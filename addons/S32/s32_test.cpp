#include "activation_client.hpp"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <vector>
namespace {
int failures=0;
void check(bool ok,const char* what){if(!ok){std::printf("FAIL %s\n",what);++failures;}else std::printf("PASS %s\n",what);}
struct Mock{
SOCKET listener;
std::string response;
std::string captured;
std::thread worker;
std::atomic<bool> accepted;
std::atomic<bool> capturedReady;
unsigned short port;
Mock(std::string r):listener(INVALID_SOCKET),response(std::move(r)),accepted(false),capturedReady(false),port(0){
listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);addr.sin_port=0;
bind(listener,reinterpret_cast<sockaddr*>(&addr),sizeof(addr));
socklen_t len=sizeof(addr);getsockname(listener,reinterpret_cast<sockaddr*>(&addr),&len);port=ntohs(addr.sin_port);
listen(listener,1);
worker=std::thread([this]{run();});
ULONGLONG until=GetTickCount64()+5000;while(!accepted&&GetTickCount64()<until)std::this_thread::yield();
}
~Mock(){if(listener!=INVALID_SOCKET)closesocket(listener);if(worker.joinable()){if(accepted)worker.join();else worker.detach();}}
void waitCapture() const{ULONGLONG until=GetTickCount64()+5000;while(!capturedReady&&GetTickCount64()<until)std::this_thread::yield();}
void run(){sockaddr_in peer{};socklen_t pl=sizeof(peer);SOCKET c=accept(listener,reinterpret_cast<sockaddr*>(&peer),&pl);accepted=true;if(c==INVALID_SOCKET)return;char buf[4096];std::string all;while(all.find("\r\n\r\n")==std::string::npos){int n=recv(c,buf,sizeof(buf),0);if(n<=0)break;all.append(buf,size_t(n));}captured=all;capturedReady=true;std::string body=response;std::string head="HTTP/1.1 200 OK\r\nDate: Wed, 25 Nov 2026 00:00:00 GMT\r\nContent-Type: text/plain\r\nContent-Length: "+std::to_string(body.size())+"\r\nConnection: close\r\n\r\n";send(c,head.data(),int(head.size()),0);if(!body.empty())send(c,body.data(),int(body.size()),0);closesocket(c);}
std::string url() const{return "http://127.0.0.1:"+std::to_string(port)+"/weblm";}
};
s32::LicensePayload payload(const std::string& base){s32::LicensePayload p;const std::string mod="modulus";std::vector<uint8_t> b(base.begin(),base.end());p.activationUrlOffset=0;p.activationUrlSize=b.size();p.modulusOffset=b.size();p.modulusSize=mod.size();b.insert(b.end(),mod.begin(),mod.end());p.bytes=b;return p;}
const std::string kCode="abc123-def456";
const std::string kQuery="activation.php?code=abc123-def456&hwid=AQIDBAUGBwg%3d&hash=e0LJpdRkshYOXIG9ouQqP9PENWQ%3d";
const std::string kOffline="dHlwZT1hY3RpdmF0aW9uJmNvZGU9YWJjMTIzLWRlZjQ1NiZod2lkPUFRSURCQVVHQndnJTNkJmhhc2g9ZTBMSnBkUmtzaFlPWElHOW91UXFQOVBFTldRJTNk";
const std::string kSerial(70,'A');
std::vector<uint8_t> hwid(){return std::vector<uint8_t>{1,2,3,4,5,6,7,8};}
void testUrls(){s32::Client c(payload("http://127.0.0.1:1/weblm"),hwid());std::string u;check(c.buildUrl(kCode,false,u),"online buildUrl succeeded");check(u=="http://127.0.0.1:1/weblm/"+kQuery,"online URL byte-exact");check(c.buildUrl(kCode,true,u),"offline buildUrl succeeded");check(u==kOffline,"offline URL byte-exact");s32::Client p(payload("http://127.0.0.1:1/weblm/"),hwid());check(p.buildUrl(kCode,false,u)&&u=="http://127.0.0.1:1/weblm/"+kQuery,"trailing slash not doubled");s32::Client bad(payload(""),hwid());check(!bad.buildUrl(kCode,false,u),"empty server URL fails closed");s32::Client bc(payload("http://127.0.0.1:1/weblm"),hwid());check(!bc.buildUrl("bad!code",false,u),"bad code fails closed");s32::LicensePayload pm=payload("http://127.0.0.1:1/weblm");pm.modulusSize=4;pm.bytes.resize(pm.modulusOffset+4);pm.bytes[pm.modulusOffset+3]='6';s32::Client cm(pm,hwid());check(cm.buildUrl(kCode,false,u)&&u.find("&hash=r5fiI4oUyHVh%2f%2b%2fwhnPAfM4Ae50%3d")!=std::string::npos,"base64 hash escaped with lowercase percent hex");}
void testWire(){Mock m("OK\n"+kSerial);s32::Client c(payload(m.url()),hwid());auto r=c.activate(kCode);check(r.status==s32::Status::Ok,"activate OK status");check(r.serial==kSerial,"activate returned serial");check(r.url==m.url()+"/"+kQuery,"activate URL recorded");check(r.serverDate==((2026u<<16)|(11u<<8)|25u),"Date header parsed");m.waitCapture();std::string first=m.captured.substr(0,m.captured.find("\r\n"));check(first=="GET /weblm/"+kQuery+" HTTP/1.1","wire request line byte-exact");check(m.captured.find("User-Agent: Mozilla/4.0 (compatible; MSIE 6.0; Windows NT 5.1)")!=std::string::npos,"wire user-agent exact");check(m.captured.find("Content-Length")==std::string::npos,"no request body");}
void testDiagnostics(){struct Case{std::string body;s32::Status expected;const char* name;};Case cases[]={{"BAD",s32::Status::BadCode,"BAD maps BadCode"},{"BANNED",s32::Status::Banned,"BANNED maps Banned"},{"USED",s32::Status::AlreadyUsed,"USED maps AlreadyUsed"},{"EXPIRED",s32::Status::Expired,"EXPIRED maps Expired"},{"NO\n"+kSerial,s32::Status::BadReply,"non-OK two-line maps BadReply"},{"OK\nshort",s32::Status::BadReply,"short serial maps BadReply"},{"OK",s32::Status::BadReply,"missing newline maps BadReply"},{"",s32::Status::NoConnection,"empty body maps NoConnection"}};for(const Case& t:cases){Mock m(t.body);s32::Client c(payload(m.url()),hwid());auto r=c.activate(kCode);check(r.status==t.expected,t.name);}}
void testDeactivation(){Mock m("OK");std::string url;const std::string serial="AQIDBAUGBwg=";s32::Client c(payload(m.url()),hwid());auto r=c.deactivate(serial);check(r.status==s32::Status::Ok,"deactivate OK status");check(r.url==m.url()+"/deactivation.php?hash=3VeDvPHpACvACtW4OpXtbk67StU%3d","deactivate URL byte-exact");m.waitCapture();std::string first=m.captured.substr(0,m.captured.find("\r\n"));check(first=="GET /weblm/deactivation.php?hash=3VeDvPHpACvACtW4OpXtbk67StU%3d HTTP/1.1","deactivate wire request line");Mock m2("ERROR");s32::Client c2(payload(m2.url()),hwid());check(c2.deactivate(serial).status==s32::Status::Corrupted,"ERROR maps Corrupted");Mock m3("UNKNOWN");s32::Client c3(payload(m3.url()),hwid());check(c3.deactivate(serial).status==s32::Status::SerialUnknown,"UNKNOWN maps SerialUnknown");s32::Client c4(payload(m3.url()),hwid());check(c4.deactivate("").status==s32::Status::BadCode,"empty serial fails closed");}
void testNoConnection(){s32::Client c(payload("http://127.0.0.1:1/weblm"),hwid());auto r=c.activate(kCode);check(r.status==s32::Status::NoConnection,"closed port maps NoConnection");check(s32::statusName(r.status)=="ACTIVATION_NO_CONNECTION","diagnostic name exact");}
}
int main(){WSADATA w{};WSAStartup(MAKEWORD(2,2),&w);testUrls();testWire();testDiagnostics();testDeactivation();testNoConnection();WSACleanup();std::printf("%s (%d failures)\n",failures?"FAILED":"OK",failures);return failures?1:0;}

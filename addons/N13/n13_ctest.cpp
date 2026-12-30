#include "n13_comparands.hpp"
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
namespace{
using u=std::uint32_t;
u fnv(const std::string& s,std::size_t limit,bool lower){u h=0x811c9dc5u;for(std::size_t i=0u;i<s.size()&&i<limit;++i){unsigned char c=static_cast<unsigned char>(s[i]);if(lower)c=static_cast<unsigned char>(std::tolower(c));h=(h^c)*0x01000193u;}return h;}
u xor_ascii(const std::string& s){u h=5381u;for(char ch:s){unsigned char c=static_cast<unsigned char>(ch);h=(h*33u)^c;}return h;}
u xor_wide(const std::string& s){u h=5381u;for(char ch:s){h=(h*33u)^static_cast<unsigned char>(ch);h=(h*33u)^0u;}return h;}
u add_ascii(const std::string& s){u h=5381u;for(char ch:s){unsigned char c=static_cast<unsigned char>(ch);h=h*33u+c;}return h;}
int checks=0;
int failures=0;
void check(bool ok,const char* label){++checks;if(!ok){++failures;std::cout<<"FAIL "<<label<<"\n";}}
}
int main(){
std::size_t rows=0u;
std::string names[128u];
std::size_t name_count=0u;
for(const auto&t:n13::kTriples){
if(t.name==nullptr)continue;
++rows;
const std::string s(t.name);
bool seen=false;
for(std::size_t i=0u;i<name_count;++i)if(names[i]==s)seen=true;
if(!seen&&name_count<128u)names[name_count++]=s;
check(t.caller!=0u&&t.push!=0u&&t.string_rva!=0u,"byte-linked rvas");
check(fnv(s,s.size(),false)==t.fnv_raw,"fnv raw hash");
check(fnv(s,8u,false)==t.fnv_first8,"fnv first8 hash");
check(fnv(s,s.size(),true)==t.fnv_lower,"fnv lowercase hash");
check(xor_ascii(s)==t.djb2_xor_ascii,"djb2 xor ascii");
check(xor_wide(s)==t.djb2_xor_wide,"djb2 xor wide");
check(add_ascii(s)==t.djb2_add_ascii,"djb2 add ascii");
}
check(rows==74u,"74 verified hash-name triples");
check(name_count==66u,"66 unique api names");
check(n13::kLiveCalls==164u,"164 live calls");
check(n13::kCallsWithName==116u,"116 calls with name");
check(n13::kByteLinkedCalls==82u,"82 byte-linked calls");
check(n13::kComparandsAtCaller==0u,"no comparand at caller");
std::cout<<"N13 triples="<<rows<<" names="<<name_count<<" linked="<<n13::kByteLinkedCalls<<" comparands="<<n13::kComparandsAtCaller<<"\n";
return failures==0?0:1;}

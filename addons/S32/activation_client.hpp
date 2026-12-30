#ifndef S32_ACTIVATION_CLIENT_HPP
#define S32_ACTIVATION_CLIENT_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace s32 {
enum class Status : int { Ok=0, SmallBuffer=1, NoConnection=2, BadReply=3, Banned=4, Corrupted=5, BadCode=6, AlreadyUsed=7, SerialUnknown=8, Expired=9, NotAvailable=10 };
struct LicensePayload {
std::vector<uint8_t> bytes;
size_t activationUrlOffset=0;
size_t activationUrlSize=0;
size_t modulusOffset=0;
size_t modulusSize=0;
};
struct RequestResult {
Status status=Status::NotAvailable;
std::string url;
std::string response;
std::string serial;
uint32_t serverDate=0;
};
class Client {
public:
Client(LicensePayload payload,std::vector<uint8_t> hwid);
bool buildUrl(const std::string& code,bool offline,std::string& out) const;
RequestResult activate(const std::string& code) const;
RequestResult deactivate(const std::string& serial) const;
private:
bool verifyCode(const std::string& code) const;
bool appendFields(const std::string& code,const std::string& hash,bool offline,std::string& out) const;
bool buildDeactivationUrl(const std::string& hash,std::string& out) const;
bool send(const std::string& url,std::string& response,uint32_t& serverDate) const;
LicensePayload payload_;
std::vector<uint8_t> hwid_;
};
std::string statusName(Status s);
}
#endif

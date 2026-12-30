#include "n09_evidence.hpp"
#include <cstddef>
#include <cstring>
namespace n09{
std::size_t fn_count() noexcept{std::size_t n=0u;for(const auto&f:kFns)if(f.name!=nullptr)++n;return n;}
std::size_t cst_count() noexcept{std::size_t n=0u;for(const auto&c:kCst)if(c.text!=nullptr)++n;return n;}
std::size_t flag_count(std::uint8_t bit) noexcept{std::size_t n=0u;for(const auto&c:kCst)if(c.text!=nullptr&&(c.flags&bit)!=0u)++n;return n;}
bool first16_valid(std::size_t index) noexcept{if(index>=fn_count())return false;const char*h=kFns[index].first16;if(h==nullptr||std::strlen(h)!=32u)return false;for(std::size_t i=0u;i<32u;++i){const char c=h[i];if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;}return true;}
bool cst_text_valid(std::size_t index) noexcept{if(index>=cst_count())return false;const char*t=kCst[index].text;if(t==nullptr||t[0]=='\0')return false;for(std::size_t i=0u;t[i]!='\0';++i){const unsigned char c=static_cast<unsigned char>(t[i]);if(c<32u||c>126u)return false;}return true;}
}

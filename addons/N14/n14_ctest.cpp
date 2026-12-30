#include "n14_boundaries.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
namespace{
int checks=0;
int failures=0;
void check(bool ok,const char* label){++checks;if(!ok){++failures;std::cout<<"FAIL "<<label<<"\n";}}
const n14::Boundary* find(const char* station){for(const auto&b:n14::kBoundaries)if(b.station!=nullptr&&std::strcmp(b.station,station)==0)return &b;return nullptr;}
}
int main(){
std::size_t rows=0u;
for(const auto&b:n14::kBoundaries)if(b.station!=nullptr)++rows;
check(rows==14u,"14 station boundary rows");
check(find("N01")!=nullptr&&std::strcmp(find("N01")->verdict,"NOT_RECOVERED")==0,"n01 boundary");
check(find("N02")!=nullptr&&std::strcmp(find("N02")->status,"NO_VERIFIED_CLONE")==0,"n02 boundary");
check(find("N03")!=nullptr&&find("N03")->count==256u,"n03 boundary");
check(find("N05")!=nullptr&&std::strcmp(find("N05")->verdict,"NOT_RECOVERED")==0,"n05 boundary");
check(find("N06")!=nullptr&&std::strcmp(find("N06")->verdict,"NOT_ANTI_VM")==0,"n06 boundary");
check(find("N07")!=nullptr&&std::strcmp(find("N07")->verdict,"NOT_RECOVERED")==0,"n07 boundary");
check(find("N08")!=nullptr&&std::strcmp(find("N08")->verdict,"NOT_RECOVERED")==0,"n08 boundary");
check(find("N10")!=nullptr&&std::strcmp(find("N10")->verdict,"BLOCKED_BY_TOOLING")==0,"n10 boundary");
check(find("N12")!=nullptr&&std::strcmp(find("N12")->verdict,"NOT_RECOVERED")==0,"n12 boundary");
check(find("N15")!=nullptr&&std::strcmp(find("N15")->verdict,"NOT_RECOVERED")==0,"n15 boundary");
std::size_t absent=0u;
for(const auto&a:n14::kAbsences){
if(a.item==nullptr)continue;
check(std::strcmp(a.status,"ABSENT")==0,"absent verdict");
check(a.hits==0u,"zero image hits");
++absent;
}
check(absent==4u,"four absent items");
check(n14::kVariantScans==14960u,"variant scan count");
check(n14::kScannedGbTenths==15436u,"scanned bytes scale");
check(n14::kVariantHits==625u,"raw hit ledger count");
check(n14::kCandidateFunctions==17u,"clone candidates");
check(n14::kVerifiedClones==0u,"no verified clone");
check(n14::kRecoveredConstants==0u,"no recovered constant");
bool distinct=true;
for(std::size_t i=0u;i<10u;++i){check(n14::kScintillaOffsets[i]!=0u,"scintilla offset");for(std::size_t j=0u;j<i;++j)if(n14::kScintillaOffsets[i]==n14::kScintillaOffsets[j])distinct=false;}
check(distinct,"ten distinct scintilla offsets");
std::cout<<"N14 boundaries="<<rows<<" absent="<<absent<<" scintilla=10 scans="<<n14::kVariantScans<<"\n";
return failures==0?0:1;}

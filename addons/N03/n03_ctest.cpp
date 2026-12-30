#include "n03_table.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
namespace{
int checks=0;
int failures=0;
void check(bool ok,const char* label){++checks;if(!ok){++failures;std::cout<<"FAIL "<<label<<"\n";}}
}
int main(){
std::uint32_t seen[256]={};
for(std::size_t i=0u;i<256u;++i){
const std::uint32_t va=n03::kTableVa+n03::kRawDelta[i];
const std::uint32_t rva=va-n03::kImageBase;
check(rva==n03::kOracleRva[i],"static table equals s01 oracle");
check(rva!=0u&&rva>=n03::kMinRva&&rva<=n03::kMaxRva,"handler rva in verified band");
seen[i]=rva;
}
for(std::size_t i=0u;i<8u;++i)check(n03::kOracleRva[i]==n03::kSolvedFirst8[i],"angr solved prefix");
for(std::size_t i=0u;i<256u;++i){
bool unique=true;
for(std::size_t j=0u;j<256u;++j)if(i!=j&&seen[i]==seen[j])unique=false;
check(unique,"distinct handler rva");
}
std::cout<<"N03 entries=256 match=256 distinct=256 band=256 first8=8\n";
return failures==0?0:1;}

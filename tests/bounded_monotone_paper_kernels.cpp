#include "fast/convolution/detail/BoundedMonotoneModulusScore.hpp"
#include <cassert>
#include <random>
#include <iostream>
namespace pm=eez::fast::bounded_monotone_min_plus_detail::paper_minplus;
namespace cc=pm::coefficient_detail;
namespace ss=pm::score_detail;
using u64=uint64_t;using U=__uint128_t;using I=__int128_t;
static U brute(const std::vector<u64>& a,const std::vector<u64>& b,const std::vector<u64>& prev,
               u64 q,u64 bucket){
 U ans=0;
 for(size_t k=0;k<prev.size();++k){
  size_t lo=k>=b.size()?k-b.size()+1:0, hi=std::min(k,a.size()-1);
  for(size_t i=lo;i<=hi;++i){
   size_t j=k-i;
   if(i!=lo && a[i]/bucket==a[i-1]/bucket && b[j]/bucket==b[j+1]/bucket)continue;
   for(int c=0;c<3;++c){
    I d=I(a[i])+b[j]-2*I(prev[k])-c;
    I L=-4*I(bucket),R=4*I(bucket);
    I off=(d-L)%I(q);if(off<0)off+=I(q);
    if(off<=R-L) ans+=U((R-L-off)/q+1);
   }
  }
 }
 return ans;
}
int main(){
 std::mt19937_64 rr(368115);
 for(int z=0;z<360;++z){
  size_t n=1+rr()%80,m=1+rr()%90,q=1+rr()%47, bucket=uint64_t(1)<<(rr()%10); if(z%8==0)bucket=UINT64_MAX;
  std::vector<u64>a(n),b(m),prev(n+m-1);
  for(auto&x:a)x=(z%2?rr()%19:rr());
  for(auto&x:b)x=(z%2?rr()%21:rr());
  for(auto&x:prev)x=rr();
  std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
  auto ref=brute(a,b,prev,q,bucket); auto res=pm::modulus_score(a,b,prev,q,bucket);assert(res==ref);
  ss::Data d(a,b,prev,q,bucket);
  assert(d.base+d.direct()==ref);assert(d.base+ss::flat_remainder(d)==ref);
  assert((d.base+ss::streamed_remainder<cc::F998,uint32_t>(d)==ref));
  if(z%4==0)assert((d.base+ss::streamed_remainder<cc::FGold,uint64_t>(d)==ref));
  if(z%15==0){const u64 bigq=UINT64_MAX-rr()%55;assert(pm::modulus_score(a,b,prev,bigq,bucket)==brute(a,b,prev,bigq,bucket));}
  cc::Targets target(n+m-1);std::vector<uint32_t> ra(n),rb(m);
  uint32_t lim=uint32_t(rr()%26);
  for(auto&x:ra)x=rr()%(lim+1);
  for(auto&x:rb)x=rr()%(lim+1);
  for(auto&row:target)for(auto&x:row)x=(rr()%6?int(rr()%(2*lim+2))-2:INT64_MAX);
  size_t w=*std::max_element(ra.begin(),ra.end())+*std::max_element(rb.begin(),rb.end())+1;
  auto truth=cc::direct(ra,rb,target);assert(pm::count_exact(ra,rb,target)==truth);assert(cc::flat(ra,rb,target,w)==truth);
  assert((cc::streamed<cc::F998,uint32_t>(ra,rb,target,w)==truth));
  if(z%4==0)assert((cc::streamed<cc::FGold,uint64_t>(ra,rb,target,w)==truth));
 }
 std::cout<<"360 seeded comparisons per kernel (direct/flat/stream 998, 90 Goldilocks), arbitrary targets & coarse congruence scores.\n";
}

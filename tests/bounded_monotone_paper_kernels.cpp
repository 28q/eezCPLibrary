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

// Independent of count_exact and of the aggregated dyadic proxy: form both
// target witnesses directly with wide arithmetic; separately compare the proxy
// against the brute signed-ranges formula above.
static void packed_and_aggregate(){
 std::mt19937_64 rng(78619);
 const u64 qs[]={1,2,3,7,16,17,127,128,129,251,255,256,257,2048,32767,32768,
                 49191,65535,65536,65537,1073741824u,2147483647u,2147483648u,4294967295u,u64(1)<<32};
 for(int z=0;z<30;++z){
  const size_t n=z%6?1+rng()%52:1, m=z%5?1+rng()%59:1;
  std::vector<u64>A(n),B(m),P(n+m-1);
  for(auto& x:A)x=z%3?rng()%302:rng();
  for(auto& x:B)x=z%4?rng()%335:rng();
  for(auto& x:P)x=rng();
  if(z%2)std::sort(A.begin(),A.end());
  if(z%3)std::sort(B.begin(),B.end());
  const unsigned top=z?unsigned(rng()%8):63;
  for(u64 q:qs){
   std::vector<uint32_t>a(n),b(m);
   for(size_t i=0;i<n;++i)a[i]=uint32_t(A[i]%q);
   for(size_t j=0;j<m;++j)b[j]=uint32_t(B[j]%q);
   cc::ResidueCounts want(P.size());
   for(size_t i=0;i<n;++i)for(size_t j=0;j<m;++j)
    for(unsigned c=0;c<2;++c)want[i+j][c]+=(u64(a[i])+b[j])%q==(2*U(P[i+j])+c)%q;
   assert(want==pm::count_residue2(a,b,P,q));
   if(q<=256 && std::has_single_bit(q) && z<9){
    assert((want==cc::cyclic_residue2<cc::F998,uint32_t>(a,b,P,q)));
    assert((want==cc::cyclic_residue2<cc::FGold,uint64_t>(a,b,P,q)));
   }
   if(q<=257 && z<19){
    U ref=0;for(unsigned s=0;s<=top;++s)ref+=brute(A,B,P,q,u64(1)<<s);
    assert(ref==pm::modulus_score_all(A,B,P,q,u64(1)<<top));
   }
  }
 }
 // Even 64 byte lanes must flush before any lane reaches 256. Both residues
 // get a long sequence of equal witnesses; odd q also tests sum overflow in u8.
 for(const u64 q:{251u,256u}){
  const size_t n=16419;
  std::vector<uint32_t> a(n,130),b(n,125);
  std::vector<u64> prev(2*n-1,127);
  auto t=pm::count_residue2(a,b,prev,q);
  for(size_t k=0;k<t.size();++k)assert(t[k][0]==0 && t[k][1]==std::min(k+1,t.size()-k));
 }
}

int main(){
 packed_and_aggregate();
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

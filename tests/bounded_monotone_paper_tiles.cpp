// Independent small oracle for exact single- and multi-bit refinements.
#include "fast/convolution/detail/BoundedMonotoneRefineTiles.hpp"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>
using namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail;
std::mt19937_64 rng(7); unsigned cases,yes,no,limited;
V brute(const V&a,const V&b,unsigned step){V c(a.size()+b.size()-1,~U(0));for(unsigned i=0;i<a.size();i++)for(unsigned j=0;j<b.size();j++)c[i+j]=std::min(c[i+j],(a[i]/step)+(b[j]/step));return c;}
void ck(bool b,const char*s){if(!b){std::fprintf(stderr,"failed %s t=%u\n",s,cases);std::abort();}}
void check(const V&a,const V&b,bool both=true){
 unsigned step = 1u << (1+(cases%10)); auto prev=brute(a,b,step),ref=brute(a,b,1);
 auto vp=run(a,b,prev,~U(0),portable,step);ck(vp.empty()||vp==ref,"portable");
 auto vd=run(a,b,prev,~U(0),kernel(),step);ck(vp==vd,"native");if(vp.empty()){++no;}else{++yes;
   if(both){auto vr=run(b,a,prev,~U(0),kernel(),step);ck(vr==vp,"swap");}}
 for(auto w:{U(0),U(1),U(2),U(32),U(111),U(2222),U(rng()%40000)}){auto zw=run(a,b,prev,w,portable,step);ck(zw.empty()||zw==ref,"work");if(!zw.empty())++limited;}
 ++cases;
}
int main(){static constexpr int ns[]={1,8,15,16,17,31,32,33,47,48,63,64,65,95,96,127,128,129,159,255};
 for(int t=0;t<1100;t++){int n=ns[rng()%20],m=ns[rng()%20],s=t%10;
 auto gen=[&](int n){V a(n);for(int i=1;i<n;i++)a[i]=a[i-1]+rng()%(1+(s%5+1)*3)*(s==6?U(1)<<32:s==8?U(1)<<18:U(1));if(s==2||s==3)a.back()+=rng()%(U(1)<<s);if(s==4)a.back()+=((U(1)<<30)+rng()%2048)-1024;if(s==9)a.back()+=U(1)<<50;return a;};check(gen(n),gen(m));}
 for(int n:ns)for(int m:ns){V a(n),b(m);for(int i=0;i<n;i++)a[i]=(U(1)<<40)*i;for(int j=0;j<m;j++)b[j]=(U(1)<<40)*j;check(a,b,false);}
 ck(yes>500&&no>500&&limited>0,"coverage");
 V x{0}, y(16), prev(16);ck(run(x,y,prev,~U(0),portable,0).empty(),"invalid zero step");
 V x2(32),y2(40),p2(71);for (const U z:{U(0),U(1),U(1025),~U(0)})
     ck(run(x2,y2,p2,~U(0),portable,z).empty(),"invalid step");
 std::printf("tile-audit cases=%u accepted=%u declined=%u limited return=%u\n",cases,yes,no,limited);}

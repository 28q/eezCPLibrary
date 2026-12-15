#include "../fast/data-structure/TravelBeats.hpp"
#include <cassert>
#include <random>
using I=std::int64_t;using W=__int128_t;using D=eez::fast::TravelBeats;
I edit(int type,I old,I x){return type==0?old+x:type==1?std::min(old,x):std::max(old,x);}
W abs_w(I a,I b){return a>=b?W(a)-b:W(b)-a;}
void verify(D::Stats z,const std::vector<I>& a,const std::vector<W>& dist,int l,int r){
 I low=a[l],high=a[l];int cl=0,ch=0;W sum=0,mov=0;
 for(int i=l;i<r;++i){low=std::min(low,a[i]);high=std::max(high,a[i]);sum+=a[i];mov+=dist[i];}
 for(int i=l;i<r;++i){cl+=a[i]==low;ch+=a[i]==high;}
 assert(z.count==r-l&&z.sum==sum&&z.travel==mov&&z.low==low&&z.high==high&&z.low_count==cl&&z.high_count==ch);
}
int main(){
 std::mt19937 rng(53769);
 for(int tc=0;tc<360;++tc){
  int n=1+rng()%103;std::vector<I>a(n);std::vector<W> history(n);
  for(auto& x:a)x=int(rng()%25)-12;
  D d(a);
  for(int q=0;q<350;++q){
   int l=rng()%n,r=rng()%n;if(l>r)std::swap(l,r);++r;
   int change=rng()%3;I x=int(rng()%41)-20;
   if(q%4==0&&change!=0){
    auto b=a;std::sort(b.begin()+l,b.begin()+r);
    if(change==1&&r-l>=2)x=b[r-2];
    if(change==2&&r-l>=2)x=b[l+1];
   }
   if(change==0)d.add(l,r,x);else if(change==1)d.chmin(l,r,x);else d.chmax(l,r,x);
   for(int i=l;i<r;++i){I y=edit(change,a[i],x);history[i]+=abs_w(a[i],y);a[i]=y;}
   int u=rng()%n,v=rng()%n;if(u>v)std::swap(u,v);++v;
   verify(d.stats(u,v),a,history,u,v);
   if(q%13==0)for(int j=0;j<n;++j)verify(d.stats(j,j+1),a,history,j,j+1);
  }
 }
 I a=std::numeric_limits<I>::min(),b=std::numeric_limits<I>::max();
 D range({a,b,a,b});
 range.chmin(0,4,a);range.chmax(0,4,b);range.chmin(0,4,a);
 assert(range.stats(0,4).travel==10*(W(b)-a));
 assert(range.stats(1,3).travel==5*(W(b)-a));
 int bad=0;
 try{range.add(1,3,-1);}catch(const std::overflow_error&){++bad;}
 assert(range.stats(0,4).sum==4*W(a)&&range.stats(0,4).travel==10*(W(b)-a));
 try{(void)range.stats(-1,0);}catch(const std::out_of_range&){++bad;}
 D empty({});empty.add(0,0,b);assert(empty.stats(0,0).count==0&&bad==2);
}

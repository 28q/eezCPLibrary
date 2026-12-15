#include "../fast/fps/BoxSeries.hpp"
#include <cassert>
#include <random>
struct F{
 int v;
 explicit F(int x):v((x%289+289)%289){}
 bool operator==(const F&)const=default;
 F operator+(F x)const{return F(v+x.v);}
 F operator-(F x)const{return F(v-x.v);}
 F operator*(F x)const{return F(v*x.v);}
};
F pow(F a,int p){F z(1);for(;p;p>>=1,a=a*a)if(p&1)z=z*a;return z;}
using V=std::vector<F>;
void transform(V& a,bool inverse){
 int n=a.size();assert(272%n==0);
 auto r=pow(F(3),272/n);if(inverse)r=pow(r,271);
 V b(n,F(0));
 for(int i=0;i<n;++i)for(int j=0;j<n;++j)b[i]=b[i]+a[j]*pow(r,i*j);
 if(inverse)for(auto& x:b)x=x*pow(F(n),271);
 a.swap(b);
}
V direct(const std::vector<int>&s,const V&a,const V&b){
 int n=a.size();V c(n,F(0));
 for(int i=0;i<n;++i)for(int j=0;j<n;++j){
  int x=i,y=j;bool keep=true;
  for(int d:s){keep=keep&&(x%d+y%d<d);x/=d;y/=d;}
  if(keep)c[i+j]=c[i+j]+a[i]*b[j];
 }
 return c;
}
F dot(const V&a,const V&b){F x(0);for(size_t i=0;i<a.size();++i)x=x+a[i]*b[i];return x;}
int main(){
 std::mt19937 rng(51377);
 for(auto s:std::vector<std::vector<int>>{{},{1,1},{7},{2,3},{2,2,2},{1,2,2,1,2}}){
  eez::fast::BoxSeries<F,decltype(&transform)> box(s,transform);
  int n=box.size();
  for(int tc=0;tc<220;++tc){
   V a(n,F(0)),b=a,w=a;
   for(int i=0;i<n;++i){a[i]=F(int(rng()%289));b[i]=F(int(rng()%289));w[i]=F(int(rng()%289));}
   if(n>1&&tc%2)a[1]=F(17);
   if(a[0].v%17==0)a[0]=F(1);
   assert(box.multiply(a,b)==direct(s,a,b));
   auto t=box.transpose(a,w);
   for(int j=0;j<n;++j){V u(n,F(0));u[j]=F(1);assert(t[j]==dot(direct(s,a,u),w));}
   V z(n,F(0));z[0]=pow(a[0],271);
   for(int j=1;j<n;++j)z[j]=F(0)-direct(s,a,z)[j]*z[0];
   assert(box.inverse(a,z[0])==z&&direct(s,a,z)[0]==F(1));
  }
 }
 int bad=0;
 try{(void)eez::fast::BoxSeries<F,decltype(&transform)>({0},transform);}catch(const std::invalid_argument&){++bad;}
 try{(void)eez::fast::BoxSeries<F,decltype(&transform)>({1<<29,2},transform);}catch(const std::length_error&){++bad;}
 eez::fast::BoxSeries<F,decltype(&transform)> box({2},transform);
 try{(void)box.inverse({F(17),F(2)},F(1));}catch(const std::invalid_argument&){++bad;}
 try{(void)box.multiply({},{});}catch(const std::invalid_argument&){++bad;}
 auto change=[](V& a,bool){a.pop_back();};
 eez::fast::BoxSeries<F,decltype(change)> malformed({2},change);
 try{(void)malformed.transpose({F(1),F(0)},{F(0),F(0)});}catch(const std::invalid_argument&){++bad;}
 assert(bad==5);
}

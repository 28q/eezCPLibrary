#include "../fast/convolution/ResidueProduct.hpp"
#include <cassert>
#include <random>
struct Z8{
 int v;
 explicit Z8(int a=0):v(a&7){}
 Z8 operator+(Z8 b)const{return Z8(v+b.v);}
 Z8 operator*(Z8 b)const{return Z8(v*b.v);}
 bool operator==(const Z8&)const=default;
};
struct MinPlus{
 int v;
 explicit MinPlus(int a=0):v(a? a:1000000){}
 MinPlus operator+(MinPlus b)const{return MinPlus(std::min(v,b.v));}
 MinPlus operator*(MinPlus b)const{return MinPlus(v==1000000||b.v==1000000?0:v+b.v);}
 bool operator==(const MinPlus&)const=default;
};
template<class F>void run(int rounds){
 std::mt19937 rng(58131);
 auto conv=[](const std::vector<F>& a,const std::vector<F>& b){
  std::vector<F> c(a.size()+b.size()-1,F(0));
  for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
  return c;
 };
 for(auto [p,k]:std::vector<std::pair<int,int>>{{2,0},{17,0},{2,1},{2,2},{2,3},{2,4},{2,7},{3,2},{3,4},{5,3},{7,2},{11,2},{17,2}}){
  eez::fast::ResidueProduct plan(p,k);int n=plan.size();
  for(int z=0;z<rounds;++z){
   std::vector<F> a(n),b(n),w(n),ans(n),dual(n);
   for(int i=0;i<n;++i){a[i]=F(int(rng()%9));b[i]=F(int(rng()%9));w[i]=F(int(rng()%9));}
   for(int i=0;i<n;++i)for(int j=0;j<n;++j){
    int h=int(1LL*i*j%n);
    ans[h]=ans[h]+a[i]*b[j];dual[j]=dual[j]+a[i]*w[h];
   }
   assert(plan.multiply(a,b,conv)==ans&&plan.transpose(a,w,conv)==dual);
  }
 }
}
int main(){
 run<Z8>(100);run<MinPlus>(70);
 int bad=0;
 try{(void)eez::fast::ResidueProduct(9,3);}catch(const std::invalid_argument&){++bad;}
 try{(void)eez::fast::ResidueProduct(2,-1);}catch(const std::invalid_argument&){++bad;}
 try{(void)eez::fast::ResidueProduct(2,30);}catch(const std::length_error&){++bad;}
 eez::fast::ResidueProduct a(3,3);
 auto wrong=[](const auto&,const auto&){return std::vector<Z8>{};};
 try{(void)a.multiply(std::vector<Z8>(27),std::vector<Z8>(27),wrong);}
 catch(const std::invalid_argument&){++bad;}
 try{(void)a.transpose(std::vector<Z8>(1),std::vector<Z8>(27),wrong);}
 catch(const std::invalid_argument&){++bad;}
 assert(bad==5);
}

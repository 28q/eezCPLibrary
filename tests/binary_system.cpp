#include "../fast/linear-algebra/BinarySystem.hpp"
#include <cassert>
#include <random>
using B=eez::fast::BinarySystem;using R=B::Row;using Mat=std::vector<R>;
int words(int n){return (n+63)/64;}
bool get(const R&a,int p){return (a[p/64]>>(p%64))&1;}
void set(R&a,int p){a[p/64]|=std::uint64_t(1)<<(p%64);}
int dot(const R&a,const R&b,size_t off=0){std::uint64_t z=0;for(size_t i=0;i<b.size();++i)z^=a[off+i]&b[i];return std::popcount(z)&1;}
struct Naive{
 int n,m,w,r=0;Mat a;std::vector<int> pos;
 Naive(int n0,const Mat& input,const R* rhs=nullptr):n(n0),m(input.size()),w(words(n)),a(input){
  for(int i=0;i<m;++i){a[i].resize(w+(rhs?1:words(m)));if(rhs)a[i][w]=get(*rhs,i);else a[i][w+i/64]=std::uint64_t(1)<<(i%64);}
  for(int j=0;j<n&&r<m;++j){
   int p=r;while(p<m&&!get(a[p],j))++p;if(p==m)continue;
   std::swap(a[p],a[r]);pos.push_back(j);
   for(int z=0;z<m;++z)if(z!=r&&get(a[z],j))for(int k=j/64;k<int(a[z].size());++k)a[z][k]^=a[r][k];
   ++r;
  }
 }
 std::pair<bool,R> solve(const R& rhs,bool inline_rhs=false)const{
  R x(w);for(int i=0;i<m;++i){int b=inline_rhs?a[i][w]:dot(a[i],rhs,w);
   if(i>=r){if(b)return {false,{}};}else if(b)set(x,pos[i]);
  }
  return {true,x};
 }
};
int main(){
 std::mt19937_64 rng(523117);
 for(int tc=0;tc<800;++tc){
  int n=rng()%155,m=rng()%132;
  Mat a(m,R(words(n)));
  for(int i=0;i<m;++i){
   if(i&&tc%3==0){a[i]=a[i/2];continue;}
   for(auto&x:a[i])x=rng();
   if(n%64)a[i].back()&=(std::uint64_t(1)<<(n%64))-1;
  }
  B f(n,a,1+rng()%10);Naive ref(n,a);
  assert(f.rank()==ref.r);
  auto ker=f.kernel();
  assert(ker.size()==std::size_t(n-ref.r));
  for(const auto& x:ker)for(const auto& row:a)assert(dot(row,x)==0);
  Naive indep(n,ker);
  assert(indep.r==int(ker.size()));
  for(int q=0;q<9;++q){
   R rhs(words(m)),w(words(n));
   for(auto&x:w)x=rng();
   if(n%64)w.back()&=(std::uint64_t(1)<<(n%64))-1;
   for(int i=0;i<m;++i)if(q%2?dot(a[i],w):bool(rng()%2))set(rhs,i);
   auto result=f.solve(rhs);auto expected=ref.solve(rhs);
   assert(result.feasible==expected.first);
   if(result.feasible){
    assert(result.solution==expected.second&&result.obstruction.empty());
    for(int j=0;j<m;++j)assert(dot(a[j],result.solution)==get(rhs,j));
   }else{
    assert(result.solution.empty()&&dot(result.obstruction,rhs));
    R z(words(n));for(int j=0;j<m;++j)if(get(result.obstruction,j))
     for(int k=0;k<words(n);++k)z[k]^=a[j][k];
    assert(z==R(words(n)));
   }
  }
  auto inv=f.inverse();
  assert(bool(inv)==(n==m&&ref.r==n));
 }
 int n=129;
 Mat upper(n,R(words(n)));
 for(int i=0;i<n;++i){set(upper[i],i);for(int j=i+1;j<n;++j)if(rng()%2)set(upper[i],j);}
 auto inverse=B(n,upper).inverse();assert(inverse);
 for(int i=0;i<n;++i)for(int j=0;j<n;++j){
  bool a0=false;for(int k=0;k<n;++k)a0^=get(upper[i],k)&&get((*inverse)[k],j);
  assert(a0==(i==j));
 }
 int bad=0;
 try{(void)B(2,{{4}});}catch(const std::invalid_argument&){++bad;}
 try{(void)B(64,{{1,0}});}catch(const std::invalid_argument&){++bad;}
 try{(void)B(1,{},11);}catch(const std::invalid_argument&){++bad;}
 try{(void)B(1,{{1}}).solve({2});}catch(const std::invalid_argument&){++bad;}
 assert(bad==4);
}

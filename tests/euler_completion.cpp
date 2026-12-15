#include "../fast/graph/EulerCompletion.hpp"
#include <cassert>
#include <map>
#include <numeric>
#include <random>
#include <vector>
using E=std::pair<int,int>;
template<int P>
struct F{
 int v;
 explicit F(int x):v((x%P+P)%P){}
 bool operator==(const F&)const=default;
 F operator+(F o)const{return F(v+o.v);}
 F operator-(F o)const{return F(v-o.v);}
 F operator*(F o)const{return F(v*o.v);}
 F inv()const{
  assert(v);
  for(int i=1;i<P;++i)if(i*v%P==1)return F(i);
  throw std::logic_error("not a prime field");
 }
};
template<int P>void oracle(int seed){
 std::mt19937 rng(seed);
 for(int tc=0;tc<520;++tc){
  int n=1+rng()%4,m=rng()%9,s=rng()%n,t=rng()%n;
  std::vector<E> e;
  if(tc%2==0){
   int v=s;for(int i=0;i<m;++i){int u=rng()%n;e.emplace_back(v,u);v=u;}
   t=v;std::shuffle(e.begin(),e.end(),rng);
  }else{
   for(int i=0;i<m;++i)e.emplace_back(rng()%n,rng()%n);
  }
  eez::fast::EulerCompletion<F<P>> f(n,e,s,t);
  std::vector<std::vector<int>> tours;
  std::vector<int> route;
  auto go=[&](auto&& self,int v,int used)->void{
   if(int(route.size())==m){if(v==t)tours.push_back(route);return;}
   for(int j=0;j<m;++j)if(!(used>>j&1)&&e[j].first==v){route.push_back(j);self(self,e[j].second,used|(1<<j));route.pop_back();}
  };
  go(go,s,0);
  assert(f.total()==F<P>(tours.size()));
  for(int i=0;i<m;++i){
   int count=0;
   for(auto& path:tours){
    for(auto it=path.rbegin();it!=path.rend();++it)if(e[*it].first==e[i].first){
     count+=*it==i;break;
    }
   }
   assert(f.last(i)==F<P>(count));
  }
  for(int q=0;q<12;++q){
   int len=rng()%(m+1);std::vector<int> p;
   if(!tours.empty()&&q%3==0){
    const auto& route0=tours[rng()%tours.size()];
    p.assign(route0.begin(),route0.begin()+len);
   }else{
    std::vector<int> perm(m);std::iota(perm.begin(),perm.end(),0);std::shuffle(perm.begin(),perm.end(),rng);
    p.assign(perm.begin(),perm.begin()+len);
    if(q%4==0&&p.size()>1)p.back()=p.front();
   }
   int global=0,local=0;
   std::vector<std::vector<int>> pref(n);
   for(int j:p)pref[e[j].first].push_back(j);
   for(auto& path:tours){
    global+=std::equal(p.begin(),p.end(),path.begin());
    std::vector<int> slot(n);bool match=true;
    for(int j:path){int u=e[j].first;if(slot[u]<int(pref[u].size())&&pref[u][slot[u]++]!=j)match=false;}
    for(int u=0;u<n;++u)match=match&&slot[u]==int(pref[u].size());
    local+=match;
   }
   assert(f.prefix(p)==F<P>(global)&&f.local_prefix(p)==F<P>(local));
  }
 }
}
int main(){
 oracle<2>(2891);oracle<3>(2892);oracle<101>(2893);
 eez::fast::EulerCompletion<F<2>> loops(1,{{0,0},{0,0},{0,0}},0,0);
 assert(loops.total()==F<2>(0)&&loops.prefix({1,0})==F<2>(1)&&loops.local_prefix({1,0})==F<2>(1));
 eez::fast::EulerCompletion<F<2>> blank(2,{},0,0);
 assert(blank.total()==F<2>(1)&&blank.prefix({})==F<2>(1));
 eez::fast::EulerCompletion<F<2>> bad(2,{},0,1);
 assert(bad.total()==F<2>(0));
 int caught=0;
 try{(void)loops.last(3);}catch(const std::out_of_range&){++caught;}
 try{(void)blank.prefix({0});}catch(const std::out_of_range&){++caught;}
 try{(void)eez::fast::EulerCompletion<F<2>>(0,{},0,0);}catch(const std::invalid_argument&){++caught;}
 assert(caught==3);
}

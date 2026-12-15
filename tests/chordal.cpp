#include "../fast/graph/Chordal.hpp"
#include <bit>
#include <cassert>
#include <random>
using eez::fast::Chordal;
using E=std::pair<int,int>;
using W=__int128_t;

bool induced_cycle_exists(const std::vector<unsigned>& adj){
 unsigned full=(1u<<adj.size())-1;
 for(unsigned s=1;s<=full;++s){
  if(std::popcount(s)<4)continue;
  bool deg2=true;
  for(unsigned a=s;a;a&=a-1)if(std::popcount(adj[std::countr_zero(a)]&s)!=2){deg2=false;break;}
  if(!deg2)continue;
  unsigned seen=s&-s,q=seen;
  while(q){unsigned v=std::countr_zero(q);q&=q-1;unsigned more=(adj[v]&s)&~seen;seen|=more;q|=more;}
  if(seen==s)return true;
 }
 return false;
}
void test(int n,const std::vector<E>& e,const std::vector<long long>& w){
 Chordal g(n,e);std::vector<unsigned> adj(n);
 for(auto [u,v]:e)if(u!=v){adj[u]|=1u<<v;adj[v]|=1u<<u;}
 auto near=[&](int a,int b){return bool(adj[a]>>b&1);};
 assert(g.chordal()==!induced_cycle_exists(adj));
 if(!g.chordal()){
  auto h=g.hole();assert(h.size()>=4);
  unsigned seen=0;
  for(int i=0;i<int(h.size());++i){
   assert(0<=h[i]&&h[i]<n&&!(seen>>h[i]&1));
   seen|=1u<<h[i];
   for(int j=0;j<i;++j)assert(near(h[i],h[j])==(j+1==i||(!j&&i+1==int(h.size()))));
  }
  return;
 }
 const auto& seq=g.order();const auto& bag=g.bags();auto& paint=g.color();
 assert(int(seq.size())==n&&int(paint.size())==n);
 unsigned suffix=(1u<<n)-1;
 for(int u:seq){
  assert(0<=u&&u<n&&(suffix>>u&1));suffix^=1u<<u;
  unsigned x=suffix&adj[u],b=0;
  for(int v:bag[u]){assert(!(b>>v&1));b|=1u<<v;}
  assert(b==(x|(1u<<u)));
  for(unsigned y=x;y;y&=y-1)assert((adj[std::countr_zero(y)]&(y&(y-1)))==(y&(y-1)));
  int closest=-1;for(int v:seq)if(x>>v&1){closest=v;break;}
  assert(g.parent()[u]==closest);
 }
 int chromatic=0;
 for(int u=0;u<n;++u){
  assert(paint[u]>=0);chromatic=std::max(chromatic,paint[u]+1);
  for(int v=0;v<u;++v)if(near(u,v))assert(paint[u]!=paint[v]);
 }
 assert(chromatic==int(g.clique().size()));
 for(int u:g.clique())for(int v:g.clique())if(u!=v)assert(near(u,v));
 auto result=g.independent(w);
 unsigned included=0;W got=0,sum=0,opt=0;
 for(int u:result.ids){assert(!(included>>u&1)&&!(adj[u]&included));included|=1u<<u;got+=w[u];}
 std::vector<W> cover(n);
 for(int i=0;i<n;++i){
  assert(result.cover[i]>=0);sum+=result.cover[i];
  for(int u:bag[i])cover[u]+=result.cover[i];
 }
 for(int i=0;i<n;++i)assert(cover[i]>=w[i]);
 for(unsigned s=1;s<(1u<<n);++s){
  bool ok=true;W x=0;
  for(unsigned y=s;y;y&=y-1){
   int v=std::countr_zero(y);if(adj[v]&s){ok=false;break;}x+=w[v];
  }
  if(ok)opt=std::max(opt,x);
 }
 assert(got==sum&&sum==result.weight&&result.weight==opt);
}
int main(){
 test(0,{},{});
 std::vector<E> all;
 for(int u=0;u<6;++u)for(int v=0;v<u;++v)all.emplace_back(u,v);
 for(unsigned s=0;s<(1u<<all.size());++s){
  std::vector<E> e;
  for(unsigned i=0;i<all.size();++i)if(s>>i&1){e.push_back(all[i]);if(i%5==0)e.push_back(all[i]);}
  if(s%7==0)e.emplace_back(2,2);
  test(6,e,{1,LLONG_MAX,-9,5,LLONG_MIN,19});
 }
 std::mt19937 rng(82889);
 for(int tc=0;tc<280;++tc){
  int n=1+rng()%12;
  std::vector<E> e;
  std::vector<long long> w(n);
  for(int u=0;u<n;++u){
   w[u]=int(rng()%100)-20;
   for(int v=0;v<u;++v)if(rng()%3==0)e.emplace_back(u,v);
  }
  test(n,e,w);
 }
 std::vector<E> cycle;
 const int n=100001;
 for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);
 Chordal long_cycle(n,cycle);
 assert(!long_cycle.chordal()&&int(long_cycle.hole().size())==n);
 for(int i=0;i<n;++i){int x=long_cycle.hole()[i],y=long_cycle.hole()[(i+1)%n];assert(std::abs(x-y)==1||std::abs(x-y)==n-1);}
 int rejected=0;
 try{(void)long_cycle.independent({});}catch(const std::logic_error&){++rejected;}
 try{(void)Chordal(1,{}).independent({});}catch(const std::invalid_argument&){++rejected;}
 try{(void)Chordal(1,{{0,1}});}catch(const std::out_of_range&){++rejected;}
 assert(rejected==3);
}

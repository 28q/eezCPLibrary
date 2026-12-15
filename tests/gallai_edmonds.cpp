#include "../fast/graph/GallaiEdmonds.hpp"
#include <bit>
#include <cassert>
#include <random>
using G=eez::fast::GallaiEdmonds;
using E=std::pair<int,int>;
int simple(int n, const std::vector<E>& edges,int skip=-1){
 std::vector<std::vector<int>> adj(n);
 for(auto [u,v]:edges)if(u!=v&&u!=skip&&v!=skip){adj[u].push_back(v);adj[v].push_back(u);}
 std::vector<int> mate(n,-1),par(n),base(n),q;
 std::vector<bool> visit(n),marked(n),seen(n);
 auto ancestor=[&](int x,int y){
  std::fill(seen.begin(),seen.end(),false);
  for(;;){x=base[x];seen[x]=true;if(mate[x]<0)break;x=par[mate[x]];}
  for(;;){y=base[y];if(seen[y])return y;y=par[mate[y]];}
 };
 auto mark=[&](int x,int b,int child){
  while(base[x]!=b){marked[base[x]]=marked[base[mate[x]]]=true;par[x]=child;child=mate[x];x=par[mate[x]];}
 };
 int ans=0;
 for(int r=0;r<n;++r)if(r!=skip&&mate[r]<0){
  std::fill(par.begin(),par.end(),-1);
  std::iota(base.begin(),base.end(),0);
  std::fill(visit.begin(),visit.end(),false);
  visit[r]=true;q.assign(1,r);
  int end=-1;
  for(std::size_t i=0;i<q.size()&&end<0;++i){
   int x=q[i];
   for(int y:adj[x]){
    if(base[x]==base[y]||mate[x]==y)continue;
    if(y==r||(mate[y]>=0&&par[mate[y]]>=0)){
     int a=ancestor(x,y);std::fill(marked.begin(),marked.end(),false);
     mark(x,a,y);mark(y,a,x);
     for(int u=0;u<n;++u)if(marked[base[u]]){base[u]=a;if(!visit[u]){visit[u]=true;q.push_back(u);}}
    }else if(par[y]<0){
     par[y]=x;
     if(mate[y]<0){end=y;break;}
     int z=mate[y];visit[z]=true;q.push_back(z);
    }
   }
  }
  if(end<0)continue;
  ++ans;
  while(end>=0){
   int a=par[end],b=mate[a];
   mate[end]=a;mate[a]=end;end=b;
  }
 }
 return ans;
}
std::vector<int> small(int n,const std::vector<E>& edges){
 std::vector<unsigned> adj(n);
 for(auto [u,v]:edges)if(u!=v){adj[u]|=1U<<v;adj[v]|=1U<<u;}
 std::vector<int> a(1<<n);
 for(unsigned mask=1;mask<a.size();++mask){
  unsigned bit=std::countr_zero(mask),rem=mask^(1U<<bit);a[mask]=a[rem];
  for(unsigned x=adj[bit]&rem;x;x&=x-1)a[mask]=std::max(a[mask],1+a[rem^(x&-x)]);
 }
 return a;
}
void witness(const std::vector<int>& ids,const std::vector<E>& e,int n,int omit,int size){
 assert((int)ids.size()==size);
 std::vector<bool> used(n);
 for(int id:ids){
  assert(0<=id&&id<int(e.size()));auto [u,v]=e[id];
  assert(u!=v&&u!=omit&&v!=omit&&!used[u]&&!used[v]);
  used[u]=used[v]=true;
 }
}

int main(){
    std::mt19937 gen(6551);
    for(int r=0;r<1700;++r){
        int n=1+gen()%13;
        std::vector<E> e;for(int m=gen()%75;m--; )e.emplace_back(gen()%n,gen()%n);
        auto dp=small(n,e);
        G a(n,e);
        assert(a.size()==dp.back());
        witness(a.matching(),e,n,-1,dp.back());
        std::vector<G::Region> regions(n,G::Region::C);
        for(int i=0;i<n;++i){
            int want=dp[(dp.size()-1)^(1U<<i)];
            assert(a.without(i)==want);
            witness(a.matching_without(i),e,n,i,want);
            if(want==a.size())regions[i]=G::Region::D;
        }
        for(auto [x,y]:e){
            if(regions[x]==G::Region::D&&regions[y]!=G::Region::D)regions[y]=G::Region::A;
            if(regions[y]==G::Region::D&&regions[x]!=G::Region::D)regions[x]=G::Region::A;
        }
        std::vector<int> barrier;
        for(int i=0;i<n;++i){
            assert(a.region(i)==regions[i]);
            if(regions[i]==G::Region::A)barrier.push_back(i);
            if(regions[i]!=G::Region::D)assert(a.odd_part(i)==-1);
        }
        assert(a.barrier()==barrier);
        assert(n-2*a.size()==a.odd_parts()-int(barrier.size()));
        for(int t=0;t<3;++t){
            std::vector<int> adj;
            auto q=e;
            for(int z=gen()%8;z--;){int i=gen()%n;adj.push_back(i);q.emplace_back(i,n);}
            assert(a.with_new_vertex(adj)==small(n+1,q).back());
        }
    }
    for(int t=0;t<80;++t){
        std::vector<E>e;for(int i=0;i<150;++i)e.emplace_back(gen()%40,gen()%40);
        G a(40,e);assert(a.size()==simple(40,e));
        for(int i=0;i<40;++i)assert(a.without(i)==simple(40,e,i));
    }
    constexpr int n=155555;
    std::vector<E> cycle;
    for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);
    G a(n,cycle);
    assert(a.odd_parts()==1&&a.barrier().empty());
    witness(a.matching_without(n/3),cycle,n,n/3,n/2);
    G empty(0,{});assert(empty.size()==0&&empty.matching().empty()&&empty.odd_parts()==0);
    bool caught=false;
    try{a.with_new_vertex({0,-1});}catch(const std::out_of_range&){caught=true;}
    assert(caught);caught=false;
    try{G bad(0,{ {0,0} });}catch(const std::out_of_range&){caught=true;}
    assert(caught);
}

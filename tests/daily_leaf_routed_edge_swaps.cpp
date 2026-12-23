#include "../daily/algorithm/LeafRoutedEdgeSwaps.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <string>

using eez::daily::LeafRoutedEdgeSwaps;
using A=std::vector<int>;using Edges=std::vector<std::pair<int,int>>;
static std::size_t checks=0;
static std::vector<A> words(int n,int k){
    std::vector<A> w(1);
    for (int i=0; i<n; ++i) {
        std::vector<A> next;
        for (auto a : w) {
            for (int x=0; x<k; ++x) {
                a.push_back(x);
                next.push_back(a);
                a.pop_back();
            }
        }
        w=std::move(next);
    }
    return w;
}
static std::map<A,int> bfs(const A& p,const Edges& e){
    std::map<A,int>d{{p,0}};std::queue<A>que;que.push(p);
    while(!que.empty()){
        A a=que.front();que.pop();int x=d.at(a);
        for(auto [u,v]:e){std::swap(a[u],a[v]);if(d.emplace(a,x+1).second)que.push(a);std::swap(a[u],a[v]);}
    }
    return d;
}
static std::uint64_t limit(int n,const Edges& e){
    std::vector<A>adj(n);for(auto [x,y]:e){adj[x].push_back(y);adj[y].push_back(x);}
    A seen(n);std::uint64_t sum=0;
    for(int i=0;i<n;i++)if(!seen[i]){A comp{i};seen[i]=1;for(std::size_t j=0;j<comp.size();++j){
            for(int y:adj[comp[j]])if(!seen[y]){seen[y]=1;comp.push_back(y);}
        }
        const std::uint64_t s=comp.size();sum+=s*(s-1)/2;}
    return sum;
}
static void check(const A& p,const A& q,const Edges& e,int optimal,std::uint64_t cap){
    ++checks;auto h=LeafRoutedEdgeSwaps::build(p,q,e);assert(bool(h)==(optimal>=0));if(!h)return;
    assert(h->component_bound()==cap && h->count()<=cap && h->count()>=static_cast<std::uint64_t>(optimal));
    for(int pass=0;pass<2;++pass){
        A a=p;std::size_t k=0;
        h->for_each_edge([&](std::size_t id){const auto [u,v]=e.at(id);assert(u!=v);std::swap(a[u],a[v]);++k;});
        assert(k==h->count() && a==q);
    }
}
int main(){
    for(int n=0;n<=4;++n){
        auto w=words(n,3);Edges pairs;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)pairs.emplace_back(i,j);
        for(std::size_t bits=0;bits<(std::size_t(1)<<pairs.size());++bits){
            Edges e;for(std::size_t i=0;i<pairs.size();++i)if(bits>>i&1)e.push_back(pairs[i]);
            auto bound=limit(n,e);
            for(const auto& p:w){auto d=bfs(p,e);for(const auto& q:w)check(p,q,e,d.contains(q)?d.at(q):-1,bound);}
        }
    }
    std::mt19937 gen(40021);
    for(int t=0;t<650;++t){
        int n=4+gen()%4;A p(n);for(auto& x:p)x=int(gen()%4)-2;
        Edges e;int m=gen()%(n+5);for(int i=0;i<m;i++){int u=gen()%n,v=gen()%n;e.emplace_back(u,v);if(gen()%8==0)e.emplace_back(v,u);}
        auto d=bfs(p,e);auto cap=limit(n,e);int quota=50;
        for(const auto& [q,l]:d){check(p,q,e,l,cap);if(!--quota)break;}
        A q=p;std::shuffle(q.begin(),q.end(),gen);check(p,q,e,d.contains(q)?d.at(q):-1,cap);
    }
    assert(!LeafRoutedEdgeSwaps::build(A{},A{1},{}));
    bool bad=false;try{(void)LeafRoutedEdgeSwaps::build(A{1},A{1},Edges{{0,1}});}
    catch(const std::out_of_range&){bad=true;}assert(bad);
    std::string p="aab",q="baa";Edges e{{1,0},{1,0},{2,1}};
    auto h=LeafRoutedEdgeSwaps::build(p,q,e);assert(h && h->count()<=3);
    h->for_each_edge([&](std::size_t id){assert(id!=1);auto [u,v]=e[id];std::swap(p[u],p[v]);});assert(p==q);
    std::cout<<checks<<" independent graph-BFS cases; repeated ID replays pass\n";
}

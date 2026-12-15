#include "../daily/graph/KShortestWalk.hpp"

#include <cassert>
#include <functional>
#include <random>
#include <set>

using eez::daily::KShortestWalk;
using E=KShortestWalk::Edge;
using C=KShortestWalk::Cost;
static constexpr C max=std::numeric_limits<C>::max();

static std::vector<C> oracle(int n,const std::vector<E>& edges,int s,int t,int k) {
    std::vector<std::vector<E>> g(n);
    for(auto e:edges) g[e.from].push_back(e);
    std::vector<int> pops(n);
    std::vector<C> result;
    using Item=std::pair<C,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    q.emplace(0,s);
    while(!q.empty() && int(result.size())<k) {
        auto [cost,v]=q.top(); q.pop();
        if(pops[v]++>=k) continue;
        if(v==t) result.push_back(cost);
        for(auto e:g[v]) if(cost<=max-e.weight) q.emplace(cost+e.weight,e.to);
    }
    return result;
}
static void check(const KShortestWalk& index,int n,const std::vector<E>& edges,int s,int t,int k) {
    auto wanted=oracle(n,edges,s,t,k);
    auto enumerator=index.enumerate(s);
    std::set<std::vector<int>> different;
    std::vector<std::size_t> handles;
    for(C expected:wanted) {
        auto walk=enumerator.next();
        assert(walk && walk->cost==expected);
        handles.push_back(walk->handle);
    }
    if(int(wanted.size())<k) assert(!enumerator.next() && !enumerator.next());
    for(std::size_t j=handles.size();j-- > 0;) {
        auto path=enumerator.edge_ids(handles[j]);
        assert(different.insert(path).second);
        int v=s;
        C cost=0;
        for(int i:path) {
            assert(0<=i && i<int(edges.size()));
            auto e=edges[i];
            assert(v==e.from && cost<=max-e.weight);
            v=e.to;
            cost+=e.weight;
        }
        assert(cost==wanted[j] && v==t);
    }
}

int main() {
    for(std::vector<E> edge: {
        std::vector<E>{{0,1,max},{0,1,max},{0,2,max},{2,1,1},{1,1,0},{1,2,1},{2,2,0}},
        std::vector<E>{{0,1,0},{1,0,0},{1,2,0},{2,1,0},{2,2,0},{2,2,1},{0,0,1}},
        std::vector<E>{{0,2,max},{2,1,1}},std::vector<E>{{1,0,1},{1,0,1},{0,2,0}},std::vector<E>{}
    }) {
        for(int t=0;t<3;++t) {
            KShortestWalk index(3,edge,t);
            for(int s=0;s<3;++s) check(index,3,edge,s,t,120);
        }
    }
    std::mt19937 rng(6132026);
    for(int test=0;test<4200;++test) {
        int n=1+rng()%10,m=rng()%55,t=rng()%n;
        std::vector<E> edge;
        for(int i=0;i<m;++i) {
            int u=rng()%n,v=rng()%n;
            if(test%5==0 && u>=v) continue;
            C w=i%9==0&&test%3==0 ? max-rng()%25 : C(rng()%13);
            edge.push_back({u,v,w});
        }
        KShortestWalk index(n,edge,t);
        for(int i=0;i<3;++i) check(index,n,edge,rng()%n,t,46);
    }
    {
        std::vector<E> dense;
        for(int u=0;u<90;++u) for(int v=u+1;v<90;++v)
            dense.push_back({u,v,C((u*v+v)%13)});
        KShortestWalk index(90,dense,89);
        check(index,90,dense,0,89,350);
        check(index,90,dense,73,89,350);
    }
    const int n=200000;
    std::vector<E> path;
    for(int v=0;v+1<n;++v) path.push_back({v,v+1,0});
    KShortestWalk deep(n,path,n-1);
    auto a=deep.enumerate(0),b=deep.enumerate(n-1);
    const auto first=a.next(),empty=b.next();
    assert(first && first->cost==0 && empty && empty->cost==0);
    assert(a.edge_ids(first->handle).size()==size_t(n-1));
    assert(b.edge_ids(empty->handle).empty());
    assert(!a.next() && !b.next());
    bool rejected=false;
    try { a.edge_ids(120); } catch(const std::out_of_range&) {rejected=true;}
    assert(rejected);
}

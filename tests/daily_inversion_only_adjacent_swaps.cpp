#include "../daily/algorithm/InversionOnlyAdjacentSwaps.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>

using A=std::vector<int>;using S=std::size_t;
using eez::daily::InversionSwapStatus;
using eez::daily::inversion_only_adjacent_swaps;
static S checks=0,certificates=0,replays=0;
static std::vector<A> words(int n,const A& alphabet) {
    std::vector<A> w(1);for(int j=0;j<n;++j){std::vector<A> next;
        for(auto p:w){for(int x:alphabet){p.push_back(x);next.push_back(p);p.pop_back();}}
        w.swap(next);
    }return w;
}
template<class Less> static std::map<A,int> bfs(const A& p,Less less) {
    std::map<A,int>d{{p,0}};std::queue<A>que;que.push(p);
    while(!que.empty()){
        auto a=que.front();que.pop();auto steps=d.at(a);
        for(S i=1;i<a.size();++i)if(less(a[i],a[i-1])){
            std::swap(a[i],a[i-1]);if(d.emplace(a,steps+1).second)que.push(a);std::swap(a[i],a[i-1]);
        }
    }return d;
}
template<class Less> static void check(const A& p,const A& q,Less less,int expect) {
    ++checks;auto h=inversion_only_adjacent_swaps(p,q,less);
    assert(bool(h.plan)==(expect>=0) && (h.status==InversionSwapStatus::reachable)==bool(h.plan));
    if(h.plan){
        ++replays;assert(!h.crossing && !h.mismatch_target && h.plan->stride()==1);
        assert(h.plan->count()==static_cast<std::uint64_t>(expect));A x=p;S used=0;
        h.plan->for_each_swap([&](S i,S j){
            assert(i+1==j && less(x.at(j),x.at(i)));std::swap(x[i],x[j]);++used;
        });
        assert(x==q && used==h.plan->count() && h.plan->runs().size()<=p.size());return;
    }
    auto a=p,b=q;std::stable_sort(a.begin(),a.end(),less);std::stable_sort(b.begin(),b.end(),less);
    if(a!=b){assert(h.status==InversionSwapStatus::incompatible_stable_class && h.mismatch_target);return;}
    ++certificates;assert(h.status==InversionSwapStatus::blocked_crossing && h.crossing && !h.mismatch_target);
    const auto [u,v,tu,tv]=*h.crossing;assert(u<v && tu>tv && p.at(u)==q.at(tu) && p.at(v)==q.at(tv));
    assert(!less(p[v],p[u]));
    auto occurrence=[&](const A& x,S j){int rank=0;for(S i=0;i<j;++i){
            if(!less(x[j],x[i]) && !less(x[i],x[j]))++rank;
        }return rank;};
    assert(occurrence(p,u)==occurrence(q,tu) && occurrence(p,v)==occurrence(q,tv));
}
int main(){
    auto abs_less=[](int a,int b){return std::abs(a)<std::abs(b);};
    auto all=[&](auto less){
        for(int n=0;n<=5;++n){const auto states=words(n,{-1,1,2});
            for(const A& p:states){auto d=bfs(p,less);for(const A& q:states)check(p,q,less,d.contains(q)?d.at(q):-1);}}
    };
    all(std::less<>{});all(std::greater<>{});all(abs_less);
    std::mt19937 gen(131077);
    for(int t=0;t<650;++t){A p(5+gen()%4);for(auto& x:p)x=int(gen()%7)-3;
        auto run=[&](auto less){auto d=bfs(p,less);int m=30;
            for(const auto& [q,v]:d){check(p,q,less,v);if(!--m)break;}
            auto q=p;std::shuffle(q.begin(),q.end(),gen);check(p,q,less,d.contains(q)?d.at(q):-1);};
        if(t%2)run(abs_less);else run(std::less<>{});
    }
    auto bad=inversion_only_adjacent_swaps(A{1,2,3,1},A{1,1,3,2});assert(bad.crossing);
    assert(inversion_only_adjacent_swaps(A{1},A{}).status==InversionSwapStatus::different_length);
    assert(inversion_only_adjacent_swaps(A{-1,1,2},A{1,-1,2},abs_less).mismatch_target==0);
    assert(inversion_only_adjacent_swaps(A{2,-1,1},A{-1,1,2},abs_less).plan->count()==2);
    constexpr int n=200000;A p(n),q(n);std::iota(q.begin(),q.end(),0);
    std::reverse_copy(q.begin(),q.end(),p.begin());auto h=inversion_only_adjacent_swaps(p,q);
    assert(h.plan && h.plan->count()==std::uint64_t(n)*(n-1)/2 && h.plan->runs().size()==n-1);
    auto z=inversion_only_adjacent_swaps(q,p);assert(z.crossing);
    std::cout<<checks<<" independent directed BFS pairs, "<<replays<<" shortest legal replays, "
             <<certificates<<" independently checked crossing certificates\n";
}

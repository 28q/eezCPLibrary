#include "../daily/algorithm/SwapRearrangement.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <vector>

using A = std::vector<int>;
using E = std::pair<int,int>;
using eez::daily::arbitrary_swap_plan;
using eez::daily::EdgeSwapPlan;

static unsigned long long free_checks=0, edge_checks=0;
static std::vector<A> words(int n,int k) {
    std::vector<A> all(1);
    for (int i=0;i<n;++i) {
        std::vector<A> next;
        for (auto p:all) for (int x=0;x<k;++x) {
            p.push_back(x); next.push_back(p); p.pop_back();
        }
        all=std::move(next);
    }
    return all;
}
static std::vector<E> complete(int n) {
    std::vector<E> e;
    for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) e.emplace_back(i,j);
    return e;
}
static std::map<A,int> bfs(A p,const std::vector<E>& e) {
    std::map<A,int> seen{{p,0}}; std::queue<A> q; q.push(p);
    while(!q.empty()) {
        auto x=q.front(); q.pop(); int d=seen.at(x);
        for(auto [a,b]:e) {
            std::swap(x[a],x[b]);
            if(seen.emplace(x,d+1).second) q.push(x);
            std::swap(x[a],x[b]);
        }
    }
    return seen;
}
static void free_check(const A& p,const A& q,int d) {
    ++free_checks;
    auto r=arbitrary_swap_plan(p,q);
    assert(bool(r)==(d>=0)); if(!r) return;
    auto x=p; std::set<int> colors; int wrong=0;
    for(std::size_t i=0;i<p.size();++i) if(p[i]!=q[i]) { ++wrong; colors.insert(p[i]); }
    for(auto [i,j]:r->swaps) {assert(i!=j); std::swap(x.at(i),x.at(j));}
    assert(x==q && r->lower_bound<=d && d<=int(r->swaps.size()));
    if(r->minimum()) assert(d==int(r->swaps.size()));
    if(colors.size()<=3 || int(colors.size())==wrong) assert(r->minimum());
}
static void graph_check(const A& p,const A& q,const std::vector<E>& edges,int d) {
    ++edge_checks;
    const auto r=EdgeSwapPlan::build(p,q,edges);
    assert(bool(r)==(d>=0)); if(!r) return;
    auto x=p; std::uint64_t count=0;
    r->for_each_swap([&](int a,int b) {
        assert(a!=b && (std::find(edges.begin(),edges.end(),E{a,b})!=edges.end()
                    || std::find(edges.begin(),edges.end(),E{b,a})!=edges.end()));
        std::swap(x.at(a),x.at(b)); ++count;
    });
    assert(x==q && count==r->count() && r->lower_bound()<=std::uint64_t(d));
    assert(std::uint64_t(d)<=count && (!r->minimum() || count==std::uint64_t(d)));
}
int main() {
    for(int n=0;n<=6;++n) {
        auto w=words(n,3); auto e=complete(n);
        for(const auto& p:w) {
            auto d=bfs(p,e);
            if(n<=4) for(const auto& q:w) free_check(p,q,d.contains(q)?d.at(q):-1);
            else for(const auto& [q,l]:d) free_check(p,q,l);
        }
    }
    for(int n=0;n<=4;++n) {
        auto edges=complete(n); auto w=words(n,n<=3?3:2);
        for(std::size_t mask=0;mask<(std::size_t{1}<<edges.size());++mask) {
            std::vector<E> e;
            for(std::size_t i=0;i<edges.size();++i) if((mask>>i)&1) e.push_back(edges[i]);
            for(const auto& p:w) {
                auto d=bfs(p,e);
                for(const auto& q:w) graph_check(p,q,e,d.contains(q)?d.at(q):-1);
            }
        }
    }
    std::mt19937 rng(124787);
    for(int rep=0;rep<220;++rep) {
        int n=5+rng()%3; A p(n); for(int& x:p)x=int(rng()%5)-2;
        auto g=complete(n); auto e=g;
        std::shuffle(e.begin(),e.end(),rng); e.resize(rng()%(e.size()+1));
        e.emplace_back(0,0); e.emplace_back(e.back());
        if(e.size()>2) e.emplace_back(e[0].second,e[0].first);
        auto all=bfs(p,g); auto d=bfs(p,e);
        for(const auto& [q,l]:all) {
            free_check(p,q,l); graph_check(p,q,e,d.contains(q)?d.at(q):-1);
        }
    }
    std::vector<std::string> a={"pear","pear","apple"}, b={"apple","pear","pear"};
    auto s=arbitrary_swap_plan(a,b); assert(s && s->minimum() && s->swaps.size()==1);
    assert(!arbitrary_swap_plan(A{1},A{}));
    assert(!EdgeSwapPlan::build(A{1},A{},{}));
    for(E invalid:std::vector<E>{{-1,0},{0,2}}) {
        bool threw=false;
        try {(void)EdgeSwapPlan::build(A{1,2},A{1,2},std::vector<E>{invalid});}
        catch(const std::out_of_range&) {threw=true;}
        assert(threw);
    }
    constexpr int n=100000; A p(n), q(n); std::iota(p.begin(),p.end(),0);
    std::reverse_copy(p.begin(),p.end(),q.begin());
    std::vector<E> line; for(int i=1;i<n;++i) line.emplace_back(i-1,i);
    auto plan=EdgeSwapPlan::build(p,q,line);
    assert(plan && plan->count()==std::uint64_t(n)*(n-1)/2 && plan->lower_bound()==n/2);
    std::cout << "free " << free_checks << ", graph " << edge_checks << "\n";
}

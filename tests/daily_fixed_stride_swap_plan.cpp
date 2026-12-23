#include "../daily/algorithm/FixedStrideSwapPlan.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <vector>

using eez::daily::FixedStrideSwapPlan;
using A=std::vector<int>;
using Mask=std::vector<unsigned char>;
static std::size_t checks=0;
static std::vector<A> words(int n,int alphabet) {
    std::vector<A> w(1);
    for (int i=0;i<n;++i) {
        std::vector<A> next;
        for(auto p:w) for(int a=0;a<alphabet;++a) {p.push_back(a); next.push_back(p); p.pop_back();}
        w=std::move(next);
    }
    return w;
}
static std::map<A,int> bfs(const A& p,std::size_t k,const Mask& blocked) {
    std::map<A,int> d{{p,0}}; std::queue<A> que; que.push(p);
    while(!que.empty()) {
        A x=que.front();que.pop(); int t=d.at(x);
        for(std::size_t i=0;i<x.size();++i) if(k && k<x.size()-i && (blocked.empty() || !blocked[i])) {
            std::swap(x[i],x[i+k]); if(d.emplace(x,t+1).second) que.push(x);
            std::swap(x[i],x[i+k]);
        }
    }
    return d;
}
static void check(A p,const A& q,std::size_t k,const Mask& blocked,int d) {
    ++checks;
    auto result=FixedStrideSwapPlan::build(p,q,k,blocked);
    assert(bool(result)==(d>=0)); if(!result)return;
    assert(result->count()==std::uint64_t(d) && result->stride()==k && result->runs().size()<=p.size());
    std::uint64_t compact=0;
    for(auto [from,to]:result->runs()) {
        assert(k && from>to && from<p.size() && (from-to)%k==0); compact+=(from-to)/k;
    }
    assert(compact==result->count()); std::uint64_t count=0;
    result->for_each_swap([&](std::size_t a,std::size_t b) {
        assert(b<p.size() && a<b && b-a==k && (blocked.empty() || !blocked.at(a)));
        std::swap(p.at(a),p.at(b)); ++count;
    });
    assert(p==q && count==result->count());
}
int main(){
    for(int n=0;n<=5;++n) {
        auto w=words(n,n<=4?3:2);
        for(int k=0;k<=n+1;++k) {
            int e=(k && k<n)?n-k:0;
            for(int bits=0;bits<(1<<e);++bits) {
                Mask m(e); for(int i=0;i<e;++i)m[i]=((bits>>i)&1)?255:0;
                for(const auto& p:w) {
                    auto d=bfs(p,k,m);
                    for(const auto& q:w) check(p,q,k,m,d.contains(q)?d.at(q):-1);
                }
            }
        }
    }
    std::mt19937 gen(824820);
    for(int t=0;t<600;++t){
        int n=5+gen()%5,k=1+gen()%n; A p(n);
        for(auto& x:p)x=int(gen()%4)-2;
        Mask m(n-k);
        if(t%2==0)m.clear(); else for(auto& x:m) x=(gen()%5==0);
        auto d=bfs(p,k,m);
        int budget=30;
        for(const auto& [q,v]:d) {check(p,q,k,m,v); if(!--budget)break;}
        auto q=p; std::shuffle(q.begin(),q.end(),gen);
        check(p,q,k,m,d.contains(q)?d.at(q):-1);
    }
    std::size_t big=std::numeric_limits<std::size_t>::max();
    check({1,2},{1,2},big,{},0);check({1,2},{2,1},big,{},-1);
    check({1},{},1,{},-1);
    bool thrown=false;
    try{(void)FixedStrideSwapPlan::build(A{1,2},A{1,2},1,Mask(2));}
    catch(const std::invalid_argument&){thrown=true;} assert(thrown);
    std::vector<bool> p1{true,false,false},q1{false,false,true};
    assert(FixedStrideSwapPlan::build(p1,q1,2)->count()==1);
    std::string p2="abcb",q2="cbab";
    assert(FixedStrideSwapPlan::build(p2,q2,2)->count()==1);
    std::vector<std::uint64_t> wide{0,UINT64_MAX,UINT64_MAX-1};
    auto rev=wide; std::reverse(rev.begin(),rev.end());
    assert(FixedStrideSwapPlan::build(wide,rev,1)->count()==3);
    constexpr int L=100000; A p(2*L),q(2*L); std::iota(p.begin(),p.end(),0);
    for(int i=0;i<L;++i) for(int r=0;r<2;++r)q[2*i+r]=p[2*(L-1-i)+r];
    auto large=FixedStrideSwapPlan::build(p,q,2);
    assert(large && large->count()==std::uint64_t(L)*(L-1) && large->runs().size()==2*(L-1));
    std::cout<<"BFS cases "<<checks<<", large plan "<<large->runs().size()<<" runs / "<<large->count()<<" swaps\n";
}

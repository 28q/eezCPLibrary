#include "../daily/algorithm/TwoRoundSwapPlan.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
using eez::daily::two_round_swap_plan;
using A=std::vector<int>;using E=std::pair<int,int>;using M=std::vector<E>;
static std::size_t checks=0;
static std::vector<M> matchings(int n) {
    std::vector<M> out; M edges;
    auto rec=[&](auto&& self,int covered)->void{
        int i=0;while(i<n && ((covered>>i)&1))++i;
        if(i==n){out.push_back(edges);return;}
        covered|=1<<i;self(self,covered);
        for(int j=i+1;j<n;++j) if(!((covered>>j)&1)) {
            edges.emplace_back(i,j);self(self,covered|(1<<j));edges.pop_back();
        }
    };rec(rec,0);return out;
}
static std::map<A,int> oracle(const A& p,const M& a,const M& b) {
    std::map<A,int> d;
    for(unsigned x=0;x<(1u<<a.size());++x) {
        A m=p; for(std::size_t i=0;i<a.size();++i) if(x>>i&1)std::swap(m[a[i].first],m[a[i].second]);
        for(unsigned y=0;y<(1u<<b.size());++y) {
            A q=m; for(std::size_t i=0;i<b.size();++i) if(y>>i&1)std::swap(q[b[i].first],q[b[i].second]);
            int w=std::popcount(x)+std::popcount(y);auto [it,_]=d.emplace(q,w);it->second=std::min(it->second,w);
        }
    }
    return d;
}
static void check(A p,const A& q,const M& a,const M& b,int d){
    ++checks;auto r=two_round_swap_plan(p,q,a,b);assert(bool(r)==(d>=0));if(!r)return;
    assert(r->count()==static_cast<std::size_t>(d));
    for(int j=0;j<2;++j){
        const M& allowed=j?b:a;std::set<int> seen;
        for(auto [u,v]:r->rounds[j]){
            assert(u!=v && seen.insert(u).second && seen.insert(v).second);
            assert(std::find(allowed.begin(),allowed.end(),E{u,v})!=allowed.end());
            std::swap(p.at(u),p.at(v));
        }
    }
    assert(p==q);
}
int main(){
    for(int n=0;n<=4;++n){auto all=matchings(n);std::vector<A> words;
        for(int x=0;x<(1<<n);++x){A p(n);for(int i=0;i<n;++i)p[i]=(x>>i)&1;words.push_back(p);}
        for(const auto& a:all)for(const auto& b:all) for(const auto& p:words){
            auto d=oracle(p,a,b);for(const auto& q:words)check(p,q,a,b,d.contains(q)?d.at(q):-1);
        }
    }
    std::mt19937 rng(344233);
    for(int t=0;t<3000;++t){
        int n=4+rng()%9; A p(n),q(n);for(auto& x:p)x=int(rng()%4)-2;
        auto gen=[&]{M e;A v(n);std::iota(v.begin(),v.end(),0);std::shuffle(v.begin(),v.end(),rng);
            for(int i=0;i<n;){if(i+1<n && rng()%3){e.emplace_back(v[i],v[i+1]);i+=2;}
                else{if(rng()%2)e.emplace_back(v[i],v[i]);++i;}}return e;};
        M a=gen(),b=gen();
        // Self-exchanges have no benefit; remove them only in the independent brute oracle.
        auto clean=[](M e){std::erase_if(e,[](E x){return x.first==x.second;});return e;};
        auto d=oracle(p,clean(a),clean(b));for(const auto& [target,cost]:d)check(p,target,a,b,cost);
        q=p;std::shuffle(q.begin(),q.end(),rng);check(p,q,a,b,d.contains(q)?d.at(q):-1);
    }
    std::string s="abc",t="bca";M first{{0,1}},second{{1,2}};
    assert(two_round_swap_plan(s,t,first,second)->count()==2 && !two_round_swap_plan(s,t,second,first));
    assert(!two_round_swap_plan(A{0},A{},first,second));
    bool bad=false;try{(void)two_round_swap_plan(A{1,2},A{1,2},M{{0,0},{0,1}},{});}
    catch(const std::invalid_argument&){bad=true;}assert(bad);
    bad=false;try{(void)two_round_swap_plan(A{1,2},A{1,2},{},M{{-1,1}});}
    catch(const std::out_of_range&){bad=true;}assert(bad);
    constexpr int n=200000;A p(n),q;std::iota(p.begin(),p.end(),0);q=p;
    M a,b;for(int i=0;i<n;i+=2){a.emplace_back(i,i+1);b.emplace_back(i+1,(i+2)%n);}
    for(const auto& pass:{a,b})for(auto [i,j]:pass)std::swap(q[i],q[j]);
    check(p,q,a,b,n);
    std::cout<<checks<<" direct subset comparisons including 200k alternating-cycle control\n";
}

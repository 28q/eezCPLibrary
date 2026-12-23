#include "../daily/algorithm/StarSwapPlan.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <vector>
using A=std::vector<int>;
using eez::daily::star_swap_plan;
static std::size_t checks=0;
static std::vector<A> words(int n,int k) {
    std::vector<A> w(1);
    for (int i=0;i<n;++i) {
        std::vector<A> next;
        for (auto a:w) for(int v=0;v<k;++v){a.push_back(v);next.push_back(a);a.pop_back();}
        w=std::move(next);
    }
    return w;
}
static std::map<A,int> bfs(const A& p,int h) {
    std::map<A,int> d{{p,0}};std::queue<A> que;que.push(p);
    while(!que.empty()) {
        A x=que.front();que.pop();int l=d.at(x);
        for(int i=0;i<int(p.size());++i) if(i!=h) {
            std::swap(x[i],x[h]);
            if(d.emplace(x,l+1).second) que.push(x);
            std::swap(x[i],x[h]);
        }
    }
    return d;
}
static void check(A p,const A& q,int hub,int d) {
    ++checks;
    const auto r=star_swap_plan(p,q,hub); assert(bool(r)==(d>=0)); if(!r)return;
    assert(r->hub==hub && r->count()==static_cast<std::size_t>(d));
    std::size_t wrong=0;
    for(int i=0;i<int(p.size());++i) if(i!=hub && p[i]!=q[i]) ++wrong;
    assert(r->wrong_leaves==wrong && r->count()==wrong+r->external_color_components);
    for(int v:r->leaves){assert(v!=hub);std::swap(p.at(v),p.at(hub));}
    assert(p==q);
}
int main(){
    check({},{},0,0);check({1},{},0,-1);
    for(int n=1;n<=6;++n) {
        auto w=words(n,n<=5?3:2);
        for(const auto& p:w) for(int h=0;h<n;++h) {
            auto b=bfs(p,h);
            if(n<=4 || n==6) for(const auto& q:w) check(p,q,h,b.contains(q)?b.at(q):-1);
            else for(const auto& [q,d]:b)check(p,q,h,d);
        }
    }
    std::mt19937 rng(124807);
    for(int t=0;t<90;++t) {
        A p(6+rng()%3); for(auto& c:p)c=int(rng()%6)-3;
        int h=int(rng()%p.size()); auto b=bfs(p,h);
        int quota=180;
        for(const auto& [q,d]:b) {check(p,q,h,d);if(!--quota)break;}
        auto q=p; std::shuffle(q.begin(),q.end(),rng);check(p,q,h,b.at(q));
    }
    assert(star_swap_plan(std::string("aab"),std::string("aba"))->count()==2);
    assert(star_swap_plan(std::vector<bool>{true,true,false},std::vector<bool>{true,false,true})->count()==2);
    for(int h:{-1,2}){
        bool threw=false;
        try{(void)star_swap_plan(A{0,1},A{1,0},h);}catch(const std::out_of_range&){threw=true;}
        assert(threw);
    }
    constexpr int n=200001;A p(n),q(n);std::iota(p.begin(),p.end(),0);q=p;
    for(int i=1;i<n;i+=2)std::swap(q[i],q[i+1]);
    auto large=star_swap_plan(p,q);assert(large && large->count()==300000);
    for(int i:large->leaves) std::swap(p[0],p[i]);
    assert(p==q);
    std::cout<<"BFS cases "<<checks<<", large exact witness "<<large->count()<<" swaps\n";
}

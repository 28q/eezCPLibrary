#include "../daily/string/BinaryAdjacentSwapFlip.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <vector>

namespace {
namespace d=eez::daily;
using U=std::uint64_t;
using Plan=d::BinaryAdjacentSwapFlipPlan;
std::size_t checks=0,steps=0;
std::string word(unsigned v,unsigned n) {
    std::string s(n,'0');
    for (unsigned i=0;i<n;++i) if ((v>>i)&1U) s[i]='1';
    return s;
}
std::vector<U> oracle(unsigned p,unsigned n,U a,U b) {
    using Edge=std::pair<U,unsigned>;
    std::vector<U> dist(1U<<n,std::numeric_limits<U>::max());
    std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>> queue;
    queue.emplace(0,p);dist[p]=0;
    while (!queue.empty()) {
        const auto [cost,state]=queue.top();queue.pop();
        if (cost!=dist[state])continue;
        auto go=[&](unsigned v,U w) { if(cost+w<dist[v]) {
            dist[v]=cost+w;queue.emplace(dist[v],v);
        }};
        for(unsigned i=0;i<n;++i) {
            go(state^(1U<<i),b);
            if(i+1<n && (((state>>i)^(state>>(i+1)))&1U)) go(state^(3U<<i),a);
        }
    }
    return dist;
}
void literal(std::string p,const std::string& q,const Plan& h,U a,U b) {
    U paid=0;
    for(auto i:h.turn_off) { assert(i<p.size() && p[i]=='1');p[i]='0';paid+=b; }
    for(auto [from,to]:h.slides) {
        assert(from<p.size() && to<p.size() && from!=to);
        while(from!=to) {
            auto next=to<from?from-1:from+1;
            assert(p[from]=='1'&&p[next]=='0');
            std::swap(p[from],p[next]);paid+=a;++steps;from=next;
        }
    }
    for(auto i:h.turn_on) { assert(i<p.size() && p[i]=='0');p[i]='1';paid+=b; }
    assert(paid==h.cost && p==q);
}
void expected(const std::string& p,const std::string& q,U a,U b,U answer) {
    auto h=d::binary_adjacent_swap_flip_plan(p,q,a,b);
    assert(h && h->cost==answer);
    assert(d::binary_adjacent_swap_flip_cost(p,q,a,b)==answer);
    literal(p,q,*h,a,b);
    ++checks;
}
void big(std::string p,const std::string& q,U a,U b,U answer) {
    auto h=d::binary_adjacent_swap_flip_plan(p,q,a,b).value();
    assert(h.cost==answer&&d::binary_adjacent_swap_flip_cost(p,q,a,b)==answer);
    std::set<std::size_t> alive;
    for(std::size_t i=0;i<p.size();++i)if(p[i]=='1')alive.insert(i);
    U paid=0;
    for(auto i:h.turn_off){ assert(alive.erase(i)==1);paid+=b; }
    for(auto [from,to]:h.slides){
        auto it=alive.lower_bound(std::min(from,to));
        assert(it!=alive.end() && *it==from);
        it=alive.erase(it);
        assert(it==alive.end() || *it>std::max(from,to));
        assert(alive.insert(to).second);
        paid+=a*(std::max(from,to)-std::min(from,to));
    }
    for(auto i:h.turn_on){ assert(alive.insert(i).second);paid+=b; }
    assert(paid==answer);
    for(std::size_t i=0;i<q.size();++i)assert(alive.contains(i)==(q[i]=='1'));
}
}

int main() {
    for(unsigned n=0;n<=7;++n) for(auto [a,b]:std::vector<std::pair<U,U>>{
            {0,0},{0,3},{3,0},{1,1},{1,20},{2,1},{3,2},{4,7},{9,1}}) {
        unsigned count=1U<<n;
        for(unsigned p=0;p<count;++p) {
            auto dist=oracle(p,n,a,b);const auto src=word(p,n);
            for(unsigned q=0;q<count;++q)expected(src,word(q,n),a,b,dist[q]);
        }
    }
    const U max=std::numeric_limits<U>::max();
    expected("001","100",max/2,max,2*(max/2));
    expected("000","101",max,max/2,2*(max/2));
    expected("01","10",max,max,max);
    expected("0","1",max,max,max);
    for(auto [a,b]:std::vector<std::pair<U,U>>{{0,max},{max,max},{max-1,max}}) {
        for(bool witness:{false,true}) {
            bool bad=false;
            try {
                if(witness)(void)d::binary_adjacent_swap_flip_plan("000","111",a,b);
                else (void)d::binary_adjacent_swap_flip_cost("000","111",a,b);
            } catch(const std::overflow_error&) {bad=true;}
            assert(bad);
        }
    }
    assert(!d::binary_adjacent_swap_flip_cost("01","1",0,0));
    assert(!d::binary_adjacent_swap_flip_plan("2","2",1,1));
    assert(!d::binary_adjacent_swap_flip_plan("0","a",1,1));
    constexpr std::size_t m=100000;
    const std::string zero(m,'0'),one(m,'1');
    // Both left and right directions, including 10^10 real unit swaps.
    big(one+zero,zero+one,1,max,U(m)*m);
    big(zero+one,one+zero,1,max,U(m)*m);
    // Sending t closest ones across the boundary costs t^2 swaps plus
    // 2*(m-t) flips. The minimum at these prices is attained at t=50.
    big(one+zero,zero+one,1,50,2500+2*(m-50)*50);
    big(one+zero,zero+one,0,50,0);
    std::string p(2*m,'0'),q=p;
    for(std::size_t i=0;i<2*m;++i) (i%2?p:q)[i]='1';
    big(p,q,1,19,m);
    std::cout<<checks<<" Dijkstra/edge checks, "<<steps<<" individual adjacent swaps; 5 N=200000 compressed replays passed\n";
}

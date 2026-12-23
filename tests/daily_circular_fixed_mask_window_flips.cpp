#include "../daily/algorithm/CircularFixedMaskWindowFlips.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

namespace {
namespace d = eez::daily;
using U=std::uint64_t;
using V=std::vector<U>;
std::size_t queries=0,witnesses=0,actions=0;

void exhaustive(int n,int k) {
    const auto states=1U<<n;
    std::vector<unsigned> op;
    if(k<=n)for(int i=0;i<n;++i) {
        unsigned o=0;
        for(int j=0;j<k;++j)o|=1U<<((i+j)%n);
        op.push_back(o);
    }
    std::vector<int> dist(states,-1);dist[0]=0;
    std::queue<unsigned> bfs;bfs.push(0);
    while(!bfs.empty()) {
        auto v=bfs.front();bfs.pop();
        for(auto o:op) if(dist[v^o]<0) {
            dist[v^o]=dist[v]+1;bfs.push(v^o);
        }
    }
    constexpr U mask=0xabba0000ffff0001ULL;
    const auto sz=static_cast<std::size_t>(n);
    const auto width=static_cast<std::size_t>(k);
    V p(sz),q(sz); for(unsigned i=0;i<sz;++i)p[i]=U(i)*437+13;
    for(unsigned state=0;state<states;++state) {
        ++queries;
        for(std::size_t i=0;i<sz;++i)q[i]=p[i]^(((state>>i)&1)?mask:0);
        auto c=d::circular_fixed_mask_window_count(p,q,mask,width);
        auto h=d::circular_fixed_mask_window_plan(p,q,mask,width);
        assert(bool(c)==(dist[state]>=0)&&bool(h)==bool(c));
        if(!h)continue;
        assert(*c==static_cast<std::size_t>(dist[state])&&h->size()==*c);
        std::vector<bool> chosen(sz);V current=p;
        for(auto i:*h) {
            assert(i<sz&&!chosen[i]);chosen[i]=true;
            for(std::size_t j=0;j<width;++j)current[(i+j)%sz]^=mask;
        }
        assert(current==q);
        ++witnesses;actions+=*c;
    }
}
V apply(const V& p, std::size_t k, U h,const std::vector<std::size_t>& starts) {
    // Independent O(N+S) interval replay; not the solver's cycle recurrence.
    auto result=p;
    const auto n=p.size();
    std::vector<bool> diff(n+1);
    auto flip=[&](std::size_t l,std::size_t r) {
        diff[l]=!diff[l];diff[r]=!diff[r];
    };
    for(auto i:starts) {
        assert(i<n && k<=n);
        if(k<=n-i)flip(i,i+k);
        else { flip(i,n);flip(0,k-(n-i)); }
    }
    bool state=false;
    for(std::size_t i=0;i<n;++i) {
        state^=diff[i];if(state)result[i]^=h;
    }
    return result;
}
void big(std::size_t n,std::size_t k) {
    constexpr auto mask=std::numeric_limits<U>::max()-6;
    V p(n); std::mt19937 gen(73322);
    for(auto& a:p)a=gen();
    std::vector<std::size_t> starts;
    // Dense witness exercises complementary solutions.
    for(std::size_t i=0;i<n;++i)if(gen()%3)starts.push_back(i);
    auto q=apply(p,k,mask,starts);
    auto actual=d::circular_fixed_mask_window_plan(p,q,mask,k).value();
    auto c=d::circular_fixed_mask_window_count(p,q,mask,k);
    assert(c && *c==actual.size()&&actual.size()<=starts.size()&&apply(p,k,mask,actual)==q);
    if(std::gcd(n,k)==1) {
        assert(actual.size()==(k%2?starts.size():std::min(starts.size(),n-starts.size())));
    }
    if(k==n)assert(actual.size()==starts.size()%2);
    if(k%2==0) {
        q[n-1]^=mask; // an even-length window never changes overall bit parity
        assert(!d::circular_fixed_mask_window_count(p,q,mask,k));
    }
}
}
int main() {
    for(int n=0;n<=13;++n)for(int k=0;k<=n+1;++k)exhaustive(n,k);
    assert(!d::circular_fixed_mask_window_count(V{},V{1},1,1));
    assert(!d::circular_fixed_mask_window_plan(V{0},V{2},3,1));
    assert(!d::circular_fixed_mask_window_count(V{1,2},V{2,2},0,1));
    assert(d::circular_fixed_mask_window_count(V{1,2},V{1,2},0,1)==0);
    assert(d::circular_fixed_mask_window_count(V{},V{},0,9)==0);
    assert(d::circular_fixed_mask_window_count(std::vector<bool>{0,0},std::vector<bool>{1,1},1,2)==1);
    assert(d::circular_fixed_mask_window_count(std::vector<std::int8_t>{-1,-2},std::vector<int>{-3,-4},2,2)==1);
    for(std::size_t k : {1U,75000U,100000U,199999U,200000U})big(200000,k);
    for(std::size_t k : {2U,100000U,200000U})big(200001,k);
    std::cout<<queries<<" BFS queries, "<<witnesses<<" shortest witnesses, "
             <<actions<<" literal moves; 8 large cyclic replay sets passed\n";
}

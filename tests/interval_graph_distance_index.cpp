#include "../fast/graph/IntervalGraphDistanceIndex.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <limits>
#include <numeric>
#include <queue>
#include <random>
#include <stdexcept>
#include <vector>
using Interval=eez::daily::ColorInterval;
using Mode=eez::daily::IntervalOverlap;
using Index=eez::fast::IntervalGraphDistanceIndex;

static void check(const std::vector<Interval>& s,Mode mode) {
    const int n=static_cast<int>(s.size());
    const Index g(s,mode);
    std::vector<std::vector<int>> adj(n);
    for(int u=0;u<n;++u) for(int v=0;v<u;++v) {
        const auto l=std::max(s[u].left,s[v].left),r=std::min(s[u].right,s[v].right);
        if((mode==Mode::Closed?l<=r:l<r)) {
            adj[u].push_back(v);adj[v].push_back(u);
        }
    }
    for(int u=0;u<n;++u) {
        std::vector<int> d(n,-1);d[u]=0;
        std::queue<int> q;q.push(u);
        while(!q.empty()) {
            int v=q.front();q.pop();
            for(int w:adj[v]) if(d[w]<0) { d[w]=d[v]+1;q.push(w); }
        }
        for(int v=0;v<n;++v) {
            assert(g.distance(u,v)==d[v]);
            const auto p=g.shortest_path(u,v);
            if(d[v]<0) { assert(p.empty()); continue; }
            assert(static_cast<int>(p.size())==d[v]+1);
            assert(p.front()==u && p.back()==v);
            for(std::size_t t=1;t<p.size();++t) {
                const auto& a=adj[p[t-1]];
                assert(std::find(a.begin(),a.end(),p[t])!=a.end());
            }
        }
    }
}
template<class Exception,class Fn> static void rejects(Fn fn) {
    bool ok=false;try{ fn(); }catch(const Exception&){ok=true;}assert(ok);
}
int main() {
    rejects<std::invalid_argument>([]{Index i(std::vector<Interval>{{4,3}});});
    const Index empty(std::vector<Interval>{});
    rejects<std::out_of_range>([&]{empty.distance(0,0);});
    const Index one(std::vector<Interval>{{2,6}});
    rejects<std::out_of_range>([&]{one.shortest_path(-1,0);});
    rejects<std::out_of_range>([&]{one.distance(0,1);});
    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();
    for(Mode mode:{Mode::HalfOpen,Mode::Closed}) {
        check({},mode);
        check({{0,0},{0,0},{0,0}},mode);
        check({{lo,lo},{lo,lo+1},{lo+1,-1},{-1,0},{0,hi},{hi,hi}},mode);
        check({{lo,hi},{lo,hi},{lo+1,hi-1},{lo+2,hi-2},{0,0}},mode);
        check({{0,2},{2,5},{3,6},{3,8},{1,7},{8,9},{6,7},{5,5},{2,4},{2,5}},mode);
    }
    std::mt19937 rng(31415927);
    for(int t=0;t<400;++t) {
        int n=1+int(rng()%55);
        std::vector<Interval> s;
        for(int i=0;i<n;++i) {
            int l=int(rng()%120)-60,r=l+int(rng()%(1+t%19));
            if(!s.empty() && !(rng()%9)) s.push_back(s[rng()%s.size()]);
            else s.push_back({l,r});
        }
        check(s,Mode::HalfOpen);check(s,Mode::Closed);
    }
    // Long jumps cannot recurse; sparse paths and dense containment stay linear space.
    constexpr int n=200000;
    std::vector<Interval> chain(n),nest(n);
    for(int i=0;i<n;++i) { chain[i]={i,i+1};nest[i]={i,2*n-i}; }
    const Index chain_graph(chain,Mode::Closed),dense_graph(nest);
    auto witness=chain_graph.shortest_path(n-1,0);
    for(int i=0;i<n;++i) {
        assert(chain_graph.distance(i,n-1)==n-1-i);
        assert(witness[i]==n-1-i);
        assert(dense_graph.distance(0,i)==(i!=0));
    }
}

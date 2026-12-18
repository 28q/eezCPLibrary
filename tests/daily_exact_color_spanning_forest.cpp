#include "../daily/graph/ExactColorSpanningForest.hpp"
#include <cassert>
#include <random>
#include <tuple>

using namespace eez::daily;
int main() {
    std::mt19937 rng(650680);
    for (int trial=0;trial<4200;++trial) {
        int n=rng()%8;
        std::vector<ColoredSpanningEdge> edges;
        for(int m=n?rng()%13:0;m;--m) {
            std::int32_t w=static_cast<int>(rng()%9)-4;
            if (trial%40==0) w=rng()%2?INT32_MAX:INT32_MIN;
            edges.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),w,bool(rng()%2)});
        }
        // Independent component labels by rescanning all n vertices on each merge.
        auto evaluate=[&](unsigned mask) {
            std::vector<int> labels(n);
            for(int v=0;v<n;++v) labels[v]=v;
            bool forest=true;
            int comps=n,red=0;
            long long cost=0;
            for(std::size_t e=0;e<edges.size();++e) if(mask>>e&1) {
                const auto [u,v,w,m]=edges[e];
                const int a=labels[u],b=labels[v];
                if(a==b) {forest=false;continue;}
                for(auto& c:labels) if(c==a) c=b;
                --comps; red+=m; cost+=w;
            }
            return std::tuple{forest,comps,red,cost};
        };
        auto [_,target,ignored,cost]=evaluate((1u<<edges.size())-1);
        std::vector<std::optional<long long>> expected(n+1);
        for(unsigned s=0;s<(1u<<edges.size());++s) {
            const auto [ok,cc,k,w]=evaluate(s);
            if(ok && cc==target && (!expected[k] || *expected[k]>w)) expected[k]=w;
        }
        for(int k=0;k<=n;++k) {
            const auto a=minimum_exact_color_spanning_forest(n,edges,k);
            assert(bool(a)==bool(expected[k]));
            if(!a) continue;
            unsigned mask=0;
            for(auto i:a->edge_ids) {
                assert(i<edges.size() && !(mask>>i&1));
                mask|=1u<<i;
            }
            const auto [ok,cc,red,sum]=evaluate(mask);
            assert(ok && cc==target && red==k && sum==*expected[k] && sum==a->cost);
        }
    }
    constexpr int n=135000, k=54001;
    std::vector<ColoredSpanningEdge> line;
    std::vector<int> delta;
    for(int v=1;v<n;++v) {
        const int d=v%951-460;
        line.push_back({v-1,v,23,false});
        line.push_back({v-1,v,23+d,true});
        delta.push_back(d);
    }
    std::sort(delta.begin(),delta.end());
    long long expected=23LL*(n-1);
    for(int i=0;i<k;++i) expected+=delta[i];
    const auto a=minimum_exact_color_spanning_forest(n,line,k);
    assert(a && a->cost==expected && a->edge_ids.size()==n-1);
}

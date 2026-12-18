#include "../daily/tree/TreeDistanceRangePairs.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
int main() {
    using Edge=std::pair<int,int>;
    const std::vector<Edge> sample{ {0,1}, {1,2}, {2,3}, {2,4} };
    assert(tree_distance_range_pairs(5,sample,2,3)==6);
    std::mt19937 rng(71180);
    for (int trial=0;trial<4100;++trial) {
        const int n=rng()%57;
        std::vector<Edge> edges;
        std::vector<std::vector<int>> g(n);
        for (int i=1;i<n;++i) if (rng()%4) {
            const int p=trial%2?static_cast<int>(rng()%i):i-1;
            edges.emplace_back(i,p); g[p].push_back(i); g[i].push_back(p);
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        std::vector<int> actual(n);
        for (int u=0;u<n;++u) {
            std::vector<int> q{u}, d(n,-1);
            d[u]=0;
            for (std::size_t i=0;i<q.size();++i) for (int v:g[q[i]]) if (d[v]<0) {
                d[v]=d[q[i]]+1; q.push_back(v);
            }
            for (int v=u+1;v<n;++v) if (d[v]>=0) ++actual[d[v]];
        }
        auto check=[&](int l,int r) {
            long long expected=0;
            for (int d=1;d<n;++d) if (l<=d && d<=r) expected+=actual[d];
            assert(tree_distance_range_pairs(n,edges,l,r)==expected);
        };
        check(std::numeric_limits<int>::min(),std::numeric_limits<int>::max());
        check(0,0);
        for (int i=0;i<12;++i) {
            int l=static_cast<int>(rng()%(n+4))-2,r=static_cast<int>(rng()%(n+4))-2;
            check(l,r); check(l,l);
        }
    }
    constexpr int n=200000;
    std::vector<Edge> chain, star, binary;
    for (int i=1;i<n;++i) {
        chain.emplace_back(i-1,i); star.emplace_back(0,i); binary.emplace_back((i-1)/2,i);
    }
    assert(tree_distance_range_pairs(n,chain,n/2,n)==1LL*(n/2)*(n/2+1)/2);
    assert(tree_distance_range_pairs(n,star,2,2)==1LL*(n-1)*(n-2)/2);
    assert(tree_distance_range_pairs(n,binary,1,35)==1LL*n*(n-1)/2);
    for (const auto& bad:std::vector<std::vector<Edge>>{
            { {0,1}, {1,0} }, { {0,0} }, { {0,1}, {1,2}, {2,0} } }) {
        try { (void)tree_distance_range_pairs(3,bad,0,9); assert(false); }
        catch (const std::invalid_argument&) {}
    }
}

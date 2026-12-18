#include "../daily/tree/IncreasingTreeLabelings.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    using U=std::uint32_t;
    std::mt19937 rng(947316);
    const std::vector<U> mods{1,2,3,4,6,8,12,16,24,27,97,120,30030,223092870,4294967295u,4294967291u,1000000007};
    assert(increasing_tree_labelings(0,{},1).empty());
    for (int trial=0;trial<2300;++trial) {
        const int n=1+rng()%11;
        std::vector<E> edges;
        std::vector<int> adj(n);
        for (int v=1;v<n;++v) {
            int p=rng()%v;
            edges.emplace_back(p,v);
            adj[v]|=1<<p; adj[p]|=1<<v;
        }
        const U modulus=trial%2==0?mods[rng()%mods.size()]:1+rng()%1000;
        std::vector<U> expected;
        // Independent connected-prefix addition orders.
        for (int r=0;r<n;++r) {
            std::vector<std::uint64_t> dp(1<<n);
            dp[1<<r]=1;
            for (int mask=1;mask<(1<<n);++mask) if (dp[mask]) {
                for (int w=0;w<n;++w) if (!(mask>>w&1) && (adj[w]&mask))
                    dp[mask|(1<<w)]+=dp[mask];
            }
            expected.push_back(dp.back()%modulus);
        }
        assert(increasing_tree_labelings(n,edges,modulus)==expected);
    }
    const U prime=1000000007;
    assert(increasing_tree_labelings(3,std::vector<E>{ {0,1}, {0,2} },prime)==(std::vector<U>{2,1,1}));
    assert(increasing_tree_labelings(2,std::vector<E>{ {0,1} },prime)==(std::vector<U>{1,1}));
    assert(increasing_tree_labelings(5,std::vector<E>{ {0,1}, {1,2}, {2,3}, {2,4} },prime)==(std::vector<U>{2,8,12,3,3}));
    assert(increasing_tree_labelings(8,std::vector<E>{ {0,1}, {1,2}, {2,3}, {2,4}, {2,5}, {5,6}, {5,7} },prime)==
           (std::vector<U>{40,280,840,120,120,504,72,72}));
    constexpr int n=200000;
    const U mod=std::numeric_limits<U>::max();
    std::vector<E> star;
    std::uint64_t leaf=1;
    for (int v=1;v<n;++v) {
        star.emplace_back(0,v);
        if (v<n-1) leaf=leaf*v%mod;
    }
    const auto a=increasing_tree_labelings(n,star,mod);
    assert(a[0]==leaf*(n-1)%mod);
    for (int v=1;v<n;++v) assert(a[v]==leaf);
}

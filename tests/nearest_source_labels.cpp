#include "../daily/graph/NearestSourceLabels.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <map>
#include <random>

using namespace eez::daily;
using Graph = std::vector<std::vector<std::pair<int,long long>>>;

int main() {
    Graph overflow(4);
    overflow[0] = {{1,0},{2,1}};
    overflow[2] = {{3,1}};
    const std::vector<LabelledSource> seeds{{0, INT_MIN, LLONG_MAX},
                                          {2, INT_MAX, LLONG_MAX-1}};
    auto x = nearest_source_labels(overflow, seeds, 3);
    assert((x[1] == std::vector<std::pair<long long,int>>{{LLONG_MAX,INT_MIN}}));
    assert((x[2] == std::vector<std::pair<long long,int>>{{LLONG_MAX-1,INT_MAX}}));
    assert((x[3] == std::vector<std::pair<long long,int>>{{LLONG_MAX,INT_MAX}}));

    std::mt19937 rng(420999);
    constexpr long long inf = 100000;
    for (int trial = 0; trial < 3500; ++trial) {
        int n = rng()%10;
        Graph g(n);
        std::vector<std::vector<long long>> d(n, std::vector<long long>(n,inf));
        for (int v=0; v<n; ++v) d[v][v] = 0;
        for (int i=0,m=rng()%55; n && i<m; ++i) {
            int u=rng()%n, v=rng()%n;
            long long w=rng()%8;
            g[u].emplace_back(v,w);
            d[u][v] = std::min(d[u][v],w);
        }
        std::vector<LabelledSource> sources;
        for (int i=0,s=rng()%23; n && i<s; ++i)
            sources.push_back({int(rng()%n),int(rng()%8)-4,static_cast<long long>(rng()%9)});
        for (int k=0; k<n; ++k)
            for (int i=0; i<n; ++i)
                for (int j=0; j<n; ++j)
                    d[i][j] = std::min(d[i][j],d[i][k]+d[k][j]);
        int k = rng()%12;
        auto got = nearest_source_labels(g,sources,k);
        assert(int(got.size()) == n);
        for (int v=0; v<n; ++v) {
            std::map<int,long long> labels;
            for (auto [u,l,start] : sources) if (d[u][v] < inf) {
                auto [it, inserted] = labels.emplace(l,start+d[u][v]);
                if (!inserted) it->second = std::min(it->second,start+d[u][v]);
            }
            std::vector<std::pair<long long,int>> want;
            for (auto [l,w] : labels) want.emplace_back(w,l);
            std::sort(want.begin(),want.end());
            if (int(want.size()) > k) want.resize(k);
            assert(got[v] == want);
        }
    }
}

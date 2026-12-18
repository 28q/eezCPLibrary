#include "../daily/tree/StaticTreePathXorBasis.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Word=std::uint64_t;

int main() {
    std::mt19937_64 rng(7160945);
    for (int trial=0;trial<1700;++trial) {
        const int n=1+rng()%23;
        std::vector<Word> values(n);
        std::vector<std::pair<int,int>> edges;
        std::vector<std::vector<int>> g(n);
        for (int v=0;v<n;++v) {
            values[v] = (rng()%8)*((Word{1}<<61)|1);
            if (v) {
                const int p=trial%3==0?v-1:static_cast<int>(rng()%v);
                edges.emplace_back(v,p); g[v].push_back(p); g[p].push_back(v);
            }
        }
        const StaticTreePathXorBasis<Word> idx(values,edges,rng()%n,1+rng()%14);
        for (int qq=0;qq<35;++qq) {
            const int s=rng()%n,t=rng()%n;
            std::vector<int> q{s}, prev(n,-1);
            prev[s]=s;
            for (std::size_t i=0;i<q.size();++i) for (int w:g[q[i]]) if (prev[w]<0) {
                prev[w]=q[i];q.push_back(w);
            }
            const Word offset=rng();
            std::vector<Word> expected{offset};
            for (int v=t;;v=prev[v]) {
                const auto before=expected.size();
                for (std::size_t i=0;i<before;++i) expected.push_back(values[v]^expected[i]);
                std::sort(expected.begin(),expected.end());
                expected.erase(std::unique(expected.begin(),expected.end()),expected.end());
                if (v==s) break;
            }
            const auto ans=idx.query(s,t);
            assert((1u<<ans.rank())==expected.size());
            assert(ans.minimum(offset)==expected.front() && ans.maximum(offset)==expected.back());
            for (std::size_t i=0;i<expected.size();++i)
                assert(ans.kth(offset,i)==expected[i] && ans.contains(expected[i]^offset));
            assert(!ans.kth(offset,expected.size()));
        }
    }
    constexpr int n=165000;
    std::vector<Word> values(n);
    std::vector<std::pair<int,int>> edges;
    for (int v=0;v<n;++v) {
        values[v]=Word{1}<<(v%64);
        if (v) edges.emplace_back(v-1,v);
    }
    const StaticTreePathXorBasis<Word> big(values,edges);
    assert(big.query(147,n-16).rank()==64);
    assert(big.query(147,149).rank()==3);
    assert(big.query(34,34).maximum()==values[34]);
    assert(big.query(147,n-16).kth(0,~Word{0})==~Word{0});
}

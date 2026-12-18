#include "../daily/graph/IncrementalXorWalks.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    std::mt19937 rng(499763);
    for(int trial=0;trial<4400;++trial) {
        int n=1+rng()%15;
        IncrementalXorWalks<unsigned> x(n);
        std::vector<std::vector<std::pair<int,unsigned>>> g(n);
        for(int q=0;q<54;++q) {
            int a=rng()%n,b=rng()%n,w=rng()%32;
            x.insert(a,b,w);
            g[a].emplace_back(b,w);g[b].emplace_back(a,w);
            int u=rng()%n,v=rng()%n;
            std::vector<std::array<bool,32>> reach(n);
            std::vector<std::pair<int,unsigned>> todo{ {u,0} };
            reach[u][0]=true;
            for(std::size_t i=0;i<todo.size();++i) {
                const auto [p,k]=todo[i];
                for(auto [y,e]:g[p])if(!reach[y][k^e]) {
                    reach[y][k^e]=true;todo.emplace_back(y,k^e);
                }
            }
            std::vector<unsigned> oracle;
            for(unsigned k=0;k<32;++k)if(reach[v][k])oracle.push_back(k);
            const auto s=x.query(u,v);
            assert(bool(s)==!oracle.empty());
            if(!s)continue;
            assert((1u<<s->rank())==oracle.size());
            assert(s->minimum()==oracle.front() && s->maximum()==oracle.back());
            for(unsigned k=0;k<oracle.size();++k)assert(s->kth(k)==oracle[k]);
            assert(!s->kth(oracle.size()));
            for(unsigned k=0;k<32;++k)assert(s->contains(k)==reach[v][k]);
        }
    }
    IncrementalXorWalks<std::uint64_t> full(2);
    for(int b=0;b<64;++b)full.insert(b%2,b%2,std::uint64_t{1}<<b);
    assert(!full.query(0,1));
    full.insert(0,1,7);
    const auto all=full.query(0,1);
    assert(all->rank()==64 && all->kth(~std::uint64_t{0})==~std::uint64_t{0});
    assert(all->kth(1309836000051ULL)==1309836000051ULL);
    IncrementalXorWalks<unsigned char> tiny(1);
    tiny.insert(0,0,128);
    assert(tiny.query(0,0)->kth(1)==128 && !tiny.query(0,0)->kth(2));
    constexpr int n=160000;
    IncrementalXorWalks<unsigned> chain(n);
    for(int v=1;v<n;++v)chain.insert(v-1,v,1);
    assert(chain.query(0,n-1)->rank()==0 && chain.query(0,n-1)->minimum()==1);
    chain.insert(0,n-1,1u<<31);
    const auto s=chain.query(0,n-1);
    assert(s->rank()==1 && s->minimum()==1 && s->maximum()==1u<<31);
}

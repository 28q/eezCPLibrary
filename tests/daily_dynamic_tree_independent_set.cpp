#include "../daily/tree/DynamicTreeIndependentSet.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;

int main() {
    using E=std::pair<int,int>;
    using I=long long;
    std::mt19937 rng(4527889);
    assert(DynamicTreeIndependentSet({},{}).maximum()==0);
    for (int trial=0;trial<1800;++trial) {
        int n=1+rng()%13;
        std::vector<E> edges;
        std::vector<I> weights(n);
        for (int v=0;v<n;++v) {
            weights[v]=static_cast<int>(rng()%41)-20;
            if (v) edges.emplace_back(v,trial%3==0?((v-1)/2):static_cast<int>(rng()%v));
        }
        std::vector<unsigned> independent;
        for (unsigned s=0;s<(1u<<n);++s) {
            bool ok=true;
            for (auto [u,v]:edges) if ((s>>u&1)&&(s>>v&1)) {ok=false;break;}
            if (ok) independent.push_back(s);
        }
        auto exact=[&] {
            I best=0;
            for (auto mask:independent) {
                I x=0;
                for (int v=0;v<n;++v) if (mask>>v&1) x+=weights[v];
                best=std::max(best,x);
            }
            return best;
        };
        DynamicTreeIndependentSet d(weights,edges,rng()%n);
        assert(d.maximum()==exact());
        for (int q=0;q<36;++q) {
            const int u=rng()%n;
            weights[u]=static_cast<int>(rng()%71)-35;
            d.set(u,weights[u]);
            assert(d.maximum()==exact());
        }
    }
    const I max=std::numeric_limits<I>::max();
    const std::vector<E> path{ {0,1}, {1,2} };
    const std::vector<I> extreme{-max+10,0,10};
    DynamicTreeIndependentSet e(extreme,path);
    assert(e.maximum()==10);
    try { e.set(1,1); assert(false); } catch (const std::overflow_error&) {}
    assert(e.maximum()==10);
    e.set(0,max-10);
    assert(e.maximum()==max);
    e.set(2,0);
    e.set(1,10);
    assert(e.maximum()==max-10);
    constexpr int n=160000;
    std::vector<I> w(n,1);
    std::vector<E> star, line;
    for (int v=1;v<n;++v) {star.emplace_back(0,v); line.emplace_back(v-1,v);}
    DynamicTreeIndependentSet a(w,star);
    assert(a.maximum()==n-1);
    a.set(0,n);
    assert(a.maximum()==n);
    DynamicTreeIndependentSet b(w,line);
    assert(b.maximum()==n/2);
    b.set(n-1,n);
    assert(b.maximum()==n+(n-2)/2);
}

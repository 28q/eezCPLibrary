#include "../daily/tree/SignedActiveTreeExtrema.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using I=long long;
    std::mt19937 rng(397853);
    for(int trial=0;trial<4200;++trial) {
        const int n=1+rng()%48;
        std::vector<SignedActiveTreeEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int v=1;v<n;++v)if(rng()%6) {
            const int p=trial%4?static_cast<int>(rng()%v):v-1,w=static_cast<int>(rng()%23)-11;
            edges.push_back({p,v,w});g[p].emplace_back(v,w);g[v].emplace_back(p,w);
        }
        SignedActiveTreeExtrema a(n,edges);
        std::vector<bool> enabled(n);
        std::vector<std::vector<std::optional<I>>> d(n,std::vector<std::optional<I>>(n));
        for(int u=0;u<n;++u) {
            d[u][u]=0;
            std::vector<int> q{u};
            for(std::size_t i=0;i<q.size();++i)for(auto [v,w]:g[q[i]])if(!d[u][v]){
                d[u][v]=*d[u][q[i]]+w;q.push_back(v);
            }
        }
        for(int q=0;q<66;++q) {
            const int v=rng()%n,x=rng()%n;bool on=rng()%2;
            assert(a.set_active(v,on)==(on!=enabled[v]));enabled[v]=on;
            for(bool exclude:{false,true}) {
                std::optional<I> lo,hi;
                for(int s=0;s<n;++s)if(enabled[s]&&d[x][s]&&(!exclude||s!=x)) {
                    if(!lo||*lo>*d[x][s])lo=d[x][s];
                    if(!hi||*hi<*d[x][s])hi=d[x][s];
                }
                const auto ans=a.query(x,exclude);
                assert(bool(ans)==bool(lo));
                if(!ans)continue;
                for(auto m:{ans->minimum,ans->maximum}) {
                    assert(enabled[m.vertex]&&d[x][m.vertex]==m.weight && (!exclude||m.vertex!=x));
                }
                assert(ans->minimum.weight==lo && ans->maximum.weight==hi);
            }
        }
    }
    constexpr int n=140000;
    std::vector<SignedActiveTreeEdge> chain;
    for(int v=1;v<n;++v)chain.push_back({v-1,v,-1});
    SignedActiveTreeExtrema big(n,chain);
    big.set_active(0);big.set_active(n-1);
    const auto x=big.query(0);
    assert(x->minimum.weight==1-n && x->maximum.weight==0);
    const auto y=big.query(0,true);
    assert(y->minimum.weight==1-n && y->maximum.weight==1-n);
    const auto max=std::numeric_limits<I>::max();
    SignedActiveTreeExtrema edge(2,std::vector<SignedActiveTreeEdge>{ {0,1,-max} });
    edge.set_active(1);
    assert(edge.query(0)->minimum.weight==-max && edge.query(0)->maximum.weight==-max);
}

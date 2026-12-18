#include "../daily/graph/CactusIndependentSet.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    using I=long long;
    std::mt19937 rng(303618);
    for(int trial=0;trial<6000;++trial) {
        int n=rng()%13;
        std::vector<I> weights(n);
        std::vector<int> pins(n);
        std::vector<E> edges;
        for(int v=0;v<n;++v) {
            weights[v]=static_cast<int>(rng()%23)-11;
            const int p=rng()%5;
            pins[v]=p<2?p:-1;
            if(rng()%13==0)edges.emplace_back(v,v);
        }
        for(int v=1;v<n;) {
            int p=rng()%v;
            switch(rng()%5) {
            case 0: ++v;break;
            case 1: edges.emplace_back(p,v); edges.emplace_back(p,v++);break;
            case 2:
            case 3:
                if(v+1<n) {
                    const int anchor=p;
                    int take=2+rng()%std::min(4,n-v-1);
                    for(int i=0;i<take;++i){edges.emplace_back(p,v);p=v++;}
                    edges.emplace_back(p,anchor);
                    break;
                }
                [[fallthrough]];
            default:edges.emplace_back(p,v++);break;
            }
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        auto evaluate=[&](unsigned mask)->std::optional<I> {
            I w=0;
            for(int v=0;v<n;++v) {
                const int x=mask>>v&1;
                if(pins[v]>=0 && pins[v]!=x)return std::nullopt;
                if(x)w+=weights[v];
            }
            for(auto [u,v]:edges)if((mask>>u&1)&&(mask>>v&1))return std::nullopt;
            return w;
        };
        std::optional<I> best;
        for(unsigned s=0;s<(1u<<n);++s)
            if(const auto a=evaluate(s);a&&(!best||*a>*best))best=a;
        const auto got=maximum_cactus_independent_set(weights,edges,pins);
        assert(bool(best)==bool(got));
        if(got) {
            unsigned seen=0;
            for(int v:got->vertices){assert(v>=0&&v<n&&!(seen>>v&1));seen|=1u<<v;}
            assert(evaluate(seen)==best && got->weight==*best);
        }
    }
    constexpr int pairs=80000,n=2*pairs+1;
    std::vector<E> windmill;
    for(int i=1;i<n;i+=2){windmill.emplace_back(0,i);windmill.emplace_back(i,i+1);windmill.emplace_back(i+1,0);}
    const auto x=maximum_cactus_independent_set(std::vector<I>(n,1),windmill);
    assert(x&&x->weight==pairs&&x->vertices.size()==pairs);
    for(const auto& bad:std::vector<std::vector<E>>{ { {0,1},{0,1},{1,0} },
            { {0,1},{1,2},{2,0},{1,3},{3,0} } }) {
        try{(void)maximum_cactus_independent_set(std::vector<I>(4),bad);assert(false);}
        catch(const std::invalid_argument&){}
    }
}

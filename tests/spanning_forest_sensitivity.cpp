#include <cassert>
#include <bit>
#include <limits>
#include <random>
#include <vector>
#include "../daily/graph/SpanningForestSensitivity.hpp"
using F=eez::daily::SpanningForestSensitivity;
using W=F::Wide;

int main(){
    std::mt19937 rng(89031);
    for(int t=0;t<4800;++t){
        const int n=1+rng()%7,m=rng()%11;
        std::vector<F::Edge> es;
        for(int j=0;j<m;++j) es.push_back({int(rng()%n),int(rng()%n),int(rng()%13)-6});
        const F f(n,es);
        unsigned base=0;
        for(int e:f.forest()) base|=1U<<e;
        std::vector<std::pair<unsigned,W>> bases;
        for(unsigned s=0;s<(1U<<m);++s){
            if(std::popcount(s)!=std::popcount(base)) continue;
            std::vector<int> cc(n);
            std::iota(cc.begin(),cc.end(),0);
            W z=0;
            bool ok=true;
            for(int j=0;j<m;++j)if(s>>j&1){
                const auto[u,v,w]=es[j];
                if(cc[u]==cc[v]){ok=false;break;}
                const int from=cc[u],to=cc[v];
                for(int& x:cc)if(x==from)x=to;
                z+=w;
            }
            if(ok) {
                for(auto [u,v,w]:es) assert(cc[u]==cc[v]);
                bases.emplace_back(s,z);
            }
        }
        auto query=[&](int e,int mode,int w){
            std::optional<W> best;
            for(auto [s,c]:bases) {
                if(mode==0 && c<=f.cost()) continue;
                if(mode==1 && !(s>>e&1)) continue;
                if(mode==2 && (s>>e&1)) continue;
                if(mode==3 && (s>>e&1)) c+=w-es[e].weight;
                if(!best || c<*best) best=c;
            }
            const auto r=mode==0?f.strict_second():mode==1?f.forced(e):mode==2?f.forbidden(e):
                std::optional<F::Change>(f.reweighted(e,w));
            assert(bool(best)==bool(r));
            if(!r)return;
            assert(*best==r->cost);
            unsigned witness=base;
            if(r->remove>=0){assert(witness>>r->remove&1);witness^=1U<<r->remove;}
            if(r->add>=0){assert(!(witness>>r->add&1));witness|=1U<<r->add;}
            bool ok=false;
            for(auto [s,c]:bases)if(s==witness){
                if(mode==1) assert(s>>e&1);
                if(mode==2) assert(!(s>>e&1));
                if(mode==3 && (s>>e&1)) c+=w-es[e].weight;
                ok=c==*best;
            }
            assert(ok);
        };
        for(auto [s,c]:bases) assert(c>=f.cost());
        query(0,0,0);
        for(int j=0;j<m;++j) {
            query(j,1,0);query(j,2,0);
            for(int w:{-8,-1,0,3,9})query(j,3,w);
        }
    }
    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();
    const F::Edge wide[]={{0,1,lo},{1,2,lo},{0,2,hi}};
    const F f(3,wide);
    assert(f.cost()==W(lo)*2 && f.strict_second()->cost==W(lo)+hi);
    assert(f.reweighted(2,lo).cost==W(lo)*2);
    assert(F(0,{}).forest().empty());
    try{(void)f.forced(3);assert(false);}catch(const std::out_of_range&){}
    constexpr int n=510000;
    std::vector<F::Edge> es;
    es.reserve(n+1);
    for(int i=1;i<n;++i) es.push_back({i-1,i,-1});
    es.push_back({0,n-1,1});es.push_back({0,0,-2});
    const F large(n,es);
    assert(large.cost()==1-n && large.forbidden(n/2)->cost==3-n &&
           large.strict_second()->cost==3-n && !large.forced(n));
}

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <random>
#include "../daily/graph/MinimumCutLattice.hpp"
using L=eez::daily::MinimumCutLattice;
using U=std::uint64_t;
using W=L::Wide;
int main(){
    std::mt19937 rng(6172);
    for(int rep=0;rep<5000;++rep){
        const int n=2+rng()%7,s=0,t=n-1;
        std::vector<L::Edge> es;
        for(unsigned j=0,m=rng()%24;j<m;++j) es.push_back({int(rng()%n),int(rng()%n),rng()%19,0});
        for(;;){
            std::vector<int> p(n,-1),id(n),todo{s};
            std::vector<bool> forward(n);
            p[s]=s;
            for(std::size_t i=0;i<todo.size();++i){
                const int u=todo[i];
                for(int j=0;j<int(es.size());++j){
                    const auto& e=es[j];
                    if(e.u==u && p[e.v]<0 && e.flow<e.capacity){
                        p[e.v]=u;id[e.v]=j;forward[e.v]=true;todo.push_back(e.v);
                    }
                    if(e.v==u && p[e.u]<0 && e.flow){
                        p[e.u]=u;id[e.u]=j;forward[e.u]=false;todo.push_back(e.u);
                    }
                }
            }
            if(p[t]<0)break;
            U d=std::numeric_limits<U>::max();
            for(int v=t;v!=s;v=p[v]){
                const auto& e=es[id[v]];
                d=std::min(d,forward[v]?e.capacity-e.flow:e.flow);
            }
            for(int v=t;v!=s;v=p[v]){
                auto& e=es[id[v]];
                if(forward[v])e.flow+=d;else e.flow-=d;
            }
        }
        const L l(n,s,t,es);
        const auto cross=[](unsigned mask,L::Edge e){return (mask>>e.u&1U) && !(mask>>e.v&1U);};
        const auto as_mask=[](const auto& v){
            unsigned r=0;
            for(std::size_t i=0;i<v.size();++i) if(v[i])r|=1U<<i;
            return r;
        };
        W min=-1;
        std::vector<unsigned> opt;
        std::vector<W> vals(1U<<n,-1);
        for(unsigned mask=0;mask<(1U<<n);++mask) if((mask&1) && !(mask>>t&1)){
            W z=0;
            for(auto e:es)if(cross(mask,e))z+=e.capacity;
            vals[mask]=z;
            if(min<0 || z<min){min=z;opt.clear();}
            if(z==min)opt.push_back(mask);
        }
        assert(l.value()==min);
        for(unsigned mask=0;mask<(1U<<n);++mask){
            std::vector<std::uint8_t> a(n);
            for(int v=0;v<n;++v)a[v]=(mask>>v)&1U;
            assert(l.is_minimum_cut(a)==(vals[mask]==min));
        }
        for(std::size_t i=0;i<es.size();++i){
            int k=0;
            for(auto mask:opt) k+=cross(mask,es[i]);
            if(!es[i].capacity) assert(!l.crossing(i));
            else assert(l.crossing(i)==(!k?L::Crossing::never:k==int(opt.size())?L::Crossing::always:L::Crossing::maybe));
        }
        for(int j=0;j<21;++j){
            const unsigned a=j?rng()%(1U<<n):0,b=j?rng()%(1U<<n):0;
            std::vector<int> in,out;
            for(int v=0;v<n;++v){if(a>>v&1)in.push_back(v);if(b>>v&1)out.push_back(v);}
            unsigned lo=(1U<<n)-1,hi=0;
            for(auto mask:opt) if((mask&a)==a && !(mask&b)){lo&=mask;hi|=mask;}
            const auto got=l.pinned_extremes(in,out);
            assert(bool(got)==bool(hi));
            if(got){assert(as_mask(got->minimum)==lo && as_mask(got->maximum)==hi);}
            if(!j)for(int v=0;v<n;++v)
                assert(l.side(v)==(lo>>v&1?L::Side::always_source:hi>>v&1?L::Side::free:L::Side::always_sink));
        }
    }
    constexpr U max=std::numeric_limits<U>::max();
    const L::Edge wide[]={{0,1,max,max},{0,1,max,max}};
    assert(L(2,0,1,wide).value()==W(max)*2);
    for(auto bad:std::vector<std::vector<L::Edge>>{
        {{0,2,2,3}},{{0,1,1,1}},{{0,2,2,1}},{{2,0,1,1}}
    }) {
        try{(void)L(3,0,2,bad);assert(false);}catch(const std::invalid_argument&){}
    }
    constexpr int n=510000;
    std::vector<L::Edge> es;
    for(int i=1;i<n;++i)es.push_back({i-1,i,1,1});
    for(int i=2;i<n-1;++i)es.push_back({i-1,i,1,0});
    const L l(n,0,n-1,es);
    assert(l.value()==1 && l.component(1)==l.component(n-2));
    const std::array<int,1> a{1},b{n-2};
    assert(!l.pinned_extremes(a,b));
}

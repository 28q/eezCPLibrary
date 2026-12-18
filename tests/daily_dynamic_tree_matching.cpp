#include "../daily/tree/DynamicTreeMatching.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    assert(DynamicTreeMatching(0,{}).maximum()==0);
    std::mt19937 rng(86010);
    for(int trial=0;trial<3100;++trial) {
        const int n=1+rng()%13;
        std::vector<DynamicMatchingEdge> edges;
        for(int v=1;v<n;++v) {
            int p=trial%4?static_cast<int>(rng()%v):(v-1)/2;
            int w=static_cast<int>(rng()%25)-12;
            if(rng()%2)edges.push_back({p,v,w});else edges.push_back({v,p,w});
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        const int m=static_cast<int>(edges.size());
        std::vector<unsigned> possible;
        for(unsigned mask=0;mask<(1u<<m);++mask) {
            unsigned vertices=0;bool valid=true;
            for(int e=0;e<m;++e)if(mask>>e&1) {
                const auto a=edges[e];const unsigned uv=(1u<<a.u)|(1u<<a.v);
                if(vertices&uv){valid=false;break;}vertices|=uv;
            }
            if(valid)possible.push_back(mask);
        }
        auto exact=[&] {
            long long best=0;
            for(unsigned mask:possible) {
                long long w=0;
                for(int e=0;e<m;++e) if(mask>>e&1)w+=edges[e].weight;
                best=std::max(best,w);
            }
            return best;
        };
        DynamicTreeMatching x(n,edges,rng()%n);
        assert(x.maximum()==exact());
        for(int q=0;m && q<45;++q) {
            int e=rng()%m,w=static_cast<int>(rng()%35)-17;
            edges[e].weight=w;
            x.set_edge(e,w);
            assert(x.maximum()==exact());
        }
    }
    constexpr int n=160000;
    std::vector<DynamicMatchingEdge> line,star;
    for(int v=1;v<n;++v){line.push_back({v-1,v,1});star.push_back({0,v,1});}
    DynamicTreeMatching a(n,line,n/2),b(n,star);
    assert(a.maximum()==n/2 && b.maximum()==1);
    a.set_edge(0,1000); b.set_edge(n-3,700);
    assert(a.maximum()==n/2+999 && b.maximum()==700);
    b.set_edge(n-3,-20); assert(b.maximum()==1);
    const auto max=std::numeric_limits<long long>::max();
    DynamicTreeMatching c(3,std::vector<DynamicMatchingEdge>{ {0,1,max-1},{1,2,1} },1);
    try {c.set_edge(1,2);assert(false);}catch(const std::overflow_error&){}
    assert(c.maximum()==max-1);
    c.set_edge(0,-max+1); assert(c.maximum()==1);
    c.set_edge(1,0); c.set_edge(0,max);
    assert(c.maximum()==max);
}

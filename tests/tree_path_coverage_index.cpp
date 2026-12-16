#include <cassert>
#include <iostream>
#include <random>
#include "../daily/tree/TreePathCoverageIndex.hpp"
using I=eez::daily::TreePathCoverageIndex;
using U=std::uint64_t;
int main(){
    std::mt19937_64 rng(447);
    std::uint64_t checks=0,total=0;
    for(int z=0;z<1700;++z){
        const int n=1+rng()%32;
        std::vector<int> p(n),root(n),depth(n);
        std::vector<std::int64_t> labels(n);
        for(int v=0;v<n;++v){
            p[v]=!v||rng()%7==0?-1:int(rng()%v);
            root[v]=p[v]<0?v:root[p[v]];
            depth[v]=p[v]<0?0:depth[p[v]]+1;
            labels[v]=rng()%5==0?(rng()%2?INT64_MAX:INT64_MIN):int(rng()%13)-6;
        }
        for(auto mode:{I::Mode::vertex,I::Mode::edge}){
            const I index(p,labels,mode);
            for(int q=0;q<20;++q,++checks){
                std::vector<I::Path> paths;
                std::vector<__uint128_t> counts(n);
                const U level=q%3?q+1:UINT64_MAX;
                for(unsigned j=0,k=rng()%16;j<k;++j){
                    int u=rng()%n,v=rng()%n;
                    if(root[v]!=root[u])v=root[u];
                    const U m=rng()%4?rng()%7:rng();
                    paths.push_back({u,v,m});
                    while(u!=v){
                        if(depth[u]<depth[v])std::swap(u,v);
                        counts[u]+=m;u=p[u];
                    }
                    if(mode==I::Mode::vertex)counts[u]+=m;
                }
                std::vector<std::int64_t> want;
                for(int v=0;v<n;++v)if(counts[v]>=level)want.push_back(labels[v]);
                std::sort(want.begin(),want.end());
                const auto r=index.prepare(paths,level);
                assert(r.size()==int(want.size()) && !r.kth(-1) && !r.kth(r.size()));
                for(int i=0;i<r.size();++i,++total)assert(r.kth(i)==want[i]);
                for(auto x:{INT64_MIN,std::int64_t(0),INT64_MAX})
                    assert(r.count_below(x)==std::lower_bound(want.begin(),want.end(),x)-want.begin());
                assert(r.count_range(-2,4)==std::lower_bound(want.begin(),want.end(),4)-std::lower_bound(want.begin(),want.end(),-2));
            }
        }
    }
    const int p[]={-1,-1};
    const std::int64_t a[]={5,6};
    const I::Path self[]={{0,0,UINT64_MAX}};
    const auto retained=I(p,a).prepare(self,UINT64_MAX);
    assert(retained.kth(0)==5);
    const I index(p,a);
    try{(void)index.prepare({},0);assert(false);}catch(const std::invalid_argument&){}
    const I::Path cross[]={{0,1,0}};
    try{(void)index.prepare(cross);assert(false);}catch(const std::invalid_argument&){}
    assert(I({},{}).prepare({}).size()==0);
    std::cout<<checks<<" prepared requests, "<<total<<" sorted labels\n";
}

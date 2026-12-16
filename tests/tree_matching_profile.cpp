#include <cassert>
#include <iostream>
#include <random>
#include "../daily/tree/TreeMatchingProfile.hpp"
using namespace eez::daily;
using W=__int128_t;

int main(){
    std::mt19937 rng(81431);
    std::uint64_t subsets=0;
    for(int i=0;i<4500;++i){
        const int n=rng()%14;
        std::vector<TreeMatchingEdge> es;
        for(int v=1;v<n;++v)
            if(rng()%4)es.push_back({v,int(rng()%v),int(rng()%51)-25});
        std::shuffle(es.begin(),es.end(),rng);
        std::vector<W> hi(1,0),lo(1,0);
        const auto dfs=[&](auto&& self,std::size_t j,unsigned used,std::size_t k,W w)->void{
            if(j==es.size()){
                ++subsets;
                if(k>=hi.size()){hi.resize(k+1,-(W(1)<<100));lo.resize(k+1,W(1)<<100);}
                hi[k]=std::max(hi[k],w);lo[k]=std::min(lo[k],w);
                return;
            }
            const auto [u,v,a]=es[j];
            const unsigned mask=(1U<<u)|(1U<<v);
            self(self,j+1,used,k,w);
            if(!(used&mask))self(self,j+1,used|mask,k+1,w+a);
        };
        dfs(dfs,0,0,0,0);
        assert(tree_matching_profile(n,es)==hi);
        assert(tree_matching_profile(n,es,TreeMatchingObjective::minimum)==lo);
    }
    std::cout<<subsets<<" literal matching subsets\n";
    const TreeMatchingEdge wide[]={{0,1,INT64_MIN},{1,2,0},{2,3,INT64_MIN}};
    assert(tree_matching_profile(4,wide,TreeMatchingObjective::minimum).back()==W(INT64_MIN)*2);
    assert(tree_matching_profile(4,wide).back()==W(INT64_MIN)*2);
    for(const auto& es:std::vector<std::vector<TreeMatchingEdge>>{
        {{0,0,1}},{{0,1,1},{1,0,2}},{{0,1,1},{1,2,2},{2,0,3}}
    })try{(void)tree_matching_profile(3,es);assert(false);}catch(const std::invalid_argument&){}
    const TreeMatchingEdge outside[]={{0,3,0}};
    try{(void)tree_matching_profile(3,outside);assert(false);}catch(const std::out_of_range&){}
    constexpr int n=24000;
    for(int shape=0;shape<3;++shape){
        std::vector<TreeMatchingEdge> es;
        for(int i=1;i<n;++i)es.push_back({i,shape==0?i-1:shape==1?0:(i-1)/2,1});
        const auto p=tree_matching_profile(n,es);
        if(shape<2)assert(p.size()==std::size_t(shape==0?n/2+1:2));
        for(std::size_t i=0;i<p.size();++i)assert(p[i]==W(i));
    }
}

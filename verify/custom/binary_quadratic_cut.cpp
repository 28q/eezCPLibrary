#include <algorithm>
#include <iostream>
#include <string>
#include "../../daily/optimization/BinaryQuadraticCut.hpp"
using Q=eez::daily::BinaryQuadraticCut;
using W=Q::Wide;

Q::Result solve(const Q& graph){
    const int n=graph.vertex_count(),s=graph.source(),t=graph.sink();
    std::vector<std::vector<std::pair<std::size_t,bool>>> adjacent(n);
    auto es=graph.arcs();
    std::vector<W> f(es.size());
    for(std::size_t j=0;j<es.size();++j){
        adjacent[es[j].from].emplace_back(j,true);
        adjacent[es[j].to].emplace_back(j,false);
    }
    for(;;){
        std::vector<int> previous(n,-1),todo{s};
        std::vector<std::size_t> edge(n);
        std::vector<bool> forwards(n);
        std::vector<std::uint8_t> mask(n);
        previous[s]=s;mask[s]=1;
        const auto residual=[&](std::size_t j,bool dir){return dir?es[j].capacity-f[j]:f[j];};
        for(std::size_t i=0;i<todo.size() && !mask[t];++i)
            for(auto [j,dir]:adjacent[todo[i]]){
                const int v=dir?es[j].to:es[j].from;
                if(!mask[v] && residual(j,dir)>0){
                    mask[v]=1;previous[v]=todo[i];edge[v]=j;forwards[v]=dir;todo.push_back(v);
                }
            }
        if(!mask[t])return graph.decode(mask,f);
        W delta=W(1)<<120;
        for(int v=t;v!=s;v=previous[v])delta=std::min(delta,residual(edge[v],forwards[v]));
        for(int v=t;v!=s;v=previous[v])f[edge[v]]+=forwards[v]?delta:-delta;
    }
}
#ifndef EEZ_BINARY_CUT_TEST
std::string decimal(W x){
    const bool neg=x<0;
    if(neg)x=-x;
    std::string s;
    do{s+=char('0'+x%10);x/=10;}while(x);
    if(neg)s+='-';
    std::reverse(s.begin(),s.end());return s;
}
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,m;
    std::int64_t c;
    while(std::cin>>n>>m>>c){
        if(n<0 || m<0)return 1;
        std::vector<std::int64_t> a(n);
        std::vector<Q::Term> b(m);
        for(auto& x:a)if(!(std::cin>>x))return 1;
        for(auto& [u,v,w]:b)if(!(std::cin>>u>>v>>w))return 1;
        const auto r=solve(Q(a,b,c));
        std::cout<<decimal(r.twice_lower_bound)<<' '<<(r.exact_value?decimal(*r.exact_value):"?");
        for(int v:r.labels)std::cout<<' '<<v;
        std::cout<<'\n';
    }
}
#endif

#include <iostream>
#include "../../daily/graph/DirectedVertexFailureSCC.hpp"

int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,m,q;
    if(!(std::cin>>n>>m>>q)||m<0||q<0)return 1;
    std::vector<std::pair<int,int>> es(m);
    for(auto& [u,v]:es)if(!(std::cin>>u>>v))return 1;
    const eez::daily::DirectedVertexFailureSCC index(n,es);
    while(q--){
        int u,v,f;
        if(!(std::cin>>u>>v>>f))return 1;
        std::cout<<index.same_without(u,v,f)<<'\n';
    }
}

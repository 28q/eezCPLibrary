#include <iostream>
#include "../../daily/tree/VirtualForest.hpp"
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,k;
    if(!(std::cin>>n>>k)||n<1||k<1)return 1;
    std::vector<std::pair<int,int>> es(n-1);
    for(auto& [u,v]:es){std::cin>>u>>v;--u;--v;}
    std::vector<int> a(k);
    for(int& v:a){std::cin>>v;--v;}
    const eez::daily::HeavyLightDecomposition hld(n,es);
    const auto forest=eez::daily::make_virtual_forest(hld,a);
    int count=1;
    forest.for_each_edge([&](int,int,int u,int v){count+=hld.depth(v)-hld.depth(u);});
    std::cout<<count<<'\n';
}

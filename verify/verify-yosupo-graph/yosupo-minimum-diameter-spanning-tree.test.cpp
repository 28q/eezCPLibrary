#define PROBLEM "https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree"
#include "../../daily/graph/AbsoluteGraphCenter.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<eez::daily::AbsoluteGraphCenter::Edge> edges(m);
    for(auto& e:edges) std::cin>>e.u>>e.v>>e.weight;
    auto res=eez::daily::AbsoluteGraphCenter(n,std::move(edges)).minimum_diameter_spanning_tree();
    if(!res) return 1;
    auto d=res->center.twice_radius;
    std::string out;
    do { out.push_back(char('0'+d%10)); d/=10; } while(d);
    std::reverse(out.begin(),out.end());
    std::cout<<out<<'\n';
    for(std::size_t i=0;i<res->edges.size();++i)
        std::cout<<res->edges[i]<<(i+1==res->edges.size()?'\n':' ');
    if(res->edges.empty()) std::cout<<'\n';
}

#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"
#include "../../daily/tree/TreeEdgeCutMetrics.hpp"
#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if(!(std::cin>>n)) return 0;
    if(n==1) {std::cout<<"0 1\n0\n";return 0;}
    std::vector<eez::daily::TreeLengthEdge> edges(n-1);
    std::vector<std::vector<int>> g(n);
    for(auto& [u,v,w]:edges) {
        std::cin>>u>>v>>w;g[u].push_back(v);g[v].push_back(u);
    }
    const auto cut=eez::daily::tree_edge_cut_metrics(n,edges);
    const auto a=cut[0][0],b=cut[0][1];
    std::int64_t length=a.eccentricity+b.eccentricity+edges[0].length;
    int s=a.farthest,t=b.farthest;
    for(const auto& x:cut[0]) if(x.diameter>length) {
        length=x.diameter;s=x.diameter_start;t=x.diameter_end;
    }
    std::vector<int> parent(n,-2),q{s},path;
    parent[s]=-1;
    for(std::size_t i=0;i<q.size();++i) for(int v:g[q[i]]) if(parent[v]==-2) {
        parent[v]=q[i];q.push_back(v);
    }
    for(int v=t;v!=-1;v=parent[v]) path.push_back(v);
    std::reverse(path.begin(),path.end());
    std::cout<<length<<' '<<path.size()<<'\n';
    for(int v:path) std::cout<<v<<' ';
    std::cout<<'\n';
}

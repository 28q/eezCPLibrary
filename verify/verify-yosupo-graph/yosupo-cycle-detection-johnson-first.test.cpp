#define PROBLEM "https://judge.yosupo.jp/problem/cycle_detection"
#include "../../daily/graph/DirectedSimpleCycles.hpp"
#include <iostream>
#include <map>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<std::vector<int>> g(n);
    std::map<std::pair<int,int>,int> ids;
    for (int i=0;i<m;++i) {
        int a,b; std::cin>>a>>b;
        g[a].push_back(b); ids.try_emplace({a,b},i);
    }
    if (eez::daily::enumerate_directed_simple_cycles(std::move(g),[&](auto c){
        std::cout<<c.size()<<'\n';
        for (std::size_t i=0;i<c.size();++i) std::cout<<ids.at({c[i],c[(i+1)%c.size()]})<<'\n';
        return false;
    })) std::cout<<-1<<'\n';
}

#define PROBLEM "https://judge.yosupo.jp/problem/counting_eulerian_circuits"
#include "../../daily/graph/DirectedEulerCircuitCount.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if(!(std::cin>>n>>m)) return 0;
    std::vector<std::pair<int,int>> edges(m);
    for(auto& [a,b]:edges) std::cin>>a>>b;
    using F=eez::daily::ModInt<998244353>;
    std::cout<<eez::daily::count_directed_euler_circuits<F>(n,edges).cyclic.value()<<'\n';
}

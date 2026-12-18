#define PROBLEM "https://judge.yosupo.jp/problem/two_sat"
#include "../../daily/logic/TwoSat.hpp"
#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    std::string p,cnf; int n,m; std::cin>>p>>cnf>>n>>m;
    eez::daily::TwoSat sat(n);
    auto lit=[](int x){return eez::daily::TwoSat::literal(std::abs(x)-1,x>0);};
    while (m--) { int a,b,z; std::cin>>a>>b>>z; sat.either(lit(a),lit(b)); }
    auto model=sat.solve();
    if (!model) { std::cout<<"s UNSATISFIABLE\n"; return 0; }
    std::cout<<"s SATISFIABLE\nv";
    for (int i=0;i<n;++i) std::cout<<' '<<((*model)[i]?i+1:-i-1);
    std::cout<<" 0\n";
}

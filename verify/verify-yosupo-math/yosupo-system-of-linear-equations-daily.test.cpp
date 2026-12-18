#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations"
#include "../../daily/linear-algebra/FieldLinearSystem.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin >> n >> m)) return 0;
    using M = eez::daily::ModInt<998244353>;
    eez::daily::DenseMatrix<M> a(n,m);
    std::vector<M> b(n);
    for(int i=0;i<n;++i) for(int j=0;j<m;++j) std::cin >> a(i,j);
    for(auto& x:b) std::cin >> x;
    auto s=eez::daily::field_solve(a,b);
    if(!s) { std::cout << "-1\n";return 0; }
    std::cout << s->nullspace.size() << '\n';
    auto print=[](const std::vector<M>& w) {
        for(std::size_t j=0;j<w.size();++j) std::cout << (j ? " " : "") << w[j];
        std::cout << '\n';
    };
    print(s->particular);
    for(const auto& v:s->nullspace) print(v);
}

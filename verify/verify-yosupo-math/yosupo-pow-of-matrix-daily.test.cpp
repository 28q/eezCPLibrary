#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_matrix"
#include "../../daily/linear-algebra/DenseMatrix.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>
#include <utility>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::uint64_t k;
    if (!(std::cin >> n >> k)) return 0;
    using M = eez::daily::ModInt<998244353>;
    eez::daily::DenseMatrix<M> a(n,n);
    for(int i=0;i<n;++i) for(int j=0;j<n;++j) std::cin >> a(i,j);
    auto r=eez::daily::matrix_power(std::move(a),k);
    for(int i=0;i<n;++i) for(int j=0;j<n;++j) std::cout << r(i,j) << (j+1==n ? '\n' : ' ');
}

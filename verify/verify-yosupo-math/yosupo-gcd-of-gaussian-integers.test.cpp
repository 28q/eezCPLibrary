#define PROBLEM "https://judge.yosupo.jp/problem/gcd_of_gaussian_integers"
#include "../../daily/math/GaussianEuclid.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        eez::daily::GaussianInteger a, b;
        std::cin >> a.real >> a.imag >> b.real >> b.imag;
        const auto g = eez::daily::gaussian_gcd(a, b);
        std::cout << g.real << ' ' << g.imag << '\n';
    }
}

#define PROBLEM "https://judge.yosupo.jp/problem/lyndon_factorization"
#include "../../daily/string/LyndonFactorization.hpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (!(std::cin >> s)) return 0;
    const auto cuts = eez::daily::lyndon_factor_boundaries(s);
    for (std::size_t i = 0; i < cuts.size(); ++i)
        std::cout << cuts[i] << (i + 1 == cuts.size() ? '\n' : ' ');
}

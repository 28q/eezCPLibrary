#define PROBLEM "https://judge.yosupo.jp/problem/zalgorithm"
#include "../../daily/string/ZAlgorithm.hpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (!(std::cin >> s)) return 0;
    const auto z = eez::daily::z_algorithm(s);
    for (std::size_t i = 0; i < z.size(); ++i) std::cout << z[i] << (i + 1 == z.size() ? '\n' : ' ');
}

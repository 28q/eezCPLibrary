#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_palindromes"
#include "../../daily/string/Manacher.hpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (!(std::cin >> s)) return 0;
    const eez::daily::Manacher m(s);
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (i) std::cout << 2 * m.even()[i] << ' ';
        std::cout << 2 * m.odd()[i] - 1 << (i + 1 == s.size() ? '\n' : ' ');
    }
}

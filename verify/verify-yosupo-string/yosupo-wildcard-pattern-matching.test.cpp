#define PROBLEM "https://judge.yosupo.jp/problem/wildcard_pattern_matching"
#include "../../daily/string/WildcardMatching.hpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s, p;
    if (!(std::cin >> s >> p)) return 0;
    for (bool ok : eez::daily::wildcard_matches(s, p, '*')) std::cout << (ok ? '1' : '0');
    std::cout << '\n';
}

#define PROBLEM "https://judge.yosupo.jp/problem/aho_corasick"
#include "../../daily/string/AhoCorasick.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::string> p(n);
    for (auto& x : p) std::cin >> x;
    const eez::daily::AhoCorasick<> ac(p);
    std::cout << ac.states() << '\n';
    for (int v = 1; v < ac.states(); ++v) std::cout << ac.parent(v) << ' ' << ac.failure(v) << '\n';
    for (int i = 0; i < n; ++i) std::cout << ac.terminal_state(i) << (i + 1 == n ? '\n' : ' ');
}

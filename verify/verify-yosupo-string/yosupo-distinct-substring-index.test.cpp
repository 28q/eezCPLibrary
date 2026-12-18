#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"
#include "../../daily/string/DistinctSubstringIndex.hpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    if (std::cin >> s) std::cout << eez::daily::DistinctSubstringIndex(s).count() << '\n';
}

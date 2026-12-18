#define PROBLEM "https://judge.yosupo.jp/problem/longest_common_substring"
#include "../../daily/string/MultiStringCommonSubstring.hpp"
#include <array>
#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s, t;
    if (!(std::cin >> s >> t)) return 0;
    const std::array<std::string_view, 2> words{s, t};
    const auto [id, start, length] = eez::daily::longest_shared_substring(words, 2);
    if (!length) {
        std::cout << "0 0 0 0\n";
        return 0;
    }
    const auto w = words[id].substr(start, length);
    const auto a = s.find(w), b = t.find(w);
    std::cout << a << ' ' << a + length << ' ' << b << ' ' << b + length << '\n';
}

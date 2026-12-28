---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLabelTimedPlaylists.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeLabelTimedPlaylists.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeLabelTimedPlaylists.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLabelTimedPlaylists.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint32_t three_label_timed_playlists(std::span<const std::pair<std::uint32_t,\
    \ unsigned>> a,\n                                                 std::uint64_t\
    \ time, std::uint32_t mod = 1000000007) {\n    using U = std::uint64_t;\n    if\
    \ (!mod || a.size() > 20)\n        throw std::invalid_argument(\"subset DP budget\
    \ or modulus\");\n    for (auto [v, g] : a)\n        if (!v || g > 2)\n      \
    \      throw std::invalid_argument(\"track\");\n    if (!time)\n        return\
    \ 1 % mod;\n    auto m = 1u << a.size();\n    std::vector<std::array<std::uint32_t,\
    \ 3>> d(m);\n    std::vector<U> sum(m);\n    U ans = 0;\n    for (unsigned s =\
    \ 1; s < m; ++s) {\n        unsigned t = s & (s - 1);\n        sum[s] = sum[t]\
    \ + a[std::countr_zero(s)].first;\n        if (sum[s] > time)\n            continue;\n\
    \        for (unsigned bits = s; bits; bits &= bits - 1) {\n            auto bit\
    \ = bits & -bits;\n            auto c = a[std::countr_zero(bit)].second;\n   \
    \         auto &prev = d[s ^ bit];\n            U z = bit == s ? 1 : U(prev[(c\
    \ + 1) % 3]) + prev[(c + 2) % 3];\n            d[s][c] = static_cast<std::uint32_t>((d[s][c]\
    \ + z) % mod);\n        }\n        if (sum[s] == time)\n            ans = (ans\
    \ + U(d[s][0]) + d[s][1] + d[s][2]) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeLabelTimedPlaylists.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLabelTimedPlaylists.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::uint32_t three_label_timed_playlists(std::span<const std::pair<std::uint32_t,\
    \ unsigned>> a,\n                                                 std::uint64_t\
    \ time, std::uint32_t mod = 1000000007) {\n    using U = std::uint64_t;\n    if\
    \ (!mod || a.size() > 20)\n        throw std::invalid_argument(\"subset DP budget\
    \ or modulus\");\n    for (auto [v, g] : a)\n        if (!v || g > 2)\n      \
    \      throw std::invalid_argument(\"track\");\n    if (!time)\n        return\
    \ 1 % mod;\n    auto m = 1u << a.size();\n    std::vector<std::array<std::uint32_t,\
    \ 3>> d(m);\n    std::vector<U> sum(m);\n    U ans = 0;\n    for (unsigned s =\
    \ 1; s < m; ++s) {\n        unsigned t = s & (s - 1);\n        sum[s] = sum[t]\
    \ + a[std::countr_zero(s)].first;\n        if (sum[s] > time)\n            continue;\n\
    \        for (unsigned bits = s; bits; bits &= bits - 1) {\n            auto bit\
    \ = bits & -bits;\n            auto c = a[std::countr_zero(bit)].second;\n   \
    \         auto &prev = d[s ^ bit];\n            U z = bit == s ? 1 : U(prev[(c\
    \ + 1) % 3]) + prev[(c + 2) % 3];\n            d[s][c] = static_cast<std::uint32_t>((d[s][c]\
    \ + z) % mod);\n        }\n        if (sum[s] == time)\n            ans = (ans\
    \ + U(d[s][0]) + d[s][1] + d[s][2]) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeLabelTimedPlaylists.hpp
  requiredBy:
  - tests/multiset_expansion_37.cpp
  - tests/multiset_expansion_37_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeLabelTimedPlaylists.hpp
layout: document
title: "\u4E09\u7A2E\u306E\u30E9\u30D9\u30EB\u3092\u9023\u7D9A\u3055\u305B\u305A\u3001\
  \u6307\u5B9A\u6642\u9593\u3061\u3087\u3046\u3069\u306E\u518D\u751F\u9806\u3092\u6570\
  \u3048\u308B"
---

正の長さと三値の分類を持つ相異なる曲が与えられる。各曲を高々一度使い、同じ分類を隣にせずに並べる。 総時間が指定値に等しい列の数を指定法で返す（時間0は空列一つ）。

## API

`three_label_timed_playlists(tracks,time,mod)`。各組は(正の長さ,0〜2の分類)、$N\le20$。

~~~cpp
#include "daily/algorithm/ThreeLabelTimedPlaylists.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,unsigned>>a{ {1,0},{2,1},{2,0} };assert(three_label_timed_playlists(a,3)==2);
}
~~~

## 正当性と計算量

集合ごとに総時間を求め、その集合を使い切り各種類を最後にする列数を保持する。未使用曲を異なる分類の末尾につなぐ遷移は各非空列から末尾を除く逆操作と一対一。

時間 $O(N2^N)$、空間 $O(2^N)$。

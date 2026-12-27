---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/WordMultiplicityAndEditingProfiles.hpp
    title: "\u6587\u5B57\u306E\u91CD\u8907\u5EA6\u30FB\u533A\u9593\u306E\u6570\u3048\
      \u4E0A\u3052\u3068\u7DE8\u96C6\u7BC4\u56F2"
  - icon: ':warning:'
    path: tests/daily_string_combinatorial.cpp
    title: tests/daily_string_combinatorial.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_41.cpp
    title: tests/sequence_text2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_41_samples.cpp
    title: tests/sequence_text2_41_samples.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
    title: verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LyndonFactorization.hpp
  bundledCode: "#line 2 \"daily/string/LyndonFactorization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq, class Less = std::less<>>\nstd::vector<std::size_t>\
    \ lyndon_factor_boundaries(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> cuts{0};\n    for (std::size_t i\
    \ = 0; i < n;) {\n        auto j = i + 1, k = i;\n        while (j < n && !less(s[j],\
    \ s[k])) {\n            k = less(s[k], s[j]) ? i : k + 1;\n            ++j;\n\
    \        }\n        const auto len = j - k;\n        while (i <= k) {\n      \
    \      i += len;\n            cuts.push_back(i);\n        }\n    }\n    return\
    \ cuts;\n}\n\nstruct CyclicRotation {\n    std::size_t start = 0;\n    std::size_t\
    \ period = 0;\n};\n\ntemplate<class Seq, class Less = std::less<>>\nCyclicRotation\
    \ minimal_cyclic_rotation(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    const auto at = [&](std::size_t i) -> decltype(auto) { return\
    \ s[i < n ? i : i - n]; };\n    CyclicRotation out;\n    // Duval's algorithm\
    \ on the virtual concatenation S + S.\n    for (std::size_t i = 0; i < n;) {\n\
    \        out.start = i;\n        auto j = i + 1, k = i;\n        while (j < n\
    \ + n && !less(at(j), at(k))) {\n            k = less(at(k), at(j)) ? i : k +\
    \ 1;\n            ++j;\n        }\n        out.period = j - k;\n        while\
    \ (i <= k) i += out.period;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LyndonFactorization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq, class Less = std::less<>>\nstd::vector<std::size_t>\
    \ lyndon_factor_boundaries(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> cuts{0};\n    for (std::size_t i\
    \ = 0; i < n;) {\n        auto j = i + 1, k = i;\n        while (j < n && !less(s[j],\
    \ s[k])) {\n            k = less(s[k], s[j]) ? i : k + 1;\n            ++j;\n\
    \        }\n        const auto len = j - k;\n        while (i <= k) {\n      \
    \      i += len;\n            cuts.push_back(i);\n        }\n    }\n    return\
    \ cuts;\n}\n\nstruct CyclicRotation {\n    std::size_t start = 0;\n    std::size_t\
    \ period = 0;\n};\n\ntemplate<class Seq, class Less = std::less<>>\nCyclicRotation\
    \ minimal_cyclic_rotation(const Seq& s, Less less = {}) {\n    const std::size_t\
    \ n = s.size();\n    const auto at = [&](std::size_t i) -> decltype(auto) { return\
    \ s[i < n ? i : i - n]; };\n    CyclicRotation out;\n    // Duval's algorithm\
    \ on the virtual concatenation S + S.\n    for (std::size_t i = 0; i < n;) {\n\
    \        out.start = i;\n        auto j = i + 1, k = i;\n        while (j < n\
    \ + n && !less(at(j), at(k))) {\n            k = less(at(k), at(j)) ? i : k +\
    \ 1;\n            ++j;\n        }\n        out.period = j - k;\n        while\
    \ (i <= k) i += out.period;\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LyndonFactorization.hpp
  requiredBy:
  - tests/sequence_text2_41_samples.cpp
  - tests/sequence_text2_41.cpp
  - tests/daily_string_combinatorial.cpp
  - daily/string/WordMultiplicityAndEditingProfiles.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-lyndon-factorization.test.cpp
documentation_of: daily/string/LyndonFactorization.hpp
layout: document
title: "Lyndon \u5206\u89E3\u3068\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u5DE1\u56DE\u30B7\
  \u30D5\u30C8"
---

## 問題

全順序のある列 $S$ を、辞書順で非増加に並ぶ Lyndon 語に分解する。
Lyndon 語は、自身より短い空でない接尾辞すべてより辞書順で小さい語。
また、$S$ の巡回シフトのうち辞書順最小のものが始まる位置を求める。

## API

名前空間は `eez::daily`。

- `lyndon_factor_boundaries(s, less={})`：分解の境界を昇順に返す。隣り合う境界で各因子の半開区間が決まる。最初は0、最後は $$\lvert S\rvert$$。空列の結果は `{0}`（因子は0個）。
- `minimal_cyclic_rotation(s, less={})`：最小シフトの開始位置 `start` と、元の列を変えない最小の正の巡回シフト幅 `period` を返す。周期がなければ `period` は $$\lvert S\rvert$$。最小シフトが複数なら最小添字を返す。`start` は0始まりで、回転した列自体は返さない。空列では両方 $$0$$。
- 空でない列では、最小シフトを与える位置は `start` に `period` の倍数を加えて得られる範囲内の全位置。
- 入力は `size()` と添字アクセスを備え、`less` は狭義弱順序。同値性は、どちらの方向でも `less` が偽と定義し、分解・最小シフト・周期はいずれもその順序で求める。巡回シフトでは $$2\lvert S\rvert$$ が `size_t` に収まること。

~~~cpp
#include "daily/string/LyndonFactorization.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    auto cuts = eez::daily::lyndon_factor_boundaries("abab"sv);
    assert((cuts == std::vector<std::size_t>{0, 2, 4}));
    auto [start, period] = eez::daily::minimal_cyclic_rotation("baba"sv);
    assert(start == 1 && period == 2);
}
~~~

## 計算量

Duval 法を用い、いずれも時間 $O(|S|)$、出力を除く空間 $O(1)$。
巡回シフトでは列を 2 回連結した場合の要素を直接参照し、コピーは作らない。

## 検証

[Library Checker: Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization)

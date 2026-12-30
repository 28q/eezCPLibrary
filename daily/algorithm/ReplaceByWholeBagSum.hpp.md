---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReplaceByWholeBagSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplaceByWholeBagSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReplaceByWholeBagSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReplaceByWholeBagSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace whole_sum_build_moves_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace whole_sum_build_moves_detail\ninline std::optional<std::uint64_t>\
    \ whole_sum_build_moves(std::span<const std::uint32_t> p) {\n    using namespace\
    \ whole_sum_build_moves_detail;\n\n    check(p.size());\n    std::vector<U> a;\n\
    \    U sum = 0, moves = 0;\n    for (U x : p) {\n        if (!x)\n           \
    \ return std::nullopt;\n        a.push_back(x);\n        sum += x;\n    }\n  \
    \  if (a.empty())\n        return 0;\n    if (a.size() == 1)\n        return a[0]\
    \ == 1 ? std::optional<std::uint64_t>{0} : std::optional<std::uint64_t>{};\n \
    \   std::make_heap(a.begin(), a.end());\n    while (a.front() > 1) {\n       \
    \ U x = a.front(), s = sum - x;\n        if (x <= s)\n            return std::nullopt;\n\
    \        U n = (x - 1) / s, drop = n * s;\n        std::pop_heap(a.begin(), a.end());\n\
    \        a.back() = x - drop;\n        sum -= drop;\n        moves += n;\n   \
    \     std::push_heap(a.begin(), a.end());\n    }\n    return moves;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplaceByWholeBagSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReplaceByWholeBagSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace whole_sum_build_moves_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace whole_sum_build_moves_detail\ninline std::optional<std::uint64_t>\
    \ whole_sum_build_moves(std::span<const std::uint32_t> p) {\n    using namespace\
    \ whole_sum_build_moves_detail;\n\n    check(p.size());\n    std::vector<U> a;\n\
    \    U sum = 0, moves = 0;\n    for (U x : p) {\n        if (!x)\n           \
    \ return std::nullopt;\n        a.push_back(x);\n        sum += x;\n    }\n  \
    \  if (a.empty())\n        return 0;\n    if (a.size() == 1)\n        return a[0]\
    \ == 1 ? std::optional<std::uint64_t>{0} : std::optional<std::uint64_t>{};\n \
    \   std::make_heap(a.begin(), a.end());\n    while (a.front() > 1) {\n       \
    \ U x = a.front(), s = sum - x;\n        if (x <= s)\n            return std::nullopt;\n\
    \        U n = (x - 1) / s, drop = n * s;\n        std::pop_heap(a.begin(), a.end());\n\
    \        a.back() = x - drop;\n        sum -= drop;\n        moves += n;\n   \
    \     std::push_heap(a.begin(), a.end());\n    }\n    return moves;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReplaceByWholeBagSum.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReplaceByWholeBagSum.hpp
layout: document
title: "\u5168\u8981\u7D20 1 \u304B\u3089\u4E00\u8981\u7D20\u3092\u7DCF\u548C\u3067\
  \u7F6E\u63DB\u3059\u308B\u914D\u5217\u69CB\u7BC9"
---

目標と同数の山がすべて 1 から始まる。1 手で一山を、その手の直前の全体和に置き換える。 目標多重集合に到達できるなら最少手数を返す。

## API

名前空間は `eez::daily`。`whole_sum_build_moves(target)`。0 を含む目標は不可能。空袋は 0 手、1 山は値 1 のみ可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ReplaceByWholeBagSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(whole_sum_build_moves(A{9,3,5})==3);
}
~~~

## 正当性と計算量

正の山が 2 個以上なら、最後に書き換えた値 $x$ は他山合計 $s$ より厳密に大きく、唯一の最大。従って逆向きには $x$ から $s$ を引く手が強制される。$x$ が $s$ 以下になるまで $(x-1)/s$ 回をまとめて引く（0 にはしない）。全部 1 になる前に $x\le s$ に詰まれば不可能。手順が逆向きに強制なので総手数も確定する。

山数 $N$、総量 $S$ として時間 $O(N+\log S\log N)$、追加空間 $O(N)$。逆処理が継続する間、最大値の連続処理 1 回で総量は高々定数倍に減る（減少率は少なくとも 1/3）。 対数の引数は計算量表記では最低 2 とする。

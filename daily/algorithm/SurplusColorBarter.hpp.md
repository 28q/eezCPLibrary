---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SurplusColorBarter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SurplusColorBarter.hpp
  bundledCode: "#line 2 \"daily/algorithm/SurplusColorBarter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SurplusColorBarter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_color_barter_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_color_barter_detail\ninline std::optional<std::uint64_t>\
    \ minimum_color_barter(std::span<const std::uint32_t> stock,\n               \
    \                                          std::span<const std::uint32_t> need,\n\
    \                                                         std::uint32_t h) {\n\
    \    using namespace minimum_color_barter_detail;\n\n    check(stock.size());\n\
    \    check(need.size());\n    if (stock.size() != need.size() || !h)\n       \
    \ return std::nullopt;\n    U have = 0, want = 0;\n    for (std::size_t i = 0;\
    \ i < stock.size(); ++i)\n        if (stock[i] >= need[i])\n            have +=\
    \ (stock[i] - need[i]) / h;\n        else\n            want += need[i] - stock[i];\n\
    \    if (want > have)\n        return std::nullopt;\n    return want;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SurplusColorBarter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SurplusColorBarter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_color_barter_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_color_barter_detail\ninline std::optional<std::uint64_t>\
    \ minimum_color_barter(std::span<const std::uint32_t> stock,\n               \
    \                                          std::span<const std::uint32_t> need,\n\
    \                                                         std::uint32_t h) {\n\
    \    using namespace minimum_color_barter_detail;\n\n    check(stock.size());\n\
    \    check(need.size());\n    if (stock.size() != need.size() || !h)\n       \
    \ return std::nullopt;\n    U have = 0, want = 0;\n    for (std::size_t i = 0;\
    \ i < stock.size(); ++i)\n        if (stock[i] >= need[i])\n            have +=\
    \ (stock[i] - need[i]) / h;\n        else\n            want += need[i] - stock[i];\n\
    \    if (want > have)\n        return std::nullopt;\n    return want;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SurplusColorBarter.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SurplusColorBarter.hpp
layout: document
title: "H \u500B\u306E\u540C\u30E9\u30D9\u30EB\u3092\u4ED6\u30E9\u30D9\u30EB1\u500B\
  \u306B\u4EA4\u63DB\u3059\u308B\u6307\u5B9A\u983B\u5EA6\u9054\u6210\u306E\u6700\u5C11\
  \u56DE\u6570"
---

色別の在庫と最低必要数が与えられる。任意の 1 色の品 $H$ 個を消費し、別の 1 色の品 1 個を得る。余りは許す。 可能なら最少交換回数を求める。

## API

名前空間は `eez::daily`。`minimum_color_barter(stock,need,h)`。長さ不一致・$H=0$・不可能は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SurplusColorBarter.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_color_barter(A{5,0,0},A{1,1,1},2)==2);
}
~~~

## 正当性と計算量

各余剰色 $i$ の直接交換可能回数 $\lfloor(p_i-q_i)/H\rfloor$ の和が、全色の不足合計 $S$ 以上なら、不足品を 1 個ずつ直接補える。逆に、ある色で $u$ 回支払い、$v$ 個受領したなら $p_i-Hu+v\ge q_i$。余剰色では正味 $u-v$ はこの上限以下、不足色の正味受領 $v-u$ は不足額以上である。従って中継を許しても条件は緩まず、最小回数は $S$。

色数 $D$ に対して時間 $O(D)$、追加空間 $O(1)$。

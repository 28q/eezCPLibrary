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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRecipeProduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRecipeProduction.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleRecipeProduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRecipeProduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_affordable_recipe_copies_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_affordable_recipe_copies_detail\ninline std::optional<std::uint64_t>\n\
    maximum_affordable_recipe_copies(std::span<const std::uint32_t> recipe,\n    \
    \                             std::span<const std::uint32_t> stock,\n        \
    \                         std::span<const std::uint32_t> price, std::uint32_t\
    \ budget) {\n    using namespace maximum_affordable_recipe_copies_detail;\n\n\
    \    check(recipe.size());\n    check(stock.size());\n    check(price.size());\n\
    \    if (recipe.size() != stock.size() || recipe.size() != price.size())\n   \
    \     throw std::invalid_argument(\"different lengths\");\n    U bound = std::numeric_limits<U>::max();\n\
    \    for (std::size_t i = 0; i < recipe.size(); ++i)\n        if (recipe[i] &&\
    \ price[i])\n            bound = std::min<U>(bound, (U(stock[i]) + budget / price[i])\
    \ / recipe[i]);\n    if (bound == std::numeric_limits<U>::max())\n        return\
    \ std::nullopt;\n    auto ok = [&](U t) {\n        U left = budget;\n        for\
    \ (std::size_t i = 0; i < recipe.size(); ++i)\n            if (recipe[i] && price[i])\
    \ {\n                if (t > (U(stock[i]) + left / price[i]) / recipe[i])\n  \
    \                  return false;\n                U used = t * recipe[i];\n  \
    \              if (used > stock[i])\n                    left -= (used - stock[i])\
    \ * price[i];\n            }\n        return true;\n    };\n    U lo = 0, hi =\
    \ bound + 1;\n    while (lo + 1 < hi) {\n        U m = (lo + hi) / 2;\n      \
    \  if (ok(m))\n            lo = m;\n        else\n            hi = m;\n    }\n\
    \    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRecipeProduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRecipeProduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_affordable_recipe_copies_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_affordable_recipe_copies_detail\ninline std::optional<std::uint64_t>\n\
    maximum_affordable_recipe_copies(std::span<const std::uint32_t> recipe,\n    \
    \                             std::span<const std::uint32_t> stock,\n        \
    \                         std::span<const std::uint32_t> price, std::uint32_t\
    \ budget) {\n    using namespace maximum_affordable_recipe_copies_detail;\n\n\
    \    check(recipe.size());\n    check(stock.size());\n    check(price.size());\n\
    \    if (recipe.size() != stock.size() || recipe.size() != price.size())\n   \
    \     throw std::invalid_argument(\"different lengths\");\n    U bound = std::numeric_limits<U>::max();\n\
    \    for (std::size_t i = 0; i < recipe.size(); ++i)\n        if (recipe[i] &&\
    \ price[i])\n            bound = std::min<U>(bound, (U(stock[i]) + budget / price[i])\
    \ / recipe[i]);\n    if (bound == std::numeric_limits<U>::max())\n        return\
    \ std::nullopt;\n    auto ok = [&](U t) {\n        U left = budget;\n        for\
    \ (std::size_t i = 0; i < recipe.size(); ++i)\n            if (recipe[i] && price[i])\
    \ {\n                if (t > (U(stock[i]) + left / price[i]) / recipe[i])\n  \
    \                  return false;\n                U used = t * recipe[i];\n  \
    \              if (used > stock[i])\n                    left -= (used - stock[i])\
    \ * price[i];\n            }\n        return true;\n    };\n    U lo = 0, hi =\
    \ bound + 1;\n    while (lo + 1 < hi) {\n        U m = (lo + hi) / 2;\n      \
    \  if (ok(m))\n            lo = m;\n        else\n            hi = m;\n    }\n\
    \    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleRecipeProduction.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleRecipeProduction.hpp
layout: document
title: "\u6750\u6599\u30D9\u30AF\u30C8\u30EB\u306E\u5B9A\u91CF\u6D88\u8CBB\u3068\u8FFD\
  \u52A0\u8CFC\u5165\u306B\u3088\u308B\u6700\u5927\u64CD\u4F5C\u56DE\u6570"
---

材料別の 1 回分の必要量・初期在庫・購入単価と総予算がある。同じレシピを繰り返す。 作成可能な最大回数を求める。

## API

名前空間は `eez::daily`。`maximum_affordable_recipe_copies(recipe,stock,price,budget)`。必要な材料がすべて無料の場合は無限を表す `nullopt`。長さ不一致は `invalid_argument`。予算は 32 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SingleRecipeProduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_affordable_recipe_copies(A{2,1},A{3,1},A{4,2},10)==2);
}
~~~

## 正当性と計算量

候補 $t$ 回に足りない分だけ買うのが最安。必要な有料材料を 1 種選べば、その在庫と予算で買える分から有限の上限が得られる。各材料について予算残額から買える量を先に割り算で調べ、64 bit を超える積を作らずに可否判定して二分探索する。

材料数 $D$、有限の探索上限 $U$ として時間 $O(D\log U)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。

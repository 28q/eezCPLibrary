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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiversityBonusSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiversityBonusSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiversityBonusSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiversityBonusSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace maximum_diversity_square_score_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace maximum_diversity_square_score_detail\n\
    inline std::optional<std::uint64_t>\nmaximum_diversity_square_score(std::span<const\
    \ std::uint32_t> label,\n                               std::span<const std::uint32_t>\
    \ value, std::uint32_t k) {\n    using namespace maximum_diversity_square_score_detail;\n\
    \n    check(label.size());\n    check(value.size());\n    if (label.size() !=\
    \ value.size())\n        throw std::invalid_argument(\"different lengths\");\n\
    \    if (k > label.size())\n        return std::nullopt;\n    std::vector<std::pair<U,\
    \ U>> items;\n    for (std::size_t i = 0; i < label.size(); ++i)\n        items.emplace_back(value[i],\
    \ label[i]);\n    std::sort(items.rbegin(), items.rend());\n    std::map<U, bool>\
    \ seen;\n    std::vector<U> spare;\n    U sum = 0;\n    for (std::size_t i = 0;\
    \ i < k; ++i) {\n        auto [v, t] = items[i];\n        sum += v;\n        if\
    \ (!seen.emplace(t, true).second)\n            spare.push_back(v);\n    }\n  \
    \  auto score = [&]() {\n        U c = seen.size(), w = c * c;\n        if (w\
    \ > std::numeric_limits<U>::max() - sum)\n            throw std::overflow_error(\"\
    diversity score overflow\");\n        return sum + w;\n    };\n    U best = score();\n\
    \    for (std::size_t i = k; i < items.size() && !spare.empty(); ++i) {\n    \
    \    auto [v, t] = items[i];\n        if (!seen.emplace(t, true).second)\n   \
    \         continue;\n        sum -= spare.back();\n        spare.pop_back();\n\
    \        sum += v;\n        best = std::max(best, score());\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiversityBonusSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiversityBonusSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace maximum_diversity_square_score_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace maximum_diversity_square_score_detail\n\
    inline std::optional<std::uint64_t>\nmaximum_diversity_square_score(std::span<const\
    \ std::uint32_t> label,\n                               std::span<const std::uint32_t>\
    \ value, std::uint32_t k) {\n    using namespace maximum_diversity_square_score_detail;\n\
    \n    check(label.size());\n    check(value.size());\n    if (label.size() !=\
    \ value.size())\n        throw std::invalid_argument(\"different lengths\");\n\
    \    if (k > label.size())\n        return std::nullopt;\n    std::vector<std::pair<U,\
    \ U>> items;\n    for (std::size_t i = 0; i < label.size(); ++i)\n        items.emplace_back(value[i],\
    \ label[i]);\n    std::sort(items.rbegin(), items.rend());\n    std::map<U, bool>\
    \ seen;\n    std::vector<U> spare;\n    U sum = 0;\n    for (std::size_t i = 0;\
    \ i < k; ++i) {\n        auto [v, t] = items[i];\n        sum += v;\n        if\
    \ (!seen.emplace(t, true).second)\n            spare.push_back(v);\n    }\n  \
    \  auto score = [&]() {\n        U c = seen.size(), w = c * c;\n        if (w\
    \ > std::numeric_limits<U>::max() - sum)\n            throw std::overflow_error(\"\
    diversity score overflow\");\n        return sum + w;\n    };\n    U best = score();\n\
    \    for (std::size_t i = k; i < items.size() && !spare.empty(); ++i) {\n    \
    \    auto [v, t] = items[i];\n        if (!seen.emplace(t, true).second)\n   \
    \         continue;\n        sum -= spare.back();\n        spare.pop_back();\n\
    \        sum += v;\n        best = std::max(best, score());\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiversityBonusSelection.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiversityBonusSelection.hpp
layout: document
title: "K \u500B\u306E\u4FA1\u5024\u3068\u7A2E\u985E\u6570\u306E\u4E8C\u4E57\u30DC\
  \u30FC\u30CA\u30B9\u3092\u6700\u5927\u5316\u3059\u308B"
---

ラベルと価値を持つ品からちょうど $K$ 個を選ぶ。価値和に、選んだラベル種類数の二乗を加える。 最大得点を求める。

## API

名前空間は `eez::daily`。`maximum_diversity_square_score(labels,values,k)`。個数不一致は `invalid_argument`、$K>N$ は `nullopt`、最適値の 64 bit 超過は `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DiversityBonusSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_diversity_square_score(A{1,1,2},A{5,4,3},2)==12);
}
~~~

## 正当性と計算量

まず価値だけで上位 $K$ 品を取る。これ以上の種類数を達成するには、既存の重複品を新しい種類の品に入れ替える。既存各色の最高価値を残し、余る重複を安い順、未選択種類の最高価値を高い順に交換する。追加種類数を固定した最良の価値和がこれで得られる。初期より種類の少ない解はボーナス・価値和の両方で初期解に勝てない。

品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。

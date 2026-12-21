---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/subset_pareto_index.cpp
    title: tests/subset_pareto_index.cpp
  - icon: ':warning:'
    path: verify/custom/subset_pareto_index.cpp
    title: verify/custom/subset_pareto_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/SubsetParetoIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SubsetParetoIndex.hpp
  bundledCode: "#line 2 \"daily/optimization/SubsetParetoIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SubsetParetoIndex.hpp.html\n\
    // Meet-in-the-middle signed knapsack with ordered witness ties.\n\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubsetParetoIndex\
    \ {\npublic:\n    using Wide = __int128_t;\n    struct Item { std::int64_t weight,\
    \ value; };\n    struct Result { Wide used_weight, value; std::uint64_t mask;\
    \ };\n\n    SubsetParetoIndex(std::span<const Item> items, std::size_t budget)\
    \ {\n        if (items.size() > 64) throw std::invalid_argument(\"SubsetParetoIndex:\
    \ too many items\");\n        if (budget == 0) throw std::length_error(\"SubsetParetoIndex:\
    \ zero frontier budget\");\n        const auto mid = items.size() / 2;\n     \
    \   left_ = build(items.first(mid), 0, budget);\n        right_ = build(items.subspan(mid),\
    \ mid, budget);\n    }\n\n    [[nodiscard]] std::optional<Result> best(Wide capacity)\
    \ const {\n        std::optional<Result> ans;\n        std::size_t j = right_.size();\n\
    \        for (const auto& left : left_) {\n            while (j != 0 && left.used_weight\
    \ + right_[j - 1].used_weight > capacity) --j;\n            if (j == 0) break;\n\
    \            const auto& right = right_[j - 1];\n            const Result next{left.used_weight\
    \ + right.used_weight,\n                              left.value + right.value,\
    \ left.mask | right.mask};\n            if (!ans || preferred(next, *ans)) ans\
    \ = next;\n        }\n        return ans;\n    }\n\nprivate:\n    std::vector<Result>\
    \ left_, right_;\n\n    static bool preferred(const Result& x, const Result& y)\
    \ {\n        return x.value > y.value || (x.value == y.value && x.mask < y.mask);\n\
    \    }\n\n    static std::vector<Result> build(std::span<const Item> items, std::size_t\
    \ offset,\n                                     std::size_t budget) {\n      \
    \  std::vector<Result> old(1);\n        for (const auto item : items) {\n    \
    \        const auto bit = std::uint64_t(1) << offset++;\n            std::vector<Result>\
    \ next;\n            // Each stream contributes at most old.size() entries.\n\
    \            next.reserve(old.size() + std::min(old.size(), budget - old.size()));\n\
    \            std::size_t i = 0, j = 0;\n            while (i < old.size() || j\
    \ < old.size()) {\n                const Wide w = j == old.size() ? 0 : old[j].used_weight\
    \ + item.weight;\n                Result candidate;\n                if (j ==\
    \ old.size() || (i < old.size() && old[i].used_weight < w)) {\n              \
    \      candidate = old[i++];\n                } else {\n                    candidate\
    \ = {w, old[j].value + item.value, old[j].mask | bit};\n                    ++j;\n\
    \                    if (i < old.size() && old[i].used_weight == w) {\n      \
    \                  if (preferred(old[i], candidate)) candidate = old[i];\n   \
    \                     ++i;\n                    }\n                }\n       \
    \         if (next.empty() || preferred(candidate, next.back())) {\n         \
    \           if (next.size() == budget)\n                        throw std::length_error(\"\
    SubsetParetoIndex: frontier budget exceeded\");\n                    next.push_back(candidate);\n\
    \                }\n            }\n            old.swap(next);\n        }\n  \
    \      return old;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SubsetParetoIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/SubsetParetoIndex.hpp.html\n\
    // Meet-in-the-middle signed knapsack with ordered witness ties.\n\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubsetParetoIndex\
    \ {\npublic:\n    using Wide = __int128_t;\n    struct Item { std::int64_t weight,\
    \ value; };\n    struct Result { Wide used_weight, value; std::uint64_t mask;\
    \ };\n\n    SubsetParetoIndex(std::span<const Item> items, std::size_t budget)\
    \ {\n        if (items.size() > 64) throw std::invalid_argument(\"SubsetParetoIndex:\
    \ too many items\");\n        if (budget == 0) throw std::length_error(\"SubsetParetoIndex:\
    \ zero frontier budget\");\n        const auto mid = items.size() / 2;\n     \
    \   left_ = build(items.first(mid), 0, budget);\n        right_ = build(items.subspan(mid),\
    \ mid, budget);\n    }\n\n    [[nodiscard]] std::optional<Result> best(Wide capacity)\
    \ const {\n        std::optional<Result> ans;\n        std::size_t j = right_.size();\n\
    \        for (const auto& left : left_) {\n            while (j != 0 && left.used_weight\
    \ + right_[j - 1].used_weight > capacity) --j;\n            if (j == 0) break;\n\
    \            const auto& right = right_[j - 1];\n            const Result next{left.used_weight\
    \ + right.used_weight,\n                              left.value + right.value,\
    \ left.mask | right.mask};\n            if (!ans || preferred(next, *ans)) ans\
    \ = next;\n        }\n        return ans;\n    }\n\nprivate:\n    std::vector<Result>\
    \ left_, right_;\n\n    static bool preferred(const Result& x, const Result& y)\
    \ {\n        return x.value > y.value || (x.value == y.value && x.mask < y.mask);\n\
    \    }\n\n    static std::vector<Result> build(std::span<const Item> items, std::size_t\
    \ offset,\n                                     std::size_t budget) {\n      \
    \  std::vector<Result> old(1);\n        for (const auto item : items) {\n    \
    \        const auto bit = std::uint64_t(1) << offset++;\n            std::vector<Result>\
    \ next;\n            // Each stream contributes at most old.size() entries.\n\
    \            next.reserve(old.size() + std::min(old.size(), budget - old.size()));\n\
    \            std::size_t i = 0, j = 0;\n            while (i < old.size() || j\
    \ < old.size()) {\n                const Wide w = j == old.size() ? 0 : old[j].used_weight\
    \ + item.weight;\n                Result candidate;\n                if (j ==\
    \ old.size() || (i < old.size() && old[i].used_weight < w)) {\n              \
    \      candidate = old[i++];\n                } else {\n                    candidate\
    \ = {w, old[j].value + item.value, old[j].mask | bit};\n                    ++j;\n\
    \                    if (i < old.size() && old[i].used_weight == w) {\n      \
    \                  if (preferred(old[i], candidate)) candidate = old[i];\n   \
    \                     ++i;\n                    }\n                }\n       \
    \         if (next.empty() || preferred(candidate, next.back())) {\n         \
    \           if (next.size() == budget)\n                        throw std::length_error(\"\
    SubsetParetoIndex: frontier budget exceeded\");\n                    next.push_back(candidate);\n\
    \                }\n            }\n            old.swap(next);\n        }\n  \
    \      return old;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/SubsetParetoIndex.hpp
  requiredBy:
  - verify/custom/subset_pareto_index.cpp
  - tests/subset_pareto_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/SubsetParetoIndex.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D 0/1 \u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
---

## 問題

重さと価値が符号付き整数の品物列と複数の容量に対して、容量以下になる部分集合の最大価値と選んだ品物を求める。

## API

- `SubsetParetoIndex(items, budget)`：`Item{weight, value}` の列を前処理します。
  両方とも符号付き64ビット。品物数の上限は64で、超過は `invalid_argument`。
  `budget` は途中も含む各半分の包絡の登録件数上限です。
  0および上限超過は `length_error`。
- `best(capacity)`：総重量が符号付き128ビットの `capacity` 以下の中で
  価値最大、同値なら数値として最小のマスクを返します。
  結果は `{used_weight, value, mask}`。前2つは符号付き128ビット（コンパイラの `__int128_t` が必要）で、
  マスクの第 i ビットは入力の第 i 品物（0始まり）です。
  空集合も候補ですが、容量が負なら選べません。解なしは `nullopt`。

半分ずつ、重さ順に並べた包絡を「品物を取る／取らない」の2列としてマージします。
より軽い状態が価値とマスクの優先順で劣らなければ、重い状態は後続の追加でも不要です。
前処理は途中の包絡サイズの総和に比例し、最悪 O(2^ceil(n/2))。
左右の最終サイズを L, R とすると問い合わせは O(L+R)、追加領域は O(1) です。
前処理中は片側の旧・新包絡と完成済みの反対側を持つため、
最大3個の包絡それぞれに `budget` 件相当までの領域を要求します。これは登録件数の上限であり、実メモリのバイト上限を保証するものではありません
（ベクトルの管理領域とアロケータのオーバーヘッドを除く）。

```cpp
#include <cassert>
#include "daily/optimization/SubsetParetoIndex.hpp"

int main() {
    using Index = eez::daily::SubsetParetoIndex;
    const Index::Item items[] = { {-5, -1}, {4, 8}, {4, 8} };
    const Index index(items, 16);
    const auto ans = index.best(-1);
    assert(ans && ans->used_weight == -1 && ans->value == 7 && ans->mask == 3);
}
```

[ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d) の小さい品物数のケースは特殊例です。
他のデータセットの制約を利用する解法は含みません。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_hypergraph_derivation.cpp
    title: tests/daily_hypergraph_derivation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/HypergraphDerivation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/HypergraphDerivation.hpp
  bundledCode: "#line 2 \"daily/graph/HypergraphDerivation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/HypergraphDerivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct DerivationRule {\n    int head;\n    std::uint64_t cost;\n    std::vector<int>\
    \ premises;\n};\nenum class DerivationCost { sum, parallel_max };\nstruct HypergraphDerivation\
    \ {\n    std::vector<std::optional<std::uint64_t>> cost;\n    std::vector<std::optional<std::size_t>>\
    \ chosen_rule;\n    std::vector<int> order; // Premises of each chosen rule precede\
    \ its head.\n};\n\n// One rule may require multiple copies of the same premise.\
    \ In sum mode\n// costs are counted per occurrence in a derivation tree, not shared\
    \ globally.\ninline HypergraphDerivation minimum_hypergraph_derivation(\n    int\
    \ n,std::span<const DerivationRule> rules,DerivationCost mode = DerivationCost::sum)\
    \ {\n    using W = std::uint64_t;\n    using Id = std::size_t;\n    using Item\
    \ = std::tuple<W,int,Id>;\n    if (n < 0) throw std::invalid_argument(\"negative\
    \ derivation graph size\");\n    if (mode != DerivationCost::sum && mode != DerivationCost::parallel_max)\n\
    \        throw std::invalid_argument(\"unknown derivation cost mode\");\n    auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    derivation graph vertex\");\n    };\n    std::vector<std::vector<Id>> uses(n);\n\
    \    std::vector<std::optional<W>> accum(rules.size(),W{0});\n    std::vector<Id>\
    \ unresolved(rules.size());\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ ready;\n    const W max = std::numeric_limits<W>::max();\n    auto enqueue =\
    \ [&](Id r) {\n        if (accum[r] && rules[r].cost <= max-*accum[r])\n     \
    \       ready.emplace(rules[r].cost+*accum[r],rules[r].head,r);\n    };\n    for\
    \ (Id r = 0; r < rules.size(); ++r) {\n        check(rules[r].head);\n       \
    \ unresolved[r] = rules[r].premises.size();\n        for (int v : rules[r].premises)\
    \ { check(v); uses[v].push_back(r); }\n        if (!unresolved[r]) enqueue(r);\n\
    \    }\n\n    HypergraphDerivation result;\n    result.cost.resize(n); result.chosen_rule.resize(n);\n\
    \    while (!ready.empty()) {\n        const auto [d,u,choice] = ready.top();\
    \ ready.pop();\n        if (result.cost[u]) continue;\n        result.cost[u]\
    \ = d;\n        result.chosen_rule[u] = choice;\n        result.order.push_back(u);\n\
    \        for (Id r : uses[u]) {\n            auto& value = accum[r];\n       \
    \     if (value) {\n                if (mode == DerivationCost::parallel_max)\
    \ *value = std::max(*value,d);\n                else if (d > max-*value) value.reset();\n\
    \                else *value += d;\n            }\n            if (--unresolved[r]\
    \ == 0) enqueue(r);\n        }\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/HypergraphDerivation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/HypergraphDerivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct DerivationRule {\n    int head;\n    std::uint64_t cost;\n    std::vector<int>\
    \ premises;\n};\nenum class DerivationCost { sum, parallel_max };\nstruct HypergraphDerivation\
    \ {\n    std::vector<std::optional<std::uint64_t>> cost;\n    std::vector<std::optional<std::size_t>>\
    \ chosen_rule;\n    std::vector<int> order; // Premises of each chosen rule precede\
    \ its head.\n};\n\n// One rule may require multiple copies of the same premise.\
    \ In sum mode\n// costs are counted per occurrence in a derivation tree, not shared\
    \ globally.\ninline HypergraphDerivation minimum_hypergraph_derivation(\n    int\
    \ n,std::span<const DerivationRule> rules,DerivationCost mode = DerivationCost::sum)\
    \ {\n    using W = std::uint64_t;\n    using Id = std::size_t;\n    using Item\
    \ = std::tuple<W,int,Id>;\n    if (n < 0) throw std::invalid_argument(\"negative\
    \ derivation graph size\");\n    if (mode != DerivationCost::sum && mode != DerivationCost::parallel_max)\n\
    \        throw std::invalid_argument(\"unknown derivation cost mode\");\n    auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    derivation graph vertex\");\n    };\n    std::vector<std::vector<Id>> uses(n);\n\
    \    std::vector<std::optional<W>> accum(rules.size(),W{0});\n    std::vector<Id>\
    \ unresolved(rules.size());\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ ready;\n    const W max = std::numeric_limits<W>::max();\n    auto enqueue =\
    \ [&](Id r) {\n        if (accum[r] && rules[r].cost <= max-*accum[r])\n     \
    \       ready.emplace(rules[r].cost+*accum[r],rules[r].head,r);\n    };\n    for\
    \ (Id r = 0; r < rules.size(); ++r) {\n        check(rules[r].head);\n       \
    \ unresolved[r] = rules[r].premises.size();\n        for (int v : rules[r].premises)\
    \ { check(v); uses[v].push_back(r); }\n        if (!unresolved[r]) enqueue(r);\n\
    \    }\n\n    HypergraphDerivation result;\n    result.cost.resize(n); result.chosen_rule.resize(n);\n\
    \    while (!ready.empty()) {\n        const auto [d,u,choice] = ready.top();\
    \ ready.pop();\n        if (result.cost[u]) continue;\n        result.cost[u]\
    \ = d;\n        result.chosen_rule[u] = choice;\n        result.order.push_back(u);\n\
    \        for (Id r : uses[u]) {\n            auto& value = accum[r];\n       \
    \     if (value) {\n                if (mode == DerivationCost::parallel_max)\
    \ *value = std::max(*value,d);\n                else if (d > max-*value) value.reset();\n\
    \                else *value += d;\n            }\n            if (--unresolved[r]\
    \ == 0) enqueue(r);\n        }\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/HypergraphDerivation.hpp
  requiredBy:
  - tests/daily_hypergraph_derivation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/HypergraphDerivation.hpp
layout: document
title: "\u8907\u6570\u306E\u524D\u63D0\u3092\u6301\u3064\u898F\u5247\u306E\u6700\u5C0F\
  \u5C0E\u51FA\u8CBB\u7528 (HypergraphDerivation)"
---

各規則の出力頂点、必要な前提頂点の列、非負の規則費用が与えられる。全ての前提を満たして規則を適用するとき、各頂点を得る最小費用を求める。

## 問題例

素材を全て用意して製品を作る。素材調達や作り方には選択肢があり、規則の依存関係に閉路があっても、有限の手順で作れる製品とその最小費用を求める。前提を並行処理した場合の完了時刻も扱う。

## API

- `minimum_hypergraph_derivation(n,rules,mode)`: `DerivationRule{head,cost,premises}` の前提を全て満たして出力を得る。前提が空なら、規則費用だけで直接作れる。
- `DerivationCost::sum`（既定）は前提費用の和に規則費用を足す。重複前提の費用も出現ごとに数え、異なる枝の作業を共有する最適化は行わない。
- `DerivationCost::parallel_max` は前提費用の最大値に規則費用を足す（前提が空なら最大値は 0）。
- `cost[v]` と `chosen_rule[v]` は最小費用と選んだ規則の入力順 ID。有限の導出がないか費用が `uint64_t` に収まらない場合は `nullopt`。`order` では各選択規則の前提が出力より先に現れる。`order` は費用が確定した頂点のみを、費用の非減少順に一度ずつ並べる。

頂点番号は $0$ 以上 $N$ 未満。規則の出力や前提が範囲外なら `std::out_of_range`。
`uint64_t` の最大値ちょうどの費用は有効。範囲を超える候補は、その規則での導出だけを除外する。

## 計算量

時間 $O(N+P+M\log M)$、領域 $O(N+P+M)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。
$N$ は頂点数、$M$ は規則数、$P$ は全前提の延べ個数。 C++20、AVX2 不要です。

最小費用が確定した頂点から、その頂点を前提とする規則の未確定数を減らす。全ての前提が確定した規則だけを優先キューに追加する。

```cpp
#include "daily/graph/HypergraphDerivation.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DerivationRule> rules{ {0,2,{} }, {1,5,{} }, {2,1,{0,1,0} } };
        const auto a = minimum_hypergraph_derivation(3,rules);
        const auto b = minimum_hypergraph_derivation(3,rules,DerivationCost::parallel_max);
        assert(a.cost[2] == 10 && b.cost[2] == 6);
}
```

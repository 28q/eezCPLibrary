---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/optimization/WeightedParallelUnitJobs.hpp
    title: "\u4E26\u5217\u6A5F\u68B0\u3067\u7DE0\u5207\u5185\u306B\u7D42\u3048\u308B\
      \u5358\u4F4D\u9577\u30B8\u30E7\u30D6\u306E\u6700\u5927\u7DCF\u91CD\u307F"
  - icon: ':warning:'
    path: tests/daily_ranked_schedules_and_matroids.cpp
    title: tests/daily_ranked_schedules_and_matroids.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedMatroidGreedy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedMatroidGreedy.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedMatroidGreedy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedMatroidGreedy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class MatroidGreedyMode { positive_only, basis };\nstruct MatroidGreedyStep\
    \ {\n    std::size_t element;\n    std::size_t prefix_rank;\n    bool accepted;\n\
    };\nstruct MatroidGreedyResult {\n    std::vector<std::size_t> selected;\n   \
    \ std::vector<MatroidGreedyStep> trace;\n    bool attained_requested_rank;\n};\n\
    \n// try_add(i) must add i to its internal independent set iff the addition is\n\
    // feasible; on rejection its independent set must remain unchanged.\ntemplate<class\
    \ Oracle>\nMatroidGreedyResult weighted_matroid_greedy(\n    std::span<const std::int64_t>\
    \ weights,Oracle&& try_add,\n    MatroidGreedyMode mode=MatroidGreedyMode::positive_only,\n\
    \    std::optional<std::size_t> target_rank=std::nullopt,bool trace=false) {\n\
    \    std::vector<std::size_t> order(weights.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){\n        return weights[i]==weights[j]?i<j:weights[i]>weights[j];\n\
    \    });\n    MatroidGreedyResult result{{},{},false};\n    for (auto i:order)\
    \ {\n        if (target_rank && result.selected.size()==*target_rank) break;\n\
    \        if (!target_rank && mode==MatroidGreedyMode::positive_only && weights[i]<=0)\
    \ break;\n        const bool accepted=try_add(i);\n        if (accepted) result.selected.push_back(i);\n\
    \        if (trace) result.trace.push_back({i,result.selected.size(),accepted});\n\
    \    }\n    result.attained_requested_rank=!target_rank || result.selected.size()==*target_rank;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedMatroidGreedy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedMatroidGreedy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class MatroidGreedyMode { positive_only, basis };\nstruct MatroidGreedyStep\
    \ {\n    std::size_t element;\n    std::size_t prefix_rank;\n    bool accepted;\n\
    };\nstruct MatroidGreedyResult {\n    std::vector<std::size_t> selected;\n   \
    \ std::vector<MatroidGreedyStep> trace;\n    bool attained_requested_rank;\n};\n\
    \n// try_add(i) must add i to its internal independent set iff the addition is\n\
    // feasible; on rejection its independent set must remain unchanged.\ntemplate<class\
    \ Oracle>\nMatroidGreedyResult weighted_matroid_greedy(\n    std::span<const std::int64_t>\
    \ weights,Oracle&& try_add,\n    MatroidGreedyMode mode=MatroidGreedyMode::positive_only,\n\
    \    std::optional<std::size_t> target_rank=std::nullopt,bool trace=false) {\n\
    \    std::vector<std::size_t> order(weights.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){\n        return weights[i]==weights[j]?i<j:weights[i]>weights[j];\n\
    \    });\n    MatroidGreedyResult result{{},{},false};\n    for (auto i:order)\
    \ {\n        if (target_rank && result.selected.size()==*target_rank) break;\n\
    \        if (!target_rank && mode==MatroidGreedyMode::positive_only && weights[i]<=0)\
    \ break;\n        const bool accepted=try_add(i);\n        if (accepted) result.selected.push_back(i);\n\
    \        if (trace) result.trace.push_back({i,result.selected.size(),accepted});\n\
    \    }\n    result.attained_requested_rank=!target_rank || result.selected.size()==*target_rank;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/WeightedMatroidGreedy.hpp
  requiredBy:
  - tests/daily_ranked_schedules_and_matroids.cpp
  - daily/optimization/WeightedParallelUnitJobs.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedMatroidGreedy.hpp
layout: document
title: "\u72EC\u7ACB\u6027\u30AA\u30E9\u30AF\u30EB\u306B\u3088\u308B\u6700\u5927\u91CD\
  \u307F\u30DE\u30C8\u30ED\u30A4\u30C9\u8CAA\u6B32\u6CD5"
---

要素の重みと、マトロイドの独立集合に要素を追加するオラクルに対して、最大重みの独立集合・基底、または指定ランクの独立集合を求める。

## API

- `weighted_matroid_greedy(weights,try_add,mode,target_rank,trace)`：`try_add(i)` は要素 $i$ を追加できるときだけ集合を変更して真を返す。最初は空集合を持たせる。失敗時は状態を変更しない。重み列は `span<const int64_t>`、採用した0始まりの番号は `selected` に処理順で返す。
- ランク指定なしの `positive_only` は正重みのみを扱い、個数の制約なしで重みを最大化する。`basis` は負重みを含めて最大ランクまで伸ばし、その中で最大重みにする。
- `target_rank=k` は上記モードによらず、要素数 $k$ の最大重み独立集合を求める。到達しない場合も得られた部分結果を返し、`attained_requested_rank=false` になる。
  指定ランクが0ならオラクルを一度も呼ばない。指定なしでは `attained_requested_rank=true`。
- `trace=true` なら、調べた各要素での採否と、その時点までに調べた**重み順の接頭辞**のランクを返す。早期終了後の要素は `trace` に含まれない。重み同値の要素は入力順に調べる。

## 使用例

各グループから高々1個選ぶ。判定関数は、採用したときだけグループを使用済みに変える。

~~~cpp
#include "daily/optimization/WeightedMatroidGreedy.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::int64_t weights[]{8,7,4};
    const int group[]{0,0,1};
    bool used[2]{};
    const auto r = weighted_matroid_greedy(weights, [&](std::size_t i) {
        if (used[group[i]]) return false;
        used[group[i]] = true;
        return true;
    });
    assert(r.selected == (std::vector<std::size_t>{0,2}));
}
~~~

## 制約（適用条件）

- 独立集合族にはマトロイドの交換公理が必要。任意の独立制約で最適とは限らない。重みの総和はこの API では計算しない。
- 要素数 $N$ で、オラクル以外の時間 $O(N\log N)$（$N\ge2$、$N\le1$ は定数時間）、空間 $O(N)$、オラクル呼び出しは最大 $N$ 回。

検索例：負辺も含む最大重み全域森、重み付き基底、weighted matroid greedy with rank target.

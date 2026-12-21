---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometric_and_sequence_optimization.cpp
    title: tests/daily_geometric_and_sequence_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/FunctionalGraphIndependentSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/FunctionalGraphIndependentSet.hpp
  bundledCode: "#line 2 \"daily/dp/FunctionalGraphIndependentSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/FunctionalGraphIndependentSet.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct FunctionalIndependentSetResult\
    \ {\n    std::uint64_t weight;\n    std::vector<bool> selected;\n};\n\n// Each\
    \ arc (i,to[i]) forbids selecting both endpoints; self-loops forbid i.\ninline\
    \ FunctionalIndependentSetResult functional_graph_independent_set(\n    std::span<const\
    \ std::size_t> to, std::span<const std::int64_t> weights) {\n    using U = std::uint64_t;\n\
    \    const auto n=to.size();\n    if (n!=weights.size()) throw std::invalid_argument(\"\
    functional graph weight size\");\n    std::vector<std::size_t> indegree(n);\n\
    \    std::vector<U> out(n),in(n);\n    U positive_total=0;\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        if (to[i]>=n) throw std::out_of_range(\"functional graph\
    \ successor\");\n        ++indegree[to[i]];\n        in[i]=weights[i]>0?U(weights[i]):0;\n\
    \        if (in[i]>std::numeric_limits<U>::max()-positive_total)\n           \
    \ throw std::overflow_error(\"sum of positive independent-set weights\");\n  \
    \      positive_total+=in[i];\n    }\n    std::vector<std::size_t> peeled;\n \
    \   for (std::size_t i=0;i<n;++i) if (!indegree[i]) peeled.push_back(i);\n   \
    \ for (std::size_t i=0;i<peeled.size();++i) {\n        const auto v=peeled[i],p=to[v];\n\
    \        out[p]+=std::max(out[v],in[v]);\n        in[p]+=out[v];\n        if (!--indegree[p])\
    \ peeled.push_back(p);\n    }\n\n    std::vector<bool> selected(n);\n    U total=0;\n\
    \    for (std::size_t r=0;r<n;++r) if (indegree[r]) {\n        if (to[r]==r) {\
    \ total+=out[r];indegree[r]=0;continue; }\n        std::vector<std::size_t> cycle;\n\
    \        auto v=r;\n        do {\n            cycle.push_back(v);\n          \
    \  indegree[v]=0;\n            v=to[v];\n        } while (v!=r);\n        const\
    \ auto size=cycle.size();\n\n        U best=0;\n        std::vector<bool> choice(size);\n\
    \        for (bool first:{false,true}) {\n            std::vector<std::array<bool,2>>\
    \ parent(size);\n            std::optional<U> no, yes;\n            if (first)\
    \ yes=in[r];\n            else no=out[r];\n            for (std::size_t i=1;i<size;++i)\
    \ {\n                v=cycle[i];\n                const bool take_prev=yes &&\
    \ (!no || *yes>*no);\n                parent[i][0]=take_prev;\n              \
    \  auto next_yes=no?std::optional<U>{*no+in[v]}:std::nullopt;\n              \
    \  no=*(take_prev?yes:no)+out[v];\n                yes=next_yes;\n           \
    \ }\n            bool state=!first && yes && *yes>*no;\n            const auto\
    \ value=*(state?yes:no);\n            if (first && value<=best) continue;\n  \
    \          best=value;\n            for (auto i=size;i--;) {\n               \
    \ choice[i]=state;\n                state=parent[i][state];\n            }\n \
    \       }\n        for (std::size_t i=0;i<size;++i) selected[cycle[i]]=choice[i];\n\
    \        total+=best;\n    }\n    for (auto i=peeled.size();i--;) {\n        const\
    \ auto v=peeled[i];\n        selected[v]=!selected[to[v]] && in[v]>out[v] && weights[v]>0;\n\
    \    }\n    // Negative roots are never needed: dropping one can only increase\
    \ the objective.\n    for (std::size_t i=0;i<n;++i) if (weights[i]<0) selected[i]=false;\n\
    \    return {total,std::move(selected)};\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/FunctionalGraphIndependentSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/FunctionalGraphIndependentSet.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct FunctionalIndependentSetResult\
    \ {\n    std::uint64_t weight;\n    std::vector<bool> selected;\n};\n\n// Each\
    \ arc (i,to[i]) forbids selecting both endpoints; self-loops forbid i.\ninline\
    \ FunctionalIndependentSetResult functional_graph_independent_set(\n    std::span<const\
    \ std::size_t> to, std::span<const std::int64_t> weights) {\n    using U = std::uint64_t;\n\
    \    const auto n=to.size();\n    if (n!=weights.size()) throw std::invalid_argument(\"\
    functional graph weight size\");\n    std::vector<std::size_t> indegree(n);\n\
    \    std::vector<U> out(n),in(n);\n    U positive_total=0;\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        if (to[i]>=n) throw std::out_of_range(\"functional graph\
    \ successor\");\n        ++indegree[to[i]];\n        in[i]=weights[i]>0?U(weights[i]):0;\n\
    \        if (in[i]>std::numeric_limits<U>::max()-positive_total)\n           \
    \ throw std::overflow_error(\"sum of positive independent-set weights\");\n  \
    \      positive_total+=in[i];\n    }\n    std::vector<std::size_t> peeled;\n \
    \   for (std::size_t i=0;i<n;++i) if (!indegree[i]) peeled.push_back(i);\n   \
    \ for (std::size_t i=0;i<peeled.size();++i) {\n        const auto v=peeled[i],p=to[v];\n\
    \        out[p]+=std::max(out[v],in[v]);\n        in[p]+=out[v];\n        if (!--indegree[p])\
    \ peeled.push_back(p);\n    }\n\n    std::vector<bool> selected(n);\n    U total=0;\n\
    \    for (std::size_t r=0;r<n;++r) if (indegree[r]) {\n        if (to[r]==r) {\
    \ total+=out[r];indegree[r]=0;continue; }\n        std::vector<std::size_t> cycle;\n\
    \        auto v=r;\n        do {\n            cycle.push_back(v);\n          \
    \  indegree[v]=0;\n            v=to[v];\n        } while (v!=r);\n        const\
    \ auto size=cycle.size();\n\n        U best=0;\n        std::vector<bool> choice(size);\n\
    \        for (bool first:{false,true}) {\n            std::vector<std::array<bool,2>>\
    \ parent(size);\n            std::optional<U> no, yes;\n            if (first)\
    \ yes=in[r];\n            else no=out[r];\n            for (std::size_t i=1;i<size;++i)\
    \ {\n                v=cycle[i];\n                const bool take_prev=yes &&\
    \ (!no || *yes>*no);\n                parent[i][0]=take_prev;\n              \
    \  auto next_yes=no?std::optional<U>{*no+in[v]}:std::nullopt;\n              \
    \  no=*(take_prev?yes:no)+out[v];\n                yes=next_yes;\n           \
    \ }\n            bool state=!first && yes && *yes>*no;\n            const auto\
    \ value=*(state?yes:no);\n            if (first && value<=best) continue;\n  \
    \          best=value;\n            for (auto i=size;i--;) {\n               \
    \ choice[i]=state;\n                state=parent[i][state];\n            }\n \
    \       }\n        for (std::size_t i=0;i<size;++i) selected[cycle[i]]=choice[i];\n\
    \        total+=best;\n    }\n    for (auto i=peeled.size();i--;) {\n        const\
    \ auto v=peeled[i];\n        selected[v]=!selected[to[v]] && in[v]>out[v] && weights[v]>0;\n\
    \    }\n    // Negative roots are never needed: dropping one can only increase\
    \ the objective.\n    for (std::size_t i=0;i<n;++i) if (weights[i]<0) selected[i]=false;\n\
    \    return {total,std::move(selected)};\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/FunctionalGraphIndependentSet.hpp
  requiredBy:
  - tests/daily_geometric_and_sequence_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/FunctionalGraphIndependentSet.hpp
layout: document
title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\
  \u5408"
---

各頂点に重みと遷移先が与えられる。どの辺の両端も同時に選ばない条件で、選ぶ頂点の重みの総和を最大にする。

## API

- `eez::daily::functional_graph_independent_set(to,weights)`：頂点ごとの遷移先を `std::span<const std::size_t>`、重みを `std::span<const std::int64_t>` で渡す。最大値 `weight` は `std::uint64_t`、`selected` は最適集合一例の入力順のフラグ。空集合も可。
- 弧の向きは独立性の判定に使わない。自己ループがある頂点は選べない。各頂点に遷移先が1個必要で、木の根も遷移先省略は不可。要素数の不一致は `std::invalid_argument`、遷移先が $[0,N)$ の外なら `std::out_of_range`。

## 制約（適用条件）

- 負の重みの頂点は選ばない。選択不可能な頂点も含む、入力中の全ての正の重みの総和が符号なし64ビットを超えると `std::overflow_error`。最適値が表せるかどうかとは別の入力制約。
- 入次数 $0$ から除去した木部分を集約し、残った各閉路で採用・不採用を DP する。頂点数 $N$ に対して時間 $O(N)$、領域 $O(N)$。

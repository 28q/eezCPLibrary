---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_distinct_subarray_folds.cpp
    title: benchmarks/offline_distinct_subarray_folds.cpp
  - icon: ':warning:'
    path: benchmarks/offline_subarray_fold_counts.cpp
    title: benchmarks/offline_subarray_fold_counts.cpp
  - icon: ':warning:'
    path: daily/algorithm/OfflineSubarrayAggregateBands.hpp
    title: "\u533A\u9593\u9577\u3068\u96C6\u7D04\u5024\u3067\u9023\u7D9A\u533A\u9593\
      \u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: fast/data-structure/OfflineSubarrayFoldCounts.hpp
    title: "\u4F4D\u7F6E\u533A\u9593\u3054\u3068\u306E\u90E8\u5206\u914D\u5217 fold\
      \ \u306E\u4EF6\u6570\uFF08\u5024\u6307\u5B9A\u30FB\u5024\u57DF\u6307\u5B9A\uFF09"
  - icon: ':warning:'
    path: tests/daily_offline_subarray_aggregate_bands.cpp
    title: tests/daily_offline_subarray_aggregate_bands.cpp
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  - icon: ':warning:'
    path: tests/offline_subarray_fold_counts.cpp
    title: tests/offline_subarray_fold_counts.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayFoldRuns.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarrayFoldRuns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each Run covers consecutive starting indices of suffixes ending at\n\
    // the current right boundary. Op is applied in left-to-right order.\ntemplate<class\
    \ T,class Op,class Equal=std::equal_to<T>>\nclass SubarrayFoldRuns {\npublic:\n\
    \    struct Run { std::size_t first,last; T value; };\nprivate:\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Equal equal_;\n    std::size_t n_=0;\n  \
    \  std::vector<Run> runs_,scratch_;\npublic:\n    explicit SubarrayFoldRuns(Op\
    \ op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}\n   \
    \ std::size_t size() const { return n_; }\n    std::span<const Run> runs() const\
    \ & { return runs_; }\n    std::span<const Run> runs() const &&=delete;\n    void\
    \ append(T value) {\n        if (n_==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"subarray fold length\");\n        scratch_.clear();\n\
    \        auto push=[&](std::size_t l,std::size_t r,T x) {\n            if (!scratch_.empty()\
    \ && equal_(scratch_.back().value,x)) scratch_.back().last=r;\n            else\
    \ scratch_.push_back({l,r,std::move(x)});\n        };\n        for (const auto&\
    \ run:runs_) push(run.first,run.last,op_(run.value,value));\n        push(n_,n_+1,std::move(value));\n\
    \        runs_.swap(scratch_);\n        ++n_;\n    }\n    void clear() {\n   \
    \     n_=0;\n        runs_.clear();\n        scratch_.clear();\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayFoldRuns.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each Run covers consecutive starting indices of suffixes ending at\n\
    // the current right boundary. Op is applied in left-to-right order.\ntemplate<class\
    \ T,class Op,class Equal=std::equal_to<T>>\nclass SubarrayFoldRuns {\npublic:\n\
    \    struct Run { std::size_t first,last; T value; };\nprivate:\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Equal equal_;\n    std::size_t n_=0;\n  \
    \  std::vector<Run> runs_,scratch_;\npublic:\n    explicit SubarrayFoldRuns(Op\
    \ op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}\n   \
    \ std::size_t size() const { return n_; }\n    std::span<const Run> runs() const\
    \ & { return runs_; }\n    std::span<const Run> runs() const &&=delete;\n    void\
    \ append(T value) {\n        if (n_==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"subarray fold length\");\n        scratch_.clear();\n\
    \        auto push=[&](std::size_t l,std::size_t r,T x) {\n            if (!scratch_.empty()\
    \ && equal_(scratch_.back().value,x)) scratch_.back().last=r;\n            else\
    \ scratch_.push_back({l,r,std::move(x)});\n        };\n        for (const auto&\
    \ run:runs_) push(run.first,run.last,op_(run.value,value));\n        push(n_,n_+1,std::move(value));\n\
    \        runs_.swap(scratch_);\n        ++n_;\n    }\n    void clear() {\n   \
    \     n_=0;\n        runs_.clear();\n        scratch_.clear();\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayFoldRuns.hpp
  requiredBy:
  - tests/daily_temporal_and_subarray_order.cpp
  - tests/daily_offline_subarray_aggregate_bands.cpp
  - tests/offline_subarray_fold_counts.cpp
  - fast/data-structure/OfflineSubarrayFoldCounts.hpp
  - benchmarks/offline_distinct_subarray_folds.cpp
  - benchmarks/offline_subarray_fold_counts.cpp
  - daily/algorithm/OfflineSubarrayAggregateBands.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayFoldRuns.hpp
layout: document
title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\u306A\
  \u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
---

列の要素が左から一つずつ与えられる。
現在の末尾で終わる各非空部分配列に結合的な演算を適用し、
集約結果が同じになる連続した左端をまとめて求める。

## API

- `SubarrayFoldRuns<T,Op,Equal>(op,equal)`：空の列から開始する。等値比較の既定値は `std::equal_to<T>`。
- `append(x)`：右端に要素を追加する。
- `runs()`：集約結果が等しい左端の半開区間を昇順のビューで返す。`{first,last,value}` は左端 $l\in[first,last)$ の区間 $[l,n)$ の集約がすべて value と比較上同値になることを表す。value はそのランの代表値で、独自条件では元の集約と同じ表現とは限らない。
- `size()`、`clear()`：現在の列の長さ、空への初期化。clear 後に runs は空だが、確保した作業領域は再利用のため保持する。

演算順は左から右。可換性や単位元は不要。
独自の等値比較は同値関係で、同値な集約に同じ値を右から結合しても同値であることが必要。
離れた左端で集約が同じでも、その間で値が変わるならランは別。照会対象は最新の末尾までの区間だけで、以前の末尾ごとの結果は保存しない。
ビューは `append`、`clear`、代入または本体の移動・破棄で使えなくなる。

例えば各末尾の GCD を求め、ランの長さを足すと、同じ GCD を取る部分配列の個数を集計できる。
符号なし整数のビット AND・OR にも使える。

## 計算量

追加直前に $C$ 個のランがあるとき、追加は $O(C)$ 回の演算と比較。その件数が $0$ の場合は定数時間。
二つの作業配列を再利用し、領域はこれまでの最大ラン数に比例する。
非負整数の GCD または $W$ ビットの AND・OR では、各末尾のラン数は $O(W)$（$W\ge1$）。$W=0$ では高々1ラン。
一般の演算ではラン数が列の長さに達することがあり、全追加の最悪時間は $O(N^2)$。

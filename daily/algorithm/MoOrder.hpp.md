---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u5168\u30DA\u30A2\u7D76\
      \u5BFE\u5DEE\u30FB\u4E2D\u592E\u5024"
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeFrequencyProfile.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u51FA\u73FE\u983B\u5EA6\
      \u5206\u5E03"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineRangeInversions.hpp
    title: "\u533A\u9593\u8EE2\u5012\u6570\u30FB\u533A\u9593\u53CD\u8EE2\u6570\u306E\
      \u4E00\u62EC\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeModeByValue.hpp
    title: "\u70B9\u5909\u66F4\u5C65\u6B74\u3068\u5024\u57DF\u3092\u6307\u5B9A\u3059\
      \u308B\u533A\u9593\u6700\u983B\u5024"
  - icon: ':warning:'
    path: daily/algorithm/RangeDisjointPairTripleStats.hpp
    title: "\u533A\u9593\u5185\u3067\u4F5C\u308C\u308B\u540C\u5024\u30DA\u30A2\u306E\
      \u6700\u5927\u6570\u3068\u540C\u5024\u4E09\u70B9\u7D44\u306E\u6570"
  - icon: ':warning:'
    path: daily/data-structure/OfflineRangeMinGap.hpp
    title: "\u533A\u9593\u5185\u306E\u4E8C\u8981\u7D20\u306E\u6700\u5C0F\u5DEE\u3068\
      \u4F4D\u7F6E"
  - icon: ':warning:'
    path: tests/daily_allocation_and_retro.cpp
    title: tests/daily_allocation_and_retro.cpp
  - icon: ':warning:'
    path: tests/daily_interval_majority_mo.cpp
    title: tests/daily_interval_majority_mo.cpp
  - icon: ':warning:'
    path: tests/daily_offline_range_absolute_differences.cpp
    title: tests/daily_offline_range_absolute_differences.cpp
  - icon: ':warning:'
    path: tests/daily_offline_range_frequency_profile.cpp
    title: tests/daily_offline_range_frequency_profile.cpp
  - icon: ':warning:'
    path: tests/daily_offline_range_mode_by_value.cpp
    title: tests/daily_offline_range_mode_by_value.cpp
  - icon: ':warning:'
    path: tests/daily_partition_and_order.cpp
    title: tests/daily_partition_and_order.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-static-range-inversions-daily.test.cpp
    title: verify/verify-yosupo-ds/yosupo-static-range-inversions-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MoOrder.hpp
  requiredBy:
  - tests/daily_allocation_and_retro.cpp
  - tests/daily_offline_range_frequency_profile.cpp
  - tests/daily_offline_range_mode_by_value.cpp
  - tests/daily_offline_range_absolute_differences.cpp
  - tests/sequence_transforms/range2_50.cpp
  - tests/daily_interval_majority_mo.cpp
  - tests/daily_partition_and_order.cpp
  - daily/data-structure/OfflineRangeMinGap.hpp
  - daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
  - daily/algorithm/OfflineRangeInversions.hpp
  - daily/algorithm/RangeDisjointPairTripleStats.hpp
  - daily/algorithm/OfflineRangeModeByValue.hpp
  - daily/algorithm/OfflineRangeFrequencyProfile.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-static-range-inversions-daily.test.cpp
documentation_of: daily/algorithm/MoOrder.hpp
layout: document
title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
  \u52A0\u30FB\u524A\u9664\uFF09"
---

更新のない数列と半開区間の列に対して、窓の左右を 1 要素ずつ追加・削除しながら、各区間の答えを求める。

## API

- `mo_order(n,ranges)`：照会の入力上の番号を、処理する順に返す。区間は `span<const pair<int,int>>` で $0\le l\le r\le N$。
- `run_mo(n,ranges,state)`：呼び出し前に `state` を空区間 $[0,0)$ に対応する状態にします。
  `add_left(i)` / `add_right(i)` は新たに含める添字、
  `remove_left(i)` / `remove_right(i)` は取り除く添字を受け取ります。
  `answer(id)` は各照会を一度ずつ呼びます。`id` は処理順の番号ではなく元の入力番号です。
- `answer` は状態が表す区間を変えないこと。すべて答えた後、最後の窓が非空なら `remove_left` で全要素を取り除きます。最後に表す区間は最後に処理した右端 $r$ の $[r,r)$ で、$[0,0)$ に座標を戻すコールバックはありません。

負の列長や逆順・範囲外の端点は `assert` の対象で、例外による検査ではありません。
削除を直接扱えない状態なら、スナップショットで戻す `RollbackMo` を参照。

## 計算量

照会数 $Q$ として、並べ替え $O(Q\log Q)$（$Q\le1$ では定数時間）。
端を動かす回数は、最後に窓を空にする操作も含めて $O(N\sqrt Q)$。$Q=0$ ならコールバックはありません。
追加領域 $O(Q)$。照会処理自体に別途 $Q$ 回の `answer` が必要です。

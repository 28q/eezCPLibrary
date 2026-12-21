---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_profiles_and_bounded_partitions.cpp
    title: tests/daily_profiles_and_bounded_partitions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/GridIndependentSets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/GridIndependentSets.hpp
  bundledCode: "#line 2 \"daily/dp/GridIndependentSets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/GridIndependentSets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// True cells may be selected. Counts all sets without\
    \ an orthogonal adjacency.\ntemplate<class Count>\nCount grid_independent_sets(const\
    \ std::vector<std::vector<bool>>& permitted,Count one) {\n    const auto h=permitted.size(),w=h?permitted.front().size():0;\n\
    \    for (const auto& row:permitted) if (row.size()!=w) throw std::invalid_argument(\"\
    ragged independent-set grid\");\n    if (!h || !w) return one;\n    const auto\
    \ width=std::min(h,w),height=std::max(h,w);\n    if (width>20) throw std::length_error(\"\
    independent-set grid is too wide\");\n    const auto size=std::size_t{1}<<width;\n\
    \    std::vector<Count> dp(size),z(size);\n    dp[0]=one;\n    std::vector<std::size_t>\
    \ row_masks;\n    for (std::size_t s=0;s<size;++s) if (!(s&(s<<1))) row_masks.push_back(s);\n\
    \    for (std::size_t i=0;i<height;++i) {\n        std::size_t allowed=0;\n  \
    \      for (std::size_t j=0;j<width;++j)\n            if (h>=w?permitted[i][j]:permitted[j][i])\
    \ allowed|=std::size_t{1}<<j;\n        z=dp;\n        for (std::size_t bit=1;bit<size;bit<<=1)\n\
    \            for (std::size_t s=0;s<size;++s)\n                if (s&bit) z[s]+=z[s^bit];\n\
    \        for (auto s:row_masks) dp[s]=((s&allowed)==s)?z[(size-1)^s]:Count{};\n\
    \    }\n    Count ans{};\n    for (auto s:row_masks) ans+=dp[s];\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/GridIndependentSets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/GridIndependentSets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// True cells may be selected. Counts all sets without\
    \ an orthogonal adjacency.\ntemplate<class Count>\nCount grid_independent_sets(const\
    \ std::vector<std::vector<bool>>& permitted,Count one) {\n    const auto h=permitted.size(),w=h?permitted.front().size():0;\n\
    \    for (const auto& row:permitted) if (row.size()!=w) throw std::invalid_argument(\"\
    ragged independent-set grid\");\n    if (!h || !w) return one;\n    const auto\
    \ width=std::min(h,w),height=std::max(h,w);\n    if (width>20) throw std::length_error(\"\
    independent-set grid is too wide\");\n    const auto size=std::size_t{1}<<width;\n\
    \    std::vector<Count> dp(size),z(size);\n    dp[0]=one;\n    std::vector<std::size_t>\
    \ row_masks;\n    for (std::size_t s=0;s<size;++s) if (!(s&(s<<1))) row_masks.push_back(s);\n\
    \    for (std::size_t i=0;i<height;++i) {\n        std::size_t allowed=0;\n  \
    \      for (std::size_t j=0;j<width;++j)\n            if (h>=w?permitted[i][j]:permitted[j][i])\
    \ allowed|=std::size_t{1}<<j;\n        z=dp;\n        for (std::size_t bit=1;bit<size;bit<<=1)\n\
    \            for (std::size_t s=0;s<size;++s)\n                if (s&bit) z[s]+=z[s^bit];\n\
    \        for (auto s:row_masks) dp[s]=((s&allowed)==s)?z[(size-1)^s]:Count{};\n\
    \    }\n    Count ans{};\n    for (auto s:row_masks) ans+=dp[s];\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/GridIndependentSets.hpp
  requiredBy:
  - tests/daily_profiles_and_bounded_partitions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/GridIndependentSets.hpp
layout: document
title: "\u96A3\u63A5\u3057\u306A\u3044\u30B0\u30EA\u30C3\u30C9\u30BB\u30EB\u306E\u9078\
  \u3073\u65B9\u306E\u6570"
---

選択可能セルを持つグリッドに対して、上下左右に隣接する2セルを同時に選ばない選択集合を数える。

## API

- `grid_independent_sets(permitted,one)`： `permitted` は長方形の真偽値行列。真のセルだけを選べる。斜めの隣接は許す。行長が不一致なら `std::invalid_argument`。行数0・列数0とも空集合1通りなので `one` を返す。
- `one` は数え上げ型の $1$。型 `Count` の既定構築が0を表し、`+=` が使えること。計数のオーバーフローは検査しない。空集合を含め、異なる位置集合を区別する。

## 制約（適用条件）

- 短辺 $W$ は20以下（超過は `std::length_error`）。縦横は自動で短い側をマスクの幅にする。長辺を $H$ とし、直前列と互いに素なマスクの個数を部分集合ゼータ変換で集約する。
- 両辺が正なら時間 $O(HW2^W)$、作業領域 $O(2^W)$。列が0のときも行長の確認は行数分必要。件数が大きい場合は剰余型を使う。

検索例：障害物のある盤面で隣接しない選択を数える、grid independent set count profile DP.

---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_rank_ranges.cpp
    title: tests/daily_temporal_rank_ranges.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineRangeMex.hpp
  bundledCode: "#line 2 \"daily/data-structure/OfflineRangeMex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMex.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/data-structure/OfflineRangeMex.hpp\"\
    \n#include <algorithm>\n#include <concepts>\n#line 7 \"daily/data-structure/OfflineRangeMex.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/data-structure/OfflineRangeMex.hpp\"\n#include\
    \ <numeric>\n#include <span>\n#line 14 \"daily/data-structure/OfflineRangeMex.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<std::integral T>\nstd::vector<std::size_t>\
    \ offline_range_mex(const std::vector<T>& a,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ queries) {\n    using S=std::size_t;\n    if(a.size()==std::numeric_limits<S>::max())throw\
    \ std::length_error(\"offline_range_mex size\");\n    std::vector<S> order(queries.size()),answer(queries.size());\n\
    \    std::iota(order.begin(),order.end(),S(0));\n    for(const auto& [l,r]:queries)if(l>r||r>a.size())throw\
    \ std::out_of_range(\"offline_range_mex range\");\n    std::sort(order.begin(),order.end(),[&](S\
    \ u,S v){return queries[u].second<queries[v].second;});\n    auto op=[](S a,S\
    \ b){return std::min(a,b);};\n    SegmentTree tree(std::vector<S>(a.size()+1),std::numeric_limits<S>::max(),op);\n\
    \    S right=0;\n    for(S q:order){\n        auto [l,r]=queries[q];\n       \
    \ while(right<r){\n            const auto x=a[right++];\n            if constexpr(std::signed_integral<T>)\
    \ if(x<0)continue;\n            const auto u=static_cast<std::uintmax_t>(x);\n\
    \            if(u<=a.size())tree.set(static_cast<S>(u),right);\n        }\n  \
    \      answer[q]=tree.max_right(0,[&](S last){return last>l;});\n    }\n    return\
    \ answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineRangeMex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMex.hpp.html\n\
    #include \"SegmentTree.hpp\"\n#include <algorithm>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\ntemplate<std::integral T>\nstd::vector<std::size_t> offline_range_mex(const\
    \ std::vector<T>& a,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ queries) {\n    using S=std::size_t;\n    if(a.size()==std::numeric_limits<S>::max())throw\
    \ std::length_error(\"offline_range_mex size\");\n    std::vector<S> order(queries.size()),answer(queries.size());\n\
    \    std::iota(order.begin(),order.end(),S(0));\n    for(const auto& [l,r]:queries)if(l>r||r>a.size())throw\
    \ std::out_of_range(\"offline_range_mex range\");\n    std::sort(order.begin(),order.end(),[&](S\
    \ u,S v){return queries[u].second<queries[v].second;});\n    auto op=[](S a,S\
    \ b){return std::min(a,b);};\n    SegmentTree tree(std::vector<S>(a.size()+1),std::numeric_limits<S>::max(),op);\n\
    \    S right=0;\n    for(S q:order){\n        auto [l,r]=queries[q];\n       \
    \ while(right<r){\n            const auto x=a[right++];\n            if constexpr(std::signed_integral<T>)\
    \ if(x<0)continue;\n            const auto u=static_cast<std::uintmax_t>(x);\n\
    \            if(u<=a.size())tree.set(static_cast<S>(u),right);\n        }\n  \
    \      answer[q]=tree.max_right(0,[&](S last){return last>l;});\n    }\n    return\
    \ answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/OfflineRangeMex.hpp
  requiredBy:
  - tests/daily_temporal_rank_ranges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OfflineRangeMex.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u306E MEX\uFF08\u6700\u5C0F\u306E\u6B20\u3051\u305F\
  \u975E\u8CA0\u6574\u6570\uFF09"
---

固定された整数列と区間照会の一覧に対し、各半開区間に現れない最小の非負整数を求める。

## API

たとえば、回答ログの各期間について、まだ一度も出ていない最小の問題番号を求める。

- `offline_range_mex(a,queries)`：整数列は `vector<T>`、照会は `pair<size_t,size_t>` の列で受け取ります。
  結果は `vector<size_t>` で、照会の入力順です。
- 区間は $0$ 始まりの半開 $[l,r)$。空区間の結果は $0$。逆順・範囲外の端点は `std::out_of_range`。
- 負の値、および $N$ より大きい値は MEX に影響しないため無視する。

## 計算量

長さ $N$、照会数 $Q$、照会の右端の最大値 $R$（照会なしなら $0$）として、
時間 $O(N+Q\log(Q+1)+(R+Q)\log(N+2))$、領域 $O(N+Q)$（列・照会がともに空なら定数）。
照会を右端順に並べ、値ごとの最後の出現位置をセグメント木で管理します。列を走査するのは右端 $R$ までですが、照会がなくても値 $0$ から $N$ を管理する木を構築します。

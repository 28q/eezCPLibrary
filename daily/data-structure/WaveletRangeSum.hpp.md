---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_inversion_edits.cpp
    title: benchmarks/sparse_inversion_edits.cpp
  - icon: ':warning:'
    path: fast/data-structure/SparseInversionEditIndex.hpp
    title: "\u5C11\u6570\u4F4D\u7F6E\u306E\u4EEE\u7F6E\u63DB\u306B\u3088\u308B\u533A\
      \u9593\u91CD\u307F\u4ED8\u304D\u8EE2\u5012\u6570\u306E\u5DEE\u5206"
  - icon: ':warning:'
    path: tests/daily_ordered_query_structures.cpp
    title: tests/daily_ordered_query_structures.cpp
  - icon: ':warning:'
    path: tests/fast_sparse_inversion_edit_index.cpp
    title: tests/fast_sparse_inversion_edit_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/WaveletRangeSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/WaveletRangeSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <functional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key, class Weight, class Less = std::less<Key>>\nclass WaveletRangeSum\
    \ {\n    using S = std::size_t;\n    struct Layer { std::vector<S> zero; std::vector<Weight>\
    \ zero_weight; };\n    struct Item { S id; Weight weight; };\n    std::vector<Key>\
    \ keys_;\n    std::vector<Layer> levels_;\n    std::vector<Weight> prefix_, tail_;\n\
    \    [[no_unique_address]] Less less_;\n\n    S key_rank(const Key& key) const\
    \ {\n        return static_cast<S>(std::lower_bound(keys_.begin(), keys_.end(),\
    \ key, less_) - keys_.begin());\n    }\n    Weight less_than(S l, S r, S rank)\
    \ const {\n        if (!rank) return Weight{};\n        if (rank == keys_.size())\
    \ return prefix_[r] - prefix_[l];\n        Weight out{};\n        for (S b = levels_.size();\
    \ b-- > 0;) {\n            const auto& a = levels_[b];\n            if ((rank\
    \ >> b) & 1) {\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            } else { l = a.zero[l];\
    \ r = a.zero[r]; }\n        }\n        return out;\n    }\n    void check(S l,\
    \ S r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"WaveletRangeSum\
    \ index range\");\n    }\n\npublic:\n    WaveletRangeSum(const std::vector<Key>&\
    \ keys, const std::vector<Weight>& weights, Less less = {})\n        : keys_(keys),\
    \ less_(std::move(less)) {\n        if (keys.size() != weights.size()) throw std::invalid_argument(\"\
    WaveletRangeSum lengths\");\n        if (weights.size() >= prefix_.max_size())\
    \ throw std::length_error(\"WaveletRangeSum length\");\n        std::sort(keys_.begin(),\
    \ keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\
    \ [&](const Key& a,const Key& b){\n            return !less_(a,b) && !less_(b,a);\n\
    \        }), keys_.end());\n        if (!keys_.empty()) levels_.resize(std::bit_width(keys_.size()-1));\n\
    \        std::vector<Item> a;\n        a.reserve(keys.size());\n        prefix_.resize(keys.size()+1);\n\
    \        for (S i = 0; i < keys.size(); ++i) {\n            a.push_back({key_rank(keys[i]),\
    \ weights[i]});\n            prefix_[i+1] = prefix_[i]; prefix_[i+1] += weights[i];\n\
    \        }\n        std::vector<Item> ordered;\n        ordered.reserve(a.size());\n\
    \        for (S b = levels_.size(); b-- > 0;) {\n            auto& level = levels_[b];\n\
    \            level.zero.resize(a.size()+1);\n            level.zero_weight.resize(a.size()+1);\n\
    \            auto is_zero = [b](const Item& i) { return ((i.id >> b) & 1) == 0;\
    \ };\n            for (S i = 0; i < a.size(); ++i) {\n                const bool\
    \ z = is_zero(a[i]);\n                level.zero[i+1] = level.zero[i] + z;\n \
    \               level.zero_weight[i+1] = level.zero_weight[i];\n             \
    \   if (z) level.zero_weight[i+1] += a[i].weight;\n            }\n           \
    \ for (auto& x : a) if (is_zero(x)) ordered.push_back(std::move(x));\n       \
    \     for (auto& x : a) if (!is_zero(x)) ordered.push_back(std::move(x));\n  \
    \          a.swap(ordered);\n            ordered.clear();\n        }\n       \
    \ tail_.resize(a.size()+1);\n        for (S i = 0; i < a.size(); ++i) { tail_[i+1]\
    \ = tail_[i]; tail_[i+1] += a[i].weight; }\n    }\n    S size() const { return\
    \ prefix_.size()-1; }\n    Weight less_sum(S l, S r, const Key& high) const {\n\
    \        check(l,r);\n        return less_than(l,r,key_rank(high));\n    }\n \
    \   Weight box_sum(S l, S r, const Key& low, const Key& high) const {\n      \
    \  check(l,r);\n        if (less_(high,low)) throw std::out_of_range(\"WaveletRangeSum\
    \ key range\");\n        return less_than(l,r,key_rank(high)) - less_than(l,r,key_rank(low));\n\
    \    }\n    Weight smallest_sum(S l, S r, S k) const {\n        check(l,r);\n\
    \        if (k > r-l) throw std::out_of_range(\"WaveletRangeSum rank\");\n   \
    \     Weight out{};\n        for (S b = levels_.size(); b-- > 0 && k;) {\n   \
    \         const auto& a = levels_[b];\n            const S cnt = a.zero[r] - a.zero[l];\n\
    \            if (k <= cnt) { l = a.zero[l]; r = a.zero[r]; }\n            else\
    \ {\n                k -= cnt;\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            }\n        }\n     \
    \   out += tail_[l+k] - tail_[l];\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/WaveletRangeSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <functional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key, class Weight, class Less = std::less<Key>>\nclass WaveletRangeSum\
    \ {\n    using S = std::size_t;\n    struct Layer { std::vector<S> zero; std::vector<Weight>\
    \ zero_weight; };\n    struct Item { S id; Weight weight; };\n    std::vector<Key>\
    \ keys_;\n    std::vector<Layer> levels_;\n    std::vector<Weight> prefix_, tail_;\n\
    \    [[no_unique_address]] Less less_;\n\n    S key_rank(const Key& key) const\
    \ {\n        return static_cast<S>(std::lower_bound(keys_.begin(), keys_.end(),\
    \ key, less_) - keys_.begin());\n    }\n    Weight less_than(S l, S r, S rank)\
    \ const {\n        if (!rank) return Weight{};\n        if (rank == keys_.size())\
    \ return prefix_[r] - prefix_[l];\n        Weight out{};\n        for (S b = levels_.size();\
    \ b-- > 0;) {\n            const auto& a = levels_[b];\n            if ((rank\
    \ >> b) & 1) {\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            } else { l = a.zero[l];\
    \ r = a.zero[r]; }\n        }\n        return out;\n    }\n    void check(S l,\
    \ S r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"WaveletRangeSum\
    \ index range\");\n    }\n\npublic:\n    WaveletRangeSum(const std::vector<Key>&\
    \ keys, const std::vector<Weight>& weights, Less less = {})\n        : keys_(keys),\
    \ less_(std::move(less)) {\n        if (keys.size() != weights.size()) throw std::invalid_argument(\"\
    WaveletRangeSum lengths\");\n        if (weights.size() >= prefix_.max_size())\
    \ throw std::length_error(\"WaveletRangeSum length\");\n        std::sort(keys_.begin(),\
    \ keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\
    \ [&](const Key& a,const Key& b){\n            return !less_(a,b) && !less_(b,a);\n\
    \        }), keys_.end());\n        if (!keys_.empty()) levels_.resize(std::bit_width(keys_.size()-1));\n\
    \        std::vector<Item> a;\n        a.reserve(keys.size());\n        prefix_.resize(keys.size()+1);\n\
    \        for (S i = 0; i < keys.size(); ++i) {\n            a.push_back({key_rank(keys[i]),\
    \ weights[i]});\n            prefix_[i+1] = prefix_[i]; prefix_[i+1] += weights[i];\n\
    \        }\n        std::vector<Item> ordered;\n        ordered.reserve(a.size());\n\
    \        for (S b = levels_.size(); b-- > 0;) {\n            auto& level = levels_[b];\n\
    \            level.zero.resize(a.size()+1);\n            level.zero_weight.resize(a.size()+1);\n\
    \            auto is_zero = [b](const Item& i) { return ((i.id >> b) & 1) == 0;\
    \ };\n            for (S i = 0; i < a.size(); ++i) {\n                const bool\
    \ z = is_zero(a[i]);\n                level.zero[i+1] = level.zero[i] + z;\n \
    \               level.zero_weight[i+1] = level.zero_weight[i];\n             \
    \   if (z) level.zero_weight[i+1] += a[i].weight;\n            }\n           \
    \ for (auto& x : a) if (is_zero(x)) ordered.push_back(std::move(x));\n       \
    \     for (auto& x : a) if (!is_zero(x)) ordered.push_back(std::move(x));\n  \
    \          a.swap(ordered);\n            ordered.clear();\n        }\n       \
    \ tail_.resize(a.size()+1);\n        for (S i = 0; i < a.size(); ++i) { tail_[i+1]\
    \ = tail_[i]; tail_[i+1] += a[i].weight; }\n    }\n    S size() const { return\
    \ prefix_.size()-1; }\n    Weight less_sum(S l, S r, const Key& high) const {\n\
    \        check(l,r);\n        return less_than(l,r,key_rank(high));\n    }\n \
    \   Weight box_sum(S l, S r, const Key& low, const Key& high) const {\n      \
    \  check(l,r);\n        if (less_(high,low)) throw std::out_of_range(\"WaveletRangeSum\
    \ key range\");\n        return less_than(l,r,key_rank(high)) - less_than(l,r,key_rank(low));\n\
    \    }\n    Weight smallest_sum(S l, S r, S k) const {\n        check(l,r);\n\
    \        if (k > r-l) throw std::out_of_range(\"WaveletRangeSum rank\");\n   \
    \     Weight out{};\n        for (S b = levels_.size(); b-- > 0 && k;) {\n   \
    \         const auto& a = levels_[b];\n            const S cnt = a.zero[r] - a.zero[l];\n\
    \            if (k <= cnt) { l = a.zero[l]; r = a.zero[r]; }\n            else\
    \ {\n                k -= cnt;\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            }\n        }\n     \
    \   out += tail_[l+k] - tail_[l];\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/WaveletRangeSum.hpp
  requiredBy:
  - fast/data-structure/SparseInversionEditIndex.hpp
  - benchmarks/sparse_inversion_edits.cpp
  - tests/fast_sparse_inversion_edit_index.cpp
  - tests/daily_ordered_query_structures.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
documentation_of: daily/data-structure/WaveletRangeSum.hpp
layout: document
title: "\u30AD\u30FC\u3068\u91CD\u307F\u3092\u5206\u96E2\u3057\u305F Wavelet Matrix\
  \ \u533A\u9593\u548C"
---

キーと独立な重みを持つ列が与えられる。指定した添字区間とキー範囲を同時に満たす要素の重みの総和、またはキー順で先頭の $k$ 要素の重みの総和を求める。

## API

- `WaveletRangeSum(keys,weights,less)`：同じ長さのキー列・重み列の `std::vector` から構築する。長さが異なれば `std::invalid_argument`。
- `box_sum(l,r,low,high)`：$i\in[l,r)$ かつ比較順でキーが $[low,high)$ にある重みを合計。
  キー端点自体が列に登録されている必要はありません。
- `less_sum(l,r,high)`：$i\in[l,r)$ でキーが `high` より前の重みを合計。
- `smallest_sum(l,r,k)`：添字区間内の要素をキーの比較順に並べた先頭 $k$ 個の重みを合計。
  重み自体で並べ替えるのではありません。比較上同じキーは元の位置順です。
- `size()`：元の列長。空範囲と $k=0$ の合計は加法単位元。

添字は $0\le l\le r\le N$、個数は $0\le k\le r-l$。添字・個数の範囲外、または比較順で逆転したキー境界は `std::out_of_range`。`box_sum` は空の添字区間でもキー境界を検査する。
比較は狭義弱順序で、照会時は `const` から呼び出せること。重みは `Weight{}` を単位元とする可換な加法を持ち、`+=` と減算を使う。負の重みも可。加減算と中間の累積和が型で表せることが必要。
値の更新は扱わない。照会の事前登録は不要。

## 計算量

長さ $N$、異なるキー数 $M$ とすると構築 $O(N\log N)$、照会 $O(\log(M+2))$、領域 $O(N\log(M+2))$。$N\le1$ の構築は定数時間。比較・重みの処理を定数時間とする。`smallest_sum(l,r,0)` は範囲を検査した後、定数時間。

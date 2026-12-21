---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_collections.cpp
    title: tests/daily_range_collections.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeModeIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeModeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModeIndex.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ RangeModeIndex {\n    using S = std::size_t;\n    Less less_;\n    S width_,\
    \ blocks_;\n    std::vector<T> keys_;\n    std::vector<S> ids_, occurrence_, mode_;\n\
    \    std::vector<std::vector<S>> positions_;\n\npublic:\n    struct Result { T\
    \ value; S frequency; };\n\n    explicit RangeModeIndex(const std::vector<T>&\
    \ a, Less less = {})\n        : less_(std::move(less)), width_(1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(a.size())))),\n          blocks_(a.size() / width_), keys_(a), ids_(a.size()),\
    \ occurrence_(a.size()) {\n        std::stable_sort(keys_.begin(), keys_.end(),\
    \ less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\n     \
    \       [&](const T& a, const T& b) { return !less_(a, b) && !less_(b, a); }),\
    \ keys_.end());\n        positions_.resize(keys_.size());\n        for (S i =\
    \ 0; i < a.size(); ++i) {\n            ids_[i] = static_cast<S>(std::lower_bound(keys_.begin(),\
    \ keys_.end(), a[i], less_) - keys_.begin());\n            occurrence_[i] = positions_[ids_[i]].size();\n\
    \            positions_[ids_[i]].push_back(i);\n        }\n        if (blocks_\
    \ && blocks_ > mode_.max_size() / blocks_) throw std::length_error(\"RangeModeIndex\"\
    );\n        mode_.resize(blocks_ * blocks_);\n        for (S i = 0; i < blocks_;\
    \ ++i) {\n            std::vector<S> counts(keys_.size());\n            S best\
    \ = ids_[i * width_];\n            for (S j = i * width_; j < blocks_ * width_;\
    \ ++j) {\n                S k = ids_[j];\n                ++counts[k];\n     \
    \           if (counts[k] > counts[best] || (counts[k] == counts[best] && k <\
    \ best)) best = k;\n                if (j % width_ == width_ - 1) mode_[i * blocks_\
    \ + j / width_] = best;\n            }\n        }\n    }\n    S size() const {\
    \ return ids_.size(); }\n    std::optional<Result> mode(S l, S r) const {\n  \
    \      if (l > r || r > size()) throw std::out_of_range(\"RangeModeIndex range\"\
    );\n        if (l == r) return std::nullopt;\n        S best = ids_[l], count\
    \ = 0;\n        const auto lo = l / width_ + (l % width_ != 0), hi = r / width_;\n\
    \        if (lo < hi) {\n            best = mode_[lo * blocks_ + hi - 1];\n  \
    \          const auto& p = positions_[best];\n            count = static_cast<S>(std::lower_bound(p.begin(),\
    \ p.end(), r)\n                                  - std::lower_bound(p.begin(),\
    \ p.end(), l));\n        }\n        auto consider = [&](S i, bool from_left) {\n\
    \            const S k = ids_[i], rank = occurrence_[i];\n            const auto&\
    \ p = positions_[k];\n            if (from_left ? (rank && p[rank - 1] >= l)\n\
    \                          : (rank + 1 < p.size() && p[rank + 1] < r)) return;\n\
    \            const S available = from_left ? p.size() - rank : rank + 1;\n   \
    \         auto exists = [&](S offset) {\n                return offset < available\
    \ && (from_left ? p[rank + offset] < r : p[rank - offset] >= l);\n           \
    \ };\n            if (count && !exists(count - 1)) return;\n            S f =\
    \ count;\n            while (exists(f)) ++f;\n            if (f > count || (f\
    \ == count && k < best)) { best = k; count = f; }\n        };\n        if (lo\
    \ < hi) {\n            for (S i = l; i < lo * width_; ++i) consider(i, true);\n\
    \            for (S i = r; i > hi * width_;) consider(--i, false);\n        }\
    \ else {\n            for (S i = l; i < r; ++i) consider(i, true);\n        }\n\
    \        return Result{keys_[best], count};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeModeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModeIndex.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ RangeModeIndex {\n    using S = std::size_t;\n    Less less_;\n    S width_,\
    \ blocks_;\n    std::vector<T> keys_;\n    std::vector<S> ids_, occurrence_, mode_;\n\
    \    std::vector<std::vector<S>> positions_;\n\npublic:\n    struct Result { T\
    \ value; S frequency; };\n\n    explicit RangeModeIndex(const std::vector<T>&\
    \ a, Less less = {})\n        : less_(std::move(less)), width_(1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(a.size())))),\n          blocks_(a.size() / width_), keys_(a), ids_(a.size()),\
    \ occurrence_(a.size()) {\n        std::stable_sort(keys_.begin(), keys_.end(),\
    \ less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\n     \
    \       [&](const T& a, const T& b) { return !less_(a, b) && !less_(b, a); }),\
    \ keys_.end());\n        positions_.resize(keys_.size());\n        for (S i =\
    \ 0; i < a.size(); ++i) {\n            ids_[i] = static_cast<S>(std::lower_bound(keys_.begin(),\
    \ keys_.end(), a[i], less_) - keys_.begin());\n            occurrence_[i] = positions_[ids_[i]].size();\n\
    \            positions_[ids_[i]].push_back(i);\n        }\n        if (blocks_\
    \ && blocks_ > mode_.max_size() / blocks_) throw std::length_error(\"RangeModeIndex\"\
    );\n        mode_.resize(blocks_ * blocks_);\n        for (S i = 0; i < blocks_;\
    \ ++i) {\n            std::vector<S> counts(keys_.size());\n            S best\
    \ = ids_[i * width_];\n            for (S j = i * width_; j < blocks_ * width_;\
    \ ++j) {\n                S k = ids_[j];\n                ++counts[k];\n     \
    \           if (counts[k] > counts[best] || (counts[k] == counts[best] && k <\
    \ best)) best = k;\n                if (j % width_ == width_ - 1) mode_[i * blocks_\
    \ + j / width_] = best;\n            }\n        }\n    }\n    S size() const {\
    \ return ids_.size(); }\n    std::optional<Result> mode(S l, S r) const {\n  \
    \      if (l > r || r > size()) throw std::out_of_range(\"RangeModeIndex range\"\
    );\n        if (l == r) return std::nullopt;\n        S best = ids_[l], count\
    \ = 0;\n        const auto lo = l / width_ + (l % width_ != 0), hi = r / width_;\n\
    \        if (lo < hi) {\n            best = mode_[lo * blocks_ + hi - 1];\n  \
    \          const auto& p = positions_[best];\n            count = static_cast<S>(std::lower_bound(p.begin(),\
    \ p.end(), r)\n                                  - std::lower_bound(p.begin(),\
    \ p.end(), l));\n        }\n        auto consider = [&](S i, bool from_left) {\n\
    \            const S k = ids_[i], rank = occurrence_[i];\n            const auto&\
    \ p = positions_[k];\n            if (from_left ? (rank && p[rank - 1] >= l)\n\
    \                          : (rank + 1 < p.size() && p[rank + 1] < r)) return;\n\
    \            const S available = from_left ? p.size() - rank : rank + 1;\n   \
    \         auto exists = [&](S offset) {\n                return offset < available\
    \ && (from_left ? p[rank + offset] < r : p[rank - offset] >= l);\n           \
    \ };\n            if (count && !exists(count - 1)) return;\n            S f =\
    \ count;\n            while (exists(f)) ++f;\n            if (f > count || (f\
    \ == count && k < best)) { best = k; count = f; }\n        };\n        if (lo\
    \ < hi) {\n            for (S i = l; i < lo * width_; ++i) consider(i, true);\n\
    \            for (S i = r; i > hi * width_;) consider(--i, false);\n        }\
    \ else {\n            for (S i = l; i < r; ++i) consider(i, true);\n        }\n\
    \        return Result{keys_[best], count};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeModeIndex.hpp
  requiredBy:
  - tests/daily_range_collections.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
documentation_of: daily/data-structure/RangeModeIndex.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u6700\u983B\u5024\uFF08\u7167\u4F1A\u306E\u4E8B\u524D\
  \u767B\u9332\u4E0D\u8981\uFF09"
---

変更しない数列 $A$ と照会区間 $[l,r)$ が与えられる。区間内で最も多く現れる値と、その出現数を求める。

## API

- `RangeModeIndex<T,Less>(a,less)`：固定配列 $A$ から前計算。比較は狭義弱順序です。
- `mode(l,r)`：値と個数を `{value,frequency}` で返す。空区間は `std::nullopt`。
  同頻度では比較順で先の同値類を採用します。返す代表はその類が元の列全体で最初に現れた要素です。
  代表の位置が照会区間内にあるとは限りません。
- `size()`：元の配列長。$0\le l\le r\le N$ を外れる照会は `std::out_of_range`。

値の更新なし。照会の事前登録や並べ替えは不要。
完全ブロック部分の最頻値を候補に含め、端に現れない他の候補は頻度を増やせない。
端では各値の最初または最後の出現だけを見る。頻度の改善総数は端の長さ以下。

## 計算量

前計算 $O(N\sqrt N)$、照会 $O(\sqrt N)$、領域 $O(N)$。比較と値のコピーは各 $O(1)$ とする。

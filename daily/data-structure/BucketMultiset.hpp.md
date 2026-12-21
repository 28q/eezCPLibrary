---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_collections.cpp
    title: tests/daily_range_collections.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/BucketMultiset.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BucketMultiset.hpp
  bundledCode: "#line 2 \"daily/data-structure/BucketMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BucketMultiset.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Less = std::less<T>>\nclass BucketMultiset {\n\
    \    using S = std::size_t;\n    Less less_;\n    S n_ = 0, base_ = 0, width_\
    \ = 1;\n    std::vector<std::vector<T>> buckets_;\n\n    bool eq(const T& a, const\
    \ T& b) const { return !less_(a, b) && !less_(b, a); }\n\n    void reset(std::vector<T>\
    \ sorted) {\n        base_ = n_;\n        width_ = 1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(n_)));\n        buckets_.clear();\n        for (S i = 0; i < n_;) {\n\
    \            S end = i + std::min(width_, n_ - i);\n            auto& b = buckets_.emplace_back();\n\
    \            b.reserve(end - i);\n            for (; i < end; ++i) b.push_back(std::move(sorted[i]));\n\
    \        }\n    }\n    void rebuild() {\n        std::vector<T> sorted;\n    \
    \    sorted.reserve(n_);\n        for (auto& b : buckets_)\n            for (auto&&\
    \ x : b) sorted.push_back(std::move(x));\n        reset(std::move(sorted));\n\
    \    }\n    S location(const T& x) const {\n        for (S i = 0; i < buckets_.size();\
    \ ++i)\n            if (!less_(buckets_[i].back(), x)) return i;\n        return\
    \ buckets_.empty() ? 0 : buckets_.size() - 1;\n    }\n\npublic:\n    explicit\
    \ BucketMultiset(Less less = {}) : less_(std::move(less)) {}\n    explicit BucketMultiset(std::vector<T>\
    \ a, Less less = {})\n        : less_(std::move(less)), n_(a.size()) {\n     \
    \   std::stable_sort(a.begin(), a.end(), less_);\n        reset(std::move(a));\n\
    \    }\n    S size() const { return n_; }\n    bool empty() const { return n_\
    \ == 0; }\n    void insert(T x) {\n        if (buckets_.empty()) buckets_.emplace_back();\n\
    \        // Find the first possible bucket, or the last bucket when the key exceeds\
    \ them all.\n        S i = buckets_.front().empty() ? 0 : location(x);\n     \
    \   auto& b = buckets_[i];\n        b.insert(std::lower_bound(b.begin(), b.end(),\
    \ x, less_), std::move(x));\n        ++n_;\n        if (!base_ || n_ - std::min(base_,\
    \ n_) > base_ || b.size() / 4 >= width_) rebuild();\n    }\n    bool erase_one(const\
    \ T& x) {\n        if (empty()) return false;\n        auto i = location(x);\n\
    \        auto& b = buckets_[i];\n        auto it = std::lower_bound(b.begin(),\
    \ b.end(), x, less_);\n        if (it == b.end() || !eq(*it, x)) return false;\n\
    \        b.erase(it);\n        --n_;\n        if (b.empty()) buckets_.erase(buckets_.begin()\
    \ + i);\n        if (n_ < base_ / 2) rebuild();\n        return true;\n    }\n\
    \    S rank(const T& x) const {\n        S out = 0;\n        for (const auto&\
    \ b : buckets_) {\n            if (!less_(b.back(), x))\n                return\
    \ out + static_cast<S>(std::lower_bound(b.begin(), b.end(), x, less_) - b.begin());\n\
    \            out += b.size();\n        }\n        return out;\n    }\n    S upper_rank(const\
    \ T& x) const {\n        S out = 0;\n        for (const auto& b : buckets_) {\n\
    \            if (less_(x, b.back()))\n                return out + static_cast<S>(std::upper_bound(b.begin(),\
    \ b.end(), x, less_) - b.begin());\n            out += b.size();\n        }\n\
    \        return out;\n    }\n    S count(const T& x) const { return upper_rank(x)\
    \ - rank(x); }\n    std::optional<T> kth(S k) const {\n        for (const auto&\
    \ b : buckets_) {\n            if (k < b.size()) return b[k];\n            k -=\
    \ b.size();\n        }\n        return std::nullopt;\n    }\n    std::optional<T>\
    \ lower_bound(const T& x) const { return kth(rank(x)); }\n    std::optional<T>\
    \ upper_bound(const T& x) const { return kth(upper_rank(x)); }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BucketMultiset.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/BucketMultiset.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Less = std::less<T>>\nclass BucketMultiset {\n\
    \    using S = std::size_t;\n    Less less_;\n    S n_ = 0, base_ = 0, width_\
    \ = 1;\n    std::vector<std::vector<T>> buckets_;\n\n    bool eq(const T& a, const\
    \ T& b) const { return !less_(a, b) && !less_(b, a); }\n\n    void reset(std::vector<T>\
    \ sorted) {\n        base_ = n_;\n        width_ = 1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(n_)));\n        buckets_.clear();\n        for (S i = 0; i < n_;) {\n\
    \            S end = i + std::min(width_, n_ - i);\n            auto& b = buckets_.emplace_back();\n\
    \            b.reserve(end - i);\n            for (; i < end; ++i) b.push_back(std::move(sorted[i]));\n\
    \        }\n    }\n    void rebuild() {\n        std::vector<T> sorted;\n    \
    \    sorted.reserve(n_);\n        for (auto& b : buckets_)\n            for (auto&&\
    \ x : b) sorted.push_back(std::move(x));\n        reset(std::move(sorted));\n\
    \    }\n    S location(const T& x) const {\n        for (S i = 0; i < buckets_.size();\
    \ ++i)\n            if (!less_(buckets_[i].back(), x)) return i;\n        return\
    \ buckets_.empty() ? 0 : buckets_.size() - 1;\n    }\n\npublic:\n    explicit\
    \ BucketMultiset(Less less = {}) : less_(std::move(less)) {}\n    explicit BucketMultiset(std::vector<T>\
    \ a, Less less = {})\n        : less_(std::move(less)), n_(a.size()) {\n     \
    \   std::stable_sort(a.begin(), a.end(), less_);\n        reset(std::move(a));\n\
    \    }\n    S size() const { return n_; }\n    bool empty() const { return n_\
    \ == 0; }\n    void insert(T x) {\n        if (buckets_.empty()) buckets_.emplace_back();\n\
    \        // Find the first possible bucket, or the last bucket when the key exceeds\
    \ them all.\n        S i = buckets_.front().empty() ? 0 : location(x);\n     \
    \   auto& b = buckets_[i];\n        b.insert(std::lower_bound(b.begin(), b.end(),\
    \ x, less_), std::move(x));\n        ++n_;\n        if (!base_ || n_ - std::min(base_,\
    \ n_) > base_ || b.size() / 4 >= width_) rebuild();\n    }\n    bool erase_one(const\
    \ T& x) {\n        if (empty()) return false;\n        auto i = location(x);\n\
    \        auto& b = buckets_[i];\n        auto it = std::lower_bound(b.begin(),\
    \ b.end(), x, less_);\n        if (it == b.end() || !eq(*it, x)) return false;\n\
    \        b.erase(it);\n        --n_;\n        if (b.empty()) buckets_.erase(buckets_.begin()\
    \ + i);\n        if (n_ < base_ / 2) rebuild();\n        return true;\n    }\n\
    \    S rank(const T& x) const {\n        S out = 0;\n        for (const auto&\
    \ b : buckets_) {\n            if (!less_(b.back(), x))\n                return\
    \ out + static_cast<S>(std::lower_bound(b.begin(), b.end(), x, less_) - b.begin());\n\
    \            out += b.size();\n        }\n        return out;\n    }\n    S upper_rank(const\
    \ T& x) const {\n        S out = 0;\n        for (const auto& b : buckets_) {\n\
    \            if (less_(x, b.back()))\n                return out + static_cast<S>(std::upper_bound(b.begin(),\
    \ b.end(), x, less_) - b.begin());\n            out += b.size();\n        }\n\
    \        return out;\n    }\n    S count(const T& x) const { return upper_rank(x)\
    \ - rank(x); }\n    std::optional<T> kth(S k) const {\n        for (const auto&\
    \ b : buckets_) {\n            if (k < b.size()) return b[k];\n            k -=\
    \ b.size();\n        }\n        return std::nullopt;\n    }\n    std::optional<T>\
    \ lower_bound(const T& x) const { return kth(rank(x)); }\n    std::optional<T>\
    \ upper_bound(const T& x) const { return kth(upper_rank(x)); }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/BucketMultiset.hpp
  requiredBy:
  - tests/daily_range_collections.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/BucketMultiset.hpp
layout: document
title: "\u672A\u767B\u9332\u306E\u30AD\u30FC\u3092\u6271\u3046\u9806\u4F4D\u4ED8\u304D\
  \u591A\u91CD\u96C6\u5408"
---

キーの挿入・削除がオンラインで与えられる。指定キーより前の要素数や、順序で $k$ 番目の要素を求める。

## API

- `BucketMultiset<T,Less>(less)`：空の集合。`BucketMultiset<T,Less>(a,less)` は `std::vector<T>` から構築。比較器は既定 `std::less<T>`。`size()`・`empty()` は重複込みの要素数・空判定。
- `insert(x)` / `erase_one(x)`：重複込みの追加・1個削除。不在の削除は `false`。比較同値のキーが複数あれば順序上の先頭の一個を削除する。
- `rank(x)` / `upper_rank(x)`：比較順で厳密に前／後でない要素数。`count(x)`：同値の個数。
- `kth(k)`：$0$ 始まりの $k$ 番目。`lower_bound(x)`、`upper_bound(x)`：比較順で $x$ より前にない最初の要素 / $x$ より後の最初の要素。
  順位が範囲外の場合や境界に該当する要素がない場合は `std::nullopt`。

比較は狭義弱順序で、降順でも上の API は比較順で解釈する。同値は相互に先行しないことをいい、キーの等値演算は使わない。キーを事前登録する必要はない。初期配列の比較同値要素は入力順を保って並び、後からの挿入はその時点の同値要素より前に入る。
値のコピー・移動・比較の費用は各 $O(1)$ とする。コンテナ内部への参照は返さない。

## 計算量

初期配列からの構築は安定ソート。$N\ge2$ で補助メモリを確保できれば $O(N\log N)$ 比較、確保できない場合の標準上界は $O(N\log^2 N)$ 比較。空からは $O(1)$。
現在の要素数を $N$ として照会・更新は $O(\sqrt N)$（更新は償却）、領域 $O(N)$。空のときはいずれも定数。更新時に全体を再配置する場合は、その一回は $O(N)$。

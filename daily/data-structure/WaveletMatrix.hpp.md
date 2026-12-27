---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/IntervalMajorityActivationTimes.hpp
    title: "\u5404\u533A\u9593\u3067\u904E\u534A\u6570\u306E\u4F4D\u7F6E\u304C\u521D\
      \u3081\u3066\u6709\u52B9\u306B\u306A\u308B\u6642\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/PermutationLocalOperationPlans.hpp
    title: "\u5C40\u6240\u4EA4\u63DB\u30FB\u5024\u5909\u5316\u30FB\u63A5\u982D\u8F9E\
      \u6D88\u53BB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrderQueries.hpp
    title: "\u7F6E\u63DB\u306E\u53CD\u5FA9\u30FB\u9806\u4F4D\u30FB\u533A\u9593\u6574\
      \u5217\u306E\u7167\u4F1A"
  - icon: ':warning:'
    path: daily/geometry/PolarSectorIndex.hpp
    title: "\u6247\u5F62\u5185\u306E\u70B9\u6570\u3068\u8DDD\u96E2\u306E\u9806\u4F4D\
      \u9078\u629E"
  - icon: ':warning:'
    path: daily/string/SubstringDocumentFrequency.hpp
    title: "\u90E8\u5206\u6587\u5B57\u5217\u3092\u542B\u3080\u6587\u66F8\u6570\u306E\
      \u7167\u4F1A"
  - icon: ':warning:'
    path: tests/daily_polar_sector_index.cpp
    title: tests/daily_polar_sector_index.cpp
  - icon: ':warning:'
    path: tests/daily_range_queries_and_sets.cpp
    title: tests/daily_range_queries_and_sets.cpp
  - icon: ':warning:'
    path: tests/daily_substring_document_frequency.cpp
    title: tests/daily_substring_document_frequency.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_03.cpp
    title: tests/sequence_perm2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_03_samples.cpp
    title: tests/sequence_perm2_03_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-range-kth-smallest.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-range-kth-smallest.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/WaveletMatrix.hpp
  bundledCode: "#line 2 \"daily/data-structure/WaveletMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass WaveletMatrix {\n    struct Level {\n        std::vector<std::size_t>\
    \ zeros;\n        std::size_t split;\n    };\n    std::vector<T> values_;\n  \
    \  std::vector<Level> levels_;\n    std::size_t n_;\n\n    std::size_t id(const\
    \ T& x) const {\n        return std::lower_bound(values_.begin(), values_.end(),\
    \ x) - values_.begin();\n    }\n\n    void validate(std::size_t l, std::size_t\
    \ r) const {\n        assert(l <= r && r <= n_);\n        (void)l;\n        (void)r;\n\
    \    }\n\npublic:\n    explicit WaveletMatrix(const std::vector<T>& a) : values_(a),\
    \ n_(a.size()) {\n        std::sort(values_.begin(), values_.end());\n       \
    \ values_.erase(std::unique(values_.begin(), values_.end(),\n                \
    \                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),\n\
    \                      values_.end());\n        if (values_.size() <= 1) return;\n\
    \        std::vector<std::size_t> ids(n_), next(n_);\n        for (std::size_t\
    \ i = 0; i < n_; ++i) ids[i] = id(a[i]);\n        for (auto bit = std::bit_width(values_.size()\
    \ - 1); bit-- > 0;) {\n            std::vector<std::size_t> z(n_ + 1);\n     \
    \       for (std::size_t i = 0; i < n_; ++i)\n                z[i + 1] = z[i]\
    \ + (((ids[i] >> bit) & 1) == 0);\n            const auto split = z.back();\n\
    \            std::size_t lo = 0, hi = split;\n            for (auto x : ids) next[((x\
    \ >> bit) & 1) ? hi++ : lo++] = x;\n            ids.swap(next);\n            levels_.push_back({std::move(z),\
    \ split});\n        }\n    }\n\n    std::size_t size() const noexcept { return\
    \ n_; }\n\n    T kth(std::size_t l, std::size_t r, std::size_t k) const {\n  \
    \      validate(l, r);\n        assert(k < r - l);\n        std::size_t code =\
    \ 0;\n        for (const auto& [z, split] : levels_) {\n            const auto\
    \ zl = z[l], zr = z[r], count = zr - zl;\n            code <<= 1;\n          \
    \  if (k < count) {\n                l = zl;\n                r = zr;\n      \
    \      } else {\n                k -= count;\n                code |= 1;\n   \
    \             l = split + (l - zl);\n                r = split + (r - zr);\n \
    \           }\n        }\n        return values_[code];\n    }\n\nprivate:\n \
    \   std::size_t less_id(std::size_t l, std::size_t r, std::size_t bound) const\
    \ {\n        if (bound >= values_.size()) return r - l;\n        std::size_t answer\
    \ = 0, bit = levels_.size();\n        for (const auto& [z, split] : levels_) {\n\
    \            const auto zl = z[l], zr = z[r];\n            if ((bound >> --bit)\
    \ & 1) {\n                answer += zr - zl;\n                l = split + (l -\
    \ zl);\n                r = split + (r - zr);\n            } else {\n        \
    \        l = zl;\n                r = zr;\n            }\n        }\n        return\
    \ answer;\n    }\n\npublic:\n    std::size_t count_less(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        validate(l, r);\n        return less_id(l, r,\
    \ id(x));\n    }\n\n    std::size_t count(std::size_t l, std::size_t r, const\
    \ T& x) const {\n        validate(l, r);\n        const auto b = id(x);\n    \
    \    if (b == values_.size() || x < values_[b]) return 0;\n        return less_id(l,\
    \ r, b + 1) - less_id(l, r, b);\n    }\n\n    std::size_t count(std::size_t l,\
    \ std::size_t r, const T& lo, const T& hi) const {\n        validate(l, r);\n\
    \        assert(!(hi < lo));\n        return less_id(l, r, id(hi)) - less_id(l,\
    \ r, id(lo));\n    }\n\n    std::optional<T> predecessor(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        const auto k = count_less(l, r, x);\n      \
    \  return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;\n    }\n\n  \
    \  std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const\
    \ {\n        const auto k = count_less(l, r, x);\n        return k < r - l ? std::optional<T>(kth(l,\
    \ r, k)) : std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/WaveletMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass WaveletMatrix {\n    struct Level {\n        std::vector<std::size_t>\
    \ zeros;\n        std::size_t split;\n    };\n    std::vector<T> values_;\n  \
    \  std::vector<Level> levels_;\n    std::size_t n_;\n\n    std::size_t id(const\
    \ T& x) const {\n        return std::lower_bound(values_.begin(), values_.end(),\
    \ x) - values_.begin();\n    }\n\n    void validate(std::size_t l, std::size_t\
    \ r) const {\n        assert(l <= r && r <= n_);\n        (void)l;\n        (void)r;\n\
    \    }\n\npublic:\n    explicit WaveletMatrix(const std::vector<T>& a) : values_(a),\
    \ n_(a.size()) {\n        std::sort(values_.begin(), values_.end());\n       \
    \ values_.erase(std::unique(values_.begin(), values_.end(),\n                \
    \                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),\n\
    \                      values_.end());\n        if (values_.size() <= 1) return;\n\
    \        std::vector<std::size_t> ids(n_), next(n_);\n        for (std::size_t\
    \ i = 0; i < n_; ++i) ids[i] = id(a[i]);\n        for (auto bit = std::bit_width(values_.size()\
    \ - 1); bit-- > 0;) {\n            std::vector<std::size_t> z(n_ + 1);\n     \
    \       for (std::size_t i = 0; i < n_; ++i)\n                z[i + 1] = z[i]\
    \ + (((ids[i] >> bit) & 1) == 0);\n            const auto split = z.back();\n\
    \            std::size_t lo = 0, hi = split;\n            for (auto x : ids) next[((x\
    \ >> bit) & 1) ? hi++ : lo++] = x;\n            ids.swap(next);\n            levels_.push_back({std::move(z),\
    \ split});\n        }\n    }\n\n    std::size_t size() const noexcept { return\
    \ n_; }\n\n    T kth(std::size_t l, std::size_t r, std::size_t k) const {\n  \
    \      validate(l, r);\n        assert(k < r - l);\n        std::size_t code =\
    \ 0;\n        for (const auto& [z, split] : levels_) {\n            const auto\
    \ zl = z[l], zr = z[r], count = zr - zl;\n            code <<= 1;\n          \
    \  if (k < count) {\n                l = zl;\n                r = zr;\n      \
    \      } else {\n                k -= count;\n                code |= 1;\n   \
    \             l = split + (l - zl);\n                r = split + (r - zr);\n \
    \           }\n        }\n        return values_[code];\n    }\n\nprivate:\n \
    \   std::size_t less_id(std::size_t l, std::size_t r, std::size_t bound) const\
    \ {\n        if (bound >= values_.size()) return r - l;\n        std::size_t answer\
    \ = 0, bit = levels_.size();\n        for (const auto& [z, split] : levels_) {\n\
    \            const auto zl = z[l], zr = z[r];\n            if ((bound >> --bit)\
    \ & 1) {\n                answer += zr - zl;\n                l = split + (l -\
    \ zl);\n                r = split + (r - zr);\n            } else {\n        \
    \        l = zl;\n                r = zr;\n            }\n        }\n        return\
    \ answer;\n    }\n\npublic:\n    std::size_t count_less(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        validate(l, r);\n        return less_id(l, r,\
    \ id(x));\n    }\n\n    std::size_t count(std::size_t l, std::size_t r, const\
    \ T& x) const {\n        validate(l, r);\n        const auto b = id(x);\n    \
    \    if (b == values_.size() || x < values_[b]) return 0;\n        return less_id(l,\
    \ r, b + 1) - less_id(l, r, b);\n    }\n\n    std::size_t count(std::size_t l,\
    \ std::size_t r, const T& lo, const T& hi) const {\n        validate(l, r);\n\
    \        assert(!(hi < lo));\n        return less_id(l, r, id(hi)) - less_id(l,\
    \ r, id(lo));\n    }\n\n    std::optional<T> predecessor(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        const auto k = count_less(l, r, x);\n      \
    \  return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;\n    }\n\n  \
    \  std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const\
    \ {\n        const auto k = count_less(l, r, x);\n        return k < r - l ? std::optional<T>(kth(l,\
    \ r, k)) : std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/WaveletMatrix.hpp
  requiredBy:
  - tests/daily_polar_sector_index.cpp
  - tests/sequence_perm2_03.cpp
  - tests/daily_substring_document_frequency.cpp
  - tests/sequence_perm2_03_samples.cpp
  - tests/sequence_transforms/range2_31.cpp
  - tests/daily_range_queries_and_sets.cpp
  - daily/geometry/PolarSectorIndex.hpp
  - daily/string/SubstringDocumentFrequency.hpp
  - daily/algorithm/PermutationOrderQueries.hpp
  - daily/algorithm/PermutationLocalOperationPlans.hpp
  - daily/algorithm/IntervalMajorityActivationTimes.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-range-kth-smallest.test.cpp
  - verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
documentation_of: daily/data-structure/WaveletMatrix.hpp
layout: document
title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
  \uFF09"
---

更新のない数列 $a$ と区間 $[l,r)$ に対し、区間内で $k$ 番目の値や、指定した値域に入る要素数を求める。
値は整数に限らず、`<` による狭義弱順序で比較できる型を使えます。

## API

- `WaveletMatrix(a)`：`vector<T>` から構築。`size()` は長さ。
- `kth(l,r,k)`：昇順で $0$ 始まりの $k$ 番目を返す。$0\le k<r-l$ が必要。
- `count_less(l,r,x)`：$x$ 未満の要素数。
- `count(l,r,x)`：$x$ と順序上同値な要素数。`count(l,r,lo,hi)`：値域 $[lo,hi)$ に入る要素数。
- `predecessor(l,r,x)`：$x$ 未満の最大値。`successor(l,r,x)`：$x$ 以上の最小値。なければ `nullopt`。

区間は $0\le l\le r\le |a|$。値域は $hi<lo$ でないことが必要で、同値なら答えは $0$ です。
度数と前後の値は、空区間にも照会できます。
不正な区間、逆順の値域、範囲外の順位は前提違反。assert で検査し、例外や nullopt で返す API ではない。
順位は重複を含みます。比較同値だが別の表現を持つ要素は、同値類の代表が返ります。

## 計算量

$N$ を要素数、$\sigma$ を比較で区別できる値の数とする。
構築 $O(N\log N)$、領域 $O(N\log\sigma)$、各照会 $O(\log\sigma)$。
$N\le1$ の構築は定数時間。$\sigma\le1$ の場合は領域 $O(N)$、各照会は定数時間。
簡潔さを優先して、各段の累積個数を整数配列で保持します。

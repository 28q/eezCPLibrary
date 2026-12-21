---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/substring_occurrences.cpp
    title: tests/substring_occurrences.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/substring_occurrences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/substring_occurrences.hpp
  bundledCode: "#line 2 \"daily/string/substring_occurrences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/substring_occurrences.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nclass SubstringOccurrences\
    \ {\n    int n_, bits_;\n    std::size_t base_;\n    std::vector<int> rank_, min_;\n\
    \    std::vector<std::vector<int>> zeros_;\n\n    static std::vector<int> suffix_array(std::string_view\
    \ s) {\n        const int n = static_cast<int>(s.size());\n        std::vector<int>\
    \ sa(n), temp(n), rank(n), next(n);\n        std::vector<int> freq(std::max(n\
    \ + 1, 257));\n        std::iota(sa.begin(), sa.end(), 0);\n        for (int i\
    \ = 0; i < n; ++i) rank[i] = static_cast<unsigned char>(s[i]) + 1;\n        for\
    \ (int len = 1; len < n;) {\n            auto first = [&](int i) { return rank[i];\
    \ };\n            auto second = [&](int i) { return i < n - len ? rank[i + len]\
    \ : 0; };\n            auto sort_key = [&](auto key) {\n                std::fill(freq.begin(),\
    \ freq.end(), 0);\n                for (int i : sa) ++freq[key(i)];\n        \
    \        int sum = 0;\n                for (int& f : freq) { int sz = f; f = sum;\
    \ sum += sz; }\n                for (int i : sa) temp[freq[key(i)]++] = i;\n \
    \               sa.swap(temp);\n            };\n            sort_key(second);\n\
    \            sort_key(first);\n            int classes = 1;\n            next[sa[0]]\
    \ = 1;\n            for (int i = 1; i < n; ++i) {\n                int x = sa[i\
    \ - 1], y = sa[i];\n                classes += first(x) != first(y) || second(x)\
    \ != second(y);\n                next[y] = classes;\n            }\n         \
    \   rank.swap(next);\n            if (classes == n) break;\n            len =\
    \ len > n / 2 ? n : 2 * len;\n        }\n        return sa;\n    }\n\n    // First\
    \ (or last) index in [ql,qr) with LCP < need.\n    int boundary(std::size_t v,\
    \ std::size_t lo, std::size_t hi,\n                 std::size_t ql, std::size_t\
    \ qr, int need, bool last) const {\n        if (qr <= lo || hi <= ql || min_[v]\
    \ >= need) return -1;\n        if (hi - lo == 1) return static_cast<int>(lo);\n\
    \        const auto mid = (lo + hi) / 2;\n        int a = last ? boundary(2*v+1,\
    \ mid, hi, ql, qr, need, last)\n                     : boundary(2*v, lo, mid,\
    \ ql, qr, need, last);\n        if (a != -1) return a;\n        return last ?\
    \ boundary(2*v, lo, mid, ql, qr, need, last)\n                    : boundary(2*v+1,\
    \ mid, hi, ql, qr, need, last);\n    }\n\n    int less(int a, int b, int bound)\
    \ const {\n        if (bound >= n_) return b - a;\n        int count = 0;\n  \
    \      for (int bit = bits_; bit-- > 0;) {\n            const auto& z = zeros_[bit];\n\
    \            if ((bound >> bit) & 1) {\n                count += z[b] - z[a];\n\
    \                a += z.back() - z[a]; b += z.back() - z[b];\n            } else\
    \ {\n                a = z[a]; b = z[b];\n            }\n        }\n        return\
    \ count;\n    }\n\n    int select(int a, int b, int k) const {\n        int pos\
    \ = 0;\n        for (int bit = bits_; bit-- > 0;) {\n            const auto& z\
    \ = zeros_[bit];\n            const int left = z[b] - z[a];\n            if (k\
    \ >= left) {\n                pos |= 1 << bit;\n                k -= left;\n \
    \               a += z.back() - z[a]; b += z.back() - z[b];\n            } else\
    \ {\n                a = z[a]; b = z[b];\n            }\n        }\n        return\
    \ pos;\n    }\n\n    void check(int a, int b, int l, int r) const {\n        if\
    \ (a < 0 || b > n_ || a >= b || l < 0 || l > r || r > n_)\n            throw std::invalid_argument(\"\
    expected nonempty pattern and valid half-open ranges\");\n    }\n\n    std::pair<int,\
    \ int> interval(int a, int need) const {\n        const int p = rank_[a];\n  \
    \      const int x = boundary(1, 0, base_, 1, p + 1, need, true);\n        const\
    \ int y = boundary(1, 0, base_, p + 1, n_, need, false);\n        return {std::max(0,\
    \ x), y == -1 ? n_ : y};\n    }\n\npublic:\n    // O(n log n) construction time/space\
    \ for n >= 2; constant otherwise. The text is not retained.\n    explicit SubstringOccurrences(std::string_view\
    \ s) {\n        if (s.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"text too long\");\n        n_ = static_cast<int>(s.size());\n\
    \        bits_ = std::bit_width(static_cast<unsigned>(n_ ? n_ - 1 : 0));\n   \
    \     base_ = std::bit_ceil(std::max(std::size_t(1), s.size()));\n        if (base_\
    \ > min_.max_size() / 2) throw std::length_error(\"text too long\");\n       \
    \ auto sa = suffix_array(s);\n        rank_.resize(n_);\n        min_.assign(2\
    \ * base_, std::numeric_limits<int>::max());\n        for (int i = 0; i < n_;\
    \ ++i) rank_[sa[i]] = i;\n        for (int i = 0, h = 0; i < n_; ++i) {\n    \
    \        int p = rank_[i];\n            if (!p) { h = 0; continue; }\n       \
    \     int j = sa[p - 1];\n            while (h < n_ - std::max(i, j) && s[i+h]\
    \ == s[j+h]) ++h;\n            min_[base_ + p] = h;\n            if (h) --h;\n\
    \        }\n        for (auto i = base_; --i > 0;) min_[i] = std::min(min_[2*i],\
    \ min_[2*i+1]);\n\n        zeros_.resize(bits_);\n        std::vector<int> temp(n_);\n\
    \        for (int bit = bits_; bit-- > 0;) {\n            auto& z = zeros_[bit];\n\
    \            z.resize(n_ + 1);\n            for (int i = 0; i < n_; ++i) z[i+1]\
    \ = z[i] + !((sa[i] >> bit) & 1);\n            for (int i = 0; i < n_; ++i) {\n\
    \                const int to = z[i] != z[i+1] ? z[i] : z.back() + (i - z[i]);\n\
    \                temp[to] = sa[i];\n            }\n            sa.swap(temp);\n\
    \        }\n    }\n\n    // Count overlapping occurrences of S[a:b] fully inside\
    \ S[l:r]. O(log n) for n >= 2; constant otherwise.\n    int count(int a, int b,\
    \ int l, int r) const {\n        check(a, b, l, r);\n        const int len = b\
    \ - a;\n        if (r - l < len) return 0;\n        auto [i, j] = interval(a,\
    \ len);\n        return less(i, j, r - len + 1) - less(i, j, l);\n    }\n\n  \
    \  // Return the k-th starting position in increasing order (zero-indexed).\n\
    \    // Out-of-range k returns nullopt. O(log n) for n >= 2; constant otherwise.\n\
    \    std::optional<int> kth(int a, int b, int l, int r, int k) const {\n     \
    \   check(a, b, l, r);\n        const int len = b - a;\n        if (k < 0 || r\
    \ - l < len) return std::nullopt;\n        auto [i, j] = interval(a, len);\n \
    \       const int skip = less(i, j, l);\n        if (k >= j - i - skip) return\
    \ std::nullopt;\n        const int pos = select(i, j, k + skip);\n        if (pos\
    \ > r - len) return std::nullopt;\n        return pos;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/substring_occurrences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/substring_occurrences.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nclass SubstringOccurrences\
    \ {\n    int n_, bits_;\n    std::size_t base_;\n    std::vector<int> rank_, min_;\n\
    \    std::vector<std::vector<int>> zeros_;\n\n    static std::vector<int> suffix_array(std::string_view\
    \ s) {\n        const int n = static_cast<int>(s.size());\n        std::vector<int>\
    \ sa(n), temp(n), rank(n), next(n);\n        std::vector<int> freq(std::max(n\
    \ + 1, 257));\n        std::iota(sa.begin(), sa.end(), 0);\n        for (int i\
    \ = 0; i < n; ++i) rank[i] = static_cast<unsigned char>(s[i]) + 1;\n        for\
    \ (int len = 1; len < n;) {\n            auto first = [&](int i) { return rank[i];\
    \ };\n            auto second = [&](int i) { return i < n - len ? rank[i + len]\
    \ : 0; };\n            auto sort_key = [&](auto key) {\n                std::fill(freq.begin(),\
    \ freq.end(), 0);\n                for (int i : sa) ++freq[key(i)];\n        \
    \        int sum = 0;\n                for (int& f : freq) { int sz = f; f = sum;\
    \ sum += sz; }\n                for (int i : sa) temp[freq[key(i)]++] = i;\n \
    \               sa.swap(temp);\n            };\n            sort_key(second);\n\
    \            sort_key(first);\n            int classes = 1;\n            next[sa[0]]\
    \ = 1;\n            for (int i = 1; i < n; ++i) {\n                int x = sa[i\
    \ - 1], y = sa[i];\n                classes += first(x) != first(y) || second(x)\
    \ != second(y);\n                next[y] = classes;\n            }\n         \
    \   rank.swap(next);\n            if (classes == n) break;\n            len =\
    \ len > n / 2 ? n : 2 * len;\n        }\n        return sa;\n    }\n\n    // First\
    \ (or last) index in [ql,qr) with LCP < need.\n    int boundary(std::size_t v,\
    \ std::size_t lo, std::size_t hi,\n                 std::size_t ql, std::size_t\
    \ qr, int need, bool last) const {\n        if (qr <= lo || hi <= ql || min_[v]\
    \ >= need) return -1;\n        if (hi - lo == 1) return static_cast<int>(lo);\n\
    \        const auto mid = (lo + hi) / 2;\n        int a = last ? boundary(2*v+1,\
    \ mid, hi, ql, qr, need, last)\n                     : boundary(2*v, lo, mid,\
    \ ql, qr, need, last);\n        if (a != -1) return a;\n        return last ?\
    \ boundary(2*v, lo, mid, ql, qr, need, last)\n                    : boundary(2*v+1,\
    \ mid, hi, ql, qr, need, last);\n    }\n\n    int less(int a, int b, int bound)\
    \ const {\n        if (bound >= n_) return b - a;\n        int count = 0;\n  \
    \      for (int bit = bits_; bit-- > 0;) {\n            const auto& z = zeros_[bit];\n\
    \            if ((bound >> bit) & 1) {\n                count += z[b] - z[a];\n\
    \                a += z.back() - z[a]; b += z.back() - z[b];\n            } else\
    \ {\n                a = z[a]; b = z[b];\n            }\n        }\n        return\
    \ count;\n    }\n\n    int select(int a, int b, int k) const {\n        int pos\
    \ = 0;\n        for (int bit = bits_; bit-- > 0;) {\n            const auto& z\
    \ = zeros_[bit];\n            const int left = z[b] - z[a];\n            if (k\
    \ >= left) {\n                pos |= 1 << bit;\n                k -= left;\n \
    \               a += z.back() - z[a]; b += z.back() - z[b];\n            } else\
    \ {\n                a = z[a]; b = z[b];\n            }\n        }\n        return\
    \ pos;\n    }\n\n    void check(int a, int b, int l, int r) const {\n        if\
    \ (a < 0 || b > n_ || a >= b || l < 0 || l > r || r > n_)\n            throw std::invalid_argument(\"\
    expected nonempty pattern and valid half-open ranges\");\n    }\n\n    std::pair<int,\
    \ int> interval(int a, int need) const {\n        const int p = rank_[a];\n  \
    \      const int x = boundary(1, 0, base_, 1, p + 1, need, true);\n        const\
    \ int y = boundary(1, 0, base_, p + 1, n_, need, false);\n        return {std::max(0,\
    \ x), y == -1 ? n_ : y};\n    }\n\npublic:\n    // O(n log n) construction time/space\
    \ for n >= 2; constant otherwise. The text is not retained.\n    explicit SubstringOccurrences(std::string_view\
    \ s) {\n        if (s.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"text too long\");\n        n_ = static_cast<int>(s.size());\n\
    \        bits_ = std::bit_width(static_cast<unsigned>(n_ ? n_ - 1 : 0));\n   \
    \     base_ = std::bit_ceil(std::max(std::size_t(1), s.size()));\n        if (base_\
    \ > min_.max_size() / 2) throw std::length_error(\"text too long\");\n       \
    \ auto sa = suffix_array(s);\n        rank_.resize(n_);\n        min_.assign(2\
    \ * base_, std::numeric_limits<int>::max());\n        for (int i = 0; i < n_;\
    \ ++i) rank_[sa[i]] = i;\n        for (int i = 0, h = 0; i < n_; ++i) {\n    \
    \        int p = rank_[i];\n            if (!p) { h = 0; continue; }\n       \
    \     int j = sa[p - 1];\n            while (h < n_ - std::max(i, j) && s[i+h]\
    \ == s[j+h]) ++h;\n            min_[base_ + p] = h;\n            if (h) --h;\n\
    \        }\n        for (auto i = base_; --i > 0;) min_[i] = std::min(min_[2*i],\
    \ min_[2*i+1]);\n\n        zeros_.resize(bits_);\n        std::vector<int> temp(n_);\n\
    \        for (int bit = bits_; bit-- > 0;) {\n            auto& z = zeros_[bit];\n\
    \            z.resize(n_ + 1);\n            for (int i = 0; i < n_; ++i) z[i+1]\
    \ = z[i] + !((sa[i] >> bit) & 1);\n            for (int i = 0; i < n_; ++i) {\n\
    \                const int to = z[i] != z[i+1] ? z[i] : z.back() + (i - z[i]);\n\
    \                temp[to] = sa[i];\n            }\n            sa.swap(temp);\n\
    \        }\n    }\n\n    // Count overlapping occurrences of S[a:b] fully inside\
    \ S[l:r]. O(log n) for n >= 2; constant otherwise.\n    int count(int a, int b,\
    \ int l, int r) const {\n        check(a, b, l, r);\n        const int len = b\
    \ - a;\n        if (r - l < len) return 0;\n        auto [i, j] = interval(a,\
    \ len);\n        return less(i, j, r - len + 1) - less(i, j, l);\n    }\n\n  \
    \  // Return the k-th starting position in increasing order (zero-indexed).\n\
    \    // Out-of-range k returns nullopt. O(log n) for n >= 2; constant otherwise.\n\
    \    std::optional<int> kth(int a, int b, int l, int r, int k) const {\n     \
    \   check(a, b, l, r);\n        const int len = b - a;\n        if (k < 0 || r\
    \ - l < len) return std::nullopt;\n        auto [i, j] = interval(a, len);\n \
    \       const int skip = less(i, j, l);\n        if (k >= j - i - skip) return\
    \ std::nullopt;\n        const int pos = select(i, j, k + skip);\n        if (pos\
    \ > r - len) return std::nullopt;\n        return pos;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/substring_occurrences.hpp
  requiredBy:
  - tests/substring_occurrences.cpp
  timestamp: '2026-12-21 18:42:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/substring_occurrences.hpp
layout: document
title: "\u90E8\u5206\u6587\u5B57\u5217\u306E\u7A93\u5185\u51FA\u73FE\u691C\u7D22"
---

固定した文字列の一部分をパターンとし、指定区間に完全に収まる
出現の個数や、開始位置順で何番目かを求める。重なりも数える。

## API

```cpp
#include "daily/string/substring_occurrences.hpp"
using eez::daily::SubstringOccurrences;
```

- `SubstringOccurrences(s)`：`std::string_view` を受け取る。
  前処理後は元の文字列を保持しなくてよい。
- `count(a,b,l,r)`：パターン `s[a:b]` の窓 `s[l:r]` 内での出現個数。
- `kth(a,b,l,r,k)`：開始位置の昇順で 0 始まりの第 `k` 番目を
  `std::optional<int>` で返す。該当なしや負の `k` は `std::nullopt`。

範囲はすべて 0 始まりの半開区間。パターンは非空、窓は空でもよい。
範囲が不正なら `std::invalid_argument` を投げる。文字列長は `INT_MAX` 未満。
添字は文字ではなくバイト単位。NUL を含め、任意のバイトを扱う。
外部パターンを渡す API ではない。

```cpp
SubstringOccurrences q("ababa");
auto c = q.count(0, 3, 0, 5);       // 2 (位置 0 と 2)
auto p = q.kth(0, 3, 0, 5, 1);      // 2
auto z = q.count(0, 3, 1, 4);       // 0
```

### 原理と計算量

接尾辞配列と LCP から、指定したパターンを接頭辞に持つ接尾辞の
連続区間を求める。その区間の接尾辞開始位置を、
窓に収まる範囲に絞って wavelet matrix で数える・選ぶ。

長さを $n$ として前処理の時間・空間は $O(n\log n)$、
各クエリは $O(\log n)$（$n\ge2$）。$n\le1$ では前処理・照会は定数時間。各ビット段で `int` の累積個数を
保存するので、大きな入力ではメモリ制限に注意。

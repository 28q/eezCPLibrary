---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_text_cover_and_fuzzy.cpp
    title: tests/daily_text_cover_and_fuzzy.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PrefixCoverIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixCoverIndex.hpp
  bundledCode: "#line 2 \"daily/string/PrefixCoverIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixCoverIndex.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s)\
    \ {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> z(n);\n\
    \    if (!n) return z;\n    z[0] = n;\n    for (std::size_t i = 1, l = 0, r =\
    \ 0; i < n; ++i) {\n        if (i < r) z[i] = std::min(r - i, z[i - l]);\n   \
    \     while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i +\
    \ z[i] > r) {\n            l = i;\n            r = i + z[i];\n        }\n    }\n\
    \    return z;\n}\n\n} // namespace eez::daily\n#line 6 \"daily/string/PrefixCoverIndex.hpp\"\
    \n#include <span>\n#line 8 \"daily/string/PrefixCoverIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// A cover is a prefix whose complete occurrences cover the\
    \ whole text.\nclass PrefixCoverIndex {\n    std::vector<std::size_t> z_, lengths_;\n\
    public:\n    template<class Seq>\n    explicit PrefixCoverIndex(const Seq& s)\
    \ : z_(z_algorithm(s)) {\n        const auto n = z_.size();\n        if (!n) {\
    \ lengths_.push_back(0); return; }\n        std::vector<std::size_t> first(n,\
    \ n), link(n, n), prev(n + 1), next(n);\n        for (std::size_t i = 1; i < n;\
    \ ++i) {\n            link[i] = first[z_[i]];\n            first[z_[i]] = i;\n\
    \            prev[i] = i - 1;\n        }\n        prev[n] = n - 1;\n        for\
    \ (std::size_t i = 0; i < n; ++i) next[i] = i + 1;\n        std::size_t largest\
    \ = 1;\n        for (std::size_t k = 1; k <= n; ++k) {\n            for (std::size_t\
    \ i = first[k - 1]; i < n; i = link[i]) {\n                const auto l = prev[i],\
    \ r = next[i];\n                largest = std::max(largest, r - l);\n        \
    \        next[l] = r;\n                prev[r] = l;\n            }\n         \
    \   if (largest <= k) lengths_.push_back(k);\n        }\n    }\n    std::span<const\
    \ std::size_t> cover_lengths() const { return lengths_; }\n    std::size_t shortest_cover()\
    \ const { return lengths_.front(); }\n    bool is_cover(std::size_t length) const\
    \ {\n        return std::binary_search(lengths_.begin(), lengths_.end(), length);\n\
    \    }\n    std::vector<std::size_t> occurrences(std::size_t length) const {\n\
    \        std::vector<std::size_t> out;\n        for (std::size_t i = 0; i < z_.size();\
    \ ++i)\n            if (z_[i] >= length) out.push_back(i);\n        if (!length)\
    \ out.push_back(z_.size());\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixCoverIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PrefixCoverIndex.hpp.html\n\
    #include \"ZAlgorithm.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <span>\n#include <vector>\n\nnamespace eez::daily {\n\n// A cover is a prefix\
    \ whose complete occurrences cover the whole text.\nclass PrefixCoverIndex {\n\
    \    std::vector<std::size_t> z_, lengths_;\npublic:\n    template<class Seq>\n\
    \    explicit PrefixCoverIndex(const Seq& s) : z_(z_algorithm(s)) {\n        const\
    \ auto n = z_.size();\n        if (!n) { lengths_.push_back(0); return; }\n  \
    \      std::vector<std::size_t> first(n, n), link(n, n), prev(n + 1), next(n);\n\
    \        for (std::size_t i = 1; i < n; ++i) {\n            link[i] = first[z_[i]];\n\
    \            first[z_[i]] = i;\n            prev[i] = i - 1;\n        }\n    \
    \    prev[n] = n - 1;\n        for (std::size_t i = 0; i < n; ++i) next[i] = i\
    \ + 1;\n        std::size_t largest = 1;\n        for (std::size_t k = 1; k <=\
    \ n; ++k) {\n            for (std::size_t i = first[k - 1]; i < n; i = link[i])\
    \ {\n                const auto l = prev[i], r = next[i];\n                largest\
    \ = std::max(largest, r - l);\n                next[l] = r;\n                prev[r]\
    \ = l;\n            }\n            if (largest <= k) lengths_.push_back(k);\n\
    \        }\n    }\n    std::span<const std::size_t> cover_lengths() const { return\
    \ lengths_; }\n    std::size_t shortest_cover() const { return lengths_.front();\
    \ }\n    bool is_cover(std::size_t length) const {\n        return std::binary_search(lengths_.begin(),\
    \ lengths_.end(), length);\n    }\n    std::vector<std::size_t> occurrences(std::size_t\
    \ length) const {\n        std::vector<std::size_t> out;\n        for (std::size_t\
    \ i = 0; i < z_.size(); ++i)\n            if (z_[i] >= length) out.push_back(i);\n\
    \        if (!length) out.push_back(z_.size());\n        return out;\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/string/PrefixCoverIndex.hpp
  requiredBy:
  - tests/daily_text_cover_and_fuzzy.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixCoverIndex.hpp
layout: document
title: "\u6587\u5B57\u5217\u5168\u4F53\u3092\u8986\u3046\u63A5\u982D\u8F9E\u306E\u9577\
  \u3055"
---

## 問題

固定列に対して、完全に収まる出現を重ねることで列全体を覆える接頭辞の長さをすべて求める。
接頭辞の出現どうしは重なってよいが、列の外にはみ出す出現は使わない。

## API

- `eez::daily::PrefixCoverIndex(s)`：`size()`・添字アクセス・要素の等値比較が使える列を前処理する。元の列は保持しない。
- `cover_lengths()`：全カバー長の昇順の参照。 `shortest_cover()`：最短の長さ。 `is_cover(k)`：長さ $k$ がカバーか。
- `occurrences(k)`：長さ $k$ の接頭辞の開始位置を0始まり昇順で返す。 $k=0$ なら $0$ から $N$ までの境界。$k>N$ なら空列を返す。
- 非空列では長さ0はカバーではない。空列では長さ0だけがカバーで、`occurrences(0)` は `{0}` を返す。

~~~cpp
#include "daily/string/PrefixCoverIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::PrefixCoverIndex index(std::string_view("ababa"));
    assert(index.shortest_cover() == 3); // "aba" at 0 and 2
    assert(index.is_cover(5) && !index.is_cover(2));
}
~~~

## 計算量

長さ $N>0$ に対し、要素の比較が定数時間なら構築時間・空間 $O(N)$。
最短長と配列の参照は $O(1)$。カバー長を $C$ 個格納している場合、判定は $O(\log C)$（$C\le1$ では定数）。出現の列挙は $O(N)$。空列の処理は定数時間・空間。

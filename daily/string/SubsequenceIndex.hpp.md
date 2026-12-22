---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_combinatorial.cpp
    title: tests/daily_string_combinatorial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/SubsequenceIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceIndex.hpp
  bundledCode: "#line 2 \"daily/string/SubsequenceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceIndex.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <functional>\n\
    #include <map>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T, class Less =\
    \ std::less<T>>\nclass SubsequenceIndex {\n    using Size = std::size_t;\n   \
    \ Size n_;\n    std::map<T, std::vector<Size>, Less> positions_;\n\npublic:\n\
    \    template<class Seq>\n    explicit SubsequenceIndex(const Seq& text, Less\
    \ less = {})\n        : n_(text.size()), positions_(std::move(less)) {\n     \
    \   for (Size i = 0; i < n_; ++i) positions_[text[i]].push_back(i);\n    }\n\n\
    \    Size size() const { return n_; }\n\n    std::optional<Size> next(Size from,\
    \ const T& x) const {\n        assert(from <= n_);\n        const auto it = positions_.find(x);\n\
    \        if (it == positions_.end()) return std::nullopt;\n        const auto&\
    \ v = it->second;\n        const auto p = std::lower_bound(v.begin(), v.end(),\
    \ from);\n        if (p == v.end()) return std::nullopt;\n        return *p;\n\
    \    }\n\n    std::optional<Size> prev(Size before, const T& x) const {\n    \
    \    assert(before <= n_);\n        const auto it = positions_.find(x);\n    \
    \    if (it == positions_.end()) return std::nullopt;\n        const auto& v =\
    \ it->second;\n        const auto p = std::lower_bound(v.begin(), v.end(), before);\n\
    \        if (p == v.begin()) return std::nullopt;\n        return *(p - 1);\n\
    \    }\n\n    template<class Seq>\n    std::optional<std::vector<Size>> earliest(const\
    \ Seq& pattern, Size l, Size r) const {\n        assert(l <= r && r <= n_);\n\
    \        if (pattern.size() > r - l) return std::nullopt;\n        std::vector<Size>\
    \ out;\n        out.reserve(pattern.size());\n        for (const auto& x : pattern)\
    \ {\n            const auto p = next(l, x);\n            if (!p || *p >= r) return\
    \ std::nullopt;\n            out.push_back(*p);\n            l = *p + 1;\n   \
    \     }\n        return out;\n    }\n\n    template<class Seq>\n    std::optional<std::vector<Size>>\
    \ latest(const Seq& pattern, Size l, Size r) const {\n        assert(l <= r &&\
    \ r <= n_);\n        if (pattern.size() > r - l) return std::nullopt;\n      \
    \  std::vector<Size> out(pattern.size());\n        for (Size i = out.size(); i\
    \ > 0; --i) {\n            const auto p = prev(r, pattern[i - 1]);\n         \
    \   if (!p || *p < l) return std::nullopt;\n            out[i - 1] = r = *p;\n\
    \        }\n        return out;\n    }\n};\n\ntemplate<class Seq, class Less =\
    \ std::less<std::remove_cvref_t<decltype(std::declval<const Seq&>()[0])>>>\nSubsequenceIndex(const\
    \ Seq&, Less = {}) -> SubsequenceIndex<std::remove_cvref_t<decltype(std::declval<const\
    \ Seq&>()[0])>, Less>;\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SubsequenceIndex.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <functional>\n\
    #include <map>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T, class Less =\
    \ std::less<T>>\nclass SubsequenceIndex {\n    using Size = std::size_t;\n   \
    \ Size n_;\n    std::map<T, std::vector<Size>, Less> positions_;\n\npublic:\n\
    \    template<class Seq>\n    explicit SubsequenceIndex(const Seq& text, Less\
    \ less = {})\n        : n_(text.size()), positions_(std::move(less)) {\n     \
    \   for (Size i = 0; i < n_; ++i) positions_[text[i]].push_back(i);\n    }\n\n\
    \    Size size() const { return n_; }\n\n    std::optional<Size> next(Size from,\
    \ const T& x) const {\n        assert(from <= n_);\n        const auto it = positions_.find(x);\n\
    \        if (it == positions_.end()) return std::nullopt;\n        const auto&\
    \ v = it->second;\n        const auto p = std::lower_bound(v.begin(), v.end(),\
    \ from);\n        if (p == v.end()) return std::nullopt;\n        return *p;\n\
    \    }\n\n    std::optional<Size> prev(Size before, const T& x) const {\n    \
    \    assert(before <= n_);\n        const auto it = positions_.find(x);\n    \
    \    if (it == positions_.end()) return std::nullopt;\n        const auto& v =\
    \ it->second;\n        const auto p = std::lower_bound(v.begin(), v.end(), before);\n\
    \        if (p == v.begin()) return std::nullopt;\n        return *(p - 1);\n\
    \    }\n\n    template<class Seq>\n    std::optional<std::vector<Size>> earliest(const\
    \ Seq& pattern, Size l, Size r) const {\n        assert(l <= r && r <= n_);\n\
    \        if (pattern.size() > r - l) return std::nullopt;\n        std::vector<Size>\
    \ out;\n        out.reserve(pattern.size());\n        for (const auto& x : pattern)\
    \ {\n            const auto p = next(l, x);\n            if (!p || *p >= r) return\
    \ std::nullopt;\n            out.push_back(*p);\n            l = *p + 1;\n   \
    \     }\n        return out;\n    }\n\n    template<class Seq>\n    std::optional<std::vector<Size>>\
    \ latest(const Seq& pattern, Size l, Size r) const {\n        assert(l <= r &&\
    \ r <= n_);\n        if (pattern.size() > r - l) return std::nullopt;\n      \
    \  std::vector<Size> out(pattern.size());\n        for (Size i = out.size(); i\
    \ > 0; --i) {\n            const auto p = prev(r, pattern[i - 1]);\n         \
    \   if (!p || *p < l) return std::nullopt;\n            out[i - 1] = r = *p;\n\
    \        }\n        return out;\n    }\n};\n\ntemplate<class Seq, class Less =\
    \ std::less<std::remove_cvref_t<decltype(std::declval<const Seq&>()[0])>>>\nSubsequenceIndex(const\
    \ Seq&, Less = {}) -> SubsequenceIndex<std::remove_cvref_t<decltype(std::declval<const\
    \ Seq&>()[0])>, Less>;\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/SubsequenceIndex.hpp
  requiredBy:
  - tests/daily_string_combinatorial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SubsequenceIndex.hpp
layout: document
title: "\u90E8\u5206\u5217\u306E\u524D\u5F8C\u63A2\u7D22\u3068\u57CB\u3081\u8FBC\u307F"
---

## 問題

固定列 $S$ に対して、指定値の次・前の出現位置を求める。
区間 $[l,r)$ とパターン列 $P$ が与えられた場合は、$P$ と等しい部分列を構成する位置列を求める。
各位置は昇順で、連続している必要はない。

## API

名前空間は `eez::daily`。

- `SubsequenceIndex(s, less={})`：値ごとの出現位置を前処理する。元の列は保持しない。`less` は狭義弱順序で、両方向で偽となる値を同一視する。`size()` は元の列長。
- `next(from, x)` / `prev(before, x)`：最小の $i\ge\mathrm{from}$ / 最大の $i<\mathrm{before}$ で、値が `x` の位置。なければ `nullopt`。
- `earliest(pattern, l, r)` / `latest(pattern, l, r)`：$[l,r)$ 内で辞書順最小・最大の位置列を返す。埋め込めなければ `nullopt`、空パターンなら空の位置列。
- 位置・境界は0始まり。`from` と `before` は両方とも $$[0,\lvert S\rvert]$$、埋め込みは $$0\le l\le r\le \lvert S\rvert$$ が前提（例外で返す API ではなく、デバッグ時に assert）。`next(|S|,x)` も `prev(0,x)` も該当なし。

~~~cpp
#include "daily/string/SubsequenceIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const eez::daily::SubsequenceIndex index("ababa"sv);
    assert(index.next(2, 'b') == 3 && index.prev(4, 'a') == 2);
    assert((*index.earliest("aa"sv, 0, 5) == std::vector<std::size_t>{0, 2}));
    assert((*index.latest("aa"sv, 0, 5) == std::vector<std::size_t>{2, 4}));
}
~~~

## 計算量

値の種類数を $\sigma$、値 x の総出現数を $f_x$ とする。
長さ $$N=\lvert S\rvert$$ の列に対し、構築時間は $\sigma\ge2$ で $O(N\log\sigma)$、1種類なら $O(N)$。空列は定数時間、空間は $O(N)$。
前後探索は $\sigma+f_x\ge2$ で $O(\log(\sigma+f_x))$、それ以外は定数時間。埋め込みは、パターン長が区間長以下なら各要素につき探索を高々1回、長さが区間を超えるなら定数時間。

---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_one_interval_rearrangement.cpp
    title: tests/daily_one_interval_rearrangement.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneIntervalRearrangement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneIntervalRearrangement.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneIntervalRearrangement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneIntervalRearrangement.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 6 \"daily/algorithm/OneIntervalRearrangement.hpp\"\n#include <optional>\n\
    #include <stdexcept>\n#line 10 \"daily/algorithm/OneIntervalRearrangement.hpp\"\
    \n\nnamespace eez::daily {\n\n// Shortest half-open interval whose reversal changes\
    \ p into q; [0,0) for equality.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>> one_reversal(const P& p, const Q& q) {\n    const std::size_t\
    \ n = p.size();\n    if (n != q.size()) return std::nullopt;\n    std::size_t\
    \ l = 0, r = n;\n    while (l < n && p[l] == q[l]) ++l;\n    if (l == n) return\
    \ std::pair{std::size_t{0}, std::size_t{0}};\n    while (p[r - 1] == q[r - 1])\
    \ --r; // l is known to differ.\n    for (std::size_t i = l, j = r; i < r; ++i)\n\
    \        if (!(p[i] == q[--j])) return std::nullopt;\n    return std::pair{l,\
    \ r};\n}\n\n// Leftmost witnessing interval of exactly k positions, including\
    \ no-change reversals.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\none_reversal_of_length(const P& p, const Q& q, std::size_t k)\
    \ {\n    const std::size_t n = p.size();\n    if (k > n) return std::nullopt;\n\
    \    const auto core = one_reversal(p, q);\n    if (!core) return std::nullopt;\n\
    \    auto [l, r] = *core;\n    if (l == r) {\n        if (k <= 1) return std::pair{std::size_t{0},\
    \ k};\n        const Manacher pal(p);\n        for (std::size_t a = 0; a <= n\
    \ - k; ++a)\n            if (pal.is_palindrome(a, a + k)) return std::pair{a,\
    \ a + k};\n        return std::nullopt;\n    }\n    const auto len = r - l;\n\
    \    if (k < len || (k - len) % 2) return std::nullopt;\n    const auto extra\
    \ = (k - len) / 2;\n    if (extra > l || extra > n - r) return std::nullopt;\n\
    \    for (std::size_t i = 0; i < extra; ++i)\n        if (!(p[l - i - 1] == q[r\
    \ + i])) return std::nullopt;\n    return std::pair{l - extra, r + extra};\n}\n\
    \nnamespace one_interval_detail {\ntemplate<class Seq> struct Slice {\n    const\
    \ Seq& s;\n    std::size_t start, length;\n    std::size_t size() const { return\
    \ length; }\n    decltype(auto) operator[](std::size_t i) const { return s[start\
    \ + i]; }\n};\n} // namespace one_interval_detail\n\n// All normalized left shifts\
    \ of the specified [l,r) turning the entire p into q.\n// Empty interval: {0}\
    \ for equality. Invalid interval on p: std::out_of_range.\ntemplate<class P, class\
    \ Q>\nstd::vector<std::size_t> interval_rotation_shifts(\n        const P& p,\
    \ const Q& q, std::size_t l, std::size_t r) {\n    const std::size_t n = p.size();\n\
    \    if (l > r || r > n) throw std::out_of_range(\"interval_rotation_shifts: invalid\
    \ interval\");\n    if (n != q.size()) return {};\n    for (std::size_t i = 0;\
    \ i < l; ++i) if (!(p[i] == q[i])) return {};\n    for (std::size_t i = r; i <\
    \ n; ++i) if (!(p[i] == q[i])) return {};\n    const auto m = r - l;\n    if (!m)\
    \ return {0};\n    const one_interval_detail::Slice<Q> pattern{q, l, m};\n   \
    \ const auto pi = prefix_function(pattern);\n    std::size_t k = 0;\n    auto\
    \ found = [&](std::size_t i) {\n        while (k && !(p[l + i] == pattern[k]))\
    \ k = pi[k - 1];\n        if (p[l + i] == pattern[k]) ++k;\n        if (k != m)\
    \ return false;\n        k = pi[m - 1];\n        return true;\n    };\n    std::vector<std::size_t>\
    \ shifts;\n    // Stream a full lap plus its first m-1 symbols. No doubled array\
    \ or 2*m counter.\n    for (std::size_t i = 0; i < m; ++i) if (found(i)) shifts.push_back(0);\n\
    \    for (std::size_t i = 0; i < m - 1; ++i) if (found(i)) shifts.push_back(i\
    \ + 1);\n    return shifts;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneIntervalRearrangement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneIntervalRearrangement.hpp.html\n\
    #include \"../string/Manacher.hpp\"\n#include \"../string/PrefixFunction.hpp\"\
    \n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Shortest half-open interval\
    \ whose reversal changes p into q; [0,0) for equality.\ntemplate<class P, class\
    \ Q>\nstd::optional<std::pair<std::size_t, std::size_t>> one_reversal(const P&\
    \ p, const Q& q) {\n    const std::size_t n = p.size();\n    if (n != q.size())\
    \ return std::nullopt;\n    std::size_t l = 0, r = n;\n    while (l < n && p[l]\
    \ == q[l]) ++l;\n    if (l == n) return std::pair{std::size_t{0}, std::size_t{0}};\n\
    \    while (p[r - 1] == q[r - 1]) --r; // l is known to differ.\n    for (std::size_t\
    \ i = l, j = r; i < r; ++i)\n        if (!(p[i] == q[--j])) return std::nullopt;\n\
    \    return std::pair{l, r};\n}\n\n// Leftmost witnessing interval of exactly\
    \ k positions, including no-change reversals.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\none_reversal_of_length(const P& p, const Q& q, std::size_t k)\
    \ {\n    const std::size_t n = p.size();\n    if (k > n) return std::nullopt;\n\
    \    const auto core = one_reversal(p, q);\n    if (!core) return std::nullopt;\n\
    \    auto [l, r] = *core;\n    if (l == r) {\n        if (k <= 1) return std::pair{std::size_t{0},\
    \ k};\n        const Manacher pal(p);\n        for (std::size_t a = 0; a <= n\
    \ - k; ++a)\n            if (pal.is_palindrome(a, a + k)) return std::pair{a,\
    \ a + k};\n        return std::nullopt;\n    }\n    const auto len = r - l;\n\
    \    if (k < len || (k - len) % 2) return std::nullopt;\n    const auto extra\
    \ = (k - len) / 2;\n    if (extra > l || extra > n - r) return std::nullopt;\n\
    \    for (std::size_t i = 0; i < extra; ++i)\n        if (!(p[l - i - 1] == q[r\
    \ + i])) return std::nullopt;\n    return std::pair{l - extra, r + extra};\n}\n\
    \nnamespace one_interval_detail {\ntemplate<class Seq> struct Slice {\n    const\
    \ Seq& s;\n    std::size_t start, length;\n    std::size_t size() const { return\
    \ length; }\n    decltype(auto) operator[](std::size_t i) const { return s[start\
    \ + i]; }\n};\n} // namespace one_interval_detail\n\n// All normalized left shifts\
    \ of the specified [l,r) turning the entire p into q.\n// Empty interval: {0}\
    \ for equality. Invalid interval on p: std::out_of_range.\ntemplate<class P, class\
    \ Q>\nstd::vector<std::size_t> interval_rotation_shifts(\n        const P& p,\
    \ const Q& q, std::size_t l, std::size_t r) {\n    const std::size_t n = p.size();\n\
    \    if (l > r || r > n) throw std::out_of_range(\"interval_rotation_shifts: invalid\
    \ interval\");\n    if (n != q.size()) return {};\n    for (std::size_t i = 0;\
    \ i < l; ++i) if (!(p[i] == q[i])) return {};\n    for (std::size_t i = r; i <\
    \ n; ++i) if (!(p[i] == q[i])) return {};\n    const auto m = r - l;\n    if (!m)\
    \ return {0};\n    const one_interval_detail::Slice<Q> pattern{q, l, m};\n   \
    \ const auto pi = prefix_function(pattern);\n    std::size_t k = 0;\n    auto\
    \ found = [&](std::size_t i) {\n        while (k && !(p[l + i] == pattern[k]))\
    \ k = pi[k - 1];\n        if (p[l + i] == pattern[k]) ++k;\n        if (k != m)\
    \ return false;\n        k = pi[m - 1];\n        return true;\n    };\n    std::vector<std::size_t>\
    \ shifts;\n    // Stream a full lap plus its first m-1 symbols. No doubled array\
    \ or 2*m counter.\n    for (std::size_t i = 0; i < m; ++i) if (found(i)) shifts.push_back(0);\n\
    \    for (std::size_t i = 0; i < m - 1; ++i) if (found(i)) shifts.push_back(i\
    \ + 1);\n    return shifts;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/Manacher.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/algorithm/OneIntervalRearrangement.hpp
  requiredBy:
  - tests/daily_one_interval_rearrangement.cpp
  timestamp: '2026-12-24 00:29:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneIntervalRearrangement.hpp
layout: document
title: "1 \u533A\u9593\u306E\u53CD\u8EE2\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u3067\
  \ 2 \u5217\u3092\u4E00\u81F4\u3055\u305B\u308B"
---

列 $P,Q$ が与えられる。$P$ の連続する部分だけを逆順にして $Q$ になる区間を求める。
区間が指定されている場合には、その区間を何個左に巡回シフトすれば $Q$ になるかをすべて求める。
値の重複を許す。区間 $[l,r)$ はすべて 0 始まりの半開区間。

**例**：`P = [7,1,2,1,2,8]`、`Q = [7,2,1,2,1,8]`。
最短の反転区間は $[1,5)$。同じ区間の左シフトでは $1$ 個と $3$ 個の両方が解になる。

## API

名前空間は `eez::daily`。入力には `std::vector`、`std::array`、`std::string` など、
`size()` と添字アクセスをもつ列を渡す。値の等値比較のみを使い、入力は変更しない。

| 関数 | 戻り値 |
| --- | --- |
| `one_reversal(p,q)` | 反転で一致する最短の $[l,r)$ を `optional<pair<size_t,size_t>>` で返す。一致済みなら $[0,0)$、不可能なら `nullopt`。 |
| `one_reversal_of_length(p,q,k)` | **ちょうど** $k$ 要素を反転する解のうち、最も左の区間。同じ列でも長さ $k$ の回文がなければ `nullopt`。$k>N$ も `nullopt`。 |
| `interval_rotation_shifts(p,q,l,r)` | 指定区間を左シフトして一致する量を `vector<size_t>` に昇順で返す。$m=r-l>0$ では $0\le s<m$。空区間で一致済みなら `{0}`。 |

長さが異なれば反転は `nullopt`、シフトは空ベクトル。シフトでは区間外も照合するため、
区間内が一致しても区間外に相違があれば解なし。
$[l,r)$ が $P$ 上の正しい区間でない場合は、長さ比較より先に `std::out_of_range`。

## 使用例

```cpp
#include "daily/algorithm/OneIntervalRearrangement.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p{7,1,2,1,2,8}, q{7,2,1,2,1,8};
    const auto rev = one_reversal(p, q);
    assert(rev && rev->first == 1 && rev->second == 5);
    auto copy = p;
    std::reverse(copy.begin() + rev->first, copy.begin() + rev->second);
    assert(copy == q);
    assert(!one_reversal_of_length(p, q, 3));
    auto shifts = interval_rotation_shifts(p, q, 1, 5);
    assert((shifts == std::vector<std::size_t>{1, 3}));
}
```

## 判定の根拠と計算量

- **反転**：一致しない最初と最後の要素を覆う最小区間を $[a,b)$ とする。
  反転で一致する区間の端が $a$ より左なら、その位置と対になる右端の値は等しく、両端とも変わらない。
  この対を順に除くと、どの解も $[a,b)$ に縮む。ここを逆向きに照合すれば必要十分で、時間 $O(N)$、補助領域 $O(1)$。
- **長さを指定した反転**：$P\ne Q$ なら $[a,b)$ の両端を同数だけ広げる候補しかない。
  $P=Q$ では反転区間が回文であることが必要十分なので、[Manacher](../string/Manacher.hpp.html) で長さ $k$ の回文を探す。
  時間 $O(N)$。補助領域は通常 $O(1)$、一致済みで $k\ge 2$ の場合のみ $O(N)$。
- **指定区間の左シフト**：$P[l,r)$ の直後に同じ区間の先頭 $m-1$ 要素が続くとみなし、$Q[l,r)$ を [KMP](../string/PrefixFunction.hpp.html) で照合する。見つかった開始位置がシフト量になる。
  時間 $O(N)$、作業領域 $O(m)$。要素を 2 周分コピーしない。区間自体を探す API ではない。

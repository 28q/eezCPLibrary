---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_palindrome_radii_reconstruction.cpp
    title: tests/daily_palindrome_radii_reconstruction.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PalindromeRadiiReconstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRadiiReconstruction.hpp
  bundledCode: "#line 2 \"daily/string/PalindromeRadiiReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRadiiReconstruction.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/string/Manacher.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n#include\
    \ <algorithm>\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_, even_;\n\
    \n    template<bool Odd, class Seq>\n    static std::vector<std::size_t> radii(const\
    \ Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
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
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/string/PalindromeRadiiReconstruction.hpp\"\
    \n#include <optional>\n#include <span>\n#line 13 \"daily/string/PalindromeRadiiReconstruction.hpp\"\
    \n\nnamespace eez::daily {\n\n// Reconstructs integer labels realizing both exact\
    \ Manacher arrays, if possible.\ninline std::optional<std::vector<std::int32_t>>\n\
    reconstruct_palindrome_radii(std::span<const std::size_t> odd,\n             \
    \               std::span<const std::size_t> even) {\n    const auto n = odd.size();\n\
    \    if (even.size() != n) return std::nullopt;\n    if (n > std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"palindrome radii reconstruction length\");\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        if (odd[i] == 0 || odd[i]\
    \ > std::min(i + 1, n - i) ||\n            even[i] > std::min(i, n - i)) return\
    \ std::nullopt;\n    }\n    UnionFind eq(static_cast<std::uint32_t>(n));\n   \
    \ const auto constrain = [&]<bool Odd>(std::span<const std::size_t> rad) {\n \
    \       for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n            auto\
    \ k = std::size_t(Odd);\n            const auto target = rad[i];\n           \
    \ if (i < r) {\n                const auto mirror = l + (r - 1 - i) + !Odd;\n\
    \                k = std::min(r - i, rad[mirror]);\n                if (target\
    \ < k) return false;\n                if (k < r - i) {\n                    //\
    \ The reflected maximal palindrome ends strictly inside [l,r).\n             \
    \       if (target != k) return false;\n                    continue;\n      \
    \          }\n            }\n            for (; k < target; ++k)\n           \
    \     eq.merge(static_cast<std::int32_t>(i - k - !Odd),\n                    \
    \     static_cast<std::int32_t>(i + k));\n            if (i + target > r) {\n\
    \                l = i - (target - Odd);\n                r = i + target;\n  \
    \          }\n        }\n        return true;\n    };\n    if (!constrain.template\
    \ operator()<true>(odd) ||\n        !constrain.template operator()<false>(even))\n\
    \        return std::nullopt;\n\n    std::vector<std::int32_t> labels(n, -1),\
    \ word(n);\n    std::int32_t next = 0;\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        auto& q = labels[eq.leader(static_cast<std::int32_t>(i))];\n    \
    \    if (q < 0) q = next++;\n        word[i] = q;\n    }\n    const Manacher check(word);\n\
    \    if (!std::equal(odd.begin(), odd.end(), check.odd().begin()) ||\n       \
    \ !std::equal(even.begin(), even.end(), check.even().begin())) return std::nullopt;\n\
    \    return word;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRadiiReconstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PalindromeRadiiReconstruction.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include \"Manacher.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Reconstructs integer labels realizing both exact Manacher\
    \ arrays, if possible.\ninline std::optional<std::vector<std::int32_t>>\nreconstruct_palindrome_radii(std::span<const\
    \ std::size_t> odd,\n                            std::span<const std::size_t>\
    \ even) {\n    const auto n = odd.size();\n    if (even.size() != n) return std::nullopt;\n\
    \    if (n > std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"palindrome radii reconstruction length\");\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (odd[i] == 0 || odd[i] > std::min(i + 1, n\
    \ - i) ||\n            even[i] > std::min(i, n - i)) return std::nullopt;\n  \
    \  }\n    UnionFind eq(static_cast<std::uint32_t>(n));\n    const auto constrain\
    \ = [&]<bool Odd>(std::span<const std::size_t> rad) {\n        for (std::size_t\
    \ i = 0, l = 0, r = 0; i < n; ++i) {\n            auto k = std::size_t(Odd);\n\
    \            const auto target = rad[i];\n            if (i < r) {\n         \
    \       const auto mirror = l + (r - 1 - i) + !Odd;\n                k = std::min(r\
    \ - i, rad[mirror]);\n                if (target < k) return false;\n        \
    \        if (k < r - i) {\n                    // The reflected maximal palindrome\
    \ ends strictly inside [l,r).\n                    if (target != k) return false;\n\
    \                    continue;\n                }\n            }\n           \
    \ for (; k < target; ++k)\n                eq.merge(static_cast<std::int32_t>(i\
    \ - k - !Odd),\n                         static_cast<std::int32_t>(i + k));\n\
    \            if (i + target > r) {\n                l = i - (target - Odd);\n\
    \                r = i + target;\n            }\n        }\n        return true;\n\
    \    };\n    if (!constrain.template operator()<true>(odd) ||\n        !constrain.template\
    \ operator()<false>(even))\n        return std::nullopt;\n\n    std::vector<std::int32_t>\
    \ labels(n, -1), word(n);\n    std::int32_t next = 0;\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        auto& q = labels[eq.leader(static_cast<std::int32_t>(i))];\n\
    \        if (q < 0) q = next++;\n        word[i] = q;\n    }\n    const Manacher\
    \ check(word);\n    if (!std::equal(odd.begin(), odd.end(), check.odd().begin())\
    \ ||\n        !std::equal(even.begin(), even.end(), check.even().begin())) return\
    \ std::nullopt;\n    return word;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: daily/string/PalindromeRadiiReconstruction.hpp
  requiredBy:
  - tests/daily_palindrome_radii_reconstruction.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PalindromeRadiiReconstruction.hpp
layout: document
title: "\u56DE\u6587\u534A\u5F84\u304B\u3089\u306E\u6574\u6570\u5217\u306E\u5FA9\u5143"
---

## 問題

各位置を中心とする奇数長・偶数長の最大回文の半径に対して、両方を満たす整数列を求める。
そのような列が存在しない場合は判定する。

## API

- `eez::daily::reconstruct_palindrome_radii(odd, even)`：同じ長さの `span<const size_t>` を2つ渡す。
  実現できなければ `nullopt`、できれば0始まりのラベル列 `vector<int32_t>` を返す。
  回文であることだけでなく、指定半径を超える回文がないことも要求する。
- `odd[i]` は位置 $i$ を中心とし、中心を含む半径。最大長は $$2\,odd[i]-1$$。
- `even[i]` は位置 $i-1$ と $i$ の間を中心とし、片側の長さ。最大長は $$2\,even[i]$$。`even` も長さ $N$ で、先頭の `even[0]` は $N>0$ なら必ず0。
  `Manacher::odd()` と `Manacher::even()` の結果はそのまま渡せる。
- 長さ不一致や不正な半径では `nullopt`。空配列2つは空の列を返す。ラベル数の最小化は行わない。長さが `INT32_MAX` を超えると `length_error`。

~~~cpp
#include "daily/string/PalindromeRadiiReconstruction.hpp"
#include <cassert>
int main() {
    const std::size_t odd[]{1, 2, 1}, even[]{0, 0, 0};
    const auto a = eez::daily::reconstruct_palindrome_radii(odd, even);
    assert(a && (*a)[0] == (*a)[2] && (*a)[0] != (*a)[1]);
}
~~~

## 計算量

既知の最右回文の内側は反射で処理する。そこから右端を延ばす文字一致を Union-Find でまとめる。
強制された同値類ごとに別のラベルを付け、Manacher で最大半径を照合する。

長さ $N$ に対して時間 $O(N\alpha(N))$、追加空間 $O(N)$。

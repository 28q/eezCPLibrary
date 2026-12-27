---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalTripleExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalTripleExtrema.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReciprocalTripleExtrema.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalTripleExtrema.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ReciprocalTripleFraction\
    \ {\n    std::int64_t numerator, denominator;\n    std::array<std::size_t, 3>\
    \ indices;\n};\ninline std::optional<std::pair<ReciprocalTripleFraction, ReciprocalTripleFraction>>\n\
    reciprocal_triple_extrema(std::span<const std::int32_t> a) {\n    using L = std::int64_t;\n\
    \    using U = std::uint64_t;\n    for (auto x : a)\n        if (!x || x < -1000000\
    \ || x > 1000000)\n            throw std::invalid_argument(\"nonzero and |x|<=1e6\"\
    );\n    if (a.size() < 3)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ ix(a.size());\n    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) {\n        auto x = a[i], y = a[j];\n        if\
    \ ((x < 0) != (y < 0))\n            return x < 0;\n        return x > y;\n   \
    \ });\n    if (ix.size() > 6) {\n        std::copy(ix.end() - 3, ix.end(), ix.begin()\
    \ + 3);\n        ix.resize(6);\n    }\n    auto cmp = [](U n, U d, U m, U e) {\n\
    \        bool rev = false;\n        for (;;) {\n            auto q = n / d, v\
    \ = m / e;\n            if (q != v)\n                return (q < v) != rev;\n\
    \            n %= d;\n            m %= e;\n            if (!n || !m)\n       \
    \         return n == m ? false : (n == 0) != rev;\n            std::swap(n, d);\n\
    \            std::swap(m, e);\n            rev = !rev;\n        }\n    };\n  \
    \  auto less = [&](auto const &x, auto const &y) {\n        if ((x.numerator <\
    \ 0) != (y.numerator < 0))\n            return x.numerator < 0;\n        if (x.numerator\
    \ < 0)\n            return cmp(-y.numerator, y.denominator, -x.numerator, x.denominator);\n\
    \        return cmp(x.numerator, x.denominator, y.numerator, y.denominator);\n\
    \    };\n    std::optional<std::pair<ReciprocalTripleFraction, ReciprocalTripleFraction>>\
    \ z;\n    for (std::size_t i = 0; i < ix.size(); ++i)\n        for (std::size_t\
    \ j = 0; j < i; ++j)\n            for (std::size_t k = 0; k < j; ++k) {\n    \
    \            L x = a[ix[i]], y = a[ix[j]], w = a[ix[k]], n = x + y + w, d = x\
    \ * y * w;\n                if (d < 0) {\n                    n = -n;\n      \
    \              d = -d;\n                }\n                auto g = std::gcd(n,\
    \ d);\n                ReciprocalTripleFraction f{n / g, d / g, {ix[k], ix[j],\
    \ ix[i]}};\n                if (!z)\n                    z = std::pair{f, f};\n\
    \                else {\n                    if (less(f, z->first))\n        \
    \                z->first = f;\n                    if (less(z->second, f))\n\
    \                        z->second = f;\n                }\n            }\n  \
    \  return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalTripleExtrema.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalTripleExtrema.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ReciprocalTripleFraction\
    \ {\n    std::int64_t numerator, denominator;\n    std::array<std::size_t, 3>\
    \ indices;\n};\ninline std::optional<std::pair<ReciprocalTripleFraction, ReciprocalTripleFraction>>\n\
    reciprocal_triple_extrema(std::span<const std::int32_t> a) {\n    using L = std::int64_t;\n\
    \    using U = std::uint64_t;\n    for (auto x : a)\n        if (!x || x < -1000000\
    \ || x > 1000000)\n            throw std::invalid_argument(\"nonzero and |x|<=1e6\"\
    );\n    if (a.size() < 3)\n        return std::nullopt;\n    std::vector<std::size_t>\
    \ ix(a.size());\n    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) {\n        auto x = a[i], y = a[j];\n        if\
    \ ((x < 0) != (y < 0))\n            return x < 0;\n        return x > y;\n   \
    \ });\n    if (ix.size() > 6) {\n        std::copy(ix.end() - 3, ix.end(), ix.begin()\
    \ + 3);\n        ix.resize(6);\n    }\n    auto cmp = [](U n, U d, U m, U e) {\n\
    \        bool rev = false;\n        for (;;) {\n            auto q = n / d, v\
    \ = m / e;\n            if (q != v)\n                return (q < v) != rev;\n\
    \            n %= d;\n            m %= e;\n            if (!n || !m)\n       \
    \         return n == m ? false : (n == 0) != rev;\n            std::swap(n, d);\n\
    \            std::swap(m, e);\n            rev = !rev;\n        }\n    };\n  \
    \  auto less = [&](auto const &x, auto const &y) {\n        if ((x.numerator <\
    \ 0) != (y.numerator < 0))\n            return x.numerator < 0;\n        if (x.numerator\
    \ < 0)\n            return cmp(-y.numerator, y.denominator, -x.numerator, x.denominator);\n\
    \        return cmp(x.numerator, x.denominator, y.numerator, y.denominator);\n\
    \    };\n    std::optional<std::pair<ReciprocalTripleFraction, ReciprocalTripleFraction>>\
    \ z;\n    for (std::size_t i = 0; i < ix.size(); ++i)\n        for (std::size_t\
    \ j = 0; j < i; ++j)\n            for (std::size_t k = 0; k < j; ++k) {\n    \
    \            L x = a[ix[i]], y = a[ix[j]], w = a[ix[k]], n = x + y + w, d = x\
    \ * y * w;\n                if (d < 0) {\n                    n = -n;\n      \
    \              d = -d;\n                }\n                auto g = std::gcd(n,\
    \ d);\n                ReciprocalTripleFraction f{n / g, d / g, {ix[k], ix[j],\
    \ ix[i]}};\n                if (!z)\n                    z = std::pair{f, f};\n\
    \                else {\n                    if (less(f, z->first))\n        \
    \                z->first = f;\n                    if (less(z->second, f))\n\
    \                        z->second = f;\n                }\n            }\n  \
    \  return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReciprocalTripleExtrema.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReciprocalTripleExtrema.hpp
layout: document
title: "\u4E09\u8981\u7D20\u306E\u548C\u3092\u7A4D\u3067\u5272\u3063\u305F\u6709\u7406\
  \u5024\u306E\u6700\u5C0F\u30FB\u6700\u5927\u3092\u4E38\u3081\u305A\u6C42\u3081\u308B"
---

非零整数列から異なる三添字を選び、値 $(x+y+z)/(xyz)$ を評価する。 最小・最大の両方を既約分数と実現添字で返す。

## API

`reciprocal_triple_extrema(values)`。要素は $1\le |x_i|\le 10^6$、三個未満は解なし。分数比較・返値は浮動小数不使用。

~~~cpp
#include "daily/algorithm/ReciprocalTripleExtrema.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,3}; auto z=reciprocal_triple_extrema(a); assert(z && z->first.numerator==1 && z->first.denominator==1);
}
~~~

## 正当性と計算量

逆数を $u,v,w$ とすれば評価は $uv+vw+wu$ で、他の二個を固定すると残り一個について一次式。全体の逆数順の両端各三個に入らない選択要素は、選択済み二個と異なる端の候補へ値を悪化させず置換できる。六候補内の全組を調べる。分数は整数部分を比べ、等しければ余りの逆数に移る連分数比較で交差積の桁あふれを避ける。

時間 $O(N\log N)$、空間 $O(N)$（入力の値域は固定）。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalTriangleCopies.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniversalTriangleCopies.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniversalTriangleCopies.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalTriangleCopies.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t, std::size_t>>\nuniversal_triangle_copies(std::span<const\
    \ std::uint32_t> a) {\n    std::vector<std::pair<std::uint32_t, std::size_t>>\
    \ p;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (!a[i])\n \
    \           throw std::invalid_argument(\"positive side\");\n        p.emplace_back(a[i],\
    \ i);\n    }\n    if (p.size() < 3)\n        return {};\n    std::sort(p.begin(),\
    \ p.end());\n    std::size_t l = 0, b = 0, e = 0;\n    for (std::size_t r = 0;\
    \ r < p.size(); ++r) {\n        while (r - l >= 2 && std::uint64_t(p[l].first)\
    \ + p[l + 1].first <= p[r].first)\n            ++l;\n        if (r + 1 - l > e\
    \ - b) {\n            b = l;\n            e = r + 1;\n        }\n    }\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> z;\n    for (std::size_t i = 0; i < p.size(); ++i)\n        if\
    \ (i < b || i >= e)\n            z.emplace_back(p[i].second, p[e - 1].second);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniversalTriangleCopies.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalTriangleCopies.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t, std::size_t>>\nuniversal_triangle_copies(std::span<const\
    \ std::uint32_t> a) {\n    std::vector<std::pair<std::uint32_t, std::size_t>>\
    \ p;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (!a[i])\n \
    \           throw std::invalid_argument(\"positive side\");\n        p.emplace_back(a[i],\
    \ i);\n    }\n    if (p.size() < 3)\n        return {};\n    std::sort(p.begin(),\
    \ p.end());\n    std::size_t l = 0, b = 0, e = 0;\n    for (std::size_t r = 0;\
    \ r < p.size(); ++r) {\n        while (r - l >= 2 && std::uint64_t(p[l].first)\
    \ + p[l + 1].first <= p[r].first)\n            ++l;\n        if (r + 1 - l > e\
    \ - b) {\n            b = l;\n            e = r + 1;\n        }\n    }\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> z;\n    for (std::size_t i = 0; i < p.size(); ++i)\n        if\
    \ (i < b || i >= e)\n            z.emplace_back(p[i].second, p[e - 1].second);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniversalTriangleCopies.hpp
  requiredBy:
  - tests/multiset_expansion_26.cpp
  - tests/multiset_expansion_26_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniversalTriangleCopies.hpp
layout: document
title: "\u4EFB\u610F\u306E\u4E09\u8981\u7D20\u304C\u4E09\u89D2\u5F62\u3092\u4F5C\u308B\
  \u3088\u3046\u3001\u4ED6\u8981\u7D20\u306E\u5024\u3092\u30B3\u30D4\u30FC\u3059\u308B\
  \u56DE\u6570\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

正整数列で、各操作では一位置へ別の位置の現在値をコピーできる。相異なる任意の三位置の値が非退化三角形を作ることを要求する。 最少回数で達成するコピー先とコピー元の元添字を返す。

## API

`universal_triangle_copies(values)`。正の32ビット値。長さ2以下は操作なし。

~~~cpp
#include "daily/algorithm/UniversalTriangleCopies.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,10,10}; assert(universal_triangle_copies(a).size()==1);
}
~~~

## 正当性と計算量

変更しない値の中で小さい二値の和が最大値より大きければよい。同じ件数・同じ最大位置で、値順に連続する最大寄りの要素を取ると小さい二値は下がらない。したがって最長の実現可能窓を二ポインタで求める。残りを窓の最大値にコピーすれば、正値なので全体の三角不等式も保てる。

時間 $O(N\log N)$、空間 $O(N)$。

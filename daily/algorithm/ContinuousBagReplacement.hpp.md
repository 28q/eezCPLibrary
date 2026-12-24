---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContinuousBagReplacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContinuousBagReplacement.hpp
  bundledCode: "#line 2 \"daily/algorithm/ContinuousBagReplacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ContinuousBagReplacement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_contiguous_value_replacements_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_contiguous_value_replacements_detail\ninline std::uint64_t\
    \ minimum_contiguous_value_replacements(std::span<const std::uint32_t> p) {\n\
    \    using namespace minimum_contiguous_value_replacements_detail;\n\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    a.erase(std::unique(a.begin(), a.end()), a.end());\n    std::size_t\
    \ i = 0, best = 0;\n    for (std::size_t j = 0; j < a.size(); ++j) {\n       \
    \ while (U(a[j]) - a[i] >= p.size())\n            ++i;\n        best = std::max(best,\
    \ j - i + 1);\n    }\n    return p.size() - best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContinuousBagReplacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContinuousBagReplacement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_contiguous_value_replacements_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_contiguous_value_replacements_detail\ninline std::uint64_t\
    \ minimum_contiguous_value_replacements(std::span<const std::uint32_t> p) {\n\
    \    using namespace minimum_contiguous_value_replacements_detail;\n\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    a.erase(std::unique(a.begin(), a.end()), a.end());\n    std::size_t\
    \ i = 0, best = 0;\n    for (std::size_t j = 0; j < a.size(); ++j) {\n       \
    \ while (U(a[j]) - a[i] >= p.size())\n            ++i;\n        best = std::max(best,\
    \ j - i + 1);\n    }\n    return p.size() - best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ContinuousBagReplacement.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContinuousBagReplacement.hpp
layout: document
title: "\u5024\u306E\u66F8\u304D\u63DB\u3048\u3067\u9023\u7D9A\u3059\u308B N \u7A2E\
  \u985E\u3092\u4E00\u3064\u305A\u3064\u96C6\u3081\u308B"
---

$N$ 個の値を持つ多重集合に対して、1 手で 1 要素を任意の非負整数に書き換えられる。 連続する $N$ 個の異なる値を一つずつ持つための最少手数を求める。

## API

名前空間は `eez::daily`。`minimum_contiguous_value_replacements(values)`。最終値は 32 bit の範囲を超えてもよい。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ContinuousBagReplacement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_contiguous_value_replacements(A{1,2,2,3,20})==2);
}
~~~

## 正当性と計算量

残せる元の品はすべて異なる値で、その最大最小差は $N-1$ 以下。逆にこの条件を満たす異なる値群は、非負の長さ $N$ の値区間に拡張でき、足りないものを余った個体に書いて完成する。従って重複除去した整列値を尺取りする。

要素数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。

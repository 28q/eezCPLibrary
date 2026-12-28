---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingCompleteKits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StreamingCompleteKits.hpp
  bundledCode: "#line 2 \"daily/algorithm/StreamingCompleteKits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingCompleteKits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t>\
    \ streaming_complete_kits(std::span<const std::uint32_t> need,\n             \
    \                                           std::span<const std::size_t> arrivals)\
    \ {\n    if (need.empty() || std::find(need.begin(), need.end(), 0u) != need.end())\n\
    \        throw std::invalid_argument(\"positive needs\");\n    std::vector<std::size_t>\
    \ f(need.size()), h(arrivals.size() + 1), out;\n    h[0] = need.size();\n    std::size_t\
    \ low = 0;\n    for (auto c : arrivals) {\n        if (c >= need.size())\n   \
    \         throw std::out_of_range(\"supply class\");\n        auto before = f[c]\
    \ / need[c];\n        auto after = ++f[c] / need[c];\n        if (after != before)\
    \ {\n            --h[before];\n            ++h[after];\n            if (!h[low])\n\
    \                ++low;\n        }\n        out.push_back(low);\n    }\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StreamingCompleteKits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingCompleteKits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t>\
    \ streaming_complete_kits(std::span<const std::uint32_t> need,\n             \
    \                                           std::span<const std::size_t> arrivals)\
    \ {\n    if (need.empty() || std::find(need.begin(), need.end(), 0u) != need.end())\n\
    \        throw std::invalid_argument(\"positive needs\");\n    std::vector<std::size_t>\
    \ f(need.size()), h(arrivals.size() + 1), out;\n    h[0] = need.size();\n    std::size_t\
    \ low = 0;\n    for (auto c : arrivals) {\n        if (c >= need.size())\n   \
    \         throw std::out_of_range(\"supply class\");\n        auto before = f[c]\
    \ / need[c];\n        auto after = ++f[c] / need[c];\n        if (after != before)\
    \ {\n            --h[before];\n            ++h[after];\n            if (!h[low])\n\
    \                ++low;\n        }\n        out.push_back(low);\n    }\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StreamingCompleteKits.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StreamingCompleteKits.hpp
layout: document
title: "\u5FC5\u8981\u6570\u304C\u7A2E\u985E\u3054\u3068\u306B\u6C7A\u307E\u3063\u305F\
  \u30AD\u30C3\u30C8\u3092\u3001\u5165\u8377\u306E\u305F\u3073\u306B\u5B8C\u6210\u3055\
  \u305B\u308B"
---

各種類の必要個数と、一点ずつ入荷する種類列が与えられる。全部の種類がそろうと即座に一組を作り、使わなかった在庫を繰り越す。 各入荷直後までに完成したキットの累積個数を返す。

## API

`streaming_complete_kits(need,arrivals)`。一種類以上、必要個数は全て正、種類IDは0始まり。

~~~cpp
#include "daily/algorithm/StreamingCompleteKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> n{2,1};std::vector<std::size_t>a{0,1,0};auto z=streaming_complete_kits(n,a);assert(z[1]==0 && z[2]==1);
}
~~~

## 正当性と計算量

各種類の累積入荷数を必要個数で割った商の最小値が、その時点で作れる個数。一入荷で一種類の商だけが高々1増える。商別に種類数を持つと、現在の最小の種類がなくなる瞬間に最小商を一つ進められる。

種類数 $C$、入荷数 $N$ で時間・空間 $O(C+N)$。

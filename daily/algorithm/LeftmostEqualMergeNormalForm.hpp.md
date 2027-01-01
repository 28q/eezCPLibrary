---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostEqualMergeNormalForm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostEqualMergeNormalForm.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftmostEqualMergeNormalForm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostEqualMergeNormalForm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::pair<std::size_t,\
    \ std::uint64_t>>\nleftmost_equal_merge_normal_form(std::span<const std::uint64_t>\
    \ a) {\n    using U = std::uint64_t;\n    std::map<U, std::vector<std::size_t>>\
    \ b;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (!a[i])\n \
    \           throw std::invalid_argument(\"positive values\");\n        b[a[i]].push_back(i);\n\
    \    }\n    std::vector<std::pair<std::size_t, U>> z;\n    while (!b.empty())\
    \ {\n        auto it = b.begin();\n        auto x = it->first;\n        auto ids\
    \ = std::move(it->second);\n        b.erase(it);\n        std::sort(ids.begin(),\
    \ ids.end());\n        if (ids.size() > 1) {\n            if (x > std::numeric_limits<U>::max()\
    \ / 2)\n                throw std::overflow_error(\"merge\");\n            auto\
    \ &q = b[2 * x];\n            for (std::size_t j = 1; j < ids.size(); j += 2)\n\
    \                q.push_back(ids[j]);\n        }\n        if (ids.size() % 2)\n\
    \            z.emplace_back(ids.back(), x);\n    }\n    std::sort(z.begin(), z.end());\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostEqualMergeNormalForm.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostEqualMergeNormalForm.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::pair<std::size_t,\
    \ std::uint64_t>>\nleftmost_equal_merge_normal_form(std::span<const std::uint64_t>\
    \ a) {\n    using U = std::uint64_t;\n    std::map<U, std::vector<std::size_t>>\
    \ b;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (!a[i])\n \
    \           throw std::invalid_argument(\"positive values\");\n        b[a[i]].push_back(i);\n\
    \    }\n    std::vector<std::pair<std::size_t, U>> z;\n    while (!b.empty())\
    \ {\n        auto it = b.begin();\n        auto x = it->first;\n        auto ids\
    \ = std::move(it->second);\n        b.erase(it);\n        std::sort(ids.begin(),\
    \ ids.end());\n        if (ids.size() > 1) {\n            if (x > std::numeric_limits<U>::max()\
    \ / 2)\n                throw std::overflow_error(\"merge\");\n            auto\
    \ &q = b[2 * x];\n            for (std::size_t j = 1; j < ids.size(); j += 2)\n\
    \                q.push_back(ids[j]);\n        }\n        if (ids.size() % 2)\n\
    \            z.emplace_back(ids.back(), x);\n    }\n    std::sort(z.begin(), z.end());\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftmostEqualMergeNormalForm.hpp
  requiredBy:
  - tests/multiset_expansion_37_samples.cpp
  - tests/multiset_expansion_37.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftmostEqualMergeNormalForm.hpp
layout: document
title: "\u6700\u5C0F\u306E\u91CD\u8907\u5024\u306E\u5148\u982D\u4E8C\u500B\u3092\u53F3\
  \u4F4D\u7F6E\u306B\u5408\u4F75\u3057\u3001\u505C\u6B62\u6642\u306E\u5217\u3092\u6C42\
  \u3081\u308B"
---

正整数列で、最小の重複値 $x$ の一個目を消し、二個目を $2x$ に置き換える。この固定規則を重複がなくなるまで反復する。 残る元添字と値を元の順に返す。

## API

`leftmost_equal_merge_normal_form(values)`。正の64ビット値。倍化時だけオーバーフローを検出する。

~~~cpp
#include "daily/algorithm/LeftmostEqualMergeNormalForm.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,1,3,1,1};auto z=leftmost_equal_merge_normal_form(a);assert(z.size()==2 && z[0].first==2 && z[1].second==4);
}
~~~

## 正当性と計算量

値は合併で真に増えるので、値の昇順に一度ずつ処理する。同じ値の全元添字を整列し、左から二個ずつ組んで大きい添字を倍化後の値のバケツに送る。奇数個なら最後だけが残る。

時間 $O(N\log N)$、空間 $O(N)$。合併のたびに生存数が一つ減る。

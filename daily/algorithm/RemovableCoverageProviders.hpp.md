---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableCoverageProviders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemovableCoverageProviders.hpp
  bundledCode: "#line 2 \"daily/algorithm/RemovableCoverageProviders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableCoverageProviders.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t>\nremovable_coverage_providers(std::span<const\
    \ unsigned> req,\n                             const std::vector<std::vector<std::size_t>>\
    \ &p) {\n    auto n = p.size(), m = req.size();\n    std::vector<std::size_t>\
    \ last(m, n), cnt(m), z;\n    for (std::size_t i = 0; i < n; ++i)\n        for\
    \ (auto x : p[i]) {\n            if (x >= m)\n                throw std::out_of_range(\"\
    resource\");\n            if (last[x] != i) {\n                last[x] = i;\n\
    \                ++cnt[x];\n            }\n        }\n    for (std::size_t x =\
    \ 0; x < m; ++x)\n        if (cnt[x] < req[x])\n            return {};\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        bool ok = true;\n        for (auto\
    \ x : p[i])\n            if (cnt[x] == req[x]) {\n                ok = false;\n\
    \                break;\n            }\n        if (ok)\n            z.push_back(i);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemovableCoverageProviders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RemovableCoverageProviders.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t>\nremovable_coverage_providers(std::span<const\
    \ unsigned> req,\n                             const std::vector<std::vector<std::size_t>>\
    \ &p) {\n    auto n = p.size(), m = req.size();\n    std::vector<std::size_t>\
    \ last(m, n), cnt(m), z;\n    for (std::size_t i = 0; i < n; ++i)\n        for\
    \ (auto x : p[i]) {\n            if (x >= m)\n                throw std::out_of_range(\"\
    resource\");\n            if (last[x] != i) {\n                last[x] = i;\n\
    \                ++cnt[x];\n            }\n        }\n    for (std::size_t x =\
    \ 0; x < m; ++x)\n        if (cnt[x] < req[x])\n            return {};\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        bool ok = true;\n        for (auto\
    \ x : p[i])\n            if (cnt[x] == req[x]) {\n                ok = false;\n\
    \                break;\n            }\n        if (ok)\n            z.push_back(i);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RemovableCoverageProviders.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RemovableCoverageProviders.hpp
layout: document
title: "\u8CC7\u6E90\u5225\u306E\u5FC5\u8981\u62C5\u5F53\u4EBA\u6570\u3092\u4FDD\u3063\
  \u305F\u307E\u307E\u5916\u305B\u308B\u62C5\u5F53\u8005\u3092\u5168\u3066\u6C42\u3081\
  \u308B"
---

各担当者の受け持つ資源と各資源の必要人数を与える。同じ人の同じ資源への重複登録は一人と数える。 一人だけ外しても全資源が必要人数に届く担当者番号を返す。

## API

`removable_coverage_providers(required,providers)`。各資源番号は0始まり。

~~~cpp
#include "daily/algorithm/RemovableCoverageProviders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>r{2,1};std::vector<std::vector<std::size_t>>p{ {0},{0,1},{1} };assert((removable_coverage_providers(r,p)==std::vector<std::size_t>{2}));
}
~~~

## 正当性と計算量

資源ごとの異なる担当者の数を時刻印で数える。元から不足なら解なし。余り0の資源を持つ担当者だけが外せない。

人数 $N$、資源数 $M$、登録総数 $L$ で時間 $O(N+M+L)$、空間 $O(N+M)$。

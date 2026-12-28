---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRackLiftingThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedRackLiftingThreshold.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairedRackLiftingThreshold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRackLiftingThreshold.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t paired_rack_lifting_threshold(const\
    \ std::vector<std::vector<std::uint32_t>> &r) {\n    std::map<std::uint32_t, unsigned>\
    \ f;\n    std::uint32_t hi = 0;\n    for (auto &v : r)\n        for (auto x :\
    \ v) {\n            if (!x || ++f[x] > 2)\n                throw std::invalid_argument(\"\
    weight multiplicity\");\n            hi = std::max(hi, x);\n        }\n    for\
    \ (auto [x, c] : f) {\n        (void)x;\n        if (c != 2)\n            throw\
    \ std::invalid_argument(\"weight multiplicity\");\n    }\n    auto good = [&](auto\
    \ t) {\n        for (auto &v : r) {\n            std::uint32_t prev = 0;\n   \
    \         for (auto x : v)\n                if (x > t) {\n                   \
    \ if (!prev)\n                        prev = x;\n                    else if (prev\
    \ != x)\n                        return false;\n                    else\n   \
    \                     prev = 0;\n                }\n            if (prev)\n  \
    \              return false;\n        }\n        return true;\n    };\n    std::uint32_t\
    \ lo = 0;\n    while (lo < hi) {\n        auto m = lo + (hi - lo) / 2;\n     \
    \   if (good(m))\n            hi = m;\n        else\n            lo = m + 1;\n\
    \    }\n    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedRackLiftingThreshold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRackLiftingThreshold.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t paired_rack_lifting_threshold(const\
    \ std::vector<std::vector<std::uint32_t>> &r) {\n    std::map<std::uint32_t, unsigned>\
    \ f;\n    std::uint32_t hi = 0;\n    for (auto &v : r)\n        for (auto x :\
    \ v) {\n            if (!x || ++f[x] > 2)\n                throw std::invalid_argument(\"\
    weight multiplicity\");\n            hi = std::max(hi, x);\n        }\n    for\
    \ (auto [x, c] : f) {\n        (void)x;\n        if (c != 2)\n            throw\
    \ std::invalid_argument(\"weight multiplicity\");\n    }\n    auto good = [&](auto\
    \ t) {\n        for (auto &v : r) {\n            std::uint32_t prev = 0;\n   \
    \         for (auto x : v)\n                if (x > t) {\n                   \
    \ if (!prev)\n                        prev = x;\n                    else if (prev\
    \ != x)\n                        return false;\n                    else\n   \
    \                     prev = 0;\n                }\n            if (prev)\n  \
    \              return false;\n        }\n        return true;\n    };\n    std::uint32_t\
    \ lo = 0;\n    while (lo < hi) {\n        auto m = lo + (hi - lo) / 2;\n     \
    \   if (good(m))\n            hi = m;\n        else\n            lo = m + 1;\n\
    \    }\n    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairedRackLiftingThreshold.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedRackLiftingThreshold.hpp
layout: document
title: "\u540C\u91CD\u91CF\u3092\u540C\u3058\u68DA\u306E\u96A3\u540C\u58EB\u306B\u3059\
  \u308B\u305F\u3081\u3001\u6301\u3061\u4E0A\u3052\u308B\u6700\u5927\u91CD\u91CF\u3092\
  \u6700\u5C0F\u5316\u3059\u308B"
---

各重量の物が二個ずつ複数の棚にある。棚での前後順を保つ横移動は無料、持ち上げた物は任意の棚・位置へ移せる。 全ての同重量ペアを隣接させる最小の持ち上げ上限を返す。

## API

`paired_rack_lifting_threshold(racks)`。各重量は正で総数が二個ちょうど。

~~~cpp
#include "daily/algorithm/PairedRackLiftingThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>r{ {2,1,2},{1} };assert(paired_rack_lifting_threshold(r)==1);
}
~~~

## 正当性と計算量

軽い物を全て除くと、重い物の棚と相対順は不変。その列が全て隣接同重ペアなら軽い物は各棚末尾へペアで置ける。持ち上げ可能重量について単調なので二分探索する。

品総数 $N$、棚数 $R$、最大重量 $V$ に対して時間 $O(N\log(N+2)+(N+R)\log(V+2))$、空間 $O(N)$。

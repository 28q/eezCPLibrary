---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeIngredientApproval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeIngredientApproval.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeIngredientApproval.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeIngredientApproval.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <set>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ThreeIngredientMix {\n    std::size_t accepted;\n    std::array<std::uint32_t,\
    \ 3> amounts;\n};\ninline ThreeIngredientMix three_ingredient_approval(std::uint32_t\
    \ budget,\n                                                    std::span<const\
    \ std::array<std::uint32_t, 3>> req) {\n    using U = std::uint64_t;\n    std::set<std::uint32_t>\
    \ first{0};\n    for (auto a : req)\n        if (U(a[0]) + a[1] + a[2] <= budget)\n\
    \            first.insert(a[0]);\n    ThreeIngredientMix best{0, {0, 0, budget}};\n\
    \    for (auto x : first) {\n        std::vector<std::pair<U, int>> ev;\n    \
    \    for (auto a : req)\n            if (a[0] <= x && U(x) + a[1] + a[2] <= budget)\
    \ {\n                ev.emplace_back(a[1], 1);\n                ev.emplace_back(U(budget)\
    \ - x - a[2] + 1, -1);\n            }\n        std::sort(ev.begin(), ev.end());\n\
    \        std::int64_t live = 0;\n        for (std::size_t i = 0; i < ev.size();)\
    \ {\n            auto y = ev[i].first;\n            do {\n                live\
    \ += ev[i++].second;\n            } while (i < ev.size() && ev[i].first == y);\n\
    \            if (static_cast<std::size_t>(live) > best.accepted)\n           \
    \     best = {static_cast<std::size_t>(live),\n                        {x, static_cast<std::uint32_t>(y),\
    \ static_cast<std::uint32_t>(budget - x - y)}};\n        }\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeIngredientApproval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeIngredientApproval.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <set>\n#include <span>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ThreeIngredientMix {\n    std::size_t accepted;\n    std::array<std::uint32_t,\
    \ 3> amounts;\n};\ninline ThreeIngredientMix three_ingredient_approval(std::uint32_t\
    \ budget,\n                                                    std::span<const\
    \ std::array<std::uint32_t, 3>> req) {\n    using U = std::uint64_t;\n    std::set<std::uint32_t>\
    \ first{0};\n    for (auto a : req)\n        if (U(a[0]) + a[1] + a[2] <= budget)\n\
    \            first.insert(a[0]);\n    ThreeIngredientMix best{0, {0, 0, budget}};\n\
    \    for (auto x : first) {\n        std::vector<std::pair<U, int>> ev;\n    \
    \    for (auto a : req)\n            if (a[0] <= x && U(x) + a[1] + a[2] <= budget)\
    \ {\n                ev.emplace_back(a[1], 1);\n                ev.emplace_back(U(budget)\
    \ - x - a[2] + 1, -1);\n            }\n        std::sort(ev.begin(), ev.end());\n\
    \        std::int64_t live = 0;\n        for (std::size_t i = 0; i < ev.size();)\
    \ {\n            auto y = ev[i].first;\n            do {\n                live\
    \ += ev[i++].second;\n            } while (i < ev.size() && ev[i].first == y);\n\
    \            if (static_cast<std::size_t>(live) > best.accepted)\n           \
    \     best = {static_cast<std::size_t>(live),\n                        {x, static_cast<std::uint32_t>(y),\
    \ static_cast<std::uint32_t>(budget - x - y)}};\n        }\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeIngredientApproval.hpp
  requiredBy:
  - tests/multiset_expansion_19_samples.cpp
  - tests/multiset_expansion_19.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeIngredientApproval.hpp
layout: document
title: "\u4E09\u6210\u5206\u306E\u7DCF\u91CF\u3092\u56FA\u5B9A\u3057\u3001\u3059\u3079\
  \u3066\u306E\u6700\u4F4E\u914D\u5408\u91CF\u3092\u6E80\u305F\u3059\u6CE8\u6587\u6570\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

総量 $B$ の整数単位を三成分に配分する。客ごとに三成分それぞれの最低必要量があり、三つとも満たすと承認する。 最大承認人数と最適な配合を一つ返す。

## API

`three_ingredient_approval(budget,minimums)`。各量は32ビット非負整数。不可能な注文は無視し、空なら任意配合。

~~~cpp
#include "daily/algorithm/ThreeIngredientApproval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {2,1,0},{1,1,1},{0,3,1} }; auto z=three_ingredient_approval(4,a); assert(z.accepted==2);
}
~~~

## 正当性と計算量

第一成分は、満たす客の第一要求の最大値まで下げ、余りを第三に回してよい。第一成分 $a$ を固定すると、客 $i$ の第二成分の許容範囲は整数区間 $[b_i,B-a-c_i]$。第三は残りで決まる。区間端を走査して重なりの最大値を取る。

客数 $N$、第一要求の異なる件数 $A$ に対し時間 $O((A+1)N\log N)$、空間 $O(N)$。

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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePowerWeightDivisions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePowerWeightDivisions.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreePowerWeightDivisions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePowerWeightDivisions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct WeightDivisionPlan {\n    unsigned\
    \ added;\n    std::array<unsigned, 3> initial, padding;\n};\ninline WeightDivisionPlan\
    \ three_power_weight_divisions(std::span<const std::int32_t> weights) {\n    if\
    \ (weights.size() > 500000)\n        throw std::length_error(\"weight classes\"\
    );\n    std::vector<std::int32_t> a(weights.begin(), weights.end());\n    std::sort(a.begin(),\
    \ a.end());\n    unsigned n = static_cast<unsigned>(a.size());\n    std::vector<unsigned>\
    \ s{0};\n    for (unsigned j = 0; j < n; ++j)\n        if (j + 1 == n || a[j]\
    \ != a[j + 1])\n            s.push_back(j + 1);\n    auto up = [](unsigned k)\
    \ { return std::bit_ceil(std::max(k, 1u)); };\n    WeightDivisionPlan z{std::numeric_limits<unsigned>::max(),\
    \ {}, {}};\n    for (unsigned cap = 1; cap <= up(n); cap *= 2) {\n        std::size_t\
    \ r = 0;\n        for (std::size_t l = 0; l < s.size(); ++l) {\n            r\
    \ = std::max(r, l);\n            while (r + 1 < s.size() && s[r + 1] - s[l] <=\
    \ cap)\n                ++r;\n            std::array<unsigned, 3> v{s[l], s[r]\
    \ - s[l], n - s[r]}, p{};\n            unsigned sum = 0;\n            for (unsigned\
    \ h = 0; h < 3; ++h) {\n                p[h] = up(v[h]) - v[h];\n            \
    \    sum += p[h];\n            }\n            if (sum < z.added)\n           \
    \     z = {sum, v, p};\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePowerWeightDivisions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePowerWeightDivisions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct WeightDivisionPlan {\n    unsigned\
    \ added;\n    std::array<unsigned, 3> initial, padding;\n};\ninline WeightDivisionPlan\
    \ three_power_weight_divisions(std::span<const std::int32_t> weights) {\n    if\
    \ (weights.size() > 500000)\n        throw std::length_error(\"weight classes\"\
    );\n    std::vector<std::int32_t> a(weights.begin(), weights.end());\n    std::sort(a.begin(),\
    \ a.end());\n    unsigned n = static_cast<unsigned>(a.size());\n    std::vector<unsigned>\
    \ s{0};\n    for (unsigned j = 0; j < n; ++j)\n        if (j + 1 == n || a[j]\
    \ != a[j + 1])\n            s.push_back(j + 1);\n    auto up = [](unsigned k)\
    \ { return std::bit_ceil(std::max(k, 1u)); };\n    WeightDivisionPlan z{std::numeric_limits<unsigned>::max(),\
    \ {}, {}};\n    for (unsigned cap = 1; cap <= up(n); cap *= 2) {\n        std::size_t\
    \ r = 0;\n        for (std::size_t l = 0; l < s.size(); ++l) {\n            r\
    \ = std::max(r, l);\n            while (r + 1 < s.size() && s[r + 1] - s[l] <=\
    \ cap)\n                ++r;\n            std::array<unsigned, 3> v{s[l], s[r]\
    \ - s[l], n - s[r]}, p{};\n            unsigned sum = 0;\n            for (unsigned\
    \ h = 0; h < 3; ++h) {\n                p[h] = up(v[h]) - v[h];\n            \
    \    sum += p[h];\n            }\n            if (sum < z.added)\n           \
    \     z = {sum, v, p};\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreePowerWeightDivisions.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreePowerWeightDivisions.hpp
layout: document
title: "\u540C\u3058\u91CD\u3055\u3092\u5206\u3051\u305A\u306B\u4E09\u968E\u7D1A\u3078\
  \u5206\u3051\u3001\u5168\u968E\u7D1A\u306E\u4EBA\u6570\u3092\u4E8C\u51AA\u306B\u3059\
  \u308B\u8FFD\u52A0\u4EBA\u6570\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

重さで整列した参加者を二つの境界で三階級に分ける。同じ重さの人は同じ階級に入り、空の階級も許す。各階級に新しい人を補充し、最終人数を正の二冪にする。 最少追加人数と各階級の元人数・追加人数を返す。

## API

`three_power_weight_divisions(weights)`。整数の重さ、50万人以下。追加した人には好きな階級に合う重さを選べる。

~~~cpp
#include "daily/algorithm/ThreePowerWeightDivisions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{3,1,2,1};assert(three_power_weight_divisions(a).added==0);
}
~~~

## 正当性と計算量

切れ目は種類ごとの累積人数上だけを選べる。中央階級の目標二冪を固定し、左境界ごとにその人数以下で最も右の境界まで取ると、中央の補充後人数は増えず右階級は小さくなる。左右境界はともに単調に動かせる。空でも目標は1人。

人数 $N$、種類数 $D$ に対し時間 $O(N\log N+D\log(N+2))$、空間 $O(N)$。

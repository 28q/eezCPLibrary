---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PassingCourseHourAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassingCourseHourAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/PassingCourseHourAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PassingCourseHourAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PassingCoursePlan {\n    std::int64_t marks;\n\
    \    std::vector<unsigned> hours;\n};\ninline std::optional<PassingCoursePlan>\n\
    passing_course_hour_allocation(std::span<const std::vector<std::int32_t>> grades,\
    \ unsigned hours,\n                               std::int32_t pass = 5) {\n \
    \   using S = std::int64_t;\n    if (grades.size() > 100 || hours > 500)\n   \
    \     throw std::length_error(\"course DP\");\n    const auto bad = std::numeric_limits<S>::min();\n\
    \    std::vector<S> d(hours + 1, bad);\n    d[0] = 0;\n    std::vector<std::vector<unsigned>>\
    \ back(grades.size(), std::vector<unsigned>(hours + 1));\n    for (std::size_t\
    \ i = 0; i < grades.size(); ++i) {\n        std::vector<S> e(hours + 1, bad);\n\
    \        for (unsigned t = 0; t <= hours; ++t)\n            if (d[t] != bad)\n\
    \                for (unsigned h = 1; h <= hours - t && h <= grades[i].size();\
    \ ++h) {\n                    auto v = grades[i][h - 1];\n                   \
    \ if (v >= pass && d[t] + v > e[t + h]) {\n                        e[t + h] =\
    \ d[t] + v;\n                        back[i][t + h] = h;\n                   \
    \ }\n                }\n        d.swap(e);\n    }\n    auto it = std::max_element(d.begin(),\
    \ d.end());\n    if (*it == bad)\n        return std::nullopt;\n    auto t = static_cast<unsigned>(it\
    \ - d.begin());\n    PassingCoursePlan z{*it, std::vector<unsigned>(grades.size())};\n\
    \    for (auto i = grades.size(); i--;) {\n        auto h = back[i][t];\n    \
    \    z.hours[i] = h;\n        t -= h;\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassingCourseHourAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PassingCourseHourAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PassingCoursePlan {\n    std::int64_t marks;\n\
    \    std::vector<unsigned> hours;\n};\ninline std::optional<PassingCoursePlan>\n\
    passing_course_hour_allocation(std::span<const std::vector<std::int32_t>> grades,\
    \ unsigned hours,\n                               std::int32_t pass = 5) {\n \
    \   using S = std::int64_t;\n    if (grades.size() > 100 || hours > 500)\n   \
    \     throw std::length_error(\"course DP\");\n    const auto bad = std::numeric_limits<S>::min();\n\
    \    std::vector<S> d(hours + 1, bad);\n    d[0] = 0;\n    std::vector<std::vector<unsigned>>\
    \ back(grades.size(), std::vector<unsigned>(hours + 1));\n    for (std::size_t\
    \ i = 0; i < grades.size(); ++i) {\n        std::vector<S> e(hours + 1, bad);\n\
    \        for (unsigned t = 0; t <= hours; ++t)\n            if (d[t] != bad)\n\
    \                for (unsigned h = 1; h <= hours - t && h <= grades[i].size();\
    \ ++h) {\n                    auto v = grades[i][h - 1];\n                   \
    \ if (v >= pass && d[t] + v > e[t + h]) {\n                        e[t + h] =\
    \ d[t] + v;\n                        back[i][t + h] = h;\n                   \
    \ }\n                }\n        d.swap(e);\n    }\n    auto it = std::max_element(d.begin(),\
    \ d.end());\n    if (*it == bad)\n        return std::nullopt;\n    auto t = static_cast<unsigned>(it\
    \ - d.begin());\n    PassingCoursePlan z{*it, std::vector<unsigned>(grades.size())};\n\
    \    for (auto i = grades.size(); i--;) {\n        auto h = back[i][t];\n    \
    \    z.hours[i] = h;\n        t -= h;\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PassingCourseHourAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PassingCourseHourAllocation.hpp
layout: document
title: "\u5168\u79D1\u76EE\u3092\u5408\u683C\u3055\u305B\u305F\u4E0A\u3067\u3001\u7DCF\
  \u52C9\u5F37\u6642\u9593\u306E\u7BC4\u56F2\u5185\u3067\u5F97\u70B9\u548C\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

各科目について、1時間以上の各勉強時間に対応する得点と、全体で使える時間が与えられる。 各科目で最低点以上を取り、得点和が最大となる配分とその和を返す。無理なら解なし。

## API

`passing_course_hour_allocation(grades,hours,pass=5)`。科目数100以下、時間500以下。得点は符号付き32ビットで単調性不要、余り時間は使わなくてよい。

~~~cpp
#include "daily/algorithm/PassingCourseHourAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {5,9},{6,7} }; auto z=passing_course_hour_allocation(a,3); assert(z->marks==15 && z->hours[0]==2);
}
~~~

## 正当性と計算量

処理した科目数と使用時間を固定すると残りの配分に影響するのはこれまでの最大得点だけ。次の科目では合格できる時間だけを全て試し、最適遷移を保存して使った時間を復元する。

科目数 $N$、予算 $H$ で時間 $O(NH^2)$、空間 $O(NH)$。

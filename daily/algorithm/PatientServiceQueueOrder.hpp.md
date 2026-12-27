---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PatientServiceQueueOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PatientServiceQueueOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/PatientServiceQueueOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PatientServiceQueueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PatientQueuePlan {\n    std::size_t satisfied;\n    std::vector<std::size_t>\
    \ order;\n};\ninline PatientQueuePlan patient_service_queue_order(std::span<const\
    \ std::uint32_t> times) {\n    if (times.size() > 1000000)\n        throw std::length_error(\"\
    queue\");\n    std::vector<std::size_t> p(times.size()), rest;\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto x, auto\
    \ y) { return times[x] < times[y]; });\n    PatientQueuePlan z{0, {}};\n    std::uint64_t\
    \ wait = 0;\n    for (auto i : p)\n        if (wait <= times[i]) {\n         \
    \   wait += times[i];\n            z.order.push_back(i);\n        } else\n   \
    \         rest.push_back(i);\n    z.satisfied = z.order.size();\n    z.order.insert(z.order.end(),\
    \ rest.begin(), rest.end());\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PatientServiceQueueOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PatientServiceQueueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PatientQueuePlan {\n    std::size_t satisfied;\n    std::vector<std::size_t>\
    \ order;\n};\ninline PatientQueuePlan patient_service_queue_order(std::span<const\
    \ std::uint32_t> times) {\n    if (times.size() > 1000000)\n        throw std::length_error(\"\
    queue\");\n    std::vector<std::size_t> p(times.size()), rest;\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto x, auto\
    \ y) { return times[x] < times[y]; });\n    PatientQueuePlan z{0, {}};\n    std::uint64_t\
    \ wait = 0;\n    for (auto i : p)\n        if (wait <= times[i]) {\n         \
    \   wait += times[i];\n            z.order.push_back(i);\n        } else\n   \
    \         rest.push_back(i);\n    z.satisfied = z.order.size();\n    z.order.insert(z.order.end(),\
    \ rest.begin(), rest.end());\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PatientServiceQueueOrder.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PatientServiceQueueOrder.hpp
layout: document
title: "\u5F85\u3061\u6642\u9593\u304C\u672C\u4EBA\u306E\u51E6\u7406\u6642\u9593\u4EE5\
  \u4E0B\u306B\u306A\u308B\u5BA2\u3092\u6700\u3082\u591A\u304F\u3059\u308B\u4E26\u3073\
  \u9806\u3092\u4F5C\u308B"
---

各客の非負の処理時間があり、全員を一列に自由に並べ替える。列の先頭から一人ずつ連続処理する。 待ち時間が処理時間以下になる人数の最大値と、その人数を達成する全員の順序を返す。

## API

`patient_service_queue_order(times)`。非負32ビット、件数100万以下。順序は0始まりの客番号。

~~~cpp
#include "daily/algorithm/PatientServiceQueueOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{15,2,1,5,3};assert(patient_service_queue_order(a).satisfied==4);
}
~~~

## 正当性と計算量

条件を満たさない客は後ろに送ってよい。満たす客だけを並べた列は、前により長い所要時間があると後者が満たせなくなるため、短い順にできる。次に入れられる最短客を選ぶと、同人数を選ぶ他の列よりも待ち時間が増えず、次の選択を妨げない。

時間 $O(N\log N)$、空間 $O(N)$。

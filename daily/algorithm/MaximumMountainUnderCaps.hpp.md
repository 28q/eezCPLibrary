---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMountainUnderCaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMountainUnderCaps.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumMountainUnderCaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMountainUnderCaps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CappedMountainPlan {\n    std::size_t peak;\n\
    \    std::uint64_t decreases;\n    std::vector<int> result;\n};\n// Lower entries,\
    \ minimizing total units, until the profile is weakly rising then weakly falling.\n\
    inline CappedMountainPlan maximum_mountain_under_caps(std::span<const int> p)\
    \ {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n      \
    \  throw std::length_error(\"mountain length\");\n    if (p.empty())\n       \
    \ return {0, 0, {}};\n    const int n = int(p.size());\n    std::vector<std::int64_t>\
    \ a(n), b(n);\n    std::vector<int> st;\n    for (int i = 0; i < n; ++i) {\n \
    \       while (!st.empty() && p[st.back()] >= p[i])\n            st.pop_back();\n\
    \        const int j = st.empty() ? -1 : st.back();\n        a[i] = (j < 0 ? 0\
    \ : a[j]) + std::int64_t(p[i]) * (i - j);\n        st.push_back(i);\n    }\n \
    \   st.clear();\n    for (int i = n - 1; i >= 0; --i) {\n        while (!st.empty()\
    \ && p[st.back()] >= p[i])\n            st.pop_back();\n        const int j =\
    \ st.empty() ? n : st.back();\n        b[i] = (j == n ? 0 : b[j]) + std::int64_t(p[i])\
    \ * (j - i);\n        st.push_back(i);\n    }\n    int best = 0;\n    for (int\
    \ i = 1; i < n; ++i)\n        if (a[i] - p[i] + b[i] > a[best] - p[best] + b[best])\n\
    \            best = i;\n    CappedMountainPlan out{std::size_t(best), 0, {p.begin(),\
    \ p.end()}};\n    for (int i = best; i > 0; --i)\n        out.result[i - 1] =\
    \ std::min(out.result[i - 1], out.result[i]);\n    for (int i = best + 1; i <\
    \ n; ++i)\n        out.result[i] = std::min(out.result[i], out.result[i - 1]);\n\
    \    for (int i = 0; i < n; ++i)\n        out.decreases += std::uint64_t(std::int64_t(p[i])\
    \ - out.result[i]);\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumMountainUnderCaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMountainUnderCaps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CappedMountainPlan {\n    std::size_t peak;\n\
    \    std::uint64_t decreases;\n    std::vector<int> result;\n};\n// Lower entries,\
    \ minimizing total units, until the profile is weakly rising then weakly falling.\n\
    inline CappedMountainPlan maximum_mountain_under_caps(std::span<const int> p)\
    \ {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n      \
    \  throw std::length_error(\"mountain length\");\n    if (p.empty())\n       \
    \ return {0, 0, {}};\n    const int n = int(p.size());\n    std::vector<std::int64_t>\
    \ a(n), b(n);\n    std::vector<int> st;\n    for (int i = 0; i < n; ++i) {\n \
    \       while (!st.empty() && p[st.back()] >= p[i])\n            st.pop_back();\n\
    \        const int j = st.empty() ? -1 : st.back();\n        a[i] = (j < 0 ? 0\
    \ : a[j]) + std::int64_t(p[i]) * (i - j);\n        st.push_back(i);\n    }\n \
    \   st.clear();\n    for (int i = n - 1; i >= 0; --i) {\n        while (!st.empty()\
    \ && p[st.back()] >= p[i])\n            st.pop_back();\n        const int j =\
    \ st.empty() ? n : st.back();\n        b[i] = (j == n ? 0 : b[j]) + std::int64_t(p[i])\
    \ * (j - i);\n        st.push_back(i);\n    }\n    int best = 0;\n    for (int\
    \ i = 1; i < n; ++i)\n        if (a[i] - p[i] + b[i] > a[best] - p[best] + b[best])\n\
    \            best = i;\n    CappedMountainPlan out{std::size_t(best), 0, {p.begin(),\
    \ p.end()}};\n    for (int i = best; i > 0; --i)\n        out.result[i - 1] =\
    \ std::min(out.result[i - 1], out.result[i]);\n    for (int i = best + 1; i <\
    \ n; ++i)\n        out.result[i] = std::min(out.result[i], out.result[i - 1]);\n\
    \    for (int i = 0; i < n; ++i)\n        out.decreases += std::uint64_t(std::int64_t(p[i])\
    \ - out.result[i]);\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumMountainUnderCaps.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumMountainUnderCaps.hpp
layout: document
title: "\u5358\u4F4D\u6E1B\u7B97\u3067\u5C71\u578B\u306B\u76F4\u3059\u7DCF\u624B\u6570\
  \u3092\u6700\u5C0F\u5316\u3059\u308B"
---

整数列の一要素を 1 減らす操作で、非減少の後に非増加となる列を作る。 最小減少量、山頂、完成列。

## API

`eez::daily::maximum_mountain_under_caps(p)`

同じ高さの連続、負値、端が山頂の場合を含む。空列の peak=0 は番兵。N≤INT_MAX。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumMountainUnderCaps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{5,3,4,1,1};
    auto a=maximum_mountain_under_caps(p);
    assert(a.decreases==1 && a.result[2]==3);
}
~~~

## 成立する理由

山頂を決めると、左右へ順に、前地点と元高さの小さい方まで下げた形が各点で最も高い。左側総和は山頂で終わる全区間の最小値の和、右側も同様。直前のより低い高さを単調スタックで探して、全山頂の左右総和を償却定数で計算する。

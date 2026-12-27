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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RenewableActivityEnergy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RenewableActivityEnergy.hpp
  bundledCode: "#line 2 \"daily/algorithm/RenewableActivityEnergy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RenewableActivityEnergy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RenewableEnergyPlan {\n    std::uint64_t value;\n    std::vector<std::uint32_t>\
    \ spent;\n};\ninline RenewableEnergyPlan renewable_activity_energy(std::uint32_t\
    \ cap, std::uint32_t recovery,\n                                             \
    \        std::span<const std::uint32_t> v) {\n    using U = std::uint64_t;\n \
    \   std::size_t n = v.size();\n    if (n > 1000000)\n        throw std::length_error(\"\
    activity count\");\n    std::vector<std::size_t> next(n, n), st;\n    for (std::size_t\
    \ i = n; i-- > 0;) {\n        while (!st.empty() && v[st.back()] <= v[i])\n  \
    \          st.pop_back();\n        if (!st.empty())\n            next[i] = st.back();\n\
    \        st.push_back(i);\n    }\n    RenewableEnergyPlan z{0, std::vector<std::uint32_t>(n)};\n\
    \    U available = cap;\n    for (std::size_t i = 0; i < n; ++i) {\n        U\
    \ keep = next[i] == n ? 0 : cap - std::min<U>(cap, U(recovery) * (next[i] - i));\n\
    \        U use = available - std::min(available, keep), gain = use * v[i];\n \
    \       if (gain > std::numeric_limits<U>::max() - z.value)\n            throw\
    \ std::overflow_error(\"energy objective\");\n        z.value += gain;\n     \
    \   z.spent[i] = static_cast<std::uint32_t>(use);\n        available = std::min<U>(cap,\
    \ available - use + recovery);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RenewableActivityEnergy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RenewableActivityEnergy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RenewableEnergyPlan {\n    std::uint64_t value;\n    std::vector<std::uint32_t>\
    \ spent;\n};\ninline RenewableEnergyPlan renewable_activity_energy(std::uint32_t\
    \ cap, std::uint32_t recovery,\n                                             \
    \        std::span<const std::uint32_t> v) {\n    using U = std::uint64_t;\n \
    \   std::size_t n = v.size();\n    if (n > 1000000)\n        throw std::length_error(\"\
    activity count\");\n    std::vector<std::size_t> next(n, n), st;\n    for (std::size_t\
    \ i = n; i-- > 0;) {\n        while (!st.empty() && v[st.back()] <= v[i])\n  \
    \          st.pop_back();\n        if (!st.empty())\n            next[i] = st.back();\n\
    \        st.push_back(i);\n    }\n    RenewableEnergyPlan z{0, std::vector<std::uint32_t>(n)};\n\
    \    U available = cap;\n    for (std::size_t i = 0; i < n; ++i) {\n        U\
    \ keep = next[i] == n ? 0 : cap - std::min<U>(cap, U(recovery) * (next[i] - i));\n\
    \        U use = available - std::min(available, keep), gain = use * v[i];\n \
    \       if (gain > std::numeric_limits<U>::max() - z.value)\n            throw\
    \ std::overflow_error(\"energy objective\");\n        z.value += gain;\n     \
    \   z.spent[i] = static_cast<std::uint32_t>(use);\n        available = std::min<U>(cap,\
    \ available - use + recovery);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RenewableActivityEnergy.hpp
  requiredBy:
  - tests/multiset_expansion_19_samples.cpp
  - tests/multiset_expansion_19.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RenewableActivityEnergy.hpp
layout: document
title: "\u56DE\u5FA9\u91CF\u3068\u5BB9\u91CF\u306E\u3042\u308B\u30A8\u30CD\u30EB\u30AE\
  \u30FC\u3092\u56FA\u5B9A\u9806\u306E\u4ED5\u4E8B\u306B\u914D\u5206\u3057\u8A55\u4FA1\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

容量 $E$ で満充電から始める。仕事 $i$ にエネルギーを任意の整数単位使うと単位あたり $v_i$ を得て、終了後に容量を超えない範囲で $R$ 回復する。 最大評価と各仕事で使う整数エネルギーを返す。

## API

`renewable_activity_energy(capacity,recovery,values)`。容量・回復・単価は非負32ビット、仕事100万件以下。最大評価が64ビット超なら例外。

~~~cpp
#include "daily/algorithm/RenewableActivityEnergy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,3,1}; auto z=renewable_activity_energy(5,2,a); assert(z.value==19 && z.spent[1]==5);
}
~~~

## 正当性と計算量

次に今より高い単価が現れる仕事 $j$ を単調スタックで求める。今から $j$ までに回復する分以外を残せば $j$ で満充電できる。それ以上残した一単位は、次の高単価までに捨てるか同額以下で使うため今使ってよい。逆にその量を割って低い単価で使う必要はない。先に高単価がなければ全量使う。

時間 $O(N)$、空間 $O(N)$。

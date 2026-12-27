---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PatienceLineMinimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PatienceLineMinimum.hpp
  bundledCode: "#line 2 \"daily/algorithm/PatienceLineMinimum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PatienceLineMinimum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct PatienceLinePlan{std::size_t\
    \ joined;std::vector<std::size_t> arrival;};\ninline PatienceLinePlan patience_line_minimum(std::span<const\
    \ std::uint64_t> a){\n    PatienceLinePlan out{0,std::vector<std::size_t>(a.size())};std::iota(out.arrival.begin(),out.arrival.end(),std::size_t(0));\n\
    \    std::sort(out.arrival.begin(),out.arrival.end(),[&](auto i,auto j){return\
    \ a[i]!=a[j]?a[i]>a[j]:i<j;});for(auto i:out.arrival)if(a[i]>=out.joined)++out.joined;return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PatienceLineMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PatienceLineMinimum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct PatienceLinePlan{std::size_t\
    \ joined;std::vector<std::size_t> arrival;};\ninline PatienceLinePlan patience_line_minimum(std::span<const\
    \ std::uint64_t> a){\n    PatienceLinePlan out{0,std::vector<std::size_t>(a.size())};std::iota(out.arrival.begin(),out.arrival.end(),std::size_t(0));\n\
    \    std::sort(out.arrival.begin(),out.arrival.end(),[&](auto i,auto j){return\
    \ a[i]!=a[j]?a[i]>a[j]:i<j;});for(auto i:out.arrival)if(a[i]>=out.joined)++out.joined;return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PatienceLineMinimum.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PatienceLineMinimum.hpp
layout: document
title: "\u5F85\u3066\u308B\u4EBA\u6570\u306E\u9055\u3046\u5BA2\u306E\u5230\u7740\u9806\
  \u3092\u9078\u3073\u3001\u5B9F\u969B\u306B\u4E26\u3076\u4EBA\u6570\u3092\u6700\u5C0F\
  \u5316\u3059\u308B"
---

各客は到着時に並んでいる人数が自身の上限以下なら必ず列に入り、超えていれば立ち去る。列からは誰も出ない。 到着順を任意に選べるときの最少入列人数と、それを達成する到着順を返す。

## API

`patience_line_minimum(tolerance)`。上限は非負64ビット。0始まりの元添字の到着順を返す。

~~~cpp
#include "daily/algorithm/PatienceLineMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{7,1,400,2,2}; assert(patience_line_minimum(a).joined==3);
}
~~~

## 正当性と計算量

許容人数の大きい順に並べると、最初の拒否以降は誰も加わらない。この順で $m$ 人が入ったなら、上限が少なくとも $m-1$ の人が $m$ 人以上いる。どの順でも最終人数が $m-1$ 以下なら彼らは全員入ってしまうので矛盾する。

時間 $O(N\log N)$、空間 $O(N)$。

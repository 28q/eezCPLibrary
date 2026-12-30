---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeOneOrTwoDisposals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExtremeOneOrTwoDisposals.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExtremeOneOrTwoDisposals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeOneOrTwoDisposals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExtremeDisposal{std::int64_t retained;std::size_t\
    \ doubles;};\ninline std::optional<ExtremeDisposal> extreme_one_two_disposals(std::span<const\
    \ std::int32_t> values,std::size_t k){\n    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"item count\");\n    auto n=values.size();if(k>n)return std::nullopt;std::vector<std::int32_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::int64_t>\
    \ s(n+1);\n    for(std::size_t i=0;i<n;++i)s[i+1]=s[i]+a[i];\n    ExtremeDisposal\
    \ best{s[n-k],0};for(std::size_t t=1;t<=std::min(n-k,k);++t){auto v=s[n-k+t]-s[2*t];if(v>best.retained)best={v,t};}return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExtremeOneOrTwoDisposals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeOneOrTwoDisposals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExtremeDisposal{std::int64_t retained;std::size_t\
    \ doubles;};\ninline std::optional<ExtremeDisposal> extreme_one_two_disposals(std::span<const\
    \ std::int32_t> values,std::size_t k){\n    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"item count\");\n    auto n=values.size();if(k>n)return std::nullopt;std::vector<std::int32_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::int64_t>\
    \ s(n+1);\n    for(std::size_t i=0;i<n;++i)s[i+1]=s[i]+a[i];\n    ExtremeDisposal\
    \ best{s[n-k],0};for(std::size_t t=1;t<=std::min(n-k,k);++t){auto v=s[n-k+t]-s[2*t];if(v>best.retained)best={v,t};}return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExtremeOneOrTwoDisposals.hpp
  requiredBy:
  - tests/multiset_expansion_10_samples.cpp
  - tests/multiset_expansion_10.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExtremeOneOrTwoDisposals.hpp
layout: document
title: "\u6700\u5C0F\u4E8C\u8981\u7D20\u307E\u305F\u306F\u6700\u5927\u4E00\u8981\u7D20\
  \u3092 K \u56DE\u524A\u9664\u3059\u308B\u6B8B\u5B58\u548C\u6700\u5927\u5316"
---

整数の袋から、現在最小の二品を一緒に取り除くか、最大の一品を取り除く手をちょうど $K$ 回行う。 残る総和の最大値と二品除去の回数を返す。

## API

`extreme_one_two_disposals(a,k)`。符号付き32ビット値、品数は32ビット以内。空にすることも許す。$K>N$ は不可能として `nullopt`。

~~~cpp
#include "daily/algorithm/ExtremeOneOrTwoDisposals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,4,8,10}; auto v=extreme_one_two_disposals(a,2); assert(v && v->retained==12 && v->doubles==1);
}
~~~

## 正当性と計算量

二品除去が $t$ 回で全体から $K+t$ 品以内を取る限り、順番によらず下位 $2t$ 個と上位 $K-t$ 個がなくなる。逆に条件を満たす $t$ はどの順でも実行可能。両側を除いた範囲和を累積和で比較する。

時間 $O(N\log N)$、空間 $O(N)$。

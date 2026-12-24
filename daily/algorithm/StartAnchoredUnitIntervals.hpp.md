---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StartAnchoredUnitIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StartAnchoredUnitIntervals.hpp
  bundledCode: "#line 2 \"daily/algorithm/StartAnchoredUnitIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StartAnchoredUnitIntervals.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StartAnchoredUnitAnswer { std::int64_t moves; std::vector<std::int64_t>\
    \ times; };\n// At i, the only available stroke increments [i,end[i]); end[i]==i\
    \ disables it.\ninline std::optional<StartAnchoredUnitAnswer> start_anchored_unit_intervals(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ end) {\n    const auto n=p.size();\n    if (n!=q.size() || n!=end.size()) return\
    \ std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max())) throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::int64_t> expires(n+1);\n\
    \    StartAnchoredUnitAnswer ans{0,std::vector<std::int64_t>(n)};\n    std::int64_t\
    \ active=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (end[i]<int(i) ||\
    \ std::size_t(end[i])>n) return std::nullopt;\n        active-=expires[i];\n \
    \       const auto x=std::int64_t(q[i])-p[i]-active;\n        if (x<0 || (x &&\
    \ end[i]==int(i))) return std::nullopt;\n        ans.times[i]=x; ans.moves+=x;\
    \ active+=x; expires[std::size_t(end[i])]+=x;\n    }\n    return ans;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StartAnchoredUnitIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StartAnchoredUnitIntervals.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StartAnchoredUnitAnswer { std::int64_t moves; std::vector<std::int64_t>\
    \ times; };\n// At i, the only available stroke increments [i,end[i]); end[i]==i\
    \ disables it.\ninline std::optional<StartAnchoredUnitAnswer> start_anchored_unit_intervals(\n\
    \        std::span<const int> p, std::span<const int> q, std::span<const int>\
    \ end) {\n    const auto n=p.size();\n    if (n!=q.size() || n!=end.size()) return\
    \ std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max())) throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::int64_t> expires(n+1);\n\
    \    StartAnchoredUnitAnswer ans{0,std::vector<std::int64_t>(n)};\n    std::int64_t\
    \ active=0;\n    for (std::size_t i=0;i<n;++i) {\n        if (end[i]<int(i) ||\
    \ std::size_t(end[i])>n) return std::nullopt;\n        active-=expires[i];\n \
    \       const auto x=std::int64_t(q[i])-p[i]-active;\n        if (x<0 || (x &&\
    \ end[i]==int(i))) return std::nullopt;\n        ans.times[i]=x; ans.moves+=x;\
    \ active+=x; expires[std::size_t(end[i])]+=x;\n    }\n    return ans;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StartAnchoredUnitIntervals.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StartAnchoredUnitIntervals.hpp
layout: document
title: "\u958B\u59CB\u4F4D\u7F6E\u3054\u3068\u306B\u7D42\u70B9\u304C\u6C7A\u307E\u3063\
  \u305F\u533A\u9593\u52A0\u7B97"
---

列 $P,Q$ と各始点に対応する終点 $R_i$ に対し、区間 $[i,R_i)$ への 1 加算で一致させるための各始点の使用回数を求める。

## API

`eez::daily::start_anchored_unit_intervals(p,q,end)`

0-based 半開。end[i]==i は使用不可。全長が一致しない、不正な終点がある、または到達不能なら `std::nullopt`。times[i] は圧縮した回数であり、総回数が大きくても一手ずつ出力しない。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/StartAnchoredUnitIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,3,1}, r{2,3,3};
    auto a=start_anchored_unit_intervals(p,q,r);
    assert(a && a->moves==3 && a->times[1]==1);
}
~~~

## 成立する理由

左から走査すると、すでに始まって現在位置を覆う加算数が既知になる。不足分は始点 $i$ の区間でしか補えない。負の不足・使用不可の始点での正の不足を棄却し、終了位置に回数を予約する。各回数は強制されるので到達した解は最短。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_03.cpp
    title: tests/sequence_transforms/range_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRampWindowStamps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRampWindowStamps.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedRampWindowStamps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRampWindowStamps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RampWindowAnswer {std::int64_t moves;std::vector<std::int64_t>\
    \ times;};\nenum class RampGoal {exact,at_least};\n// Every full width-k stamp\
    \ adds [1,2,...,k] in that order.\ninline std::optional<RampWindowAnswer> fixed_ramp_window_stamps(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,RampGoal\
    \ goal=RampGoal::exact){\n    const auto n=p.size();if(q.size()!=n || !k)return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    RampWindowAnswer a{0,std::vector<std::int64_t>(n)};\n\
    \    if(k>n){for(std::size_t i=0;i<n;++i)if(goal==RampGoal::exact?p[i]!=q[i]:p[i]<q[i])return\
    \ std::nullopt;return a;}\n    std::int64_t height=0,slope=0;\n    if(goal==RampGoal::exact){\n\
    \        for(std::size_t i=0;i<n;++i){\n            if(i>=k){const auto done=a.times[i-k];height-=done*std::int64_t(k);slope-=done;}\n\
    \            height+=slope;\n            const auto need=std::int64_t(q[i])-p[i]-height;\n\
    \            if(need<0 || (need && i>n-k))return std::nullopt;\n            a.times[i]=need;a.moves+=need;height+=need;slope+=need;\n\
    \        }\n    }else{\n        for(std::size_t i=n;i--;){\n            const\
    \ auto left=i+1>=k?i+1-k:0;const auto width=std::int64_t(i-left+1);\n        \
    \    const auto need=std::int64_t(q[i])-p[i]-height;\n            if(need>0){\n\
    \                const auto count=(need+width-1)/width;a.times[left]+=count;\n\
    \                a.moves+=count;height+=width*count;slope+=count;\n          \
    \  }\n            height-=slope;slope-=a.times[i];\n        }\n    }\n    return\
    \ a;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRampWindowStamps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRampWindowStamps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RampWindowAnswer {std::int64_t moves;std::vector<std::int64_t>\
    \ times;};\nenum class RampGoal {exact,at_least};\n// Every full width-k stamp\
    \ adds [1,2,...,k] in that order.\ninline std::optional<RampWindowAnswer> fixed_ramp_window_stamps(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,RampGoal\
    \ goal=RampGoal::exact){\n    const auto n=p.size();if(q.size()!=n || !k)return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    RampWindowAnswer a{0,std::vector<std::int64_t>(n)};\n\
    \    if(k>n){for(std::size_t i=0;i<n;++i)if(goal==RampGoal::exact?p[i]!=q[i]:p[i]<q[i])return\
    \ std::nullopt;return a;}\n    std::int64_t height=0,slope=0;\n    if(goal==RampGoal::exact){\n\
    \        for(std::size_t i=0;i<n;++i){\n            if(i>=k){const auto done=a.times[i-k];height-=done*std::int64_t(k);slope-=done;}\n\
    \            height+=slope;\n            const auto need=std::int64_t(q[i])-p[i]-height;\n\
    \            if(need<0 || (need && i>n-k))return std::nullopt;\n            a.times[i]=need;a.moves+=need;height+=need;slope+=need;\n\
    \        }\n    }else{\n        for(std::size_t i=n;i--;){\n            const\
    \ auto left=i+1>=k?i+1-k:0;const auto width=std::int64_t(i-left+1);\n        \
    \    const auto need=std::int64_t(q[i])-p[i]-height;\n            if(need>0){\n\
    \                const auto count=(need+width-1)/width;a.times[left]+=count;\n\
    \                a.moves+=count;height+=width*count;slope+=count;\n          \
    \  }\n            height-=slope;slope-=a.times[i];\n        }\n    }\n    return\
    \ a;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedRampWindowStamps.hpp
  requiredBy:
  - tests/sequence_transforms/range_03.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedRampWindowStamps.hpp
layout: document
title: "\u56FA\u5B9A\u5E45\u306E\u533A\u9593\u306B 1,2,\u2026,K \u3092\u8DB3\u3059"
---

長さ K の窓に左から 1,2,…,K を足し、各位置を指定値に一致させるか、指定値以上にする。 最小回数と開始位置ごとの使用回数。

## API

`eez::daily::fixed_ramp_window_stamps(p,q,k,goal)`

既定 goal=RampGoal::exact。at_least は超過を許す。正の K が N を越えると使用できる窓はない。非正の幅・長さ違い・不能は `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedRampWindowStamps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,3,3,2};
    auto a=fixed_ramp_window_stamps(p,q,2);
    assert(a && a->moves==3);
}
~~~

## 成立する理由

一致版は左から走査すると、現在位置の不足はこの位置を始点とする窓でしか補えず、使用数が一意に決まる。以上版は右から見て、位置 $i$ を補う窓を可能な限り左から開始させる。この移動は未処理の全位置で寄与を減らさず、処理済みの右側は貪欲法が既に保証済み。必要数を切り上げて使い、窓の本数と傾きから次の寄与を更新する。

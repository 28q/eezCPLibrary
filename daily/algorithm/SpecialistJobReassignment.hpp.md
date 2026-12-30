---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpecialistJobReassignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpecialistJobReassignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/SpecialistJobReassignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SpecialistJobReassignment.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint32_t minimum_specialist_makespan(std::span<const\
    \ std::uint32_t> own){\n    if(own.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many workers\");\n    std::uint32_t lo=0,hi=0;for(auto\
    \ x:own)hi=std::max(hi,x);\n    while(lo<hi){\n        auto t=lo+(hi-lo)/2;std::uint64_t\
    \ need=0,give=0;\n        for(auto x:own){if(x>t)need+=x-t;else give+=(t-x)/2;}\n\
    \        if(give>=need)hi=t;else lo=t+1;\n    }\n    return lo;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpecialistJobReassignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SpecialistJobReassignment.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint32_t minimum_specialist_makespan(std::span<const\
    \ std::uint32_t> own){\n    if(own.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many workers\");\n    std::uint32_t lo=0,hi=0;for(auto\
    \ x:own)hi=std::max(hi,x);\n    while(lo<hi){\n        auto t=lo+(hi-lo)/2;std::uint64_t\
    \ need=0,give=0;\n        for(auto x:own){if(x>t)need+=x-t;else give+=(t-x)/2;}\n\
    \        if(give>=need)hi=t;else lo=t+1;\n    }\n    return lo;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SpecialistJobReassignment.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpecialistJobReassignment.hpp
layout: document
title: "\u6307\u5B9A\u62C5\u5F53\u8005\u3067\u306F\u51E6\u7406\u6642\u9593 1\u3001\
  \u4ED6\u3067\u306F 2 \u306E\u6700\u77ED\u4E26\u5217\u30B9\u30B1\u30B8\u30E5\u30FC\
  \u30EA\u30F3\u30B0"
---

仕事にはそれぞれ一人の専門担当者がいる。自分の仕事は 1 時間、それ以外の人の仕事は 2 時間かかり、各人は同時に一つだけ作業できる。 全仕事を終える最短時間を求める。

## API

`minimum_specialist_makespan(own)`。各人の担当件数を与え、時間は `uint32_t`。空配列なら 0。人数は32ビット範囲内。

~~~cpp
#include "daily/algorithm/SpecialistJobReassignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> own{5,0,0};
    assert(minimum_specialist_makespan(own)==3);
}
~~~

## 正当性と計算量

完了時刻 $t$ を決める。他人に任せつつ別の仕事を引き受ける人がいれば、自分の仕事を優先するよう交換でき、必要時間は増えない。自分の仕事が $t$ 件を超える人の超過分は他人が担当する必要があり、空きが $r$ 時間の人は $\lfloor r/2\rfloor$ 件まで代行できる。供給と需要の比較が必要十分。

人数 $N$、担当数最大 $A$ として時間 $O(N\log(A+2))$、追加空間 $O(1)$。

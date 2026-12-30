---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ActiveCohortRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActiveCohortRewards.hpp
  bundledCode: "#line 2 \"daily/algorithm/ActiveCohortRewards.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ActiveCohortRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> active_cohort_rewards(std::uint32_t n,std::span<const\
    \ std::uint32_t> toggles){\n    using U=std::uint64_t;if(toggles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"toggle count\");\n    std::vector<U> scores(n),start(n);std::vector<bool>\
    \ active(n);U total=0,count=0;\n    for(auto i:toggles){if(i>=n)throw std::out_of_range(\"\
    participant\");if(active[i]){scores[i]+=total-start[i];--count;}else{start[i]=total;++count;}active[i]=!active[i];total+=count;}\n\
    \    for(std::size_t i=0;i<n;++i)if(active[i])scores[i]+=total-start[i];\n   \
    \ return scores;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActiveCohortRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ActiveCohortRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> active_cohort_rewards(std::uint32_t n,std::span<const\
    \ std::uint32_t> toggles){\n    using U=std::uint64_t;if(toggles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"toggle count\");\n    std::vector<U> scores(n),start(n);std::vector<bool>\
    \ active(n);U total=0,count=0;\n    for(auto i:toggles){if(i>=n)throw std::out_of_range(\"\
    participant\");if(active[i]){scores[i]+=total-start[i];--count;}else{start[i]=total;++count;}active[i]=!active[i];total+=count;}\n\
    \    for(std::size_t i=0;i<n;++i)if(active[i])scores[i]+=total-start[i];\n   \
    \ return scores;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ActiveCohortRewards.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ActiveCohortRewards.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u306E\u6240\u5C5E\u53CD\u8EE2\u3068\u96C6\u5408\u30B5\
  \u30A4\u30BA\u306E\u4E00\u62EC\u52A0\u7B97"
---

各操作で指定位置の所属を反転し、その直後に所属する全要素へ現在の集合の要素数を加える。 全操作後の各位置の累積加算値を求める。

## API

`active_cohort_rewards(n,toggles)` は空席から開始。人は0始まり、各人の64ビット得点を返す。人数・手数は非負32ビット。

~~~cpp
#include "daily/algorithm/ActiveCohortRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{0,1,0}; auto a=active_cohort_rewards(3,t); assert((a==std::vector<std::uint64_t>{3,3,0}));
}
~~~

## 正当性と計算量

全体に配った一人当たりの点を時刻方向に累積する。入場の直前の累積点を覚えておけば、退場直前の累積点との差がこの出席期間の得点になる。最後まで出席している期間も同じ差分で閉じる。

時間 $O(N+Q)$、空間 $O(N)$。

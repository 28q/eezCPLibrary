---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FullPartialGardenScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullPartialGardenScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/FullPartialGardenScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FullPartialGardenScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t full_partial_garden_score(std::span<const\
    \ std::uint32_t> gardens,std::uint64_t extra,std::uint32_t target,std::uint32_t\
    \ full,std::uint32_t partial){\n    using U=std::uint64_t;if(!target)throw std::invalid_argument(\"\
    positive target\");if(gardens.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"garden count\");\n    std::vector<std::uint32_t> a;for(auto\
    \ v:gardens)if(v<target)a.push_back(v);std::sort(a.begin(),a.end());std::vector<U>\
    \ pref(a.size()+1);for(std::size_t i=0;i<a.size();++i)pref[i+1]=pref[i]+a[i];\n\
    \    U best=0;for(std::size_t keep=a.size();;--keep){U complete=U(gardens.size()-keep)*full,v=0;if(keep){U\
    \ hi=target-1;\n            while(v<hi){auto dif=hi-v,mid=v+dif/2+dif%2;auto count=std::size_t(std::lower_bound(a.begin(),a.begin()+std::ptrdiff_t(keep),mid)-a.begin());if(mid*count-pref[count]<=extra)v=mid;else\
    \ hi=mid-1;}}\n        U rest=v*partial;if(rest>std::numeric_limits<U>::max()-complete)throw\
    \ std::overflow_error(\"garden score\");best=std::max(best,complete+rest);if(!keep)break;U\
    \ cost=target-a[keep-1];if(cost>extra)break;extra-=cost;}\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullPartialGardenScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FullPartialGardenScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t full_partial_garden_score(std::span<const\
    \ std::uint32_t> gardens,std::uint64_t extra,std::uint32_t target,std::uint32_t\
    \ full,std::uint32_t partial){\n    using U=std::uint64_t;if(!target)throw std::invalid_argument(\"\
    positive target\");if(gardens.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"garden count\");\n    std::vector<std::uint32_t> a;for(auto\
    \ v:gardens)if(v<target)a.push_back(v);std::sort(a.begin(),a.end());std::vector<U>\
    \ pref(a.size()+1);for(std::size_t i=0;i<a.size();++i)pref[i+1]=pref[i]+a[i];\n\
    \    U best=0;for(std::size_t keep=a.size();;--keep){U complete=U(gardens.size()-keep)*full,v=0;if(keep){U\
    \ hi=target-1;\n            while(v<hi){auto dif=hi-v,mid=v+dif/2+dif%2;auto count=std::size_t(std::lower_bound(a.begin(),a.begin()+std::ptrdiff_t(keep),mid)-a.begin());if(mid*count-pref[count]<=extra)v=mid;else\
    \ hi=mid-1;}}\n        U rest=v*partial;if(rest>std::numeric_limits<U>::max()-complete)throw\
    \ std::overflow_error(\"garden score\");best=std::max(best,complete+rest);if(!keep)break;U\
    \ cost=target-a[keep-1];if(cost>extra)break;extra-=cost;}\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FullPartialGardenScore.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FullPartialGardenScore.hpp
layout: document
title: "\u5358\u4F4D\u52A0\u7B97\u4E88\u7B97\u5185\u306E\u95BE\u5024\u9054\u6210\u6570\
  \u3068\u672A\u9054\u8981\u7D20\u6700\u5C0F\u5024\u306E\u91CD\u307F\u4ED8\u304D\u6700\
  \u5927\u5316"
---

各庭の花を予算の範囲で一つずつ増やせる。目標本数以上の庭ごとに固定点、未達の庭があればその最低本数に比例した点を得る。 両者の和を最大化する。

## API

`full_partial_garden_score(gardens,extra,target,full,partial)`。target は正。花数・件数・配点は非負32ビット、追加予算は非負64ビット。最適点が64ビットを超す場合は `overflow_error`。

~~~cpp
#include "daily/algorithm/FullPartialGardenScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,3,1,1}; assert(full_partial_garden_score(a,7,6,12,1)==14);
}
~~~

## 正当性と計算量

満杯にする未達の庭が小さく、満杯にしない庭がそれより大きければ役割を交換できる。必要な追加本数は増えない（小さい庭は未達群の目標最低量まで増やせばよい）。従って満杯にするのは整列後の接尾辞で足りる。各接尾辞の費用を順に引き、残りの庭を同じ最低量まで持ち上げる費用を累積和と下限検索で計算する。

時間 $O(N\log N\log(T+2))$、空間 $O(N)$。$T$ は目標本数。

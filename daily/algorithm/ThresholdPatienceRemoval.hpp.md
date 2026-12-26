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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdPatienceRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdPatienceRemoval.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThresholdPatienceRemoval.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdPatienceRemoval.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::size_t> threshold_patience_removal(std::span<const std::int32_t>\
    \ arrivals,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive stack\
    \ size\");\n    std::set<std::int32_t> seen;std::map<std::int32_t,std::size_t>\
    \ tops;auto n=arrivals.size();std::vector<std::size_t> under(n,n),count(n,1),answer(n);\n\
    \    for(std::size_t i=0;i<n;++i){auto x=arrivals[i];if(!seen.insert(x).second)throw\
    \ std::invalid_argument(\"distinct cards\");auto it=tops.lower_bound(x);\n   \
    \     if(it!=tops.end()){under[i]=it->second;count[i]+=count[it->second];tops.erase(it);}\n\
    \        if(count[i]==k){for(auto j=i;j!=n;j=under[j])answer[j]=i+1;}else tops.emplace(x,i);}\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdPatienceRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdPatienceRemoval.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::size_t> threshold_patience_removal(std::span<const std::int32_t>\
    \ arrivals,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive stack\
    \ size\");\n    std::set<std::int32_t> seen;std::map<std::int32_t,std::size_t>\
    \ tops;auto n=arrivals.size();std::vector<std::size_t> under(n,n),count(n,1),answer(n);\n\
    \    for(std::size_t i=0;i<n;++i){auto x=arrivals[i];if(!seen.insert(x).second)throw\
    \ std::invalid_argument(\"distinct cards\");auto it=tops.lower_bound(x);\n   \
    \     if(it!=tops.end()){under[i]=it->second;count[i]+=count[it->second];tops.erase(it);}\n\
    \        if(count[i]==k){for(auto j=i;j!=n;j=under[j])answer[j]=i+1;}else tops.emplace(x,i);}\n\
    \    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdPatienceRemoval.hpp
  requiredBy:
  - tests/multiset_expansion_08.cpp
  - tests/multiset_expansion_08_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdPatienceRemoval.hpp
layout: document
title: "\u5C71\u672D\u3092\u9802\u4E0A\u306E\u9806\u306B\u7F6E\u304D\u3001\u898F\u5B9A\
  \u679A\u6570\u3067\u5C71\u3054\u3068\u53D6\u308A\u9664\u304F"
---

値が互いに異なるカードが順に到着する。値以上の頂上のうち最小の山に置き、なければ新しい山を作る。山の枚数が $K$ に達したら山全体を除去する。 到着添字ごとに除去された手数を返す。

## API

`threshold_patience_removal(arrivals,k)`。返値は各札の1始まりの除去時刻、未除去は0。正の閾値と相異なる32ビット符号付き札を要求。

~~~cpp
#include "daily/algorithm/ThresholdPatienceRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{4,2,1,3}; assert((threshold_patience_removal(a,2)==std::vector<std::size_t>{2,2,0,0}));
}
~~~

## 正当性と計算量

頂上と各山の末尾札を順序付き集合で管理し、下限検索で規則通りの山を決定する。各札に真下の札へのリンクを保存し、山の消滅時だけ列挙する。除去される札は一度しか辿らない。

時間 $O(N\log N)$、空間 $O(N)$。

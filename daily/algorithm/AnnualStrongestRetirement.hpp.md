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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AnnualStrongestRetirement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnnualStrongestRetirement.hpp
  bundledCode: "#line 2 \"daily/algorithm/AnnualStrongestRetirement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AnnualStrongestRetirement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::optional<std::size_t>>\
    \ annual_strongest_retirement(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ entrants,std::int32_t first_year,std::uint32_t years){\n    using P=std::pair<std::int32_t,std::size_t>;auto\
    \ cmp=[](P a,P b){return a.first!=b.first?a.first<b.first:a.second>b.second;};std::priority_queue<P,std::vector<P>,decltype(cmp)>\
    \ h(cmp);\n    std::vector<std::size_t> id;for(std::size_t i=0;i<entrants.size();++i){if(entrants[i].first<first_year)throw\
    \ std::invalid_argument(\"entry before first season\");id.push_back(i);}\n   \
    \ std::sort(id.begin(),id.end(),[&](auto i,auto j){return entrants[i].first<entrants[j].first;});std::vector<std::optional<std::size_t>>\
    \ out(years);std::size_t pos=0;\n    for(std::uint32_t t=0;t<years;++t){auto y=std::int64_t(first_year)+t;while(pos<id.size()&&entrants[id[pos]].first<=y){auto\
    \ j=id[pos++];h.emplace(entrants[j].second,j);}if(!h.empty()){out[t]=h.top().second;h.pop();}}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnnualStrongestRetirement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AnnualStrongestRetirement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::optional<std::size_t>>\
    \ annual_strongest_retirement(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ entrants,std::int32_t first_year,std::uint32_t years){\n    using P=std::pair<std::int32_t,std::size_t>;auto\
    \ cmp=[](P a,P b){return a.first!=b.first?a.first<b.first:a.second>b.second;};std::priority_queue<P,std::vector<P>,decltype(cmp)>\
    \ h(cmp);\n    std::vector<std::size_t> id;for(std::size_t i=0;i<entrants.size();++i){if(entrants[i].first<first_year)throw\
    \ std::invalid_argument(\"entry before first season\");id.push_back(i);}\n   \
    \ std::sort(id.begin(),id.end(),[&](auto i,auto j){return entrants[i].first<entrants[j].first;});std::vector<std::optional<std::size_t>>\
    \ out(years);std::size_t pos=0;\n    for(std::uint32_t t=0;t<years;++t){auto y=std::int64_t(first_year)+t;while(pos<id.size()&&entrants[id[pos]].first<=y){auto\
    \ j=id[pos++];h.emplace(entrants[j].second,j);}if(!h.empty()){out[t]=h.top().second;h.pop();}}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AnnualStrongestRetirement.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AnnualStrongestRetirement.hpp
layout: document
title: "\u6BCE\u5E74\u306E\u65B0\u898F\u53C2\u52A0\u5F8C\u306B\u6700\u5F37\u306E\u4E00\
  \u4EBA\u304C\u512A\u52DD\u3057\u3066\u5F15\u9000\u3059\u308B\u5927\u4F1A\u306E\u6B74\
  \u4EE3\u512A\u52DD\u8005\u3092\u6C42\u3081\u308B"
---

各参加者の加入年と強さは既知。加入年以降に一度優勝するまで参加し、各年には最高の強さの一人が優勝して以後は参加しない。 指定した期間内の各年の優勝者番号を返す。

## API

`annual_strongest_retirement(entrants,first_year,years)`。参加者は `{year,strength}`。開始年より前の登録は不可、強さ同点は元番号が小さい方。空の年は `nullopt`。

~~~cpp
#include "daily/algorithm/AnnualStrongestRetirement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,4},{1,2},{2,3} }; auto z=annual_strongest_retirement(a,1,3); assert(z[0]==0 && z[1]==2 && z[2]==1);
}
~~~

## 正当性と計算量

参加年の昇順に入力を読んで、その年に参加する全員を最大ヒープに追加する。その後一人だけ最大を抜けば未優勝の参加者だけが次年に残り、年順の規則をそのまま満たす。

参加者 $N$、年数 $Y$ に対して時間 $O(N\log(N+2)+Y)$、空間 $O(N+Y)$。

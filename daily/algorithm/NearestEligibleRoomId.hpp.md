---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearestEligibleRoomId.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestEligibleRoomId.hpp
  bundledCode: "#line 2 \"daily/algorithm/NearestEligibleRoomId.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestEligibleRoomId.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::optional<std::int32_t>> nearest_eligible_room_ids(std::vector<std::pair<std::int32_t,std::uint32_t>>\
    \ rooms,std::span<const std::pair<std::int32_t,std::uint32_t>> query){\n    std::set<std::int32_t>\
    \ ids;for(auto [r,s]:rooms)if(!ids.insert(r).second)throw std::invalid_argument(\"\
    distinct room ids\");ids.clear();\n    std::sort(rooms.begin(),rooms.end(),[](auto\
    \ a,auto b){return a.second>b.second;});std::vector<std::size_t> order(query.size());std::iota(order.begin(),order.end(),std::size_t(0));std::sort(order.begin(),order.end(),[&](auto\
    \ i,auto j){return query[i].second>query[j].second;});\n    std::vector<std::optional<std::int32_t>>\
    \ out(order.size());std::size_t k=0;for(auto i:order){auto [want,sz]=query[i];while(k<rooms.size()&&rooms[k].second>=sz)ids.insert(rooms[k++].first);\n\
    \        auto it=ids.lower_bound(want);if(it!=ids.end())out[i]=*it;if(it!=ids.begin()){auto\
    \ prev=*std::prev(it);if(!out[i]||std::int64_t(want)-prev<=std::int64_t(*out[i])-want)out[i]=prev;}}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestEligibleRoomId.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearestEligibleRoomId.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::optional<std::int32_t>> nearest_eligible_room_ids(std::vector<std::pair<std::int32_t,std::uint32_t>>\
    \ rooms,std::span<const std::pair<std::int32_t,std::uint32_t>> query){\n    std::set<std::int32_t>\
    \ ids;for(auto [r,s]:rooms)if(!ids.insert(r).second)throw std::invalid_argument(\"\
    distinct room ids\");ids.clear();\n    std::sort(rooms.begin(),rooms.end(),[](auto\
    \ a,auto b){return a.second>b.second;});std::vector<std::size_t> order(query.size());std::iota(order.begin(),order.end(),std::size_t(0));std::sort(order.begin(),order.end(),[&](auto\
    \ i,auto j){return query[i].second>query[j].second;});\n    std::vector<std::optional<std::int32_t>>\
    \ out(order.size());std::size_t k=0;for(auto i:order){auto [want,sz]=query[i];while(k<rooms.size()&&rooms[k].second>=sz)ids.insert(rooms[k++].first);\n\
    \        auto it=ids.lower_bound(want);if(it!=ids.end())out[i]=*it;if(it!=ids.begin()){auto\
    \ prev=*std::prev(it);if(!out[i]||std::int64_t(want)-prev<=std::int64_t(*out[i])-want)out[i]=prev;}}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearestEligibleRoomId.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearestEligibleRoomId.hpp
layout: document
title: "\u5FC5\u8981\u9762\u7A4D\u4EE5\u4E0A\u306E\u90E8\u5C4B\u306E\u3046\u3061\u3001\
  \u5E0C\u671B\u3059\u308B\u756A\u53F7\u306B\u6700\u3082\u8FD1\u3044\u90E8\u5C4B\u756A\
  \u53F7\u3092\u8FD4\u3059"
---

各部屋には相異なる整数番号と面積がある。各質問で希望番号と必要面積が与えられる。番号の距離が同じときは小さい番号を選ぶ。 質問ごとに条件を満たす最近番号または該当なしかを返す。

## API

`nearest_eligible_room_ids(rooms,queries)`。組はともに `{int32 番号,uint32 面積}`。返値は元の質問順の `optional<int32_t>`。

~~~cpp
#include "daily/algorithm/NearestEligibleRoomId.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::uint32_t>> q{ {3,2},{2,9} }; auto v=nearest_eligible_room_ids({ {1,3},{5,4} },q); assert(v[0]==1 && !v[1]);
}
~~~

## 正当性と計算量

面積・必要面積の大きい順に部屋と質問を処理して適格な部屋の番号集合を保つ。希望番号の挿入位置の直前と直後だけが最近になりうる。距離比較を64ビットで行い同距離は小さい側にする。

部屋 $N$、質問 $Q$ に対して時間 $O((N+Q)\log(N+Q+2))$、空間 $O(N+Q)$。

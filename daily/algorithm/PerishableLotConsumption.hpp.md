---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PerishableLotConsumption.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerishableLotConsumption.hpp
  bundledCode: "#line 2 \"daily/algorithm/PerishableLotConsumption.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PerishableLotConsumption.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct PerishableLot{std::uint64_t arrival,expires,units;};\n\
    inline std::uint64_t consume_perishable_lots(std::span<const PerishableLot> lots){\n\
    \    using U=std::uint64_t;using Node=std::pair<U,U>;std::vector<PerishableLot>\
    \ sorted(lots.begin(),lots.end());\n    std::sort(sorted.begin(),sorted.end(),[](auto\
    \ a,auto b){return a.arrival<b.arrival;});\n    std::priority_queue<Node,std::vector<Node>,std::greater<>>\
    \ q;std::size_t i=0;U time=0,eaten=0;\n    while(i<sorted.size()||!q.empty()){\n\
    \        if(q.empty())time=std::max(time,sorted[i].arrival);\n        while(i<sorted.size()\
    \ && sorted[i].arrival<=time){auto x=sorted[i++];if(x.expires>time && x.units)q.emplace(x.expires,x.units);}\n\
    \        if(q.empty())continue;\n        auto [end,count]=q.top();q.pop();if(end<=time)continue;\n\
    \        auto stop=i<sorted.size()?std::min(end,sorted[i].arrival):end;\n    \
    \    auto take=std::min(count,stop-time);time+=take;eaten+=take;\n        if(count>take\
    \ && time<end)q.emplace(end,count-take);\n    }return eaten;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerishableLotConsumption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PerishableLotConsumption.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct PerishableLot{std::uint64_t arrival,expires,units;};\n\
    inline std::uint64_t consume_perishable_lots(std::span<const PerishableLot> lots){\n\
    \    using U=std::uint64_t;using Node=std::pair<U,U>;std::vector<PerishableLot>\
    \ sorted(lots.begin(),lots.end());\n    std::sort(sorted.begin(),sorted.end(),[](auto\
    \ a,auto b){return a.arrival<b.arrival;});\n    std::priority_queue<Node,std::vector<Node>,std::greater<>>\
    \ q;std::size_t i=0;U time=0,eaten=0;\n    while(i<sorted.size()||!q.empty()){\n\
    \        if(q.empty())time=std::max(time,sorted[i].arrival);\n        while(i<sorted.size()\
    \ && sorted[i].arrival<=time){auto x=sorted[i++];if(x.expires>time && x.units)q.emplace(x.expires,x.units);}\n\
    \        if(q.empty())continue;\n        auto [end,count]=q.top();q.pop();if(end<=time)continue;\n\
    \        auto stop=i<sorted.size()?std::min(end,sorted[i].arrival):end;\n    \
    \    auto take=std::min(count,stop-time);time+=take;eaten+=take;\n        if(count>take\
    \ && time<end)q.emplace(end,count-take);\n    }return eaten;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PerishableLotConsumption.hpp
  requiredBy:
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PerishableLotConsumption.hpp
layout: document
title: "\u5931\u52B9\u6642\u523B\u306E\u9055\u3046\u5165\u8377\u30ED\u30C3\u30C8\u3092\
  \u65E5\u3005\u3067\u304D\u308B\u3060\u3051\u6D88\u8CBB\u3059\u308B"
---

各ロットには入荷日 $s$、失効日 $e$、個数がある。利用日は $s\le d<e$ で、全ロット合計で 1 日に 1 個まで消費できる。 消費可能な最大個数を、日付ごとの配列に展開せず求める。

## API

`consume_perishable_lots(lots)` は最大個数。`PerishableLot{arrival,expires,units}` の各値は非負64ビット、$e\le s$ のロットは消費不能。

~~~cpp
#include "daily/algorithm/PerishableLotConsumption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<PerishableLot> a{ {0,2,3},{1,4,2} }; assert(consume_perishable_lots(a)==4);
}
~~~

## 正当性と計算量

各日に在庫のうち最も早く失効するものを優先する。最適解が別の品を使っていたら、今の品とより早い期限の品を入れ替えても後の消費を妨げない。不使用日にも使える在庫を消費してよい。次の入荷までは同じ先頭ロットを、残数や期限に達するまで日単位のループなしで消費する。

ロット数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。

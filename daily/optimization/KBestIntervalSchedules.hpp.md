---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/ranked_interval_schedule_index.cpp
    title: benchmarks/ranked_interval_schedule_index.cpp
  - icon: ':warning:'
    path: fast/optimization/RankedIntervalScheduleIndex.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\
      \u30F3\u30B0\u306E\u9078\u629E\u96C6\u5408\u3092\u7DCF\u91CD\u307F\u9806\u306B\
      \u5217\u6319"
  - icon: ':warning:'
    path: tests/daily_ranked_schedules_and_matroids.cpp
    title: tests/daily_ranked_schedules_and_matroids.cpp
  - icon: ':warning:'
    path: tests/fast_ranked_interval_schedule_index.cpp
    title: tests/fast_ranked_interval_schedule_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KBestIntervalSchedules.hpp
  bundledCode: "#line 2 \"daily/optimization/KBestIntervalSchedules.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RankedScheduleInterval { std::int64_t start,end,weight;\
    \ };\nstruct RankedIntervalSchedule {\n    std::int64_t weight;\n    std::vector<std::size_t>\
    \ indices;\n};\n\ninline std::vector<RankedIntervalSchedule> k_best_interval_schedules(\n\
    \    std::span<const RankedScheduleInterval> intervals,std::size_t k) {\n    using\
    \ I=std::int64_t;\n    if (!k) return {};\n    struct Job { I start,end,weight;std::size_t\
    \ id; };\n    std::vector<Job> a;\n    for (std::size_t i=0;i<intervals.size();++i)\
    \ {\n        auto [l,r,w]=intervals[i];\n        if (l>=r) throw std::invalid_argument(\"\
    empty ranked schedule interval\");\n        a.push_back({l,r,w,i});\n    }\n \
    \   std::sort(a.begin(),a.end(),[](auto l,auto r) {return l.end==r.end?l.id<r.id:l.end<r.end;});\n\
    \    std::vector<I> ends;\n    for(auto x:a)ends.push_back(x.end);\n    struct\
    \ Chain { std::size_t item,prev; };\n    struct Entry { I weight;std::size_t path;\
    \ };\n    std::vector<Chain> pool{{0,0}};\n    std::vector<std::vector<Entry>>\
    \ dp(a.size()+1);\n    dp[0].push_back({0,0});\n    const auto add=[](I x,I y)\
    \ {\n        if ((y>0&&x>std::numeric_limits<I>::max()-y) ||\n            (y<0&&x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"ranked schedule weight\");\n        return\
    \ x+y;\n    };\n    for (std::size_t i=0;i<a.size();++i) {\n        const auto\
    \ x=a[i];\n        const auto p=std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin();\n\
    \        const auto& skip=dp[i];const auto& compatible=dp[p];\n        auto& cur=dp[i+1];\n\
    \        std::size_t j=0,t=0;\n        while(cur.size()<k && (j<skip.size()||t<compatible.size())){\n\
    \            if(t==compatible.size() || (j<skip.size()&&skip[j].weight>=add(compatible[t].weight,x.weight))){\n\
    \                cur.push_back(skip[j++]);continue;\n            }\n         \
    \   const auto other=compatible[t++];\n            pool.push_back({x.id,other.path});\n\
    \            cur.push_back({add(other.weight,x.weight),pool.size()-1});\n    \
    \    }\n    }\n    std::vector<RankedIntervalSchedule> result;\n    for(auto e:dp.back()){\n\
    \        RankedIntervalSchedule x{e.weight,{}};\n        for(auto t=e.path;t;t=pool[t].prev)x.indices.push_back(pool[t].item);\n\
    \        std::reverse(x.indices.begin(),x.indices.end());\n        result.push_back(std::move(x));\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KBestIntervalSchedules.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/KBestIntervalSchedules.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RankedScheduleInterval { std::int64_t start,end,weight;\
    \ };\nstruct RankedIntervalSchedule {\n    std::int64_t weight;\n    std::vector<std::size_t>\
    \ indices;\n};\n\ninline std::vector<RankedIntervalSchedule> k_best_interval_schedules(\n\
    \    std::span<const RankedScheduleInterval> intervals,std::size_t k) {\n    using\
    \ I=std::int64_t;\n    if (!k) return {};\n    struct Job { I start,end,weight;std::size_t\
    \ id; };\n    std::vector<Job> a;\n    for (std::size_t i=0;i<intervals.size();++i)\
    \ {\n        auto [l,r,w]=intervals[i];\n        if (l>=r) throw std::invalid_argument(\"\
    empty ranked schedule interval\");\n        a.push_back({l,r,w,i});\n    }\n \
    \   std::sort(a.begin(),a.end(),[](auto l,auto r) {return l.end==r.end?l.id<r.id:l.end<r.end;});\n\
    \    std::vector<I> ends;\n    for(auto x:a)ends.push_back(x.end);\n    struct\
    \ Chain { std::size_t item,prev; };\n    struct Entry { I weight;std::size_t path;\
    \ };\n    std::vector<Chain> pool{{0,0}};\n    std::vector<std::vector<Entry>>\
    \ dp(a.size()+1);\n    dp[0].push_back({0,0});\n    const auto add=[](I x,I y)\
    \ {\n        if ((y>0&&x>std::numeric_limits<I>::max()-y) ||\n            (y<0&&x<std::numeric_limits<I>::min()-y))\n\
    \            throw std::overflow_error(\"ranked schedule weight\");\n        return\
    \ x+y;\n    };\n    for (std::size_t i=0;i<a.size();++i) {\n        const auto\
    \ x=a[i];\n        const auto p=std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin();\n\
    \        const auto& skip=dp[i];const auto& compatible=dp[p];\n        auto& cur=dp[i+1];\n\
    \        std::size_t j=0,t=0;\n        while(cur.size()<k && (j<skip.size()||t<compatible.size())){\n\
    \            if(t==compatible.size() || (j<skip.size()&&skip[j].weight>=add(compatible[t].weight,x.weight))){\n\
    \                cur.push_back(skip[j++]);continue;\n            }\n         \
    \   const auto other=compatible[t++];\n            pool.push_back({x.id,other.path});\n\
    \            cur.push_back({add(other.weight,x.weight),pool.size()-1});\n    \
    \    }\n    }\n    std::vector<RankedIntervalSchedule> result;\n    for(auto e:dp.back()){\n\
    \        RankedIntervalSchedule x{e.weight,{}};\n        for(auto t=e.path;t;t=pool[t].prev)x.indices.push_back(pool[t].item);\n\
    \        std::reverse(x.indices.begin(),x.indices.end());\n        result.push_back(std::move(x));\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/KBestIntervalSchedules.hpp
  requiredBy:
  - fast/optimization/RankedIntervalScheduleIndex.hpp
  - benchmarks/ranked_interval_schedule_index.cpp
  - tests/fast_ranked_interval_schedule_index.cpp
  - tests/daily_ranked_schedules_and_matroids.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/KBestIntervalSchedules.hpp
layout: document
title: "\u91CD\u307F\u306E\u5927\u304D\u3044\u9806\u306B\u5217\u6319\u3059\u308B\u533A\
  \u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB"
---

重みつきの区間列に対して、互いに交わらない区間の選び方を、総重みの大きい順に最大 $K$ 通り求める。

## API

- `k_best_interval_schedules(intervals,k)`：各区間は `RankedScheduleInterval{start,end,weight}`。結果は総重み `weight` と実施順の元の0始まりの区間番号 `indices`。
- 区間は非空半開区間。接点だけを共有してもよい。空の選択も候補に含め、入力番号の集合が違えば別に数える。同点の順序は未規定。入力が空で $K>0$ なら、総重み0の空スケジュール1件だけを返す。

## 使用例

半開区間 $[0,2)$ と $[2,3)$ は同時に選べる。最良はその2区間、次点は3番目の区間だけ。

~~~cpp
#include "daily/optimization/KBestIntervalSchedules.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    using namespace eez::daily;
    const RankedScheduleInterval intervals[]{ {0,2,4}, {2,3,3}, {1,3,6}};
    const auto r = k_best_interval_schedules(intervals, 2);
    assert(r.size() == 2 && r[0].weight == 7 && r[1].weight == 6);
    assert(r[0].indices == (std::vector<std::size_t>{0,1}));
}
~~~

## 制約（適用条件）

- 時刻・重みは `int64_t`。$K=0$ なら区間を検査せず空の結果を返す。$K>0$ で端点が $l\ge r$ なら `std::invalid_argument`。
  上位を選ぶ比較中に計算した総重みが範囲外なら `std::overflow_error`。実際に返る解の重みだけが範囲内でも十分とは限らない。
- 区間数 $N$、出力される添字数の総和 $L$ として、$N\ge2$、$K>0$ で時間 $O(N\log N+KN+L)$、出力以外の領域 $O(KN)$。$N\le1$ または $K=0$ なら定数時間・領域。

検索例：重ならない区間の上位Kスケジュール、次善の区間選択、k-best weighted interval schedules.

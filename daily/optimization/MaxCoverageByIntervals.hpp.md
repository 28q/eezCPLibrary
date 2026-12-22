---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_density_and_scheduling.cpp
    title: tests/daily_density_and_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/MaxCoverageByIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaxCoverageByIntervals.hpp
  bundledCode: "#line 2 \"daily/optimization/MaxCoverageByIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MaxCoverageByIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct IntervalCoverageChoice\
    \ {\n    std::uint64_t weight;\n    std::vector<std::size_t> indices;\n};\n\n\
    inline IntervalCoverageChoice max_coverage_by_intervals(\n    std::span<const\
    \ std::uint64_t> weights,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ intervals, std::size_t k) {\n    using U=std::uint64_t;\n    struct Interval\
    \ { std::size_t l,r,id; };\n    std::vector<Interval> a;\n    for (std::size_t\
    \ i=0;i<intervals.size();++i) {\n        const auto [l,r]=intervals[i];\n    \
    \    if (l>r || r>weights.size()) throw std::out_of_range(\"coverage interval\"\
    );\n        if (l<r) a.push_back({l,r,i});\n    }\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y) {\n        if (x.l!=y.l) return x.l<y.l;\n        if (x.r!=y.r) return\
    \ x.r>y.r;\n        return x.id<y.id;\n    });\n    std::size_t n=0;\n    for\
    \ (auto x:a) if (!n || x.r>a[n-1].r) a[n++]=x;\n    a.resize(n);\n    k=std::min(k,n);\n\
    \    if (!k) return {0,{}};\n    std::vector<U> p{0};\n    for (auto v:weights)\
    \ {\n        if (v>std::numeric_limits<U>::max()-p.back()) throw std::overflow_error(\"\
    coverage weight\");\n        p.push_back(p.back()+v);\n    }\n    std::vector<std::vector<std::size_t>>\
    \ parent(k,std::vector<std::size_t>(n,n));\n    std::vector<std::optional<U>>\
    \ dp(n),next(n);\n    U best=0;\n    std::size_t layer=0,last=n;\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        dp[i]=p[a[i].r]-p[a[i].l];\n        if (*dp[i]>best)\
    \ {best=*dp[i];last=i;}\n    }\n    for (std::size_t t=1;t<k;++t) {\n        std::deque<std::size_t>\
    \ overlap;\n        std::size_t split=0,disjoint=n;\n        const auto slack=[&](std::size_t\
    \ j) {return p[a[j].r]-*dp[j];};\n        for (std::size_t i=0;i<n;++i) {\n  \
    \          if (i && dp[i-1]) {\n                while (!overlap.empty() && slack(overlap.back())>slack(i-1))\
    \ overlap.pop_back();\n                overlap.push_back(i-1);\n            }\n\
    \            while (split<i && a[split].r<=a[i].l) {\n                if (dp[split]\
    \ && (disjoint==n || *dp[disjoint]<*dp[split])) disjoint=split;\n            \
    \    ++split;\n            }\n            while (!overlap.empty() && overlap.front()<split)\
    \ overlap.pop_front();\n            next[i]=std::nullopt;\n            if (disjoint!=n)\
    \ {\n                next[i]=*dp[disjoint]+(p[a[i].r]-p[a[i].l]);\n          \
    \      parent[t][i]=disjoint;\n            }\n            if (!overlap.empty())\
    \ {\n                auto j=overlap.front();\n                auto value=p[a[i].r]-slack(j);\n\
    \                if (!next[i] || *next[i]<value) { next[i]=value;parent[t][i]=j;\
    \ }\n            }\n            if (next[i] && *next[i]>best) {best=*next[i];layer=t;last=i;}\n\
    \        }\n        dp.swap(next);\n    }\n    IntervalCoverageChoice result{best,{}};\n\
    \    while (last!=n) {\n        result.indices.push_back(a[last].id);\n      \
    \  last=parent[layer][last];\n        if (layer) --layer;\n    }\n    std::reverse(result.indices.begin(),result.indices.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaxCoverageByIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/MaxCoverageByIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct IntervalCoverageChoice\
    \ {\n    std::uint64_t weight;\n    std::vector<std::size_t> indices;\n};\n\n\
    inline IntervalCoverageChoice max_coverage_by_intervals(\n    std::span<const\
    \ std::uint64_t> weights,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ intervals, std::size_t k) {\n    using U=std::uint64_t;\n    struct Interval\
    \ { std::size_t l,r,id; };\n    std::vector<Interval> a;\n    for (std::size_t\
    \ i=0;i<intervals.size();++i) {\n        const auto [l,r]=intervals[i];\n    \
    \    if (l>r || r>weights.size()) throw std::out_of_range(\"coverage interval\"\
    );\n        if (l<r) a.push_back({l,r,i});\n    }\n    std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y) {\n        if (x.l!=y.l) return x.l<y.l;\n        if (x.r!=y.r) return\
    \ x.r>y.r;\n        return x.id<y.id;\n    });\n    std::size_t n=0;\n    for\
    \ (auto x:a) if (!n || x.r>a[n-1].r) a[n++]=x;\n    a.resize(n);\n    k=std::min(k,n);\n\
    \    if (!k) return {0,{}};\n    std::vector<U> p{0};\n    for (auto v:weights)\
    \ {\n        if (v>std::numeric_limits<U>::max()-p.back()) throw std::overflow_error(\"\
    coverage weight\");\n        p.push_back(p.back()+v);\n    }\n    std::vector<std::vector<std::size_t>>\
    \ parent(k,std::vector<std::size_t>(n,n));\n    std::vector<std::optional<U>>\
    \ dp(n),next(n);\n    U best=0;\n    std::size_t layer=0,last=n;\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        dp[i]=p[a[i].r]-p[a[i].l];\n        if (*dp[i]>best)\
    \ {best=*dp[i];last=i;}\n    }\n    for (std::size_t t=1;t<k;++t) {\n        std::deque<std::size_t>\
    \ overlap;\n        std::size_t split=0,disjoint=n;\n        const auto slack=[&](std::size_t\
    \ j) {return p[a[j].r]-*dp[j];};\n        for (std::size_t i=0;i<n;++i) {\n  \
    \          if (i && dp[i-1]) {\n                while (!overlap.empty() && slack(overlap.back())>slack(i-1))\
    \ overlap.pop_back();\n                overlap.push_back(i-1);\n            }\n\
    \            while (split<i && a[split].r<=a[i].l) {\n                if (dp[split]\
    \ && (disjoint==n || *dp[disjoint]<*dp[split])) disjoint=split;\n            \
    \    ++split;\n            }\n            while (!overlap.empty() && overlap.front()<split)\
    \ overlap.pop_front();\n            next[i]=std::nullopt;\n            if (disjoint!=n)\
    \ {\n                next[i]=*dp[disjoint]+(p[a[i].r]-p[a[i].l]);\n          \
    \      parent[t][i]=disjoint;\n            }\n            if (!overlap.empty())\
    \ {\n                auto j=overlap.front();\n                auto value=p[a[i].r]-slack(j);\n\
    \                if (!next[i] || *next[i]<value) { next[i]=value;parent[t][i]=j;\
    \ }\n            }\n            if (next[i] && *next[i]>best) {best=*next[i];layer=t;last=i;}\n\
    \        }\n        dp.swap(next);\n    }\n    IntervalCoverageChoice result{best,{}};\n\
    \    while (last!=n) {\n        result.indices.push_back(a[last].id);\n      \
    \  last=parent[layer][last];\n        if (layer) --layer;\n    }\n    std::reverse(result.indices.begin(),result.indices.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MaxCoverageByIntervals.hpp
  requiredBy:
  - tests/daily_density_and_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MaxCoverageByIntervals.hpp
layout: document
title: "K\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\u6700\u5927\u88AB\u8986"
---

位置ごとの非負重みと候補区間に対して、高々 $K$ 個の区間を選び、その和集合に含まれる重みの合計を最大にする。

## API

- `max_coverage_by_intervals(weights, intervals, k)`：候補は半開区間 `{l,r}`。 `weight` が最適値、`indices` が選んだ元の0始まりの候補番号。
- 重なる位置の重みは一度だけ足す。空区間は無視するが、各候補について $0\le l\le r\le N$ を検査し、違反すると `std::out_of_range`。
  高々 $K$ 個なので、最大被覆重みが0なら空選択を返す。

## 使用例

区間 $[0,2)$ と $[1,3)$ の和集合を選ぶ。重なる位置の重み5は一度だけ数える。

~~~cpp
#include "daily/optimization/MaxCoverageByIntervals.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>

int main() {
    using namespace eez::daily;
    const std::uint64_t weights[]{2,5,3};
    const std::pair<std::size_t,std::size_t> intervals[]{ {0,2}, {1,3}};
    const auto r = max_coverage_by_intervals(weights, intervals, 2);
    assert(r.weight == 10 && r.indices.size() == 2);
}
~~~

## 制約（適用条件）

- 重みは `uint64_t`。候補が残っていて $K>0$ の場合は、全位置の重みの合計が `uint64_t` を超えると `std::overflow_error`。
  $K=0$ でも候補は検査するが、重みの和は計算しない。重みが負では包含区間を除外できないため適用不可。
- 列長 $N$、候補数 $M$、空区間と他の区間に含まれる候補を除いた後の件数 $R$、$$K'=\min(K,R)$$ として、
  $M\ge2$ では時間 $$O(N+M\log M+K'R)$$、領域 $$O(N+M+K'R)$$。$M\le1$ ではソートは定数時間。

検索例：重なってもよい区間をK個選ぶ、和集合の重みを最大化、maximum weighted interval coverage.

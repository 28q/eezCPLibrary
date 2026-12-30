---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SemesterCappedPrerequisitePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SemesterCappedPrerequisitePlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/SemesterCappedPrerequisitePlan.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SemesterCappedPrerequisitePlan.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SemesterCappedPrerequisitePlan.hpp\"\
    \n#include <bit>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::vector<int>>> semester_capped_prerequisite_plan(int\
    \ n,const std::vector<std::pair<int,int>>& before,int k){\n    using namespace\
    \ transport_detail;check(n>=0 && k>0);if(n>18)throw std::length_error(\"semester\
    \ state limit\");\n    std::vector<unsigned> prereq(n);for(auto[a,b]:before){check(a>=0\
    \ && a<n && b>=0 && b<n);prereq[b]|=1u<<a;}\n    unsigned all=(1u<<n)-1;std::vector<int>\
    \ dp(all+1,n+1);std::vector<unsigned> prev(all+1);dp[0]=0;\n    for(unsigned mask=0;mask<all;++mask)if(dp[mask]<=n){\n\
    \        unsigned options=0;for(int v=0;v<n;++v)if(!(mask>>v&1u) && !(prereq[v]&~mask))options|=1u<<v;\n\
    \        if(!options)continue;\n        auto take=[&](unsigned term){unsigned\
    \ nx=mask|term;if(dp[nx]>dp[mask]+1){dp[nx]=dp[mask]+1;prev[nx]=mask;}};\n   \
    \     if(std::popcount(options)<=k)take(options);\n        else for(unsigned sub=options;sub;sub=(sub-1)&options)if(std::popcount(sub)==k)take(sub);\n\
    \    }\n    if(dp[all]>n)return std::nullopt;\n    std::vector<std::vector<int>>\
    \ plan;\n    for(unsigned mask=all;mask;mask=prev[mask]){plan.emplace_back();unsigned\
    \ term=mask^prev[mask];while(term){plan.back().push_back(std::countr_zero(term));term&=term-1;}}\n\
    \    std::reverse(plan.begin(),plan.end());return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SemesterCappedPrerequisitePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SemesterCappedPrerequisitePlan.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <optional>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<int>>>\
    \ semester_capped_prerequisite_plan(int n,const std::vector<std::pair<int,int>>&\
    \ before,int k){\n    using namespace transport_detail;check(n>=0 && k>0);if(n>18)throw\
    \ std::length_error(\"semester state limit\");\n    std::vector<unsigned> prereq(n);for(auto[a,b]:before){check(a>=0\
    \ && a<n && b>=0 && b<n);prereq[b]|=1u<<a;}\n    unsigned all=(1u<<n)-1;std::vector<int>\
    \ dp(all+1,n+1);std::vector<unsigned> prev(all+1);dp[0]=0;\n    for(unsigned mask=0;mask<all;++mask)if(dp[mask]<=n){\n\
    \        unsigned options=0;for(int v=0;v<n;++v)if(!(mask>>v&1u) && !(prereq[v]&~mask))options|=1u<<v;\n\
    \        if(!options)continue;\n        auto take=[&](unsigned term){unsigned\
    \ nx=mask|term;if(dp[nx]>dp[mask]+1){dp[nx]=dp[mask]+1;prev[nx]=mask;}};\n   \
    \     if(std::popcount(options)<=k)take(options);\n        else for(unsigned sub=options;sub;sub=(sub-1)&options)if(std::popcount(sub)==k)take(sub);\n\
    \    }\n    if(dp[all]>n)return std::nullopt;\n    std::vector<std::vector<int>>\
    \ plan;\n    for(unsigned mask=all;mask;mask=prev[mask]){plan.emplace_back();unsigned\
    \ term=mask^prev[mask];while(term){plan.back().push_back(std::countr_zero(term));term&=term-1;}}\n\
    \    std::reverse(plan.begin(),plan.end());return plan;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SemesterCappedPrerequisitePlan.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SemesterCappedPrerequisitePlan.hpp
layout: document
title: "\u5148\u884C\u95A2\u4FC2DAG\u3068\u6642\u523B\u3054\u3068\u306E\u51E6\u7406\
  \u6570\u4E0A\u9650\u306B\u3088\u308B\u6700\u5C11\u6642\u523B\u6570"
---

## 問題

各科目の先修関係と一学期の履修上限 K に対し、全科目を取り終える最小学期数と履修計画を求める。

## API

`semester_capped_prerequisite_plan(n, before, k)`。辺 `(a,b)` は a を b より前の学期に修了する制約。$0\le N\le18$、$K>0$。

## 計算量

時間 $O(3^N+N2^N+M)$、空間 $O(2^N+N)$。

## なぜ正しいか

履修済み集合だけで次学期の選択肢は決まる。同時に履修できる候補の一部を後ろに送って有利になることはなく、空きがあれば前倒ししてよい。このため候補全体またはちょうど $K$ 科目の部分集合への遷移だけで最短学期数を得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SemesterCappedPrerequisitePlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=semester_capped_prerequisite_plan(4,{{0,2},{1,2},{2,3}},2);
    assert(p && p->size()==3);
}
~~~
{% endraw %}

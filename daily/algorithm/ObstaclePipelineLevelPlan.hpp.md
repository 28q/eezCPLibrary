---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ObstaclePipelineLevelPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ObstaclePipelineLevelPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/ObstaclePipelineLevelPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ObstaclePipelineLevelPlan.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ObstaclePipelineLevelPlan.hpp\"\
    \n#include <array>\n#include <optional>\n#include <string_view>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> obstacle_pipeline_level_cost(std::string_view\
    \ blocked,std::uint32_t a,std::uint32_t b){\n    using namespace transport_detail;\n\
    \    // An attainable overflowing candidate must not suppress a smaller finite\
    \ path.\n    struct Cost{bool reachable=false,overflow=false;U v=0;};\n    std::array<Cost,2>\
    \ dp{};dp[0]={true,false,b};\n    for(char x:blocked){\n        check(x=='0' ||\
    \ x=='1');std::array<Cost,2> nd{};\n        for(int i=0;i<2;++i)for(int j=0;j<2;++j){\n\
    \            if(!dp[i].reachable || (x=='1' && (i!=1 || j!=1)))continue;\n   \
    \         U inc=U(a)*(1+(i!=j))+U(b)*(1+j);\n            Cost y=dp[i];if(!y.overflow){if(inc>std::numeric_limits<U>::max()-y.v)y.overflow=true;else\
    \ y.v+=inc;}\n            if(!nd[j].reachable || (nd[j].overflow && !y.overflow)\
    \ || (!y.overflow && y.v<nd[j].v))nd[j]=y;\n        }\n        dp=nd;\n    }\n\
    \    if(!dp[0].reachable)return std::nullopt;\n    if(dp[0].overflow)throw std::overflow_error(\"\
    pipeline cost\");\n    return dp[0].v;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ObstaclePipelineLevelPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ObstaclePipelineLevelPlan.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <optional>\n\
    #include <string_view>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ obstacle_pipeline_level_cost(std::string_view blocked,std::uint32_t a,std::uint32_t\
    \ b){\n    using namespace transport_detail;\n    // An attainable overflowing\
    \ candidate must not suppress a smaller finite path.\n    struct Cost{bool reachable=false,overflow=false;U\
    \ v=0;};\n    std::array<Cost,2> dp{};dp[0]={true,false,b};\n    for(char x:blocked){\n\
    \        check(x=='0' || x=='1');std::array<Cost,2> nd{};\n        for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j){\n            if(!dp[i].reachable || (x=='1' && (i!=1 || j!=1)))continue;\n\
    \            U inc=U(a)*(1+(i!=j))+U(b)*(1+j);\n            Cost y=dp[i];if(!y.overflow){if(inc>std::numeric_limits<U>::max()-y.v)y.overflow=true;else\
    \ y.v+=inc;}\n            if(!nd[j].reachable || (nd[j].overflow && !y.overflow)\
    \ || (!y.overflow && y.v<nd[j].v))nd[j]=y;\n        }\n        dp=nd;\n    }\n\
    \    if(!dp[0].reachable)return std::nullopt;\n    if(dp[0].overflow)throw std::overflow_error(\"\
    pipeline cost\");\n    return dp[0].v;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ObstaclePipelineLevelPlan.hpp
  requiredBy:
  - tests/sequence_transport/batch2_14.cpp
  - tests/sequence_transport/official2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ObstaclePipelineLevelPlan.hpp
layout: document
title: "\u969C\u5BB3\u533A\u9593\u3092\u307E\u305F\u3050\u4E8C\u6BB5\u9AD8\u30D1\u30A4\
  \u30D7\u30E9\u30A4\u30F3\u306E\u6700\u5C0F\u8CBB\u7528"
---

## 問題

一列の区間と障害位置に対し、障害を越える二段高のパイプを敷く。支柱高と管長の総費用の最小値を求める。

## API

`obstacle_pipeline_level_cost(blocked, pipe_unit, pillar_unit)`。`blocked` の各文字は `0/1`。高さは 1/2、障害区間は両端高さ 2 が必要。各区間の水平長は 1、段差は追加の管長になる。費用単価は `uint32_t`。表現範囲を超える最小値は例外。

## 計算量

時間 $O(N)$、補助空間 $O(1)$。

## なぜ正しいか

区間境界の高さが同じなら将来の敷設可能性は過去によらない。合法な前後の高さを全列挙し、水平管・縦管・次の支柱をちょうど一度ずつ加算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ObstaclePipelineLevelPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(obstacle_pipeline_level_cost("010",1,1)==11);
    assert(!obstacle_pipeline_level_cost("1",1,1));
}
~~~
{% endraw %}

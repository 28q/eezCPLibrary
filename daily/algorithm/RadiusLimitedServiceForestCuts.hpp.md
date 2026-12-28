---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RadiusLimitedServiceForestCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RadiusLimitedServiceForestCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/RadiusLimitedServiceForestCuts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/RadiusLimitedServiceForestCuts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RadiusLimitedServiceForestCuts.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct RadiusLimitedServiceForestCuts\
    \ {\n    static std::optional<std::vector<int>> cuts(std::span<const int> p,std::span<const\
    \ int> stations,int radius){\n        using namespace transport_detail;Tree t(p);check(radius>=0);std::vector<int>owner(t.n,-1),d(t.n),q;\n\
    \        for(int s:stations){check(0<=s&&s<t.n);if(owner[s]<0){owner[s]=s;q.push_back(s);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];if(d[u]>=radius)continue;auto\
    \ extend=[&](int v){if(v>=0&&owner[v]<0){owner[v]=owner[u];d[v]=d[u]+1;q.push_back(v);}};\n\
    \            extend(p[u]);for(int v:t.child[u])extend(v);}\n        if(q.size()!=p.size())return\
    \ {};\n        std::vector<int> a;for(int i=0;i<t.n;++i)if(p[i]>=0&&owner[i]!=owner[p[i]])a.push_back(i);\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RadiusLimitedServiceForestCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RadiusLimitedServiceForestCuts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct RadiusLimitedServiceForestCuts {\n    static std::optional<std::vector<int>>\
    \ cuts(std::span<const int> p,std::span<const int> stations,int radius){\n   \
    \     using namespace transport_detail;Tree t(p);check(radius>=0);std::vector<int>owner(t.n,-1),d(t.n),q;\n\
    \        for(int s:stations){check(0<=s&&s<t.n);if(owner[s]<0){owner[s]=s;q.push_back(s);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];if(d[u]>=radius)continue;auto\
    \ extend=[&](int v){if(v>=0&&owner[v]<0){owner[v]=owner[u];d[v]=d[u]+1;q.push_back(v);}};\n\
    \            extend(p[u]);for(int v:t.child[u])extend(v);}\n        if(q.size()!=p.size())return\
    \ {};\n        std::vector<int> a;for(int i=0;i<t.n;++i)if(p[i]>=0&&owner[i]!=owner[p[i]])a.push_back(i);\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RadiusLimitedServiceForestCuts.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RadiusLimitedServiceForestCuts.hpp
layout: document
title: "\u3069\u306E\u99C5\u3082\u6307\u5B9A\u8DDD\u96E2\u4EE5\u5185\u3067\u7A93\u53E3\
  \u306B\u5C4A\u304F\u3088\u3046\u306B\u6700\u591A\u306E\u8DEF\u7DDA\u3092\u5916\u3059"
---

## 問題

木、サービス窓口がある駅、距離上限が与えられる。全駅が残した路線だけでいずれかの窓口へ上限以内に到達可能という条件のもと、最大数の辺を取り除く。

## API

`cuts(parent, stations, radius)`。`stations` には重複可。可なら「頂点 $v$ と親を結ぶ辺を消す」という $v$ の列を返す。そもそも距離内に窓口のない駅があれば `nullopt`。

## 計算量

駅数 $N$、窓口入力件数 $K$ に対し時間・空間 $O(N+K)$。

## なぜ正しいか

全窓口を同時に始点にして木を BFS し、各駅に最短距離と担当窓口を付ける。同じ担当の駅は、その窓口へ続く BFS 辺で必ず連結。異なる担当間の辺だけを消すと、一窓口につき一成分となり距離も保たれる。窓口のない成分は作れないため、これ以上多くの辺は消せない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RadiusLimitedServiceForestCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>p{-1,0,1,2},s{0,3};auto a=RadiusLimitedServiceForestCuts::cuts(p,s,1);
    assert(a && a->size()==1);
}
~~~
{% endraw %}

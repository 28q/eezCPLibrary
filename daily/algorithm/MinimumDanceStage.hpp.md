---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDanceStage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumDanceStage.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumDanceStage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDanceStage.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinimumDanceStage.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> minimum_dance_stage(std::span<const std::uint32_t>\
    \ d,std::uint64_t deadline) {\n    int n=transport_detail::size(d.size());\n \
    \   if(!n)return 0;\n    for(auto x:d)if(x>deadline)return {};\n    auto ok=[&](int\
    \ k){\n        std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>>\
    \ q;\n        for(auto x:d){\n            std::uint64_t t=0;\n            if(static_cast<int>(q.size())==k){t=q.top();q.pop();}\n\
    \            if(x>deadline-t)return false;\n            q.push(t+x);\n       \
    \ }\n        return true;\n    };\n    int l=1,r=n;\n    while(l<r){int m=l+(r-l)/2;if(ok(m))r=m;else\
    \ l=m+1;}\n    return l;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumDanceStage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDanceStage.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n\nnamespace eez::daily {\ninline std::optional<int> minimum_dance_stage(std::span<const\
    \ std::uint32_t> d,std::uint64_t deadline) {\n    int n=transport_detail::size(d.size());\n\
    \    if(!n)return 0;\n    for(auto x:d)if(x>deadline)return {};\n    auto ok=[&](int\
    \ k){\n        std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>>\
    \ q;\n        for(auto x:d){\n            std::uint64_t t=0;\n            if(static_cast<int>(q.size())==k){t=q.top();q.pop();}\n\
    \            if(x>deadline-t)return false;\n            q.push(t+x);\n       \
    \ }\n        return true;\n    };\n    int l=1,r=n;\n    while(l<r){int m=l+(r-l)/2;if(ok(m))r=m;else\
    \ l=m+1;}\n    return l;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumDanceStage.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumDanceStage.hpp
layout: document
title: "\u9806\u5E8F\u56FA\u5B9A\u30BF\u30B9\u30AF\u3092\u7DE0\u5207\u307E\u3067\u306B\
  \u51E6\u7406\u3059\u308B\u6700\u5C0F\u4E26\u5217\u6570"
---

## 問題

演目を入力順に、空き枠ができた瞬間に開始する。各演目の時間と全体の締切から、全演目を締切内に終えられる最小の並列枠数を求める。

## API

`minimum_dance_stage(durations,deadline)` は枠数または `nullopt`。時間は非負32ビット、締切は非負64ビット。空の演目列は0枠。

## 計算量

演目数 $N$ に対して $O(N\log^2 N)$ 時間、$O(N)$ 領域。

## なぜ正しいか

枠数を決めると、最も早く空く枠に次の演目を置くだけで実際の開始時刻を再現できる。枠を増やした運行では、各演目の開始時点でそれ以前に終了した演目の数は元の運行以上であることが帰納的に従う。全体の終了時刻は増えないため枠数を二分探索できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumDanceStage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> d{4,7,8,6,4};
    assert(minimum_dance_stage(d,10)==4);
}
~~~
{% endraw %}

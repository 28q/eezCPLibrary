---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_44.cpp
    title: tests/sequence_transport/batch2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_44.cpp
    title: tests/sequence_transport/official2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingJumpTollProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingJumpTollProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingJumpTollProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingJumpTollProfile.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingJumpTollProfile.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct AlternatingJumpTollProfile\
    \ {\n    static std::vector<std::optional<std::uint64_t>> totals(const std::vector<std::uint32_t>&\
    \ tail) {\n        using namespace transport_detail;\n        int m=size(tail.size());check(m<=(std::numeric_limits<int>::max()-2)/2);\n\
    \        for(auto x:tail)check(x>0);\n        int n=m+1;std::vector<int> mark(2*n),end(2*n),path;\n\
    \        std::vector<U> sum(2*n);std::vector<std::optional<U>> out(m);\n     \
    \   for(int i=1;i<n;++i) {\n            path.clear();int s=2*i+1,term=0;U cost=0;\n\
    \            for(;;) {\n                if(mark[s]){if(mark[s]==1)term=-1;else{term=end[s];cost=sum[s];}break;}\n\
    \                mark[s]=1;path.push_back(s);int v=s/2;bool left=s%2;\n      \
    \          std::int64_t w=tail[v-1],next=left?v-w:v+w;\n                if(next<0||next>=n)break;\n\
    \                if(next==0){term=left?-1:1;break;}\n                s=int(2*next)+!left;\n\
    \            }\n            for(auto j=path.rbegin();j!=path.rend();++j){int u=*j;cost=add(cost,tail[u/2-1]);sum[u]=cost;end[u]=term;mark[u]=2;}\n\
    \            if(term!=-1)out[i-1]=add(cost,U(i)*(term?2:1));\n        }\n    \
    \    return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingJumpTollProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingJumpTollProfile.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct AlternatingJumpTollProfile {\n    static std::vector<std::optional<std::uint64_t>>\
    \ totals(const std::vector<std::uint32_t>& tail) {\n        using namespace transport_detail;\n\
    \        int m=size(tail.size());check(m<=(std::numeric_limits<int>::max()-2)/2);\n\
    \        for(auto x:tail)check(x>0);\n        int n=m+1;std::vector<int> mark(2*n),end(2*n),path;\n\
    \        std::vector<U> sum(2*n);std::vector<std::optional<U>> out(m);\n     \
    \   for(int i=1;i<n;++i) {\n            path.clear();int s=2*i+1,term=0;U cost=0;\n\
    \            for(;;) {\n                if(mark[s]){if(mark[s]==1)term=-1;else{term=end[s];cost=sum[s];}break;}\n\
    \                mark[s]=1;path.push_back(s);int v=s/2;bool left=s%2;\n      \
    \          std::int64_t w=tail[v-1],next=left?v-w:v+w;\n                if(next<0||next>=n)break;\n\
    \                if(next==0){term=left?-1:1;break;}\n                s=int(2*next)+!left;\n\
    \            }\n            for(auto j=path.rbegin();j!=path.rend();++j){int u=*j;cost=add(cost,tail[u/2-1]);sum[u]=cost;end[u]=term;mark[u]=2;}\n\
    \            if(term!=-1)out[i-1]=add(cost,U(i)*(term?2:1));\n        }\n    \
    \    return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingJumpTollProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingJumpTollProfile.hpp
layout: document
title: "\u4EA4\u4E92\u306B\u524D\u9032\u30FB\u5F8C\u9000\u3059\u308B\u30AA\u30D5\u30BB\
  \u30C3\u30C8\u9077\u79FB\u306E\u521D\u671F\u79FB\u52D5\u5E45\u5225\u7D2F\u7A4D\u8CBB\
  \u7528"
---

## 問題

先頭の歩幅を変え、現在地の歩幅だけ右・左へ交互に進む。各初手で場外へ出るまでの総歩幅、または永久に巡回するかを求める。

## API

`totals(tail)` は先頭以外の正の歩幅を受け取る。返値の添字 `i-1` が初手 `i`。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

先頭以外では位置と次の方向が同じなら以後の道は固定である。先頭に戻って右向きなら初期状態の反復、左向きなら初手と同じ量を一度払い場外に出る。各状態を一度だけ確定する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingJumpTollProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=AlternatingJumpTollProfile::totals({1,3});
    assert(z[0] == std::nullopt && z[1] == 5);
}
~~~
{% endraw %}

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleCompleteStationPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleCompleteStationPath.hpp
  bundledCode: "#line 2 \"daily/algorithm/ToggleCompleteStationPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleCompleteStationPath.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ToggleCompleteStationPath.hpp\"\
    \n\nnamespace eez::daily {\nclass ToggleCompleteStationPath{\n    std::vector<int>\
    \ p_,on_,children_;int vertices_=0,edges_=0,two_=0,many_=0,two_id_=0;\n    void\
    \ classify(int v,int delta){if(v<0 || !on_[v])return;if(children_[v]==2){two_+=delta;two_id_^=v;}else\
    \ if(children_[v]>2)many_+=delta;}\npublic:\n    ToggleCompleteStationPath(std::vector<int>\
    \ p,std::vector<int> active):p_(std::move(p)),on_(std::move(active)){\n      \
    \  using namespace transport_detail;Tree t(p_);check(on_.size()==p_.size());bits(on_);children_.assign(t.n,0);\n\
    \        for(int v=0;v<t.n;++v)if(on_[v]){++vertices_;if(p_[v]>=0)++children_[p_[v]];}\n\
    \        for(int v=0;v<t.n;++v){if(on_[v])edges_+=children_[v];classify(v,1);}\n\
    \    }\n    bool is_path() const{return vertices_>0 && edges_==vertices_-1 &&\
    \ !many_ && (two_==0 || (two_==1 && (p_[two_id_]<0 || !on_[p_[two_id_]])));}\n\
    \    bool toggle(int v){transport_detail::check(v>=0 && static_cast<std::size_t>(v)<p_.size());int\
    \ par=p_[v],delta=on_[v]?-1:1;classify(v,-1);classify(par,-1);\n        vertices_+=delta;edges_+=delta*(children_[v]+(par>=0\
    \ && on_[par]));on_[v]^=1;if(par>=0)children_[par]+=delta;\n        classify(v,1);classify(par,1);return\
    \ is_path();}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleCompleteStationPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleCompleteStationPath.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nclass ToggleCompleteStationPath{\n\
    \    std::vector<int> p_,on_,children_;int vertices_=0,edges_=0,two_=0,many_=0,two_id_=0;\n\
    \    void classify(int v,int delta){if(v<0 || !on_[v])return;if(children_[v]==2){two_+=delta;two_id_^=v;}else\
    \ if(children_[v]>2)many_+=delta;}\npublic:\n    ToggleCompleteStationPath(std::vector<int>\
    \ p,std::vector<int> active):p_(std::move(p)),on_(std::move(active)){\n      \
    \  using namespace transport_detail;Tree t(p_);check(on_.size()==p_.size());bits(on_);children_.assign(t.n,0);\n\
    \        for(int v=0;v<t.n;++v)if(on_[v]){++vertices_;if(p_[v]>=0)++children_[p_[v]];}\n\
    \        for(int v=0;v<t.n;++v){if(on_[v])edges_+=children_[v];classify(v,1);}\n\
    \    }\n    bool is_path() const{return vertices_>0 && edges_==vertices_-1 &&\
    \ !many_ && (two_==0 || (two_==1 && (p_[two_id_]<0 || !on_[p_[two_id_]])));}\n\
    \    bool toggle(int v){transport_detail::check(v>=0 && static_cast<std::size_t>(v)<p_.size());int\
    \ par=p_[v],delta=on_[v]?-1:1;classify(v,-1);classify(par,-1);\n        vertices_+=delta;edges_+=delta*(children_[v]+(par>=0\
    \ && on_[par]));on_[v]^=1;if(par>=0)children_[par]+=delta;\n        classify(v,1);classify(par,1);return\
    \ is_path();}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ToggleCompleteStationPath.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ToggleCompleteStationPath.hpp
layout: document
title: "\u6728\u306E\u9802\u70B9\u96C6\u5408\u306E\u52D5\u7684\u53CD\u8EE2\u3068\u5358\
  \u7D14\u8DEF\u9802\u70B9\u96C6\u5408\u306E\u5224\u5B9A"
---

## 問題

木の各駅を有効または無効とする。一駅ずつ反転した後、有効駅の集合が一本の単純路の頂点集合とちょうど一致するかを毎回求める。

## API

`ToggleCompleteStationPath index(parent,bits)`、`index.toggle(v)`、変更せず調べる `index.is_path()`。一点の路線も真、全駅無効は偽。

## 計算量

構築時間・空間 $O(N)$、1 反転・判定は $O(1)$。

## なぜ正しいか

有効駅の誘導森は、親も有効な駅数を辺数として持つ。辺数が頂点数より一少なければ連結である。次数 3 以上の駅を除くには、有効な子が 3 以上の有効駅を禁じ、有効な子が 2 の有効駅は高々一つかつその親が無効でなければならない。連結路において子を二つ持てるのは最上段の駅だけだからである。反転は本人と親の子数分類だけを変える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ToggleCompleteStationPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    ToggleCompleteStationPath q({-1,0,0,0},{1,1,1,1});
    assert(!q.is_path() && q.toggle(2));
}
~~~
{% endraw %}

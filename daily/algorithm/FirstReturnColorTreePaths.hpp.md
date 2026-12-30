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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstReturnColorTreePaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstReturnColorTreePaths.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstReturnColorTreePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstReturnColorTreePaths.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstReturnColorTreePaths.hpp\"\
    \n#include <map>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ first_return_color_tree_paths(const std::vector<int>& parent,const std::vector<int>&\
    \ color) {\n    using namespace transport_detail;\n    Tree t(parent); check(color.size()==parent.size());\n\
    \    std::vector<std::map<int,U>> m(t.n);\n    U ans=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ {\n        int v=*it;\n        for(int w:t.child[v]) {\n            auto found=m[w].find(color[v]);\n\
    \            if(found!=m[w].end()){ ans+=found->second; m[w].erase(found); }\n\
    \            if(m[v].size()<m[w].size()) m[v].swap(m[w]);\n            for(auto\
    \ [c,k]:m[w]){ auto& x=m[v][c]; ans+=x*k; x+=k; }\n            m[w].clear();\n\
    \        }\n        m[v][color[v]]=1;\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstReturnColorTreePaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstReturnColorTreePaths.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::uint64_t first_return_color_tree_paths(const\
    \ std::vector<int>& parent,const std::vector<int>& color) {\n    using namespace\
    \ transport_detail;\n    Tree t(parent); check(color.size()==parent.size());\n\
    \    std::vector<std::map<int,U>> m(t.n);\n    U ans=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ {\n        int v=*it;\n        for(int w:t.child[v]) {\n            auto found=m[w].find(color[v]);\n\
    \            if(found!=m[w].end()){ ans+=found->second; m[w].erase(found); }\n\
    \            if(m[v].size()<m[w].size()) m[v].swap(m[w]);\n            for(auto\
    \ [c,k]:m[w]){ auto& x=m[v][c]; ans+=x*k; x+=k; }\n            m[w].clear();\n\
    \        }\n        m[v][color[v]]=1;\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FirstReturnColorTreePaths.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstReturnColorTreePaths.hpp
layout: document
title: "\u540C\u5024\u7AEF\u70B9\u30E9\u30D9\u30EB\u304C\u5185\u90E8\u3067\u73FE\u308C\
  \u306A\u3044\u6728\u306E\u5358\u7D14\u8DEF\u6570"
---

## 問題

色付きの木に対し、両端の色が一致し、その色が内部に現れない単純路の本数を求める。

## API

`first_return_color_tree_paths(parent, color)`。`parent` は根を `-1` とする親配列。色は任意の `int`。

## 計算量

時間 $O(N\log^2 N)$、空間 $O(N)$。

## なぜ正しいか

各部分木からその根を見たとき、途中に同色のない頂点数を色別に保つ。根と同色の子孫は根と組み合わせてから隠す。残る色は異なる子から一つずつ取った積だけ増える。各道を最浅共通祖先で一度だけ数える。併合では小さい辞書を移す。重複キーが半分以上ならその消滅に、それ以外なら辞書の定数倍率の成長に反復を課金できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstReturnColorTreePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(first_return_color_tree_paths({-1,0,1,1},{1,2,1,1})==3);
}
~~~
{% endraw %}

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportRootIndex.hpp
    title: daily/algorithm/detail/TransportRootIndex.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SameGenerationAncestorCohorts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameGenerationAncestorCohorts.hpp
  bundledCode: "#line 2 \"daily/algorithm/SameGenerationAncestorCohorts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SameGenerationAncestorCohorts.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/SameGenerationAncestorCohorts.hpp\"\
    \n\nnamespace eez::daily {\nclass SameGenerationAncestorCohorts {\n    transport_detail::RootIndex\
    \ idx;std::vector<std::vector<int>> by_depth;\n    static std::vector<int> augment(std::span<const\
    \ int> p){using namespace transport_detail;int n=size(p.size());\n        check(n<std::numeric_limits<int>::max());std::vector<int>\
    \ a(p.begin(),p.end());\n        for(int &x:a){check(x>=-1&&x<n);if(x==-1)x=n;}a.push_back(-1);return\
    \ a;}\npublic:\n    explicit SameGenerationAncestorCohorts(std::span<const int>\
    \ p):idx(augment(p)),by_depth(idx.tree.n){\n        for(int u:idx.po.at)by_depth[idx.tree.depth[u]].push_back(idx.po.first[u]);}\n\
    \    int count(int v,int k)const{using namespace transport_detail;check(k>=0&&0<=v&&v<idx.tree.root);int\
    \ h=idx.tree.depth[v];\n        if(k>=h)return 0;\n        int u=idx.jump(v,k);const\
    \ auto &row=by_depth[h];\n        return static_cast<int>(std::lower_bound(row.begin(),row.end(),idx.po.past[u])-std::lower_bound(row.begin(),row.end(),idx.po.first[u]))-1;}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameGenerationAncestorCohorts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameGenerationAncestorCohorts.hpp.html\n\
    #include \"detail/TransportRootIndex.hpp\"\n\nnamespace eez::daily {\nclass SameGenerationAncestorCohorts\
    \ {\n    transport_detail::RootIndex idx;std::vector<std::vector<int>> by_depth;\n\
    \    static std::vector<int> augment(std::span<const int> p){using namespace transport_detail;int\
    \ n=size(p.size());\n        check(n<std::numeric_limits<int>::max());std::vector<int>\
    \ a(p.begin(),p.end());\n        for(int &x:a){check(x>=-1&&x<n);if(x==-1)x=n;}a.push_back(-1);return\
    \ a;}\npublic:\n    explicit SameGenerationAncestorCohorts(std::span<const int>\
    \ p):idx(augment(p)),by_depth(idx.tree.n){\n        for(int u:idx.po.at)by_depth[idx.tree.depth[u]].push_back(idx.po.first[u]);}\n\
    \    int count(int v,int k)const{using namespace transport_detail;check(k>=0&&0<=v&&v<idx.tree.root);int\
    \ h=idx.tree.depth[v];\n        if(k>=h)return 0;\n        int u=idx.jump(v,k);const\
    \ auto &row=by_depth[h];\n        return static_cast<int>(std::lower_bound(row.begin(),row.end(),idx.po.past[u])-std::lower_bound(row.begin(),row.end(),idx.po.first[u]))-1;}\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SameGenerationAncestorCohorts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SameGenerationAncestorCohorts.hpp
layout: document
title: "\u540C\u3058\u4E16\u4EE3\u3067\u6307\u5B9A\u4EE3\u6570\u306E\u7956\u5148\u3092\
  \u5171\u6709\u3059\u308B\u99C5\u306E\u6570"
---

## 問題

親を高々一つ持つ森で、駅 v と k 代前の祖先が等しい同世代の別の駅を数える。該当する祖先がなければ 0 とする。

## API

`SameGenerationAncestorCohorts(parent)` で親が `-1` の各根を持つ森を構築。`count(v,k)` は `k` 代前が存在しなければ 0。`k=0` も 0。0 始まりの駅を使う。

## 計算量

構築時間・空間 $O(N\log N)$、照会 $O(\log N)$。

## なぜ正しいか

k 代前の点を二分累乗で求める。該当点と同世代かつその祖先の部分木に含まれる点だけが候補なので、深さ別の DFS 番号列に対して部分木区間の個数を二分探索し、自分を一つ引く。森を結ぶ仮想根を実祖先としない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SameGenerationAncestorCohorts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SameGenerationAncestorCohorts f(std::vector<int>{-1,0,0,-1});
    assert(f.count(1,1)==1 && f.count(1,2)==0);
}
~~~
{% endraw %}

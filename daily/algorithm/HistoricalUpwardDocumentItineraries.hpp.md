---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp
  bundledCode: "#line 2 \"daily/algorithm/HistoricalUpwardDocumentItineraries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp.html\n\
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
    };\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind\
    \ {\n    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n)\
    \ {}\n\n    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/HistoricalUpwardDocumentItineraries.hpp\"\
    \n#include <numeric>\n#line 7 \"daily/algorithm/HistoricalUpwardDocumentItineraries.hpp\"\
    \n\nnamespace eez::daily {\nstruct HistoricalUpwardDocumentItineraries {\n   \
    \ enum class Kind{link,dispatch,ask};\n    struct Event{Kind kind;int a,b;\n \
    \       static Event link(int child,int parent){return {Kind::link,child,parent};}\n\
    \        static Event dispatch(int sender){return {Kind::dispatch,sender,0};}\n\
    \        static Event ask(int station,int doc){return {Kind::ask,station,doc};}\n\
    \    };\n    static std::vector<bool> solve(int n,std::span<const Event> events){\n\
    \        using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());UnionFind\
    \ d(n);std::vector<int> p(n+1,n),root(n);p[n]=-1;\n        std::iota(root.begin(),root.end(),0);std::vector<std::pair<int,int>>\
    \ docs,ask;\n        for(auto [k,a,b]:events){check(0<=a&&a<n);\n            if(k==Kind::link){check(0<=b&&b<n&&p[a]==n&&!d.same(a,b));int\
    \ top=root[d.leader(b)];p[a]=b;d.merge(a,b);root[d.leader(a)]=top;}\n        \
    \    else if(k==Kind::dispatch)docs.emplace_back(a,root[d.leader(a)]);\n     \
    \       else{check(k==Kind::ask&&0<=b&&std::size_t(b)<docs.size());ask.emplace_back(a,b);}}\n\
    \        Tree t(p);Preorder po(t);std::vector<bool> result;for(auto [u,j]:ask){auto\
    \ [s,r]=docs[j];\n            result.push_back(po.contains(r,u)&&po.contains(u,s));}return\
    \ result;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HistoricalUpwardDocumentItineraries.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\nstruct HistoricalUpwardDocumentItineraries\
    \ {\n    enum class Kind{link,dispatch,ask};\n    struct Event{Kind kind;int a,b;\n\
    \        static Event link(int child,int parent){return {Kind::link,child,parent};}\n\
    \        static Event dispatch(int sender){return {Kind::dispatch,sender,0};}\n\
    \        static Event ask(int station,int doc){return {Kind::ask,station,doc};}\n\
    \    };\n    static std::vector<bool> solve(int n,std::span<const Event> events){\n\
    \        using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());UnionFind\
    \ d(n);std::vector<int> p(n+1,n),root(n);p[n]=-1;\n        std::iota(root.begin(),root.end(),0);std::vector<std::pair<int,int>>\
    \ docs,ask;\n        for(auto [k,a,b]:events){check(0<=a&&a<n);\n            if(k==Kind::link){check(0<=b&&b<n&&p[a]==n&&!d.same(a,b));int\
    \ top=root[d.leader(b)];p[a]=b;d.merge(a,b);root[d.leader(a)]=top;}\n        \
    \    else if(k==Kind::dispatch)docs.emplace_back(a,root[d.leader(a)]);\n     \
    \       else{check(k==Kind::ask&&0<=b&&std::size_t(b)<docs.size());ask.emplace_back(a,b);}}\n\
    \        Tree t(p);Preorder po(t);std::vector<bool> result;for(auto [u,j]:ask){auto\
    \ [s,r]=docs[j];\n            result.push_back(po.contains(r,u)&&po.contains(u,s));}return\
    \ result;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/HistoricalUpwardDocumentItineraries.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HistoricalUpwardDocumentItineraries.hpp
layout: document
title: "\u89AA\u8FBA\u306E\u9010\u6B21\u8FFD\u52A0\u3068\u904E\u53BB\u6642\u70B9\u306E\
  \u7956\u5148\u95A2\u4FC2\u30AF\u30A8\u30EA"
---

## 問題

親リンクが後から追加される組織で、文書は発送時の全祖先を上る。指定した文書がある駅を実際に経由したかを、発送後の照会に答える。

## API

`HistoricalUpwardDocumentItineraries::solve(n, events)`。`Event::link(child,parent)` はまだ親のない駅に親を設定し、`dispatch(sender)` は 0 始まりで新しい文書 ID を採番、`ask(station,doc)` は既に発送済みの文書について照会する。閉路と二重親は例外。

## 計算量

時間 $O((N+Q)\alpha(N))$、空間 $O(N+Q)$。

## なぜ正しいか

親は一度決まると変わらないので、発送時の文書の経路は最終森の「発送元から当時の成分の根まで」の区間になる。Union-Find で当時の根を発送ごとに記録し、最終森の DFS 区間で照会駅がこの二点の間の祖先かを確認する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HistoricalUpwardDocumentItineraries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=HistoricalUpwardDocumentItineraries; using E=R::Event;
    const std::vector<E> e{E::link(1,0),E::dispatch(1),E::link(0,2),E::ask(0,0),E::ask(2,0)};
    assert((R::solve(3,e)==std::vector<bool>{true,false}));
}
~~~
{% endraw %}

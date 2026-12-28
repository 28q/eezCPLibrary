---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumDiameterRingRoadRetirement.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/MinimumDiameterRingRoadRetirement.hpp\"\
    \n\nnamespace eez::daily {\nstruct MinimumDiameterRingRoadRetirement {\n    struct\
    \ Road{int u,v;std::uint32_t length;};struct Plan{int road;std::uint64_t diameter;};\n\
    \    static Plan best(int n,const std::vector<Road>& e) {\n        using namespace\
    \ transport_detail;check(n>=1&&size(e.size())==n);UnionFind f(n);std::vector<std::vector<int>>adj(n);\n\
    \        for(int i=0;i<n;++i){auto [u,v,w]=e[i];(void)w;check(u>=0&&u<n&&v>=0&&v<n);f.merge(u,v);adj[u].push_back(i);adj[v].push_back(i);}check(f.component_count()==1);\n\
    \        auto other=[&](int i,int v){return e[i].u==v?e[i].v:e[i].u;};std::vector<std::size_t>deg(n);std::vector<int>q;\n\
    \        for(int i=0;i<n;++i){deg[i]=adj[i].size();if(deg[i]==1)q.push_back(i);}\n\
    \        std::vector<bool>gone(n);std::vector<U>h(n);U internal=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i){int v=q[i];for(int id:adj[v])if(!gone[id]){\n          \
    \  gone[id]=true;int u=other(id,v);U x=h[v]+e[id].length;internal=std::max(internal,x+h[u]);h[u]=std::max(h[u],x);--deg[v];if(--deg[u]==1)q.push_back(u);}}\n\
    \        int start=0;while(!deg[start])++start;int v=start,last=-1;std::vector<int>ring,edge;\n\
    \        do {ring.push_back(v);int next=-1;for(int id:adj[v])if(!gone[id]&&id!=last){next=id;break;}check(next>=0);\n\
    \            edge.push_back(next);last=next;v=other(next,v);}while(v!=start);\n\
    \        struct S{U len,left,right,wide;};auto join=[](S a,U w,S b){return S{a.len+w+b.len,std::max(a.left,a.len+w+b.left),std::max(b.right,b.len+w+a.right),std::max({a.wide,b.wide,a.right+w+b.left})};};\n\
    \        int k=size(ring.size());std::vector<S>pre(k),suf(k);for(int i=0;i<k;++i)pre[i]=suf[i]=S{0,h[ring[i]],h[ring[i]],0};\n\
    \        for(int i=1;i<k;++i)pre[i]=join(pre[i-1],e[edge[i-1]].length,pre[i]);\n\
    \        for(int i=k-1;i>0;--i)suf[i-1]=join(suf[i-1],e[edge[i-1]].length,suf[i]);\n\
    \        Plan best{edge.back(),std::max(internal,pre.back().wide)};\n        for(int\
    \ i=0;i+1<k;++i){U diameter=std::max(internal,join(suf[i+1],e[edge.back()].length,pre[i]).wide);\n\
    \            if(diameter<best.diameter)best={edge[i],diameter};}\n        return\
    \ best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n\nnamespace eez::daily {\nstruct MinimumDiameterRingRoadRetirement {\n    struct\
    \ Road{int u,v;std::uint32_t length;};struct Plan{int road;std::uint64_t diameter;};\n\
    \    static Plan best(int n,const std::vector<Road>& e) {\n        using namespace\
    \ transport_detail;check(n>=1&&size(e.size())==n);UnionFind f(n);std::vector<std::vector<int>>adj(n);\n\
    \        for(int i=0;i<n;++i){auto [u,v,w]=e[i];(void)w;check(u>=0&&u<n&&v>=0&&v<n);f.merge(u,v);adj[u].push_back(i);adj[v].push_back(i);}check(f.component_count()==1);\n\
    \        auto other=[&](int i,int v){return e[i].u==v?e[i].v:e[i].u;};std::vector<std::size_t>deg(n);std::vector<int>q;\n\
    \        for(int i=0;i<n;++i){deg[i]=adj[i].size();if(deg[i]==1)q.push_back(i);}\n\
    \        std::vector<bool>gone(n);std::vector<U>h(n);U internal=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i){int v=q[i];for(int id:adj[v])if(!gone[id]){\n          \
    \  gone[id]=true;int u=other(id,v);U x=h[v]+e[id].length;internal=std::max(internal,x+h[u]);h[u]=std::max(h[u],x);--deg[v];if(--deg[u]==1)q.push_back(u);}}\n\
    \        int start=0;while(!deg[start])++start;int v=start,last=-1;std::vector<int>ring,edge;\n\
    \        do {ring.push_back(v);int next=-1;for(int id:adj[v])if(!gone[id]&&id!=last){next=id;break;}check(next>=0);\n\
    \            edge.push_back(next);last=next;v=other(next,v);}while(v!=start);\n\
    \        struct S{U len,left,right,wide;};auto join=[](S a,U w,S b){return S{a.len+w+b.len,std::max(a.left,a.len+w+b.left),std::max(b.right,b.len+w+a.right),std::max({a.wide,b.wide,a.right+w+b.left})};};\n\
    \        int k=size(ring.size());std::vector<S>pre(k),suf(k);for(int i=0;i<k;++i)pre[i]=suf[i]=S{0,h[ring[i]],h[ring[i]],0};\n\
    \        for(int i=1;i<k;++i)pre[i]=join(pre[i-1],e[edge[i-1]].length,pre[i]);\n\
    \        for(int i=k-1;i>0;--i)suf[i-1]=join(suf[i-1],e[edge[i-1]].length,suf[i]);\n\
    \        Plan best{edge.back(),std::max(internal,pre.back().wide)};\n        for(int\
    \ i=0;i+1<k;++i){U diameter=std::max(internal,join(suf[i+1],e[edge.back()].length,pre[i]).wide);\n\
    \            if(diameter<best.diameter)best={edge[i],diameter};}\n        return\
    \ best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
  requiredBy:
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
layout: document
title: "\u4E00\u9589\u8DEF\u7DB2\u304B\u3089\u4E00\u672C\u9053\u8DEF\u3092\u5916\u3057\
  \u305F\u5F8C\u306E\u76F4\u5F84\u3092\u6700\u5C0F\u5316"
---

## 問題

連結で頂点と道路の個数が等しい重み付き無向網が与えられる。連結を保って一本道路を外した後の最大駅間距離が最小となる除去辺と直径を求める。

## API

`MinimumDiameterRingRoadRetirement::best(n,edges)` は `{road,diameter}`。`Road{u,v,length}` は無向、長さは `uint32_t`。頂点数と辺数が等しい連結網。自己ループや二重辺で構成される閉路にも対応する。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

葉を順に除いて各閉路駅の枝の最大高さと枝内直径を求める。閉路を一辺で切ると、残る閉路駅は一本道になる。連続区間ごとに長さ、両端から最遠の距離、内部の最大距離を持つ。隣接区間を結ぶと、両区間をまたぐ道の最大値は両方の最遠距離と連結辺長の和。前後の区間をそれぞれ一度集計すれば、全切断候補を定数時間ずつで比較できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumDiameterRingRoadRetirement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=MinimumDiameterRingRoadRetirement;
    std::vector<R::Road> e{{0,1,9},{1,2,2},{2,0,1}};
    auto z=R::best(3,e);
    assert(z.road==0 && z.diameter==3);
}
~~~
{% endraw %}

---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/MonochromeLeafTreeRegions.hpp
    title: "\u672B\u7AEF\u99C5\u304C\u3059\u3079\u3066\u540C\u3058\u8272\u306E\u9023\
      \u7D50\u306A\u6A39\u72B6\u8DEF\u7DDA\u533A"
  - icon: ':warning:'
    path: daily/algorithm/SameLineTerminalDistanceTotals.hpp
    title: "\u540C\u4E00\u8DEF\u7DDA\u30B0\u30EB\u30FC\u30D7\u306E\u99C5\u5BFE\u8DDD\
      \u96E2\u3092\u8272\u3054\u3068\u306B\u5408\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/SeparateMarkedTreeStations.hpp
    title: "\u6307\u5B9A\u99C5\u3092\u6B8B\u3057\u3066\u4E92\u3044\u306B\u884C\u304D\
      \u6765\u3067\u304D\u306A\u304F\u3059\u308B\u6700\u5C11\u306E\u4E2D\u7D99\u99C5\
      \u4F11\u6B62\u6570"
  - icon: ':warning:'
    path: daily/tree/TreePathCoverageIndex.hpp
    title: "\u8907\u6570\u306E\u6728\u4E0A\u30D1\u30B9\u306B\u8986\u308F\u308C\u308B\
      \u9802\u70B9\u30FB\u8FBA\u306E\u9806\u4F4D"
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  - icon: ':warning:'
    path: tests/tree_path_coverage_index.cpp
    title: tests/tree_path_coverage_index.cpp
  - icon: ':warning:'
    path: tests/virtual_forest.cpp
    title: tests/virtual_forest.cpp
  - icon: ':warning:'
    path: verify/custom/tree_path_coverage_index.cpp
    title: verify/custom/tree_path_coverage_index.cpp
  - icon: ':warning:'
    path: verify/custom/virtual_forest.cpp
    title: verify/custom/virtual_forest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/VirtualForest.hpp
  bundledCode: "#line 2 \"daily/tree/VirtualForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 6 \"daily/tree/HeavyLightDecomposition.hpp\"\n#include\
    \ <limits>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r;\
    \ bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 11 \"daily/tree/VirtualForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VirtualForest {\n    std::vector<int> vertices,parent,terminal_index,order;\n\
    \n    template<class Emit>\n    void for_each_edge(Emit emit) const {\n      \
    \  for(int child:order)\n            if(const int p=parent[child];p>=0)\n    \
    \            emit(p,child,vertices[p],vertices[child]);\n    }\n};\n\n// The oracle\
    \ uses one preorder and subtree end convention per component.\ntemplate<class\
    \ Component,class Preorder,class SubtreeEnd,class LCA>\nVirtualForest make_virtual_forest(int\
    \ n,std::span<const int> terminals,\n                                  std::span<const\
    \ int> anchors,\n                                  Component component,Preorder\
    \ preorder,SubtreeEnd subtree_end,LCA lca) {\n    if(n<0)throw std::invalid_argument(\"\
    negative virtual forest size\");\n    using Key=std::tuple<int,int,int>; // component,\
    \ preorder, original vertex\n    const auto key=[&](int v) ->Key{\n        if(v<0\
    \ || v>=n)throw std::out_of_range(\"virtual forest vertex\");\n        return\
    \ {component(v),preorder(v),v};\n    };\n    std::vector<Key> nodes,roots;\n \
    \   roots.reserve(anchors.size());\n    for(int v:anchors)roots.push_back(key(v));\n\
    \    const auto unique_sort=[](auto& a){\n        std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    };\n    unique_sort(roots);\n    for(std::size_t i=1;i<roots.size();++i)\n\
    \        if(std::get<0>(roots[i-1])==std::get<0>(roots[i]))\n            throw\
    \ std::invalid_argument(\"multiple reroot anchors in one component\");\n    if(terminals.size()>nodes.max_size()-roots.size())\n\
    \        throw std::length_error(\"too many virtual terminals\");\n    nodes.reserve(terminals.size()+roots.size());\n\
    \    for(int v:terminals)nodes.push_back(key(v));\n    nodes.insert(nodes.end(),roots.begin(),roots.end());\n\
    \    unique_sort(nodes);\n    const auto count=nodes.size();\n    for(std::size_t\
    \ i=1;i<count;++i){\n        const auto [p,pi,u]=nodes[i-1];\n        const auto\
    \ [q,qi,v]=nodes[i];\n        if(p==q) {\n            const auto a=key(lca(u,v));\n\
    \            if(std::get<0>(a)!=p) throw std::invalid_argument(\"invalid virtual\
    \ forest LCA\");\n            nodes.push_back(a);\n        }\n    }\n    unique_sort(nodes);\n\
    \    VirtualForest out;\n    out.vertices.reserve(nodes.size());out.parent.reserve(nodes.size());out.order.reserve(nodes.size());\n\
    \    std::vector<int> stack;\n    std::size_t anchor=0;\n    for(std::size_t l=0;l<nodes.size();){\n\
    \        const auto group=std::get<0>(nodes[l]);\n        const bool reroot=anchor<roots.size()\
    \ && std::get<0>(roots[anchor])==group;\n        std::size_t r=l;\n        stack.clear();\n\
    \        while(r<nodes.size() && std::get<0>(nodes[r])==group){\n            const\
    \ auto [c,pos,v]=nodes[r];\n            while(!stack.empty() && subtree_end(out.vertices[stack.back()])<=pos)stack.pop_back();\n\
    \            out.vertices.push_back(v);\n            out.parent.push_back(stack.empty()?-1:stack.back());\n\
    \            stack.push_back(int(r++));\n        }\n        if(!reroot) {\n  \
    \          for(auto i=l;i<r;++i)out.order.push_back(int(i));\n        }else{\n\
    \            const int root=int(std::lower_bound(nodes.begin()+l,nodes.begin()+r,roots[anchor++])-nodes.begin());\n\
    \            // Reverse just the original root-to-anchor path, then traverse.\n\
    \            int previous=-1;\n            for(int v=root;v>=0;){\n          \
    \      const int next=out.parent[v];out.parent[v]=previous;previous=v;v=next;\n\
    \            }\n            std::vector<std::vector<int>> children(r-l);\n   \
    \         for(auto i=l;i<r;++i)if(out.parent[i]>=0)children[out.parent[i]-l].push_back(int(i));\n\
    \            stack.clear();stack.push_back(root);\n            while(!stack.empty()){\n\
    \                const int x=stack.back();stack.pop_back();out.order.push_back(x);\n\
    \                for(auto i=children[x-l].rbegin();i!=children[x-l].rend();++i)stack.push_back(*i);\n\
    \            }\n        }\n        l=r;\n    }\n    out.terminal_index.reserve(terminals.size());\n\
    \    for(int v:terminals)\n        out.terminal_index.push_back(int(std::lower_bound(nodes.begin(),nodes.end(),key(v))-nodes.begin()));\n\
    \    return out;\n}\n\ninline VirtualForest make_virtual_forest(const HeavyLightDecomposition&\
    \ hld,\n                                         std::span<const int> terminals,\n\
    \                                         std::span<const int> anchors={}) {\n\
    \    return make_virtual_forest(hld.size(),terminals,anchors,[](int){return 0;},\n\
    \        [&](int v){return hld.position(v);},[&](int v){return hld.subtree(v).second;},\n\
    \        [&](int u,int v){return hld.lca(u,v);});\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/VirtualForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n#include \"HeavyLightDecomposition.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VirtualForest {\n    std::vector<int> vertices,parent,terminal_index,order;\n\
    \n    template<class Emit>\n    void for_each_edge(Emit emit) const {\n      \
    \  for(int child:order)\n            if(const int p=parent[child];p>=0)\n    \
    \            emit(p,child,vertices[p],vertices[child]);\n    }\n};\n\n// The oracle\
    \ uses one preorder and subtree end convention per component.\ntemplate<class\
    \ Component,class Preorder,class SubtreeEnd,class LCA>\nVirtualForest make_virtual_forest(int\
    \ n,std::span<const int> terminals,\n                                  std::span<const\
    \ int> anchors,\n                                  Component component,Preorder\
    \ preorder,SubtreeEnd subtree_end,LCA lca) {\n    if(n<0)throw std::invalid_argument(\"\
    negative virtual forest size\");\n    using Key=std::tuple<int,int,int>; // component,\
    \ preorder, original vertex\n    const auto key=[&](int v) ->Key{\n        if(v<0\
    \ || v>=n)throw std::out_of_range(\"virtual forest vertex\");\n        return\
    \ {component(v),preorder(v),v};\n    };\n    std::vector<Key> nodes,roots;\n \
    \   roots.reserve(anchors.size());\n    for(int v:anchors)roots.push_back(key(v));\n\
    \    const auto unique_sort=[](auto& a){\n        std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    };\n    unique_sort(roots);\n    for(std::size_t i=1;i<roots.size();++i)\n\
    \        if(std::get<0>(roots[i-1])==std::get<0>(roots[i]))\n            throw\
    \ std::invalid_argument(\"multiple reroot anchors in one component\");\n    if(terminals.size()>nodes.max_size()-roots.size())\n\
    \        throw std::length_error(\"too many virtual terminals\");\n    nodes.reserve(terminals.size()+roots.size());\n\
    \    for(int v:terminals)nodes.push_back(key(v));\n    nodes.insert(nodes.end(),roots.begin(),roots.end());\n\
    \    unique_sort(nodes);\n    const auto count=nodes.size();\n    for(std::size_t\
    \ i=1;i<count;++i){\n        const auto [p,pi,u]=nodes[i-1];\n        const auto\
    \ [q,qi,v]=nodes[i];\n        if(p==q) {\n            const auto a=key(lca(u,v));\n\
    \            if(std::get<0>(a)!=p) throw std::invalid_argument(\"invalid virtual\
    \ forest LCA\");\n            nodes.push_back(a);\n        }\n    }\n    unique_sort(nodes);\n\
    \    VirtualForest out;\n    out.vertices.reserve(nodes.size());out.parent.reserve(nodes.size());out.order.reserve(nodes.size());\n\
    \    std::vector<int> stack;\n    std::size_t anchor=0;\n    for(std::size_t l=0;l<nodes.size();){\n\
    \        const auto group=std::get<0>(nodes[l]);\n        const bool reroot=anchor<roots.size()\
    \ && std::get<0>(roots[anchor])==group;\n        std::size_t r=l;\n        stack.clear();\n\
    \        while(r<nodes.size() && std::get<0>(nodes[r])==group){\n            const\
    \ auto [c,pos,v]=nodes[r];\n            while(!stack.empty() && subtree_end(out.vertices[stack.back()])<=pos)stack.pop_back();\n\
    \            out.vertices.push_back(v);\n            out.parent.push_back(stack.empty()?-1:stack.back());\n\
    \            stack.push_back(int(r++));\n        }\n        if(!reroot) {\n  \
    \          for(auto i=l;i<r;++i)out.order.push_back(int(i));\n        }else{\n\
    \            const int root=int(std::lower_bound(nodes.begin()+l,nodes.begin()+r,roots[anchor++])-nodes.begin());\n\
    \            // Reverse just the original root-to-anchor path, then traverse.\n\
    \            int previous=-1;\n            for(int v=root;v>=0;){\n          \
    \      const int next=out.parent[v];out.parent[v]=previous;previous=v;v=next;\n\
    \            }\n            std::vector<std::vector<int>> children(r-l);\n   \
    \         for(auto i=l;i<r;++i)if(out.parent[i]>=0)children[out.parent[i]-l].push_back(int(i));\n\
    \            stack.clear();stack.push_back(root);\n            while(!stack.empty()){\n\
    \                const int x=stack.back();stack.pop_back();out.order.push_back(x);\n\
    \                for(auto i=children[x-l].rbegin();i!=children[x-l].rend();++i)stack.push_back(*i);\n\
    \            }\n        }\n        l=r;\n    }\n    out.terminal_index.reserve(terminals.size());\n\
    \    for(int v:terminals)\n        out.terminal_index.push_back(int(std::lower_bound(nodes.begin(),nodes.end(),key(v))-nodes.begin()));\n\
    \    return out;\n}\n\ninline VirtualForest make_virtual_forest(const HeavyLightDecomposition&\
    \ hld,\n                                         std::span<const int> terminals,\n\
    \                                         std::span<const int> anchors={}) {\n\
    \    return make_virtual_forest(hld.size(),terminals,anchors,[](int){return 0;},\n\
    \        [&](int v){return hld.position(v);},[&](int v){return hld.subtree(v).second;},\n\
    \        [&](int u,int v){return hld.lca(u,v);});\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/VirtualForest.hpp
  requiredBy:
  - daily/algorithm/SameLineTerminalDistanceTotals.hpp
  - daily/algorithm/MonochromeLeafTreeRegions.hpp
  - daily/algorithm/SeparateMarkedTreeStations.hpp
  - daily/tree/TreePathCoverageIndex.hpp
  - verify/custom/tree_path_coverage_index.cpp
  - verify/custom/virtual_forest.cpp
  - tests/tree_path_coverage_index.cpp
  - tests/virtual_forest.cpp
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/official2_29.cpp
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/official2_30.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/VirtualForest.hpp
layout: document
title: "\u4EEE\u60F3\u68EE\u3068\u5411\u304D\u4ED8\u304D\u7D4C\u8DEF"
---

森と指定頂点の列に対して、各成分で指定頂点同士を結ぶ経路を、補助頂点と圧縮辺で表す仮想森を求める。
仮想辺は元の森のパスに対応し、元の辺は異なる仮想辺に重複して現れません。

## API

- `make_virtual_forest(hld,terminals,anchors={})`：重軽分解済みの木から構築。
- `make_virtual_forest(n,terminals,anchors,component,preorder,subtree_end,lca)`：
  一般の森用。成分IDと、各成分内で一貫した DFS 前順・半開部分木区間を返す
  コールバックを渡します。LCA は同じ成分にだけ問い合わせます。
- `anchors` は追加で含める頂点です。成分ごとに異なる頂点を二つ以上指定することはできず、
  その頂点を仮想木の根にします。その頂点までの経路も含むため、端点だけを結ぶ部分木より大きくなる場合があります。
  同じ頂点の重複指定は一つにまとめます。端点がない成分でも、指定すれば 1 頂点が残ります。
- `vertices` は圧縮ID順の元頂点、`parent` は圧縮親ID（根は −1）。
  `terminal_index` は入力位置から圧縮IDへの写像で、重複入力も保存します。
  `order` は親が子より先に現れる走査順です。根を変えると圧縮 ID の大小と親子の順序は一致しないことがあります。
- `for_each_edge(emit)` は `emit(parent_id,child_id,original_from,original_to)` を
  根から子に向かう順で呼びます。経路上の非可換な集約には元の端点をこの順で使います。

## 計算量

前順で隣接する頂点の LCA を追加し、最も近い祖先と結びます。
端点と根指定を重複込みで $K$ 件とすると、LCA 以外は時間 $O(K\log K)$（$K\le1$ は定数時間）、領域 $O(K)$。
LCA の呼び出しは最大 $\max(0,K-1)$ 回です。前順・成分 ID・部分木末尾の照会が定数時間の場合の上界です。
重軽分解版では LCA が $O(\log N)$ なので、$K,N\geq 2$ では全体で $O(K\log(KN))$。$K\leq 1$ なら定数時間です。元の頂点数に比例した領域を照会ごとに確保しません。

```cpp
#include <cassert>
#include "daily/tree/VirtualForest.hpp"
int main(){
    const std::pair<int,int> edges[] = { {0,1}, {1,2} };
    const int terminals[] = {0,2,2}, anchor[] = {2};
    const eez::daily::HeavyLightDecomposition hld(3,edges);
    const auto v=eez::daily::make_virtual_forest(hld,terminals,anchor);
    assert(v.vertices.size()==2 && v.vertices[v.order[0]]==2);
    assert(v.terminal_index[1]==v.terminal_index[2]);
}
```

木上の最小 Steiner 部分木の頂点数を数える
[ABC368 D](https://atcoder.jp/contests/abc368/tasks/abc368_d) は特殊例です。

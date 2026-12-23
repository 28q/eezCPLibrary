---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LeafRoutedEdgeSwaps.hpp
    title: "\u8FBA\u4EA4\u63DB\u306B\u3088\u308B\u5217\u306E\u4E26\u3079\u66FF\u3048\
      \uFF08\u51FA\u529B\u56DE\u6570\u306E\u4E0A\u9650\u3092\u4FDD\u8A3C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://atcoder.jp/contests/abc233/tasks/abc233_f
  bundledCode: "#line 1 \"verification/abc233f_leaf_routing.cpp\"\n// Local sample/constructed-case\
    \ adapter: https://atcoder.jp/contests/abc233/tasks/abc233_f\n// Official constraints\
    \ imply sum s*(s-1)/2 <= 499500 < 500000. No online verdict.\n#line 2 \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafRoutedEdgeSwaps.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 7 \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\
    \n#include <map>\n#include <numeric>\n#include <optional>\n#include <span>\n#line\
    \ 14 \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\n\nnamespace eez::daily {\n\n\
    // A capped-length witness for undirected edge swaps. Distinct occurrences of\n\
    // the same value are eligible; the chosen schedule is not necessarily shortest.\n\
    class LeafRoutedEdgeSwaps {\n    using S=std::size_t;using U=std::uint64_t;\n\
    \    std::vector<int> parent_,depth_;\n    std::vector<S> edge_;\n    std::vector<std::pair<int,int>>\
    \ routes_; // one tree path per fixed leaf\n    U count_=0,bound_=0;\n    LeafRoutedEdgeSwaps()=default;\n\
    \n    // Call visit(child) for each successive edge (child,parent[child]) on a->b.\n\
    \    template<class F> void walk(int a,int b,std::vector<int>& tail,F visit) const\
    \ {\n        tail.clear();\n        while(depth_[a]>depth_[b]){visit(a);a=parent_[a];}\n\
    \        while(depth_[b]>depth_[a]){tail.push_back(b);b=parent_[b];}\n       \
    \ while(a!=b){visit(a);a=parent_[a];tail.push_back(b);b=parent_[b];}\n       \
    \ for(auto it=tail.rbegin();it!=tail.rend();++it)visit(*it);\n    }\npublic:\n\
    \    U count() const {return count_;}\n    U component_bound() const {return bound_;}\
    \ // sum s(s-1)/2 over components\n    // id is a zero-based index into the original\
    \ edge span, even for multigraphs.\n    template<class Emit> void for_each_edge(Emit\
    \ emit) const {\n        std::vector<int> tail;\n        for(auto [a,b]:routes_)\
    \ walk(a,b,tail,[&](int child){emit(edge_[child]);});\n    }\n\n    template<class\
    \ Seq> static std::optional<LeafRoutedEdgeSwaps> build(\n        const Seq& p,const\
    \ Seq& q,std::span<const std::pair<int,int>> edges) {\n        if(p.size()!=q.size())return\
    \ std::nullopt;\n        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many swap positions\");\n        const\
    \ int n=static_cast<int>(p.size());\n        UnionFind uf(static_cast<std::uint32_t>(n));\n\
    \        std::vector<std::vector<std::pair<int,S>>> tree(n);\n        for(S id=0;id<edges.size();++id){\n\
    \            const auto [a,b]=edges[id];\n            if(a<0 || a>=n || b<0 ||\
    \ b>=n)throw std::out_of_range(\"swap edge endpoint\");\n            if(uf.merge(a,b)){tree[a].emplace_back(b,id);tree[b].emplace_back(a,id);}\n\
    \        }\n\n        // Match target tokens inside each component without disturbing\
    \ correct\n        // positions just to choose another equal-valued occurrence.\n\
    \        using Key=std::pair<int,typename Seq::value_type>;\n        std::map<Key,std::vector<int>>\
    \ spare;\n        std::vector<int> target(n);\n        for(int i=0;i<n;++i)if(p[i]!=q[i])spare[{uf.leader(i),p[i]}].push_back(i);\n\
    \        for(int i=0;i<n;++i){\n            if(p[i]==q[i]){target[i]=i;continue;}\n\
    \            auto it=spare.find({uf.leader(i),q[i]});\n            if(it==spare.end()\
    \ || it->second.empty())return std::nullopt;\n            target[i]=it->second.back();it->second.pop_back();\n\
    \        }\n\n        LeafRoutedEdgeSwaps out;\n        out.parent_.assign(n,-2);out.depth_.resize(n);out.edge_.resize(n);\n\
    \        std::vector<int> order;order.reserve(n);\n        for(int root=0;root<n;++root)if(out.parent_[root]==-2){\n\
    \            const S begin=order.size();\n            order.push_back(root);out.parent_[root]=-1;\n\
    \            for(S j=begin;j<order.size();++j){\n                const int a=order[j];\n\
    \                for(auto [b,id]:tree[a])if(b!=out.parent_[a]){\n            \
    \        out.parent_[b]=a;out.depth_[b]=out.depth_[a]+1;out.edge_[b]=id;\n   \
    \                 order.push_back(b);\n                }\n            }\n    \
    \        const U s=order.size()-begin;out.bound_+=s*(s-1)/2;\n        }\n\n  \
    \      std::vector<int> at(n),where,tail;\n        std::iota(at.begin(),at.end(),0);where=at;\n\
    \        for(auto it=order.rbegin();it!=order.rend();++it){\n            const\
    \ int leaf=*it,src=where[target[leaf]];\n            if(src==leaf)continue;\n\
    \            // Positions visited earlier have been peeled. The path connecting\n\
    \            // two remaining positions stays in their remaining tree.\n     \
    \       out.routes_.emplace_back(src,leaf);\n            out.walk(src,leaf,tail,[&](int\
    \ a){\n                const int b=out.parent_[a];std::swap(at[a],at[b]);\n  \
    \              where[at[a]]=a;where[at[b]]=b;++out.count_;\n            });\n\
    \        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 4 \"verification/abc233f_leaf_routing.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #line 7 \"verification/abc233f_leaf_routing.cpp\"\nint main() {\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n;if(!(std::cin>>n))return 1;\n    std::vector<int> p(n),q(n);for(int&\
    \ x:p)std::cin>>x;std::iota(q.begin(),q.end(),1);\n    int m;std::cin>>m;std::vector<std::pair<int,int>>\
    \ e(m);\n    for(auto& [u,v]:e){std::cin>>u>>v;--u;--v;}\n    auto h=eez::daily::LeafRoutedEdgeSwaps::build(p,q,e);\n\
    \    if(!h){std::cout<<\"-1\\n\";return 0;}\n    assert(h->count()<=h->component_bound()\
    \ && h->component_bound()<=500000);\n    std::cout<<h->count()<<'\\n';bool first=true;\n\
    \    h->for_each_edge([&](std::size_t id){if(!first)std::cout<<' ';std::cout<<id+1;first=false;});\n\
    \    std::cout<<'\\n';\n}\n"
  code: "// Local sample/constructed-case adapter: https://atcoder.jp/contests/abc233/tasks/abc233_f\n\
    // Official constraints imply sum s*(s-1)/2 <= 499500 < 500000. No online verdict.\n\
    #include \"daily/algorithm/LeafRoutedEdgeSwaps.hpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <numeric>\nint main() {\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n;if(!(std::cin>>n))return 1;\n    std::vector<int> p(n),q(n);for(int&\
    \ x:p)std::cin>>x;std::iota(q.begin(),q.end(),1);\n    int m;std::cin>>m;std::vector<std::pair<int,int>>\
    \ e(m);\n    for(auto& [u,v]:e){std::cin>>u>>v;--u;--v;}\n    auto h=eez::daily::LeafRoutedEdgeSwaps::build(p,q,e);\n\
    \    if(!h){std::cout<<\"-1\\n\";return 0;}\n    assert(h->count()<=h->component_bound()\
    \ && h->component_bound()<=500000);\n    std::cout<<h->count()<<'\\n';bool first=true;\n\
    \    h->for_each_edge([&](std::size_t id){if(!first)std::cout<<' ';std::cout<<id+1;first=false;});\n\
    \    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/LeafRoutedEdgeSwaps.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: verification/abc233f_leaf_routing.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verification/abc233f_leaf_routing.cpp
layout: document
redirect_from:
- /library/verification/abc233f_leaf_routing.cpp
- /library/verification/abc233f_leaf_routing.cpp.html
title: verification/abc233f_leaf_routing.cpp
---

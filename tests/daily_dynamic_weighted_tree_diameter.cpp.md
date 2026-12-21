---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/DynamicWeightedTreeDiameter.hpp
    title: "\u8FBA\u91CD\u307F\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u306E\u76F4\
      \u5F84 (DynamicWeightedTreeDiameter)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/DynamicWeightedTreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicWeightedTreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct DynamicDiameterEdge { int u,v; long long weight;\
    \ };\nstruct DynamicDiameterResult { long long length; int u,v; };\n\nclass DynamicWeightedTreeDiameter\
    \ {\n    using I = long long;\n    using Id = std::size_t;\n    static constexpr\
    \ I limit = std::numeric_limits<I>::max()/4;\n    struct Peak { I value; int endpoint;\
    \ };\n    struct Node {\n        Peak high{}, left{}, right{};\n        I low\
    \ = 0, lazy = 0;\n        DynamicDiameterResult path{};\n    };\n    struct Euler\
    \ { int v; I depth; };\n    std::vector<Node> data;\n    std::vector<std::pair<Id,Id>>\
    \ interval;\n    std::vector<I> weights;\n    Id length = 0;\n    I total = 0;\n\
    \n    static Peak choose(Peak a,Peak b) { return a.value >= b.value ? a : b; }\n\
    \    static DynamicDiameterResult choose(DynamicDiameterResult a,DynamicDiameterResult\
    \ b) {\n        return a.length >= b.length ? a : b;\n    }\n    static Node merge(const\
    \ Node& a,const Node& b) {\n        Node out;\n        out.high = choose(a.high,b.high);\n\
    \        out.low = std::max(a.low,b.low);\n        out.left = choose(choose(a.left,b.left),{a.high.value+b.low,a.high.endpoint});\n\
    \        out.right = choose(choose(a.right,b.right),{a.low+b.high.value,b.high.endpoint});\n\
    \        out.path = choose(choose(a.path,b.path),\n                          {a.left.value+b.high.value,a.left.endpoint,b.high.endpoint});\n\
    \        out.path = choose(out.path,{a.high.value+b.right.value,a.high.endpoint,b.right.endpoint});\n\
    \        return out;\n    }\n    void build(Id p,Id l,Id r,const std::vector<Euler>&\
    \ tour) {\n        if (r-l == 1) {\n            const auto [v,d] = tour[l];\n\
    \            data[p] = Node{{d,v},{-d,v},{-d,v},-2*d,0,{0,v,v}};\n           \
    \ return;\n        }\n        const Id mid = l+(r-l)/2;\n        const Id right\
    \ = p+2*(mid-l);\n        build(p+1,l,mid,tour); build(right,mid,r,tour);\n  \
    \      data[p] = merge(data[p+1],data[right]);\n    }\n    void apply(Id p,I delta)\
    \ {\n        auto& x = data[p];\n        x.high.value += delta;\n        x.low\
    \ -= 2*delta;\n        x.left.value -= delta;\n        x.right.value -= delta;\n\
    \        x.lazy += delta;\n    }\n    void add(Id p,Id l,Id r,Id a,Id b,I delta)\
    \ {\n        if (a <= l && r <= b) { apply(p,delta); return; }\n        const\
    \ Id mid = l+(r-l)/2, right = p+2*(mid-l);\n        if (data[p].lazy) {\n    \
    \        apply(p+1,data[p].lazy); apply(right,data[p].lazy);\n            data[p].lazy\
    \ = 0;\n        }\n        if (a < mid) add(p+1,l,mid,a,b,delta);\n        if\
    \ (b > mid) add(right,mid,r,a,b,delta);\n        data[p] = merge(data[p+1],data[right]);\n\
    \    }\n\npublic:\n    DynamicWeightedTreeDiameter(int n,std::span<const DynamicDiameterEdge>\
    \ edges,int root = 0) {\n        if (n < 0 || root < 0 || (n ? root >= n : root\
    \ != 0) ||\n            edges.size() != static_cast<Id>(n ? n-1 : 0))\n      \
    \      throw std::invalid_argument(\"invalid dynamic diameter tree size or root\"\
    );\n        if (!n) return;\n        std::vector<std::vector<std::pair<int,Id>>>\
    \ graph(n);\n        interval.resize(edges.size());\n        weights.reserve(edges.size());\n\
    \        for (Id i = 0; i < edges.size(); ++i) {\n            const auto [u,v,w]\
    \ = edges[i];\n            if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    dynamic diameter endpoint\");\n            if (w < 0) throw std::invalid_argument(\"\
    negative dynamic diameter weight\");\n            if (w > limit-total) throw std::overflow_error(\"\
    sum of dynamic diameter weights\");\n            total += w;\n            graph[u].emplace_back(v,i);\
    \ graph[v].emplace_back(u,i);\n            weights.push_back(w);\n        }\n\
    \        struct Frame { int v; Id parent_edge,next; I depth; };\n        std::vector<Frame>\
    \ stack{ {root,edges.size(),0,0} };\n        std::vector<bool> seen(n);\n    \
    \    seen[root] = true;\n        const auto vn = static_cast<Id>(n);\n       \
    \ if (vn > data.max_size()/4) throw std::length_error(\"dynamic diameter table\
    \ too large\");\n        std::vector<Euler> tour{ {root,0} };\n        tour.reserve(2*vn-1);\n\
    \        while (!stack.empty()) {\n            auto& f = stack.back();\n     \
    \       if (f.next < graph[f.v].size()) {\n                const auto [v,e] =\
    \ graph[f.v][f.next++];\n                if (e == f.parent_edge) continue;\n \
    \               if (seen[v]) throw std::invalid_argument(\"dynamic diameter tree\
    \ has a cycle\");\n                seen[v] = true;\n                const I d\
    \ = f.depth+weights[e];\n                interval[e].first = tour.size();\n  \
    \              tour.push_back({v,d});\n                stack.push_back({v,e,0,d});\n\
    \            } else {\n                const Id e = f.parent_edge;\n         \
    \       stack.pop_back();\n                if (!stack.empty()) {\n           \
    \         interval[e].second = tour.size();\n                    tour.push_back({stack.back().v,stack.back().depth});\n\
    \                }\n            }\n        }\n        if (tour.size() != 2*vn-1)\
    \ throw std::invalid_argument(\"dynamic diameter tree disconnected\");\n     \
    \   length = tour.size();\n        data.resize(2*length);\n        build(1,0,length,tour);\n\
    \    }\n    std::optional<DynamicDiameterResult> diameter() const {\n        if\
    \ (!length) return std::nullopt;\n        return data[1].path;\n    }\n    void\
    \ set_edge(Id id,I weight) {\n        if (id >= weights.size()) throw std::out_of_range(\"\
    dynamic diameter edge\");\n        if (weight < 0) throw std::invalid_argument(\"\
    negative dynamic diameter weight\");\n        const I rest = total-weights[id];\n\
    \        if (weight > limit-rest) throw std::overflow_error(\"sum of dynamic diameter\
    \ weights\");\n        const I delta = weight-weights[id];\n        total = rest+weight;\n\
    \        weights[id] = weight;\n        const auto [l,r] = interval[id];\n   \
    \     if (delta) add(1,0,length,l,r,delta);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_dynamic_weighted_tree_diameter.cpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    assert(!DynamicWeightedTreeDiameter(0,{}).diameter());\n\
    \    assert(DynamicWeightedTreeDiameter(1,{}).diameter()->length==0);\n    std::mt19937\
    \ rng(148918);\n    for (int trial=0;trial<2200;++trial) {\n        const int\
    \ n=1+rng()%30;\n        std::vector<DynamicDiameterEdge> edges;\n        std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for (int v=1;v<n;++v) {\n            const int p=rng()%v;\n \
    \           g[v].emplace_back(p,v-1); g[p].emplace_back(v,v-1);\n            edges.push_back({p,v,static_cast<long\
    \ long>(rng()%39)});\n        }\n        DynamicWeightedTreeDiameter d(n,edges,rng()%n);\n\
    \        auto check=[&] {\n            const auto a=*d.diameter();\n         \
    \   long long best=0, witnessed=-1;\n            for (int s=0;s<n;++s) {\n   \
    \             std::vector<int> q{s};\n                std::vector<long long> dist(n,-1);\n\
    \                dist[s]=0;\n                for (std::size_t i=0;i<q.size();++i)\
    \ for (auto [v,e]:g[q[i]]) if(dist[v]<0) {\n                    dist[v]=dist[q[i]]+edges[e].weight;\
    \ q.push_back(v);\n                    best=std::max(best,dist[v]);\n        \
    \        }\n                if(s==a.u) witnessed=dist[a.v];\n            }\n \
    \           assert(best==a.length && witnessed==best);\n        };\n        check();\n\
    \        for(int q=0;n>1 && q<44;++q) {\n            const auto e=rng()%edges.size();\n\
    \            edges[e].weight=rng()%100;\n            d.set_edge(e,edges[e].weight);\n\
    \            check();\n        }\n    }\n    const auto limit=std::numeric_limits<long\
    \ long>::max()/4;\n    const std::vector<DynamicDiameterEdge> big{ {0,1,limit-1},{1,2,1}\
    \ };\n    DynamicWeightedTreeDiameter e(3,big,2);\n    assert(e.diameter()->length==limit);\n\
    \    try { e.set_edge(1,2); assert(false); } catch(const std::overflow_error&)\
    \ {}\n    assert(e.diameter()->length==limit);\n    e.set_edge(0,0);\n    e.set_edge(1,limit);\n\
    \    assert(e.diameter()->length==limit);\n    constexpr int n=155000;\n    std::vector<DynamicDiameterEdge>\
    \ line, star;\n    for(int v=1;v<n;++v) {line.push_back({v-1,v,1});star.push_back({0,v,1});}\n\
    \    DynamicWeightedTreeDiameter d(n,line,n/2);\n    for(int v=0;v<5000;++v) d.set_edge(v,5);\n\
    \    assert(d.diameter()->length==n-1+4*5000);\n    DynamicWeightedTreeDiameter\
    \ s(n,star);\n    s.set_edge(50,600); s.set_edge(24,440);\n    assert(s.diameter()->length==1040);\n\
    }\n"
  code: "#include \"../daily/tree/DynamicWeightedTreeDiameter.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    assert(!DynamicWeightedTreeDiameter(0,{}).diameter());\n\
    \    assert(DynamicWeightedTreeDiameter(1,{}).diameter()->length==0);\n    std::mt19937\
    \ rng(148918);\n    for (int trial=0;trial<2200;++trial) {\n        const int\
    \ n=1+rng()%30;\n        std::vector<DynamicDiameterEdge> edges;\n        std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for (int v=1;v<n;++v) {\n            const int p=rng()%v;\n \
    \           g[v].emplace_back(p,v-1); g[p].emplace_back(v,v-1);\n            edges.push_back({p,v,static_cast<long\
    \ long>(rng()%39)});\n        }\n        DynamicWeightedTreeDiameter d(n,edges,rng()%n);\n\
    \        auto check=[&] {\n            const auto a=*d.diameter();\n         \
    \   long long best=0, witnessed=-1;\n            for (int s=0;s<n;++s) {\n   \
    \             std::vector<int> q{s};\n                std::vector<long long> dist(n,-1);\n\
    \                dist[s]=0;\n                for (std::size_t i=0;i<q.size();++i)\
    \ for (auto [v,e]:g[q[i]]) if(dist[v]<0) {\n                    dist[v]=dist[q[i]]+edges[e].weight;\
    \ q.push_back(v);\n                    best=std::max(best,dist[v]);\n        \
    \        }\n                if(s==a.u) witnessed=dist[a.v];\n            }\n \
    \           assert(best==a.length && witnessed==best);\n        };\n        check();\n\
    \        for(int q=0;n>1 && q<44;++q) {\n            const auto e=rng()%edges.size();\n\
    \            edges[e].weight=rng()%100;\n            d.set_edge(e,edges[e].weight);\n\
    \            check();\n        }\n    }\n    const auto limit=std::numeric_limits<long\
    \ long>::max()/4;\n    const std::vector<DynamicDiameterEdge> big{ {0,1,limit-1},{1,2,1}\
    \ };\n    DynamicWeightedTreeDiameter e(3,big,2);\n    assert(e.diameter()->length==limit);\n\
    \    try { e.set_edge(1,2); assert(false); } catch(const std::overflow_error&)\
    \ {}\n    assert(e.diameter()->length==limit);\n    e.set_edge(0,0);\n    e.set_edge(1,limit);\n\
    \    assert(e.diameter()->length==limit);\n    constexpr int n=155000;\n    std::vector<DynamicDiameterEdge>\
    \ line, star;\n    for(int v=1;v<n;++v) {line.push_back({v-1,v,1});star.push_back({0,v,1});}\n\
    \    DynamicWeightedTreeDiameter d(n,line,n/2);\n    for(int v=0;v<5000;++v) d.set_edge(v,5);\n\
    \    assert(d.diameter()->length==n-1+4*5000);\n    DynamicWeightedTreeDiameter\
    \ s(n,star);\n    s.set_edge(50,600); s.set_edge(24,440);\n    assert(s.diameter()->length==1040);\n\
    }\n"
  dependsOn:
  - daily/tree/DynamicWeightedTreeDiameter.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_weighted_tree_diameter.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_weighted_tree_diameter.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_weighted_tree_diameter.cpp
- /library/tests/daily_dynamic_weighted_tree_diameter.cpp.html
title: tests/daily_dynamic_weighted_tree_diameter.cpp
---

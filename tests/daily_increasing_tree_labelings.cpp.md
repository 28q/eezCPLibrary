---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: daily/tree/IncreasingTreeLabelings.hpp
    title: "\u5168\u3066\u306E\u6839\u3067\u306E\u5358\u8ABF\u5897\u52A0\u30E9\u30D9\
      \u30EB\u4ED8\u3051\u6570 (IncreasingTreeLabelings)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/IncreasingTreeLabelings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/IncreasingTreeLabelings.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r; bool\
    \ reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/tree/IncreasingTreeLabelings.hpp\"\
    \n#include <cstdint>\n#line 10 \"daily/tree/IncreasingTreeLabelings.hpp\"\n\n\
    namespace eez::daily {\n\n// ways[r] counts bijective vertex labelings increasing\
    \ away from root r.\ninline std::vector<std::uint32_t> increasing_tree_labelings(\n\
    \    int n,std::span<const std::pair<int,int>> edges,std::uint32_t modulus) {\n\
    \    using U = std::uint32_t;\n    using W = std::uint64_t;\n    if (!modulus)\
    \ throw std::invalid_argument(\"increasing tree labelings: zero modulus\");\n\
    \    const HeavyLightDecomposition tree(n,edges);\n    std::vector<U> result(n);\n\
    \    if (!n || modulus == 1) return result;\n    auto mul = [&](U x,U y) { return\
    \ static_cast<U>((W{x}*y)%modulus); };\n    auto power = [&](U x,U e) {\n    \
    \    U y = 1;\n        while (e) {\n            if (e&1) y = mul(y,x);\n     \
    \       x = mul(x,x); e >>= 1;\n        }\n        return y;\n    };\n    std::vector<U>\
    \ primes;\n    U remaining = modulus, phi = modulus;\n    for (U p = 2; W{p}*p\
    \ <= remaining; ++p) if (remaining%p == 0) {\n        primes.push_back(p);\n \
    \       phi -= phi/p;\n        do { remaining /= p; } while (remaining%p == 0);\n\
    \    }\n    if (remaining > 1) { primes.push_back(remaining); phi -= phi/remaining;\
    \ }\n    const auto size = static_cast<std::size_t>(n)+1;\n    std::vector<U>\
    \ unit(size,1), prod(size,1), inverse(size,1);\n    std::vector<std::vector<unsigned\
    \ char>> valuation(primes.size(),std::vector<unsigned char>(size));\n    std::vector<std::vector<U>>\
    \ powers(primes.size());\n    std::vector<int> exp(primes.size());\n    for (std::size_t\
    \ i = 1; i < size; ++i) {\n        U x = static_cast<U>(i);\n        for (std::size_t\
    \ j = 0; j < primes.size(); ++j) {\n            unsigned char e = 0;\n       \
    \     while (x%primes[j] == 0) { x /= primes[j]; ++e; }\n            valuation[j][i]\
    \ = e;\n            exp[j] += e;\n        }\n        unit[i] = x%modulus;\n  \
    \      prod[i] = mul(prod[i-1],unit[i]);\n    }\n    for (std::size_t j = 0; j\
    \ < primes.size(); ++j) {\n        powers[j].assign(static_cast<std::size_t>(exp[j])+1,1);\n\
    \        for (std::size_t k = 1; k < powers[j].size(); ++k)\n            powers[j][k]\
    \ = mul(powers[j][k-1],primes[j]);\n    }\n    // All stripped units are coprime\
    \ to the modulus; invert all by one exponentiation.\n    U inverse_prefix = power(prod[n],phi-1);\n\
    \    for (int i = n; i > 0; --i) {\n        inverse[i] = mul(inverse_prefix,prod[i-1]);\n\
    \        inverse_prefix = mul(inverse_prefix,unit[i]);\n    }\n    U value = prod[n];\n\
    \    std::vector<int> subtree(n);\n    for (int v = 0; v < n; ++v) {\n       \
    \ const auto [l,r] = tree.subtree(v);\n        const int s = subtree[v] = r-l;\n\
    \        value = mul(value,inverse[s]);\n        for (std::size_t j = 0; j < primes.size();\
    \ ++j) exp[j] -= valuation[j][s];\n    }\n    auto shift = [&](int numerator,int\
    \ denominator) {\n        value = mul(mul(value,unit[numerator]),inverse[denominator]);\n\
    \        for (std::size_t j = 0; j < primes.size(); ++j)\n            exp[j] +=\
    \ static_cast<int>(valuation[j][numerator])-valuation[j][denominator];\n    };\n\
    \    auto evaluated = [&] {\n        U ans = value;\n        for (std::size_t\
    \ j = 0; j < primes.size(); ++j) ans = mul(ans,powers[j][exp[j]]);\n        return\
    \ ans;\n    };\n    int current = 0;\n    result[0] = evaluated();\n    for (int\
    \ i = 1; i < n; ++i) {\n        const int v = tree.vertex_at(i), p = tree.parent(v);\n\
    \        // Preorder enters an unvisited child after ascending out of prior subtrees.\n\
    \        while (current != p) {\n            shift(n-subtree[current],subtree[current]);\n\
    \            current = tree.parent(current);\n        }\n        shift(subtree[v],n-subtree[v]);\n\
    \        result[v] = evaluated();\n        current = v;\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_increasing_tree_labelings.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/daily_increasing_tree_labelings.cpp\"\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using E=std::pair<int,int>;\n\
    \    using U=std::uint32_t;\n    std::mt19937 rng(947316);\n    const std::vector<U>\
    \ mods{1,2,3,4,6,8,12,16,24,27,97,120,30030,223092870,4294967295u,4294967291u,1000000007};\n\
    \    assert(increasing_tree_labelings(0,{},1).empty());\n    for (int trial=0;trial<2300;++trial)\
    \ {\n        const int n=1+rng()%11;\n        std::vector<E> edges;\n        std::vector<int>\
    \ adj(n);\n        for (int v=1;v<n;++v) {\n            int p=rng()%v;\n     \
    \       edges.emplace_back(p,v);\n            adj[v]|=1<<p; adj[p]|=1<<v;\n  \
    \      }\n        const U modulus=trial%2==0?mods[rng()%mods.size()]:1+rng()%1000;\n\
    \        std::vector<U> expected;\n        // Independent connected-prefix addition\
    \ orders.\n        for (int r=0;r<n;++r) {\n            std::vector<std::uint64_t>\
    \ dp(1<<n);\n            dp[1<<r]=1;\n            for (int mask=1;mask<(1<<n);++mask)\
    \ if (dp[mask]) {\n                for (int w=0;w<n;++w) if (!(mask>>w&1) && (adj[w]&mask))\n\
    \                    dp[mask|(1<<w)]+=dp[mask];\n            }\n            expected.push_back(dp.back()%modulus);\n\
    \        }\n        assert(increasing_tree_labelings(n,edges,modulus)==expected);\n\
    \    }\n    const U prime=1000000007;\n    assert(increasing_tree_labelings(3,std::vector<E>{\
    \ {0,1}, {0,2} },prime)==(std::vector<U>{2,1,1}));\n    assert(increasing_tree_labelings(2,std::vector<E>{\
    \ {0,1} },prime)==(std::vector<U>{1,1}));\n    assert(increasing_tree_labelings(5,std::vector<E>{\
    \ {0,1}, {1,2}, {2,3}, {2,4} },prime)==(std::vector<U>{2,8,12,3,3}));\n    assert(increasing_tree_labelings(8,std::vector<E>{\
    \ {0,1}, {1,2}, {2,3}, {2,4}, {2,5}, {5,6}, {5,7} },prime)==\n           (std::vector<U>{40,280,840,120,120,504,72,72}));\n\
    \    constexpr int n=200000;\n    const U mod=std::numeric_limits<U>::max();\n\
    \    std::vector<E> star;\n    std::uint64_t leaf=1;\n    for (int v=1;v<n;++v)\
    \ {\n        star.emplace_back(0,v);\n        if (v<n-1) leaf=leaf*v%mod;\n  \
    \  }\n    const auto a=increasing_tree_labelings(n,star,mod);\n    assert(a[0]==leaf*(n-1)%mod);\n\
    \    for (int v=1;v<n;++v) assert(a[v]==leaf);\n}\n"
  code: "#include \"../daily/tree/IncreasingTreeLabelings.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using E=std::pair<int,int>;\n    using U=std::uint32_t;\n    std::mt19937\
    \ rng(947316);\n    const std::vector<U> mods{1,2,3,4,6,8,12,16,24,27,97,120,30030,223092870,4294967295u,4294967291u,1000000007};\n\
    \    assert(increasing_tree_labelings(0,{},1).empty());\n    for (int trial=0;trial<2300;++trial)\
    \ {\n        const int n=1+rng()%11;\n        std::vector<E> edges;\n        std::vector<int>\
    \ adj(n);\n        for (int v=1;v<n;++v) {\n            int p=rng()%v;\n     \
    \       edges.emplace_back(p,v);\n            adj[v]|=1<<p; adj[p]|=1<<v;\n  \
    \      }\n        const U modulus=trial%2==0?mods[rng()%mods.size()]:1+rng()%1000;\n\
    \        std::vector<U> expected;\n        // Independent connected-prefix addition\
    \ orders.\n        for (int r=0;r<n;++r) {\n            std::vector<std::uint64_t>\
    \ dp(1<<n);\n            dp[1<<r]=1;\n            for (int mask=1;mask<(1<<n);++mask)\
    \ if (dp[mask]) {\n                for (int w=0;w<n;++w) if (!(mask>>w&1) && (adj[w]&mask))\n\
    \                    dp[mask|(1<<w)]+=dp[mask];\n            }\n            expected.push_back(dp.back()%modulus);\n\
    \        }\n        assert(increasing_tree_labelings(n,edges,modulus)==expected);\n\
    \    }\n    const U prime=1000000007;\n    assert(increasing_tree_labelings(3,std::vector<E>{\
    \ {0,1}, {0,2} },prime)==(std::vector<U>{2,1,1}));\n    assert(increasing_tree_labelings(2,std::vector<E>{\
    \ {0,1} },prime)==(std::vector<U>{1,1}));\n    assert(increasing_tree_labelings(5,std::vector<E>{\
    \ {0,1}, {1,2}, {2,3}, {2,4} },prime)==(std::vector<U>{2,8,12,3,3}));\n    assert(increasing_tree_labelings(8,std::vector<E>{\
    \ {0,1}, {1,2}, {2,3}, {2,4}, {2,5}, {5,6}, {5,7} },prime)==\n           (std::vector<U>{40,280,840,120,120,504,72,72}));\n\
    \    constexpr int n=200000;\n    const U mod=std::numeric_limits<U>::max();\n\
    \    std::vector<E> star;\n    std::uint64_t leaf=1;\n    for (int v=1;v<n;++v)\
    \ {\n        star.emplace_back(0,v);\n        if (v<n-1) leaf=leaf*v%mod;\n  \
    \  }\n    const auto a=increasing_tree_labelings(n,star,mod);\n    assert(a[0]==leaf*(n-1)%mod);\n\
    \    for (int v=1;v<n;++v) assert(a[v]==leaf);\n}\n"
  dependsOn:
  - daily/tree/IncreasingTreeLabelings.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/daily_increasing_tree_labelings.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_increasing_tree_labelings.cpp
layout: document
redirect_from:
- /library/tests/daily_increasing_tree_labelings.cpp
- /library/tests/daily_increasing_tree_labelings.cpp.html
title: tests/daily_increasing_tree_labelings.cpp
---

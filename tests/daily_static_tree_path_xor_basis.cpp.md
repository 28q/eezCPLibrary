---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/XorBasis.hpp
    title: "\u9806\u4F4D\u691C\u7D22\u3068\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u304C\
      \u3067\u304D\u308B XOR \u57FA\u5E95 (XorBasis)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: daily/tree/StaticTreePathXorBasis.hpp
    title: "\u6728\u306E\u30D1\u30B9\u4E0A\u306E\u90E8\u5206\u96C6\u5408 XOR \u57FA\
      \u5E95 (StaticTreePathXorBasis)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/StaticTreePathXorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/StaticTreePathXorBasis.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/linear-algebra/XorBasis.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/XorBasis.hpp.html\n\
    \n#line 5 \"daily/linear-algebra/XorBasis.hpp\"\n#include <cassert>\n#include\
    \ <concepts>\n#include <cstdint>\n#line 9 \"daily/linear-algebra/XorBasis.hpp\"\
    \n#include <optional>\n#include <type_traits>\n\nnamespace eez::daily {\n\ntemplate<std::unsigned_integral\
    \ Word = std::uint64_t>\n    requires (!std::same_as<Word, bool> && std::same_as<Word,\
    \ std::remove_cv_t<Word>>)\nclass XorBasis {\n    static constexpr int bits =\
    \ std::numeric_limits<Word>::digits;\n    std::array<Word, bits> pivot{};\n  \
    \  std::array<int, bits> inserted{};\n    int count = 0;\n\n    static bool bit(Word\
    \ x, int k) { return (x >> k) & Word(1); }\n\npublic:\n    int rank() const {\
    \ return count; }\n\n    bool insert(Word x) {\n        for (int i = bits; i--\
    \ > 0;) if (bit(x, i)) {\n            if (pivot[i]) x ^= pivot[i];\n         \
    \   else {\n                pivot[i] = x;\n                inserted[count++] =\
    \ i;\n                return true;\n            }\n        }\n        return false;\n\
    \    }\n    Word minimum(Word offset = 0) const {\n        for (int i = bits;\
    \ i-- > 0;)\n            if (bit(offset, i)) offset ^= pivot[i];\n        return\
    \ offset;\n    }\n    Word maximum(Word offset = 0) const {\n        for (int\
    \ i = bits; i-- > 0;)\n            if (!bit(offset, i)) offset ^= pivot[i];\n\
    \        return offset;\n    }\n    bool contains(Word x) const { return minimum(x)\
    \ == 0; }\n\n    // k is the zero-based index of a distinct value in offset XOR\
    \ span.\n    std::optional<Word> kth(Word offset, Word k) const {\n        if\
    \ (count < bits && (k >> count) != 0) return std::nullopt;\n        int r = count;\n\
    \        for (int i = bits; i-- > 0;) if (pivot[i]) {\n            // After assigning\
    \ higher pivots, this pivot splits the remaining\n            // values equally\
    \ into the 0-bit and 1-bit halves.\n            if (bit(offset, i) != bit(k, --r))\
    \ offset ^= pivot[i];\n        }\n        return offset;\n    }\n\n    // Tokens\
    \ denote depths on the current history (not discarded branches).\n    int snapshot()\
    \ const { return count; }\n    void rollback(int token) {\n        assert(0 <=\
    \ token && token <= count);\n        while (count > token) pivot[inserted[--count]]\
    \ = 0;\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/tree/StaticTreePathXorBasis.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/tree/StaticTreePathXorBasis.hpp\"\n#include\
    \ <bit>\n#line 17 \"daily/tree/StaticTreePathXorBasis.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::unsigned_integral Word = std::uint64_t>\nrequires (!std::same_as<Word,bool>\
    \ && std::same_as<Word,std::remove_cv_t<Word>>)\nclass StaticTreePathXorBasis\
    \ {\n    static constexpr int bits = std::numeric_limits<Word>::digits;\n    struct\
    \ Prefix {\n        std::array<Word,bits> pivot{};\n        std::array<int,bits>\
    \ depth{};\n        void insert(Word x,int d) {\n            while (x) {\n   \
    \             const int b = std::bit_width(x)-1;\n                if (!pivot[b])\
    \ { pivot[b] = x; depth[b] = d; return; }\n                if (d > depth[b]) {\
    \ std::swap(x,pivot[b]); std::swap(d,depth[b]); }\n                x ^= pivot[b];\n\
    \            }\n        }\n    };\n    static int checked_size(std::size_t n)\
    \ {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"tree XOR path size\");\n        return\
    \ static_cast<int>(n);\n    }\n\n    HeavyLightDecomposition tree;\n    std::vector<Word>\
    \ values;\n    std::vector<int> checkpoint;\n    std::vector<Prefix> states;\n\
    \n    Prefix prefix(int v) const {\n        int c = v;\n        while (checkpoint[c]\
    \ < 0) c = tree.parent(c);\n        auto basis = states[checkpoint[c]];\n    \
    \    // Depth-aware insertion permits inserting the replay segment backwards.\n\
    \        for (; v != c; v = tree.parent(v)) basis.insert(values[v],tree.depth(v));\n\
    \        return basis;\n    }\n\npublic:\n    StaticTreePathXorBasis(std::span<const\
    \ Word> input,\n                           std::span<const std::pair<int,int>>\
    \ edges,\n                           int root = 0,int stride = 16)\n        :\
    \ tree(checked_size(input.size()),edges,root),\n          values(input.begin(),input.end()),\
    \ checkpoint(input.size(),-1) {\n        if (stride < 1) throw std::invalid_argument(\"\
    invalid tree XOR checkpoint stride\");\n        const int n = tree.size();\n \
    \       if (!n) return;\n        std::vector<int> height(n);\n        for (int\
    \ i = n; i-- > 1;) {\n            const int v = tree.vertex_at(i), p = tree.parent(v);\n\
    \            height[p] = std::max(height[p],height[v]+1);\n        }\n       \
    \ states.reserve(1+static_cast<std::size_t>(n)/stride);\n        Prefix first;\n\
    \        first.insert(values[root],0);\n        states.push_back(first);\n   \
    \     checkpoint[root] = 0;\n        for (int i = 1; i < n; ++i) {\n         \
    \   const int v = tree.vertex_at(i), d = tree.depth(v);\n            if (d%stride\
    \ != 0 || height[v] < stride) continue;\n            auto basis = prefix(tree.parent(v));\n\
    \            basis.insert(values[v],d);\n            checkpoint[v] = static_cast<int>(states.size());\n\
    \            states.push_back(basis);\n        }\n    }\n\n    int size() const\
    \ { return tree.size(); }\n    XorBasis<Word> query(int u,int v) const {\n   \
    \     const int ancestor = tree.lca(u,v), bound = tree.depth(ancestor);\n    \
    \    XorBasis<Word> result;\n        const auto add = [&](int x,int lower) {\n\
    \            auto b = prefix(x);\n            for (int i = 0; i < bits; ++i)\n\
    \                if (b.pivot[i] && b.depth[i] >= lower) result.insert(b.pivot[i]);\n\
    \        };\n        add(u,bound);\n        if (v != ancestor) add(v,bound+1);\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_static_tree_path_xor_basis.cpp\"\
    \n#include <random>\n\nusing namespace eez::daily;\nusing Word=std::uint64_t;\n\
    \nint main() {\n    std::mt19937_64 rng(7160945);\n    for (int trial=0;trial<1700;++trial)\
    \ {\n        const int n=1+rng()%23;\n        std::vector<Word> values(n);\n \
    \       std::vector<std::pair<int,int>> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=0;v<n;++v) {\n            values[v] = (rng()%8)*((Word{1}<<61)|1);\n\
    \            if (v) {\n                const int p=trial%3==0?v-1:static_cast<int>(rng()%v);\n\
    \                edges.emplace_back(v,p); g[v].push_back(p); g[p].push_back(v);\n\
    \            }\n        }\n        const StaticTreePathXorBasis<Word> idx(values,edges,rng()%n,1+rng()%14);\n\
    \        for (int qq=0;qq<35;++qq) {\n            const int s=rng()%n,t=rng()%n;\n\
    \            std::vector<int> q{s}, prev(n,-1);\n            prev[s]=s;\n    \
    \        for (std::size_t i=0;i<q.size();++i) for (int w:g[q[i]]) if (prev[w]<0)\
    \ {\n                prev[w]=q[i];q.push_back(w);\n            }\n           \
    \ const Word offset=rng();\n            std::vector<Word> expected{offset};\n\
    \            for (int v=t;;v=prev[v]) {\n                const auto before=expected.size();\n\
    \                for (std::size_t i=0;i<before;++i) expected.push_back(values[v]^expected[i]);\n\
    \                std::sort(expected.begin(),expected.end());\n               \
    \ expected.erase(std::unique(expected.begin(),expected.end()),expected.end());\n\
    \                if (v==s) break;\n            }\n            const auto ans=idx.query(s,t);\n\
    \            assert((1u<<ans.rank())==expected.size());\n            assert(ans.minimum(offset)==expected.front()\
    \ && ans.maximum(offset)==expected.back());\n            for (std::size_t i=0;i<expected.size();++i)\n\
    \                assert(ans.kth(offset,i)==expected[i] && ans.contains(expected[i]^offset));\n\
    \            assert(!ans.kth(offset,expected.size()));\n        }\n    }\n   \
    \ constexpr int n=165000;\n    std::vector<Word> values(n);\n    std::vector<std::pair<int,int>>\
    \ edges;\n    for (int v=0;v<n;++v) {\n        values[v]=Word{1}<<(v%64);\n  \
    \      if (v) edges.emplace_back(v-1,v);\n    }\n    const StaticTreePathXorBasis<Word>\
    \ big(values,edges);\n    assert(big.query(147,n-16).rank()==64);\n    assert(big.query(147,149).rank()==3);\n\
    \    assert(big.query(34,34).maximum()==values[34]);\n    assert(big.query(147,n-16).kth(0,~Word{0})==~Word{0});\n\
    }\n"
  code: "#include \"../daily/tree/StaticTreePathXorBasis.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing Word=std::uint64_t;\n\n\
    int main() {\n    std::mt19937_64 rng(7160945);\n    for (int trial=0;trial<1700;++trial)\
    \ {\n        const int n=1+rng()%23;\n        std::vector<Word> values(n);\n \
    \       std::vector<std::pair<int,int>> edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (int v=0;v<n;++v) {\n            values[v] = (rng()%8)*((Word{1}<<61)|1);\n\
    \            if (v) {\n                const int p=trial%3==0?v-1:static_cast<int>(rng()%v);\n\
    \                edges.emplace_back(v,p); g[v].push_back(p); g[p].push_back(v);\n\
    \            }\n        }\n        const StaticTreePathXorBasis<Word> idx(values,edges,rng()%n,1+rng()%14);\n\
    \        for (int qq=0;qq<35;++qq) {\n            const int s=rng()%n,t=rng()%n;\n\
    \            std::vector<int> q{s}, prev(n,-1);\n            prev[s]=s;\n    \
    \        for (std::size_t i=0;i<q.size();++i) for (int w:g[q[i]]) if (prev[w]<0)\
    \ {\n                prev[w]=q[i];q.push_back(w);\n            }\n           \
    \ const Word offset=rng();\n            std::vector<Word> expected{offset};\n\
    \            for (int v=t;;v=prev[v]) {\n                const auto before=expected.size();\n\
    \                for (std::size_t i=0;i<before;++i) expected.push_back(values[v]^expected[i]);\n\
    \                std::sort(expected.begin(),expected.end());\n               \
    \ expected.erase(std::unique(expected.begin(),expected.end()),expected.end());\n\
    \                if (v==s) break;\n            }\n            const auto ans=idx.query(s,t);\n\
    \            assert((1u<<ans.rank())==expected.size());\n            assert(ans.minimum(offset)==expected.front()\
    \ && ans.maximum(offset)==expected.back());\n            for (std::size_t i=0;i<expected.size();++i)\n\
    \                assert(ans.kth(offset,i)==expected[i] && ans.contains(expected[i]^offset));\n\
    \            assert(!ans.kth(offset,expected.size()));\n        }\n    }\n   \
    \ constexpr int n=165000;\n    std::vector<Word> values(n);\n    std::vector<std::pair<int,int>>\
    \ edges;\n    for (int v=0;v<n;++v) {\n        values[v]=Word{1}<<(v%64);\n  \
    \      if (v) edges.emplace_back(v-1,v);\n    }\n    const StaticTreePathXorBasis<Word>\
    \ big(values,edges);\n    assert(big.query(147,n-16).rank()==64);\n    assert(big.query(147,149).rank()==3);\n\
    \    assert(big.query(34,34).maximum()==values[34]);\n    assert(big.query(147,n-16).kth(0,~Word{0})==~Word{0});\n\
    }\n"
  dependsOn:
  - daily/tree/StaticTreePathXorBasis.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/linear-algebra/XorBasis.hpp
  isVerificationFile: false
  path: tests/daily_static_tree_path_xor_basis.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_static_tree_path_xor_basis.cpp
layout: document
redirect_from:
- /library/tests/daily_static_tree_path_xor_basis.cpp
- /library/tests/daily_static_tree_path_xor_basis.cpp.html
title: tests/daily_static_tree_path_xor_basis.cpp
---

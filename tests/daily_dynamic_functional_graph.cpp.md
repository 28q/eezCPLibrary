---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DynamicFunctionalGraph.hpp
    title: "\u884C\u304D\u5148\u3092\u66F4\u65B0\u3067\u304D\u308B\u95A2\u6570\u30B0\
      \u30E9\u30D5 (DynamicFunctionalGraph)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DynamicFunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct DynamicFunctionalOrbit { int entry,tail_length,cycle_length;\
    \ };\n\nnamespace detail {\n\nstruct EmptyFunctionalGraphFold {};\n\n// A rooted\
    \ forest with one omitted outgoing edge per functional cycle.\n// Augmentation\
    \ sees only the two auxiliary children, never virtual children.\ntemplate<class\
    \ Augmentation>\nclass DynamicFunctionalGraphCore {\nprotected:\n    [[no_unique_address]]\
    \ Augmentation augmentation_;\n    struct Node { int child[2]{},parent = 0,size\
    \ = 1; };\n    std::vector<Node> node;\n    std::vector<int> extra, successor;\
    \ // internal IDs start at 1; zero is absent.\n\n    static std::size_t checked(std::size_t\
    \ n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n    int index(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= successor.size())\n            throw std::out_of_range(\"dynamic functional\
    \ graph vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        node[x].size\
    \ = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;\n        if constexpr\
    \ (!std::is_same_v<Augmentation,EmptyFunctionalGraphFold>)\n            augmentation_.pull(x,node[x].child[0],node[x].child[1]);\n\
    \    }\n    void rotate(int x) {\n        const int p = node[x].parent,g = node[p].parent,d\
    \ = node[p].child[1] == x;\n        const int b = node[x].child[1-d];\n      \
    \  if (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;\n        node[x].parent\
    \ = g;\n        node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d]\
    \ = b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n\
    \    void splay(int x) {\n        while (!aux_root(x)) {\n            const int\
    \ p = node[x].parent,g = node[p].parent;\n            if (!aux_root(p)) {\n  \
    \              const bool zigzig = (node[p].child[1] == x) == (node[g].child[1]\
    \ == p);\n                rotate(zigzig ? p : x);\n            }\n           \
    \ rotate(x);\n        }\n    }\n    int access(int x) {\n        int last = 0;\n\
    \        for (int y = x; y; y = node[y].parent) {\n            splay(y);\n   \
    \         node[y].child[1] = last;\n            if (last) node[last].parent =\
    \ y;\n            pull(y); last = y;\n        }\n        splay(x);\n        return\
    \ last;\n    }\n    int select(int x,int k) {\n        for (;;) {\n          \
    \  const int l = node[x].child[0], m = node[l].size;\n            if (k < m) x\
    \ = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1]; }\n    \
    \        else { splay(x); return x; }\n        }\n    }\n    int root(int x) {\
    \ access(x); return select(x,0); }\n    int depth(int x) const { return node[node[x].child[0]].size;\
    \ } // after access(x)\n    void link_root(int x,int y) { access(x); node[x].parent\
    \ = y; }\n    void cut_parent(int x) {\n        access(x);\n        node[node[x].child[0]].parent\
    \ = 0;\n        node[x].child[0] = 0;\n        pull(x);\n    }\n    void attach(int\
    \ x,int y) {\n        if (root(y) == x) extra[x] = y;\n        else link_root(x,y);\n\
    \    }\n\npublic:\n    explicit DynamicFunctionalGraphCore(std::span<const int>\
    \ next,Augmentation augmentation)\n        : augmentation_(std::move(augmentation)),\n\
    \          node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end())\
    \ {\n        node[0].size = 0;\n        for (int v : next) index(v);\n       \
    \ for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));\n\
    \    }\n    int size() const { return static_cast<int>(successor.size()); }\n\
    \    int next(int u) const { return successor[index(u)-1]; }\n    void set_next(int\
    \ u,int v) {\n        const int x = index(u), y = index(v);\n        if (successor[u]\
    \ == v) return;\n        const int r = root(x), cycle_head = extra[r];\n     \
    \   if (x == r) {\n            extra[r] = 0;\n        } else {\n            cut_parent(x);\n\
    \            if (root(cycle_head) == x) {\n                // The cut opened the\
    \ old cycle. Its omitted edge is now a tree edge.\n                extra[r] =\
    \ 0;\n                link_root(r,cycle_head);\n            }\n        }\n   \
    \     attach(x,y);\n        successor[u] = v;\n    }\n    int jump(int v,std::uint64_t\
    \ steps) {\n        const int x = index(v);\n        access(x);\n        const\
    \ int d = depth(x);\n        if (steps <= static_cast<std::uint64_t>(d)) return\
    \ select(x,d-static_cast<int>(steps))-1;\n        const int r = select(x,0), h\
    \ = extra[r];\n        access(h);\n        const int cycle = depth(h)+1;\n   \
    \     const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);\n\
    \        return (step ? select(h,cycle-step) : r)-1;\n    }\n    DynamicFunctionalOrbit\
    \ orbit(int v) {\n        const int x = index(v), h = extra[root(x)];\n      \
    \  access(x);\n        const int d = depth(x);\n        const int entry = access(h);\n\
    \        const int cycle = depth(h)+1;\n        access(entry);\n        return\
    \ {entry-1,d-depth(entry),cycle};\n    }\n};\n\n} // namespace detail\n\nclass\
    \ DynamicFunctionalGraph : private detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>\
    \ {\n    using Core=detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>;\n\
    public:\n    explicit DynamicFunctionalGraph(std::span<const int> next) : Core(next,{})\
    \ {}\n\n    int size() const { return Core::size(); }\n    int next(int u) const\
    \ { return Core::next(u); }\n    void set_next(int u,int v) { Core::set_next(u,v);\
    \ }\n    int jump(int v,std::uint64_t steps) { return Core::jump(v,steps); }\n\
    \    DynamicFunctionalOrbit orbit(int v) { return Core::orbit(v); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_dynamic_functional_graph.cpp\"\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing UInt=std::uint64_t;\n\
    static void check(DynamicFunctionalGraph& g,const std::vector<int>& next,int s,UInt\
    \ k) {\n    std::vector<int> first(next.size(),-1), walk;\n    int v=s;\n    while\
    \ (first[v]<0) {\n        first[v]=static_cast<int>(walk.size());\n        walk.push_back(v);\
    \ v=next[v];\n    }\n    const int tail=first[v],cycle=static_cast<int>(walk.size())-tail;\n\
    \    assert(g.next(s)==next[s]);\n    auto a=g.orbit(s);\n    assert(a.entry==v\
    \ && a.tail_length==tail && a.cycle_length==cycle);\n    const UInt request=k;\n\
    \    if (k>=walk.size()) k=tail+(k-tail)%cycle;\n    assert(g.jump(s,request)==walk[k]);\n\
    }\nint main() {\n    const auto max=std::numeric_limits<UInt>::max();\n    for\
    \ (int n=1;n<=4;++n) {\n        int ways=1;\n        for (int i=0;i<n;++i) ways*=n;\n\
    \        for(int state=0;state<ways;++state) {\n            int j=state;\n   \
    \         std::vector<int> initial(n);\n            for(int i=0;i<n;++i) {initial[i]=j%n;j/=n;}\n\
    \            for(int u=0;u<n;++u)for(int v=0;v<n;++v) {\n                DynamicFunctionalGraph\
    \ g(initial);\n                auto f=initial;f[u]=v;\n                g.set_next(u,v);\n\
    \                for(int s=0;s<n;++s) {\n                    check(g,f,s,max);\n\
    \                    check(g,f,s,0);\n                    check(g,f,s,n);\n  \
    \              }\n            }\n        }\n    }\n    std::mt19937_64 rng(7552853);\n\
    \    for(int trial=0;trial<3800;++trial) {\n        int n=1+rng()%95;\n      \
    \  std::vector<int> f(n);\n        for(auto& v:f)v=rng()%n;\n        DynamicFunctionalGraph\
    \ g(f);\n        for(int q=0;q<70;++q) {\n            int u=rng()%n,v=rng()%n;\n\
    \            if(rng()%3) {g.set_next(u,v);f[u]=v;}\n            const int s=q%4?static_cast<int>(rng()%n):u;\n\
    \            auto k=q%2?rng():rng()%(n+1);\n            const auto d=g.orbit(s);\n\
    \            if(k&1) {\n                // Check the actual huge jump before the\
    \ oracle's modular reduction.\n                const auto remainder=k<static_cast<UInt>(d.tail_length)?k:\n\
    \                    d.tail_length+(k-d.tail_length)%d.cycle_length;\n       \
    \         assert(g.jump(s,k)==g.jump(s,remainder));\n            }\n         \
    \   check(g,f,s,k);\n        }\n    }\n    constexpr int n=190000;\n    std::vector<int>\
    \ f(n);\n    for(int i=0;i<n;++i)f[i]=(i+1)%n;\n    DynamicFunctionalGraph ring(f);\n\
    \    assert(ring.orbit(0).cycle_length==n && ring.jump(0,max)==static_cast<int>(max%n));\n\
    \    for(int i=0;i<1700;++i) {\n        ring.set_next(i,i);\n        assert(ring.jump(n-1,max)==i);\n\
    \        assert(ring.orbit(i+1).tail_length==n-1);\n        ring.set_next(i,i+1);\n\
    \    }\n    assert(ring.orbit(0).tail_length==0 && ring.orbit(0).cycle_length==n);\n\
    }\n"
  code: "#include \"../daily/graph/DynamicFunctionalGraph.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing UInt=std::uint64_t;\n\
    static void check(DynamicFunctionalGraph& g,const std::vector<int>& next,int s,UInt\
    \ k) {\n    std::vector<int> first(next.size(),-1), walk;\n    int v=s;\n    while\
    \ (first[v]<0) {\n        first[v]=static_cast<int>(walk.size());\n        walk.push_back(v);\
    \ v=next[v];\n    }\n    const int tail=first[v],cycle=static_cast<int>(walk.size())-tail;\n\
    \    assert(g.next(s)==next[s]);\n    auto a=g.orbit(s);\n    assert(a.entry==v\
    \ && a.tail_length==tail && a.cycle_length==cycle);\n    const UInt request=k;\n\
    \    if (k>=walk.size()) k=tail+(k-tail)%cycle;\n    assert(g.jump(s,request)==walk[k]);\n\
    }\nint main() {\n    const auto max=std::numeric_limits<UInt>::max();\n    for\
    \ (int n=1;n<=4;++n) {\n        int ways=1;\n        for (int i=0;i<n;++i) ways*=n;\n\
    \        for(int state=0;state<ways;++state) {\n            int j=state;\n   \
    \         std::vector<int> initial(n);\n            for(int i=0;i<n;++i) {initial[i]=j%n;j/=n;}\n\
    \            for(int u=0;u<n;++u)for(int v=0;v<n;++v) {\n                DynamicFunctionalGraph\
    \ g(initial);\n                auto f=initial;f[u]=v;\n                g.set_next(u,v);\n\
    \                for(int s=0;s<n;++s) {\n                    check(g,f,s,max);\n\
    \                    check(g,f,s,0);\n                    check(g,f,s,n);\n  \
    \              }\n            }\n        }\n    }\n    std::mt19937_64 rng(7552853);\n\
    \    for(int trial=0;trial<3800;++trial) {\n        int n=1+rng()%95;\n      \
    \  std::vector<int> f(n);\n        for(auto& v:f)v=rng()%n;\n        DynamicFunctionalGraph\
    \ g(f);\n        for(int q=0;q<70;++q) {\n            int u=rng()%n,v=rng()%n;\n\
    \            if(rng()%3) {g.set_next(u,v);f[u]=v;}\n            const int s=q%4?static_cast<int>(rng()%n):u;\n\
    \            auto k=q%2?rng():rng()%(n+1);\n            const auto d=g.orbit(s);\n\
    \            if(k&1) {\n                // Check the actual huge jump before the\
    \ oracle's modular reduction.\n                const auto remainder=k<static_cast<UInt>(d.tail_length)?k:\n\
    \                    d.tail_length+(k-d.tail_length)%d.cycle_length;\n       \
    \         assert(g.jump(s,k)==g.jump(s,remainder));\n            }\n         \
    \   check(g,f,s,k);\n        }\n    }\n    constexpr int n=190000;\n    std::vector<int>\
    \ f(n);\n    for(int i=0;i<n;++i)f[i]=(i+1)%n;\n    DynamicFunctionalGraph ring(f);\n\
    \    assert(ring.orbit(0).cycle_length==n && ring.jump(0,max)==static_cast<int>(max%n));\n\
    \    for(int i=0;i<1700;++i) {\n        ring.set_next(i,i);\n        assert(ring.jump(n-1,max)==i);\n\
    \        assert(ring.orbit(i+1).tail_length==n-1);\n        ring.set_next(i,i+1);\n\
    \    }\n    assert(ring.orbit(0).tail_length==0 && ring.orbit(0).cycle_length==n);\n\
    }\n"
  dependsOn:
  - daily/graph/DynamicFunctionalGraph.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_functional_graph.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_functional_graph.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_functional_graph.cpp
- /library/tests/daily_dynamic_functional_graph.cpp.html
title: tests/daily_dynamic_functional_graph.cpp
---

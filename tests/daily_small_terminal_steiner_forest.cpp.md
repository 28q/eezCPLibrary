---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/SmallTerminalSteinerForest.hpp
    title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u30B7\u30E5\u30BF\u30A4\u30CA\
      \u30FC\u68EE (SmallTerminalSteinerForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/SmallTerminalSteinerForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalSteinerForest.hpp.html\n\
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
    namespace eez::daily { using ::UnionFind; }\n#line 4 \"daily/graph/SmallTerminalSteinerForest.hpp\"\
    \n#include <bit>\n#line 7 \"daily/graph/SmallTerminalSteinerForest.hpp\"\n#include\
    \ <functional>\n#line 9 \"daily/graph/SmallTerminalSteinerForest.hpp\"\n#include\
    \ <optional>\n#include <queue>\n#include <span>\n#line 15 \"daily/graph/SmallTerminalSteinerForest.hpp\"\
    \n\nnamespace eez::daily {\nstruct SteinerForestEdge { int u,v; std::uint64_t\
    \ weight; };\nstruct SmallTerminalSteinerForest { std::uint64_t weight; std::vector<std::size_t>\
    \ edges; };\n\ninline std::optional<SmallTerminalSteinerForest> minimum_small_terminal_steiner_forest(\n\
    \    int n,std::span<const SteinerForestEdge> edges,std::span<const std::pair<int,int>>\
    \ demands,\n    std::size_t max_states=2000000) {\n    using Id=std::size_t;\n\
    \    using U=std::uint64_t;\n    using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U limit=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative Steiner forest size\");\n    auto check=[&](int\
    \ v) {if(v<0 || v>=n) throw std::out_of_range(\"Steiner forest vertex\");};\n\
    \    std::vector<std::vector<Id>> adj(n);\n    U total=0;\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        const auto [a,b,w]=edges[i];check(a);check(b);\n        if(w>limit-total)\
    \ throw std::overflow_error(\"Steiner forest edge weight sum\");\n        total+=w;\n\
    \        if(a!=b) {adj[a].push_back(i);adj[b].push_back(i);}\n    }\n    UnionFind\
    \ groups(n);\n    std::vector<bool> required(n);\n    for(auto [a,b]:demands)\
    \ {\n        check(a);check(b);\n        if(a!=b) {required[a]=required[b]=true;groups.merge(a,b);}\n\
    \    }\n    std::vector<int> terminals;\n    std::vector<Mask> by_group(n);\n\
    \    for(int v=0;v<n;++v) if(required[v]) {\n        if(terminals.size()==16)\
    \ throw std::length_error(\"at most 16 distinct Steiner terminals\");\n      \
    \  by_group[groups.leader(v)]|=Mask{1}<<terminals.size();\n        terminals.push_back(v);\n\
    \    }\n    if(terminals.empty()) return SmallTerminalSteinerForest{0,{}};\n \
    \   const Mask masks=Mask{1}<<terminals.size();\n    const Id width=n;\n    if(masks>max_states/width)\
    \ throw std::length_error(\"Steiner forest state budget\");\n    std::vector<Mask>\
    \ group_mask;\n    for(Mask m:by_group) if(m) group_mask.push_back(m);\n    auto\
    \ index=[&](Mask m,int v){return static_cast<Id>(m)*width+v;};\n    auto other=[&](Id\
    \ e,int a){return edges[e].u==a?edges[e].v:edges[e].u;};\n\n    struct Record\
    \ { U cost=inf;Id choice=0;bool move=false; };\n    std::vector<Record> dp(static_cast<Id>(masks)*width);\n\
    \    using Item=std::pair<U,int>;\n    for(Mask m=1;m<masks;++m) {\n        auto*\
    \ current=dp.data()+index(m,0);\n        if(std::has_single_bit(m)) current[terminals[std::countr_zero(m)]].cost=0;\n\
    \        else for(Mask a=(m-1)&m;a;a=(a-1)&m) {\n            const Mask b=m^a;\n\
    \            if(a>=b) continue;\n            const auto* left=dp.data()+index(a,0);\n\
    \            const auto* right=dp.data()+index(b,0);\n            for(int v=0;v<n;++v)\
    \ if(left[v].cost!=inf && right[v].cost!=inf) {\n                const U cost=left[v].cost+right[v].cost;\n\
    \                if(cost<=total && cost<current[v].cost) current[v]={cost,a,false};\n\
    \            }\n        }\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        for(int v=0;v<n;++v) if(current[v].cost!=inf) queue.emplace(current[v].cost,v);\n\
    \        while(!queue.empty()) {\n            auto [cost,u]=queue.top();queue.pop();\n\
    \            if(current[u].cost!=cost) continue;\n            for(Id id:adj[u])\
    \ {\n                const int v=other(id,u);\n                const U next=cost+edges[id].weight;\n\
    \                if(next<=total && next<current[v].cost) {\n                 \
    \   current[v]={next,id,true};queue.emplace(next,v);\n                }\n    \
    \        }\n        }\n    }\n\n    const Mask combinations=Mask{1}<<group_mask.size();\n\
    \    std::vector<Mask> combined(combinations),choice(combinations);\n    std::vector<U>\
    \ best(combinations,inf);\n    best[0]=0;\n    for(Mask g=1;g<combinations;++g)\
    \ {\n        combined[g]=combined[g&(g-1)]|group_mask[std::countr_zero(g)];\n\
    \        const Mask low=g&-g;\n        for(Mask sub=g;sub;sub=(sub-1)&g) if(sub&low)\
    \ {\n            const Mask terminals_here=combined[sub];\n            const int\
    \ root=terminals[std::countr_zero(terminals_here)];\n            const U tree=dp[index(terminals_here,root)].cost,tail=best[g^sub];\n\
    \            if(tree!=inf && tail!=inf && tree+tail<=total && tree+tail<best[g])\
    \ {\n                best[g]=tree+tail;choice[g]=sub;\n            }\n       \
    \ }\n    }\n    if(best.back()==inf) return std::nullopt;\n    std::vector<std::pair<Mask,int>>\
    \ pending;\n    for(Mask g=combinations-1;g;g^=choice[g]) {\n        const Mask\
    \ m=combined[choice[g]];\n        pending.emplace_back(m,terminals[std::countr_zero(m)]);\n\
    \    }\n    std::vector<bool> used_state(dp.size()),selected(edges.size());\n\
    \    while(!pending.empty()) {\n        const auto [m,v]=pending.back();pending.pop_back();\n\
    \        const Id at=index(m,v);\n        if(used_state[at]) continue;\n     \
    \   used_state[at]=true;\n        const auto [cost,take,move]=dp[at];(void)cost;\n\
    \        if(move) {selected[take]=true;pending.emplace_back(m,other(take,v));}\n\
    \        else if(take) {pending.emplace_back(static_cast<Mask>(take),v);pending.emplace_back(m^static_cast<Mask>(take),v);}\n\
    \    }\n    UnionFind forest(n);\n    SmallTerminalSteinerForest out{0,{}};\n\
    \    for(Id i=0;i<selected.size();++i) if(selected[i] && forest.merge(edges[i].u,edges[i].v))\
    \ {\n        out.edges.push_back(i);out.weight+=edges[i].weight;\n    }\n    if(out.weight!=best.back())\
    \ throw std::logic_error(\"Steiner forest witness invariant\");\n    return out;\n\
    }\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_small_terminal_steiner_forest.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_small_terminal_steiner_forest.cpp\"\
    \n#include <numeric>\n#line 7 \"tests/daily_small_terminal_steiner_forest.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_small_terminal_steiner_forest.cpp\"\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\n\nint main() {\n    std::mt19937\
    \ gen(566084);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<3100;++it) {\n        const int n=1+r(9),m=r(13);\n     \
    \   std::vector<SteinerForestEdge> e;\n        for(int i=0;i<m;++i) e.push_back({r(n),r(n),static_cast<U>(r(19))});\n\
    \        std::vector<std::pair<int,int>> demand;\n        for(int j=r(7);j>0;--j)\
    \ demand.emplace_back(r(n),r(n));\n        auto cost=[&](unsigned s,bool forest)->std::optional<U>\
    \ {\n            std::vector<int> label(n);\n            std::iota(label.begin(),label.end(),0);\n\
    \            U value=0;\n            for(int i=0;i<m;++i) if(s>>i&1U) {\n    \
    \            const auto [u,v,w]=e[i];\n                const int a=label[u],b=label[v];\n\
    \                if(forest && a==b) return std::nullopt;\n                for(int&\
    \ x:label) if(x==a) x=b;\n                value+=w;\n            }\n         \
    \   for(auto [a,b]:demand) if(label[a]!=label[b]) return std::nullopt;\n     \
    \       return value;\n        };\n        std::optional<U> best;\n        for(unsigned\
    \ s=0;s<(1U<<m);++s) if(auto tot=cost(s,false);tot && (!best || *tot<*best)) best=tot;\n\
    \        const auto result=minimum_small_terminal_steiner_forest(n,e,demand);\n\
    \        assert(bool(result)==bool(best));\n        if(result) {\n           \
    \ unsigned set=0;\n            for(auto i:result->edges) {assert(i<e.size() &&\
    \ !(set>>i&1U));set|=1U<<i;}\n            assert(cost(set,true)==best && result->weight==*best);\n\
    \        }\n    }\n    const std::vector<SteinerForestEdge> separate{ {0,1,1},\
    \ {2,3,1}, {1,2,100} };\n    const std::vector<std::pair<int,int>> pairs{ {0,1},\
    \ {2,3} };\n    assert(minimum_small_terminal_steiner_forest(4,separate,pairs)->weight==2);\n\
    \    const std::vector<SteinerForestEdge> shared{ {0,4,1}, {4,1,1}, {4,5,2}, {5,2,1},\
    \ {5,3,1} };\n    const std::vector<std::pair<int,int>> cross{ {0,2}, {1,3} };\n\
    \    assert(minimum_small_terminal_steiner_forest(6,shared,cross)->weight==6);\n\
    \    const std::vector<std::pair<int,int>> one{ {0,1} };\n    const U hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<SteinerForestEdge> high{ {0,1,hi} };\n    assert(minimum_small_terminal_steiner_forest(2,high,one)->weight==hi);\n\
    \    try {(void)minimum_small_terminal_steiner_forest(2,high,one,7);assert(false);}\n\
    \    catch(const std::length_error&) {}\n}\n"
  code: "#include \"../daily/graph/SmallTerminalSteinerForest.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <random>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\n\nint main() {\n    std::mt19937 gen(566084);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<3100;++it)\
    \ {\n        const int n=1+r(9),m=r(13);\n        std::vector<SteinerForestEdge>\
    \ e;\n        for(int i=0;i<m;++i) e.push_back({r(n),r(n),static_cast<U>(r(19))});\n\
    \        std::vector<std::pair<int,int>> demand;\n        for(int j=r(7);j>0;--j)\
    \ demand.emplace_back(r(n),r(n));\n        auto cost=[&](unsigned s,bool forest)->std::optional<U>\
    \ {\n            std::vector<int> label(n);\n            std::iota(label.begin(),label.end(),0);\n\
    \            U value=0;\n            for(int i=0;i<m;++i) if(s>>i&1U) {\n    \
    \            const auto [u,v,w]=e[i];\n                const int a=label[u],b=label[v];\n\
    \                if(forest && a==b) return std::nullopt;\n                for(int&\
    \ x:label) if(x==a) x=b;\n                value+=w;\n            }\n         \
    \   for(auto [a,b]:demand) if(label[a]!=label[b]) return std::nullopt;\n     \
    \       return value;\n        };\n        std::optional<U> best;\n        for(unsigned\
    \ s=0;s<(1U<<m);++s) if(auto tot=cost(s,false);tot && (!best || *tot<*best)) best=tot;\n\
    \        const auto result=minimum_small_terminal_steiner_forest(n,e,demand);\n\
    \        assert(bool(result)==bool(best));\n        if(result) {\n           \
    \ unsigned set=0;\n            for(auto i:result->edges) {assert(i<e.size() &&\
    \ !(set>>i&1U));set|=1U<<i;}\n            assert(cost(set,true)==best && result->weight==*best);\n\
    \        }\n    }\n    const std::vector<SteinerForestEdge> separate{ {0,1,1},\
    \ {2,3,1}, {1,2,100} };\n    const std::vector<std::pair<int,int>> pairs{ {0,1},\
    \ {2,3} };\n    assert(minimum_small_terminal_steiner_forest(4,separate,pairs)->weight==2);\n\
    \    const std::vector<SteinerForestEdge> shared{ {0,4,1}, {4,1,1}, {4,5,2}, {5,2,1},\
    \ {5,3,1} };\n    const std::vector<std::pair<int,int>> cross{ {0,2}, {1,3} };\n\
    \    assert(minimum_small_terminal_steiner_forest(6,shared,cross)->weight==6);\n\
    \    const std::vector<std::pair<int,int>> one{ {0,1} };\n    const U hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<SteinerForestEdge> high{ {0,1,hi} };\n    assert(minimum_small_terminal_steiner_forest(2,high,one)->weight==hi);\n\
    \    try {(void)minimum_small_terminal_steiner_forest(2,high,one,7);assert(false);}\n\
    \    catch(const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/graph/SmallTerminalSteinerForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/daily_small_terminal_steiner_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_small_terminal_steiner_forest.cpp
layout: document
redirect_from:
- /library/tests/daily_small_terminal_steiner_forest.cpp
- /library/tests/daily_small_terminal_steiner_forest.cpp.html
title: tests/daily_small_terminal_steiner_forest.cpp
---

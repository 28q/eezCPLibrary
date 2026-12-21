---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/DegreeBoundedTreeSubgraph.hpp
    title: "\u68EE\u306E\u6B21\u6570\u5236\u7D04\u4ED8\u304D\u6700\u9069\u8FBA\u9078\
      \u629E (DegreeBoundedTreeSubgraph)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/DegreeBoundedTreeSubgraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DegreeBoundedTreeSubgraph.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreeDegreeBounds\
    \ { int lower=0,upper=std::numeric_limits<int>::max(); };\nstruct TreeDegreeEdge\
    \ { int u,v; std::int64_t weight; };\nenum class TreeDegreeObjective { Maximize,\
    \ Minimize };\nstruct DegreeBoundedTreeSubgraph {\n    std::int64_t weight;\n\
    \    std::vector<std::size_t> edges;\n    std::vector<int> degree;\n};\n\ninline\
    \ std::optional<DegreeBoundedTreeSubgraph> degree_bounded_tree_subgraph(\n   \
    \ std::span<const TreeDegreeBounds> bounds,std::span<const TreeDegreeEdge> edges,\n\
    \    TreeDegreeObjective objective=TreeDegreeObjective::Maximize) {\n    using\
    \ I=std::int64_t;\n    using Id=std::size_t;\n    using Cost=std::optional<I>;\n\
    \    constexpr I max=std::numeric_limits<I>::max();\n    if(bounds.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"bounded degree forest size\");\n    const int\
    \ n=static_cast<int>(bounds.size());\n    for(auto [low,high]:bounds) if(low<0\
    \ || high<low)\n        throw std::invalid_argument(\"invalid forest degree bounds\"\
    );\n    struct Link {int vertex;Id edge;};\n    std::vector<std::vector<Link>>\
    \ g(n),children(n);\n    I magnitude=0;\n    for(Id i=0;i<edges.size();++i) {\n\
    \        const auto [u,v,w]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"bounded degree tree vertex\");\n        if(w< -max)\
    \ throw std::overflow_error(\"bounded degree weight magnitude\");\n        const\
    \ I a=w<0?-w:w;\n        if(a>max-magnitude) throw std::overflow_error(\"bounded\
    \ degree absolute weight sum\");\n        magnitude+=a;\n        g[u].push_back({v,i});g[v].push_back({u,i});\n\
    \    }\n    const Id nil=edges.size();\n    std::vector<Id> incoming(n,nil);\n\
    \    std::vector<int> order,roots;\n    std::vector<bool> seen(n);\n    for(int\
    \ s=0;s<n;++s) if(!seen[s]) {\n        Id at=order.size();\n        order.push_back(s);roots.push_back(s);seen[s]=true;\n\
    \        for(;at<order.size();++at) {\n            const int u=order[at];\n  \
    \          for(auto [v,e]:g[u]) if(e!=incoming[u]) {\n                if(seen[v])\
    \ throw std::invalid_argument(\"degree-bounded selection requires a forest\");\n\
    \                seen[v]=true;incoming[v]=e;children[u].push_back({v,e});order.push_back(v);\n\
    \            }\n        }\n    }\n\n    struct Option {Id edge;I gain;};\n   \
    \ std::vector<std::vector<Option>> options(n);\n    std::vector<std::array<int,2>>\
    \ take(n);\n    std::vector<std::array<Cost,2>> dp(n);\n    std::vector<bool>\
    \ selected(edges.size());\n    const bool maximize=objective==TreeDegreeObjective::Maximize;\n\
    \    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        I base=0;int forced=0;\n        auto& row=options[u];\n        for(const\
    \ auto [v,e]:children[u]) {\n            auto [no,yes]=dp[v];\n            if(yes)\
    \ *yes+=edges[e].weight;\n            if(!no && !yes) return std::nullopt;\n \
    \           if(!no) {selected[e]=true;++forced;base+=*yes;}\n            else\
    \ {\n                base+=*no;\n                if(yes) row.push_back({e,*yes-*no});\n\
    \            }\n        }\n        std::sort(row.begin(),row.end(),[&](const Option&\
    \ a,const Option& b) {\n            if(a.gain!=b.gain) return maximize?a.gain>b.gain:a.gain<b.gain;\n\
    \            return a.edge<b.edge;\n        });\n        int favorable=0;\n  \
    \      std::vector<I> prefix{0};\n        for(auto [e,gain]:row) {\n         \
    \   (void)e;\n            if(maximize?gain>0:gain<0) ++favorable;\n          \
    \  prefix.push_back(prefix.back()+gain);\n        }\n        for(int parent=0;parent<=1;++parent)\
    \ {\n            const int low=std::max(0,bounds[u].lower-forced-parent);\n  \
    \          const int high=std::min(static_cast<int>(row.size()),bounds[u].upper-forced-parent);\n\
    \            if(low>high) continue;\n            const int k=std::clamp(favorable,low,high);\n\
    \            take[u][parent]=k;dp[u][parent]=base+prefix[k];\n        }\n    }\n\
    \    DegreeBoundedTreeSubgraph out{0,{},std::vector<int>(n)};\n    for(int root:roots)\
    \ {\n        if(!dp[root][0]) return std::nullopt;\n        out.weight+=*dp[root][0];\n\
    \    }\n    for(int u:order) {\n        const int parent=incoming[u]!=nil && selected[incoming[u]];\n\
    \        for(int j=0;j<take[u][parent];++j) selected[options[u][j].edge]=true;\n\
    \    }\n    for(Id i=0;i<edges.size();++i) if(selected[i]) {\n        out.edges.push_back(i);++out.degree[edges[i].u];++out.degree[edges[i].v];\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"tests/daily_degree_bounded_tree_subgraph.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_degree_bounded_tree_subgraph.cpp\"\
    \n#include <random>\n#line 8 \"tests/daily_degree_bounded_tree_subgraph.cpp\"\n\
    using namespace eez::daily;\nusing I=std::int64_t;\n\nint main() {\n    std::mt19937\
    \ gen(957139);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<4300;++it) {\n        const int n=r(14);\n        std::vector<TreeDegreeEdge>\
    \ edges;\n        for(int i=1;i<n;++i) if(r(5)) {\n            int p=r(i);\n \
    \           if(r(2)) edges.push_back({p,i,r(29)-14});else edges.push_back({i,p,r(29)-14});\n\
    \        }\n        std::vector<TreeDegreeBounds> rules(n);\n        for(auto&\
    \ rule:rules) {\n            rule.lower=it%3==0?0:r(3);\n            rule.upper=rule.lower+r(4);\n\
    \        }\n        auto cost=[&](unsigned selected,std::vector<int>* witness)->std::optional<I>\
    \ {\n            std::vector<int> degree(n);\n            I w=0;\n           \
    \ for(std::size_t i=0;i<edges.size();++i) if(selected>>i&1U) {\n             \
    \   auto [u,v,price]=edges[i];++degree[u];++degree[v];w+=price;\n            }\n\
    \            for(int i=0;i<n;++i) if(degree[i]<rules[i].lower || rules[i].upper<degree[i])\
    \ return std::nullopt;\n            if(witness) *witness=degree;\n           \
    \ return w;\n        };\n        std::optional<I> low,high;\n        for(unsigned\
    \ s=0;s<(1U<<edges.size());++s) if(auto x=cost(s,nullptr)) {\n            if(!low\
    \ || *x<*low) low=x;\n            if(!high || *x>*high) high=x;\n        }\n \
    \       for(auto mode:{TreeDegreeObjective::Minimize,TreeDegreeObjective::Maximize})\
    \ {\n            const auto want=mode==TreeDegreeObjective::Minimize?low:high;\n\
    \            const auto answer=degree_bounded_tree_subgraph(rules,edges,mode);\n\
    \            assert(bool(answer)==bool(want));\n            if(!answer) continue;\n\
    \            unsigned set=0;\n            for(auto i:answer->edges) {assert(i<edges.size()\
    \ && !(set>>i&1U));set|=1U<<i;}\n            std::vector<int> degrees;\n     \
    \       assert(cost(set,&degrees)==want && answer->weight==want && answer->degree==degrees);\n\
    \        }\n    }\n    // AtCoder ABC259 F public samples, with vertices converted\
    \ to zero-based indices.\n    auto sample=[](const auto& upper,const std::vector<TreeDegreeEdge>&\
    \ e) {\n        std::vector<TreeDegreeBounds> rules;\n        for(int x:upper)\
    \ rules.push_back({0,x});\n        return degree_bounded_tree_subgraph(rules,e)->weight;\n\
    \    };\n    assert(sample(std::vector<int>{1,2,1,0,2,1,1},\n        {{0,1,8},{1,2,9},{1,3,10},{1,4,-3},{4,5,8},{4,6,3}})==28);\n\
    \    assert(sample(std::vector<int>{0,2,0,1,2,1,0,0,3,0,1,1,1,1,0,0,3,0,1,2},\n\
    \        {{3,8,583},{3,5,-431},{4,8,325},{16,5,131},{16,1,-520},{1,15,696},{4,6,662},\n\
    \         {16,14,845},{6,7,307},{12,6,849},{8,18,242},{19,5,909},{6,10,-775},{16,17,557},\n\
    \         {13,19,95},{17,9,646},{3,2,-168},{0,2,-917},{10,11,30}})==2184);\n \
    \   constexpr auto high=std::numeric_limits<I>::max();\n    const std::vector<TreeDegreeBounds>\
    \ required{ {1,1}, {1,1} };\n    const std::vector<TreeDegreeEdge> big{ {0,1,-high}\
    \ };\n    assert(degree_bounded_tree_subgraph(required,big)->weight==-high);\n\
    \    constexpr int n=150000;\n    std::vector<TreeDegreeEdge> line;\n    for(int\
    \ i=0;i+1<n;++i) line.push_back({i,i+1,1});\n    const std::vector<TreeDegreeBounds>\
    \ degree(n,{0,1});\n    assert(degree_bounded_tree_subgraph(degree,line)->weight==n/2);\n\
    }\n"
  code: "#include \"../daily/tree/DegreeBoundedTreeSubgraph.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <random>\n\
    #include <vector>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\nint main()\
    \ {\n    std::mt19937 gen(957139);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<4300;++it) {\n        const int n=r(14);\n        std::vector<TreeDegreeEdge>\
    \ edges;\n        for(int i=1;i<n;++i) if(r(5)) {\n            int p=r(i);\n \
    \           if(r(2)) edges.push_back({p,i,r(29)-14});else edges.push_back({i,p,r(29)-14});\n\
    \        }\n        std::vector<TreeDegreeBounds> rules(n);\n        for(auto&\
    \ rule:rules) {\n            rule.lower=it%3==0?0:r(3);\n            rule.upper=rule.lower+r(4);\n\
    \        }\n        auto cost=[&](unsigned selected,std::vector<int>* witness)->std::optional<I>\
    \ {\n            std::vector<int> degree(n);\n            I w=0;\n           \
    \ for(std::size_t i=0;i<edges.size();++i) if(selected>>i&1U) {\n             \
    \   auto [u,v,price]=edges[i];++degree[u];++degree[v];w+=price;\n            }\n\
    \            for(int i=0;i<n;++i) if(degree[i]<rules[i].lower || rules[i].upper<degree[i])\
    \ return std::nullopt;\n            if(witness) *witness=degree;\n           \
    \ return w;\n        };\n        std::optional<I> low,high;\n        for(unsigned\
    \ s=0;s<(1U<<edges.size());++s) if(auto x=cost(s,nullptr)) {\n            if(!low\
    \ || *x<*low) low=x;\n            if(!high || *x>*high) high=x;\n        }\n \
    \       for(auto mode:{TreeDegreeObjective::Minimize,TreeDegreeObjective::Maximize})\
    \ {\n            const auto want=mode==TreeDegreeObjective::Minimize?low:high;\n\
    \            const auto answer=degree_bounded_tree_subgraph(rules,edges,mode);\n\
    \            assert(bool(answer)==bool(want));\n            if(!answer) continue;\n\
    \            unsigned set=0;\n            for(auto i:answer->edges) {assert(i<edges.size()\
    \ && !(set>>i&1U));set|=1U<<i;}\n            std::vector<int> degrees;\n     \
    \       assert(cost(set,&degrees)==want && answer->weight==want && answer->degree==degrees);\n\
    \        }\n    }\n    // AtCoder ABC259 F public samples, with vertices converted\
    \ to zero-based indices.\n    auto sample=[](const auto& upper,const std::vector<TreeDegreeEdge>&\
    \ e) {\n        std::vector<TreeDegreeBounds> rules;\n        for(int x:upper)\
    \ rules.push_back({0,x});\n        return degree_bounded_tree_subgraph(rules,e)->weight;\n\
    \    };\n    assert(sample(std::vector<int>{1,2,1,0,2,1,1},\n        {{0,1,8},{1,2,9},{1,3,10},{1,4,-3},{4,5,8},{4,6,3}})==28);\n\
    \    assert(sample(std::vector<int>{0,2,0,1,2,1,0,0,3,0,1,1,1,1,0,0,3,0,1,2},\n\
    \        {{3,8,583},{3,5,-431},{4,8,325},{16,5,131},{16,1,-520},{1,15,696},{4,6,662},\n\
    \         {16,14,845},{6,7,307},{12,6,849},{8,18,242},{19,5,909},{6,10,-775},{16,17,557},\n\
    \         {13,19,95},{17,9,646},{3,2,-168},{0,2,-917},{10,11,30}})==2184);\n \
    \   constexpr auto high=std::numeric_limits<I>::max();\n    const std::vector<TreeDegreeBounds>\
    \ required{ {1,1}, {1,1} };\n    const std::vector<TreeDegreeEdge> big{ {0,1,-high}\
    \ };\n    assert(degree_bounded_tree_subgraph(required,big)->weight==-high);\n\
    \    constexpr int n=150000;\n    std::vector<TreeDegreeEdge> line;\n    for(int\
    \ i=0;i+1<n;++i) line.push_back({i,i+1,1});\n    const std::vector<TreeDegreeBounds>\
    \ degree(n,{0,1});\n    assert(degree_bounded_tree_subgraph(degree,line)->weight==n/2);\n\
    }\n"
  dependsOn:
  - daily/tree/DegreeBoundedTreeSubgraph.hpp
  isVerificationFile: false
  path: tests/daily_degree_bounded_tree_subgraph.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_degree_bounded_tree_subgraph.cpp
layout: document
redirect_from:
- /library/tests/daily_degree_bounded_tree_subgraph.cpp
- /library/tests/daily_degree_bounded_tree_subgraph.cpp.html
title: tests/daily_degree_bounded_tree_subgraph.cpp
---

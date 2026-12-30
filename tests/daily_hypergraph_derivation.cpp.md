---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/HypergraphDerivation.hpp
    title: "\u6709\u5411\u8D85\u8FBA\u306E\u524D\u63D0\u96C6\u5408\u3092\u3059\u3079\
      \u3066\u6E80\u305F\u3059\u6700\u5C0F\u5C0E\u51FA\u8CBB\u7528"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/HypergraphDerivation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/HypergraphDerivation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct DerivationRule {\n    int head;\n    std::uint64_t cost;\n    std::vector<int>\
    \ premises;\n};\nenum class DerivationCost { sum, parallel_max };\nstruct HypergraphDerivation\
    \ {\n    std::vector<std::optional<std::uint64_t>> cost;\n    std::vector<std::optional<std::size_t>>\
    \ chosen_rule;\n    std::vector<int> order; // Premises of each chosen rule precede\
    \ its head.\n};\n\n// One rule may require multiple copies of the same premise.\
    \ In sum mode\n// costs are counted per occurrence in a derivation tree, not shared\
    \ globally.\ninline HypergraphDerivation minimum_hypergraph_derivation(\n    int\
    \ n,std::span<const DerivationRule> rules,DerivationCost mode = DerivationCost::sum)\
    \ {\n    using W = std::uint64_t;\n    using Id = std::size_t;\n    using Item\
    \ = std::tuple<W,int,Id>;\n    if (n < 0) throw std::invalid_argument(\"negative\
    \ derivation graph size\");\n    if (mode != DerivationCost::sum && mode != DerivationCost::parallel_max)\n\
    \        throw std::invalid_argument(\"unknown derivation cost mode\");\n    auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    derivation graph vertex\");\n    };\n    std::vector<std::vector<Id>> uses(n);\n\
    \    std::vector<std::optional<W>> accum(rules.size(),W{0});\n    std::vector<Id>\
    \ unresolved(rules.size());\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ ready;\n    const W max = std::numeric_limits<W>::max();\n    auto enqueue =\
    \ [&](Id r) {\n        if (accum[r] && rules[r].cost <= max-*accum[r])\n     \
    \       ready.emplace(rules[r].cost+*accum[r],rules[r].head,r);\n    };\n    for\
    \ (Id r = 0; r < rules.size(); ++r) {\n        check(rules[r].head);\n       \
    \ unresolved[r] = rules[r].premises.size();\n        for (int v : rules[r].premises)\
    \ { check(v); uses[v].push_back(r); }\n        if (!unresolved[r]) enqueue(r);\n\
    \    }\n\n    HypergraphDerivation result;\n    result.cost.resize(n); result.chosen_rule.resize(n);\n\
    \    while (!ready.empty()) {\n        const auto [d,u,choice] = ready.top();\
    \ ready.pop();\n        if (result.cost[u]) continue;\n        result.cost[u]\
    \ = d;\n        result.chosen_rule[u] = choice;\n        result.order.push_back(u);\n\
    \        for (Id r : uses[u]) {\n            auto& value = accum[r];\n       \
    \     if (value) {\n                if (mode == DerivationCost::parallel_max)\
    \ *value = std::max(*value,d);\n                else if (d > max-*value) value.reset();\n\
    \                else *value += d;\n            }\n            if (--unresolved[r]\
    \ == 0) enqueue(r);\n        }\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_hypergraph_derivation.cpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using W=std::uint64_t;\n\
    \    std::mt19937 rng(610344);\n    for(int trial=0;trial<6300;++trial) {\n  \
    \      const int n=1+rng()%9;\n        std::vector<DerivationRule> rules;\n  \
    \      for(int m=rng()%31;m;--m) {\n            DerivationRule r{static_cast<int>(rng()%n),rng()%9,{}};\n\
    \            for(int i=rng()%5;i;--i)r.premises.push_back(rng()%n);\n        \
    \    rules.push_back(std::move(r));\n        }\n        for(auto mode:{DerivationCost::sum,DerivationCost::parallel_max})\
    \ {\n            std::vector<std::optional<W>> oracle(n);\n            // Bellman-style\
    \ synchronous relaxation bounds the derivation-tree height.\n            for(int\
    \ round=0;round<n+1;++round) {\n                auto next=oracle;\n          \
    \      for(const auto& r:rules) {\n                    W value=0;bool finite=true;\n\
    \                    for(int p:r.premises) {\n                        if(!oracle[p]){finite=false;break;}\n\
    \                        if(mode==DerivationCost::sum)value+=*oracle[p];\n   \
    \                     else value=std::max(value,*oracle[p]);\n               \
    \     }\n                    if(finite && (!next[r.head] || *next[r.head]>value+r.cost))\n\
    \                        next[r.head]=value+r.cost;\n                }\n     \
    \           oracle=std::move(next);\n            }\n            const auto a=minimum_hypergraph_derivation(n,rules,mode);\n\
    \            assert(a.cost==oracle);\n            std::vector<bool> visited(n);\n\
    \            for(int v:a.order) {\n                assert(!visited[v]&&a.chosen_rule[v]&&a.cost[v]);\n\
    \                const auto& choice=rules[*a.chosen_rule[v]];\n              \
    \  assert(choice.head==v);\n                W value=0;\n                for(int\
    \ p:choice.premises) {\n                    assert(visited[p]);\n            \
    \        if(mode==DerivationCost::sum)value+=*a.cost[p];\n                   \
    \ else value=std::max(value,*a.cost[p]);\n                }\n                assert(value+choice.cost==*a.cost[v]);\n\
    \                visited[v]=true;\n            }\n            for(int v=0;v<n;++v)assert(visited[v]==bool(oracle[v])\
    \ && visited[v]==bool(a.chosen_rule[v]));\n        }\n    }\n    constexpr int\
    \ n=175000;\n    std::vector<DerivationRule> rules{ {0,1,{}} };\n    for(int v=1;v<n;++v)rules.push_back({v,1,{v-1}});\n\
    \    rules.push_back({0,0,{n-1}});\n    assert(minimum_hypergraph_derivation(n,rules).cost.back()==n);\n\
    \    const auto max=std::numeric_limits<W>::max();\n    const std::vector<DerivationRule>\
    \ wide{ {0,max,{}},{1,0,{0}},{2,1,{0}},{3,0,{0,0}} };\n    const auto a=minimum_hypergraph_derivation(4,wide);\n\
    \    assert(a.cost[1]==max && !a.cost[2] && !a.cost[3]);\n    const auto b=minimum_hypergraph_derivation(4,wide,DerivationCost::parallel_max);\n\
    \    assert(b.cost[3]==max && !b.cost[2]);\n}\n"
  code: "#include \"../daily/graph/HypergraphDerivation.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using W=std::uint64_t;\n\
    \    std::mt19937 rng(610344);\n    for(int trial=0;trial<6300;++trial) {\n  \
    \      const int n=1+rng()%9;\n        std::vector<DerivationRule> rules;\n  \
    \      for(int m=rng()%31;m;--m) {\n            DerivationRule r{static_cast<int>(rng()%n),rng()%9,{}};\n\
    \            for(int i=rng()%5;i;--i)r.premises.push_back(rng()%n);\n        \
    \    rules.push_back(std::move(r));\n        }\n        for(auto mode:{DerivationCost::sum,DerivationCost::parallel_max})\
    \ {\n            std::vector<std::optional<W>> oracle(n);\n            // Bellman-style\
    \ synchronous relaxation bounds the derivation-tree height.\n            for(int\
    \ round=0;round<n+1;++round) {\n                auto next=oracle;\n          \
    \      for(const auto& r:rules) {\n                    W value=0;bool finite=true;\n\
    \                    for(int p:r.premises) {\n                        if(!oracle[p]){finite=false;break;}\n\
    \                        if(mode==DerivationCost::sum)value+=*oracle[p];\n   \
    \                     else value=std::max(value,*oracle[p]);\n               \
    \     }\n                    if(finite && (!next[r.head] || *next[r.head]>value+r.cost))\n\
    \                        next[r.head]=value+r.cost;\n                }\n     \
    \           oracle=std::move(next);\n            }\n            const auto a=minimum_hypergraph_derivation(n,rules,mode);\n\
    \            assert(a.cost==oracle);\n            std::vector<bool> visited(n);\n\
    \            for(int v:a.order) {\n                assert(!visited[v]&&a.chosen_rule[v]&&a.cost[v]);\n\
    \                const auto& choice=rules[*a.chosen_rule[v]];\n              \
    \  assert(choice.head==v);\n                W value=0;\n                for(int\
    \ p:choice.premises) {\n                    assert(visited[p]);\n            \
    \        if(mode==DerivationCost::sum)value+=*a.cost[p];\n                   \
    \ else value=std::max(value,*a.cost[p]);\n                }\n                assert(value+choice.cost==*a.cost[v]);\n\
    \                visited[v]=true;\n            }\n            for(int v=0;v<n;++v)assert(visited[v]==bool(oracle[v])\
    \ && visited[v]==bool(a.chosen_rule[v]));\n        }\n    }\n    constexpr int\
    \ n=175000;\n    std::vector<DerivationRule> rules{ {0,1,{}} };\n    for(int v=1;v<n;++v)rules.push_back({v,1,{v-1}});\n\
    \    rules.push_back({0,0,{n-1}});\n    assert(minimum_hypergraph_derivation(n,rules).cost.back()==n);\n\
    \    const auto max=std::numeric_limits<W>::max();\n    const std::vector<DerivationRule>\
    \ wide{ {0,max,{}},{1,0,{0}},{2,1,{0}},{3,0,{0,0}} };\n    const auto a=minimum_hypergraph_derivation(4,wide);\n\
    \    assert(a.cost[1]==max && !a.cost[2] && !a.cost[3]);\n    const auto b=minimum_hypergraph_derivation(4,wide,DerivationCost::parallel_max);\n\
    \    assert(b.cost[3]==max && !b.cost[2]);\n}\n"
  dependsOn:
  - daily/graph/HypergraphDerivation.hpp
  isVerificationFile: false
  path: tests/daily_hypergraph_derivation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_hypergraph_derivation.cpp
layout: document
redirect_from:
- /library/tests/daily_hypergraph_derivation.cpp
- /library/tests/daily_hypergraph_derivation.cpp.html
title: tests/daily_hypergraph_derivation.cpp
---

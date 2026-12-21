---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/WeightedForestDomination.hpp
    title: "\u68EE\u306E\u8CBB\u7528\u4ED8\u304D\u652F\u914D\u9802\u70B9\u96C6\u5408\
      \ (WeightedForestDomination)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/WeightedForestDomination.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/WeightedForestDomination.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class DominationSite { Free,\
    \ Required, Forbidden };\nstruct ForestDominationVertex {\n    std::int64_t cost;\n\
    \    bool must_be_covered=true;\n    DominationSite site=DominationSite::Free;\n\
    };\nstruct WeightedForestDomination { std::int64_t cost; std::vector<int> selected;\
    \ };\n\ninline std::optional<WeightedForestDomination> minimum_weight_forest_domination(\n\
    \    std::span<const ForestDominationVertex> vertices,std::span<const std::pair<int,int>>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using Cost=std::optional<I>;\n\
    \    if(vertices.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n  \
    \      throw std::length_error(\"weighted forest domination size\");\n    const\
    \ int n=static_cast<int>(vertices.size());\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    I magnitude=0;\n    for(const auto& x:vertices) {\n        if(x.cost< -max)\
    \ throw std::overflow_error(\"domination absolute cost\");\n        const I a=x.cost<0?-x.cost:x.cost;\n\
    \        if(a>max-magnitude) throw std::overflow_error(\"domination absolute sum\"\
    );\n        magnitude+=a;\n        if(x.site!=DominationSite::Free && x.site!=DominationSite::Required\
    \ && x.site!=DominationSite::Forbidden)\n            throw std::invalid_argument(\"\
    unknown domination site rule\");\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ g(n);\n    for(Id id=0;id<edges.size();++id) {\n        const auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"domination edge\
    \ vertex\");\n        g[u].emplace_back(v,id);g[v].emplace_back(u,id);\n    }\n\
    \    std::vector<std::vector<int>> children(n);\n    std::vector<int> order,roots;\n\
    \    std::vector<bool> seen(n);\n    std::vector<Id> incoming(n,edges.size());\n\
    \    for(int s=0;s<n;++s) if(!seen[s]) {\n        const Id start=order.size();\n\
    \        roots.push_back(s);order.push_back(s);seen[s]=true;\n        for(Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for(auto [v,e]:g[u]) if(e!=incoming[u])\
    \ {\n                if(seen[v]) throw std::invalid_argument(\"domination requires\
    \ forest edges\");\n                seen[v]=true;incoming[v]=e;children[u].push_back(v);order.push_back(v);\n\
    \            }\n        }\n    }\n\n    enum { Picked,Covered,Pending };\n   \
    \ using State=std::array<Cost,3>;\n    std::vector<State> dp(n);\n    std::vector<int>\
    \ covered_flag(n);\n    struct Choice {int old_flag,child_state;};\n    std::vector<std::array<Choice,2>>\
    \ decisions(n);\n    auto best=[](const auto& costs,int limit) {\n        int\
    \ k=-1;\n        for(int j=0;j<limit;++j) if(costs[j] && (k<0 || *costs[j]<*costs[k]))\
    \ k=j;\n        return k;\n    };\n    auto add=[](Cost a,Cost b)->Cost {if(a\
    \ && b) return *a+*b;return std::nullopt;};\n    for(auto it=order.rbegin();it!=order.rend();++it)\
    \ {\n        const int u=*it;\n        Cost picked=vertices[u].cost;\n       \
    \ std::array<Cost,2> no_pick{I{0},std::nullopt};\n        for(int v:children[u])\
    \ {\n            const State& d=dp[v];\n            const int j=best(d,3);\n \
    \           picked=add(picked,j<0?Cost{}:d[j]);\n            std::array<Cost,2>\
    \ next;\n            for(int flag=0;flag<2;++flag) if(no_pick[flag])\n       \
    \         for(int st=0;st<2;++st) if(d[st]) {\n                    const int updated=flag\
    \ || st==Picked;\n                    const I val=*no_pick[flag]+*d[st];\n   \
    \                 if(!next[updated] || val<*next[updated]) {\n               \
    \         next[updated]=val;\n                        decisions[v][updated]={flag,st};\n\
    \                    }\n                }\n            no_pick=next;\n       \
    \ }\n        if(vertices[u].site!=DominationSite::Forbidden) dp[u][Picked]=picked;\n\
    \        if(vertices[u].site!=DominationSite::Required) {\n            const int\
    \ c=vertices[u].must_be_covered?1:best(no_pick,2);\n            if(c>=0) { dp[u][Covered]=no_pick[c];covered_flag[u]=c;\
    \ }\n            if(vertices[u].must_be_covered) dp[u][Pending]=no_pick[0];\n\
    \        }\n    }\n    WeightedForestDomination ans{0,{}};\n    std::vector<int>\
    \ state(n);\n    for(int s:roots) {\n        const int q=best(dp[s],2);\n    \
    \    if(q<0) return std::nullopt;\n        state[s]=q;ans.cost+=*dp[s][q];\n \
    \   }\n    for(int u:order) {\n        if(state[u]==Picked) {\n            for(int\
    \ v:children[u]) state[v]=best(dp[v],3);\n        } else {\n            int flag=state[u]==Pending?0:covered_flag[u];\n\
    \            for(auto it=children[u].rbegin();it!=children[u].rend();++it) {\n\
    \                auto [old,st]=decisions[*it][flag];\n                state[*it]=st;flag=old;\n\
    \            }\n        }\n    }\n    for(int u=0;u<n;++u) if(state[u]==Picked)\
    \ ans.selected.push_back(u);\n    return ans;\n}\n}  // namespace eez::daily\n\
    #line 2 \"tests/daily_weighted_forest_domination.cpp\"\n#include <algorithm>\n\
    #include <cassert>\n#line 7 \"tests/daily_weighted_forest_domination.cpp\"\n#include\
    \ <random>\n#line 10 \"tests/daily_weighted_forest_domination.cpp\"\nusing namespace\
    \ eez::daily;\n\nint main() {\n    std::mt19937 rng(347834);\n    auto draw=[&](unsigned\
    \ n){return static_cast<int>(rng()%n);};\n    for(int it=0;it<4300;++it) {\n \
    \       const int n=draw(13);\n        std::vector<ForestDominationVertex> vertices(n);\n\
    \        std::vector<std::pair<int,int>> edges;\n        std::vector<unsigned>\
    \ close(n);\n        for(int i=0;i<n;++i) {\n            close[i]|=1U<<i;\n  \
    \          if(i && draw(4)) {\n                int p=draw(i);\n              \
    \  edges.emplace_back(i,p);close[p]|=1U<<i;close[i]|=1U<<p;\n            }\n \
    \           auto& v=vertices[i];\n            v.cost=draw(39)-18;\n          \
    \  v.must_be_covered=it%3!=0 || draw(2);\n            v.site=it%3==1?DominationSite::Free:static_cast<DominationSite>(draw(3));\n\
    \        }\n        auto cost=[&](unsigned chosen)->std::optional<std::int64_t>\
    \ {\n            std::int64_t total=0;\n            for(int i=0;i<n;++i) {\n \
    \               const auto [w,need,site]=vertices[i];\n                if(need\
    \ && !(close[i]&chosen)) return std::nullopt;\n                if(chosen>>i&1U)\
    \ {\n                    if(site==DominationSite::Forbidden) return std::nullopt;\n\
    \                    total+=w;\n                } else if(site==DominationSite::Required)\
    \ return std::nullopt;\n            }\n            return total;\n        };\n\
    \        std::optional<std::int64_t> best;\n        for(unsigned s=0;s<(1U<<n);++s)\
    \ if(const auto opt=cost(s);opt && (!best || *opt<*best)) best=opt;\n        const\
    \ auto result=minimum_weight_forest_domination(vertices,edges);\n        assert(bool(result)==bool(best));\n\
    \        if(result) {\n            unsigned mask=0;\n            for(int i:result->selected)\
    \ {assert(0<=i && i<n && !(mask>>i&1U));mask|=1U<<i;}\n            assert(cost(mask)==best\
    \ && result->cost==*best);\n        }\n    }\n    constexpr auto max=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<ForestDominationVertex> isolated{{max}},uncovered{ {1,true,DominationSite::Forbidden}\
    \ };\n    assert(minimum_weight_forest_domination(isolated,{})->cost==max);\n\
    \    assert(!minimum_weight_forest_domination(uncovered,{}));\n    constexpr int\
    \ n=170000;\n    std::vector<ForestDominationVertex> line(n,{1});\n    std::vector<std::pair<int,int>>\
    \ edges;\n    for(int i=0;i+1<n;++i) edges.emplace_back(i,i+1);\n    const auto\
    \ best=minimum_weight_forest_domination(line,edges);\n    assert(best->cost==(n+2)/3\
    \ && best->selected.size()==static_cast<std::size_t>((n+2)/3));\n}\n"
  code: "#include \"../daily/tree/WeightedForestDomination.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nint main() {\n    std::mt19937 rng(347834);\n    auto draw=[&](unsigned n){return\
    \ static_cast<int>(rng()%n);};\n    for(int it=0;it<4300;++it) {\n        const\
    \ int n=draw(13);\n        std::vector<ForestDominationVertex> vertices(n);\n\
    \        std::vector<std::pair<int,int>> edges;\n        std::vector<unsigned>\
    \ close(n);\n        for(int i=0;i<n;++i) {\n            close[i]|=1U<<i;\n  \
    \          if(i && draw(4)) {\n                int p=draw(i);\n              \
    \  edges.emplace_back(i,p);close[p]|=1U<<i;close[i]|=1U<<p;\n            }\n \
    \           auto& v=vertices[i];\n            v.cost=draw(39)-18;\n          \
    \  v.must_be_covered=it%3!=0 || draw(2);\n            v.site=it%3==1?DominationSite::Free:static_cast<DominationSite>(draw(3));\n\
    \        }\n        auto cost=[&](unsigned chosen)->std::optional<std::int64_t>\
    \ {\n            std::int64_t total=0;\n            for(int i=0;i<n;++i) {\n \
    \               const auto [w,need,site]=vertices[i];\n                if(need\
    \ && !(close[i]&chosen)) return std::nullopt;\n                if(chosen>>i&1U)\
    \ {\n                    if(site==DominationSite::Forbidden) return std::nullopt;\n\
    \                    total+=w;\n                } else if(site==DominationSite::Required)\
    \ return std::nullopt;\n            }\n            return total;\n        };\n\
    \        std::optional<std::int64_t> best;\n        for(unsigned s=0;s<(1U<<n);++s)\
    \ if(const auto opt=cost(s);opt && (!best || *opt<*best)) best=opt;\n        const\
    \ auto result=minimum_weight_forest_domination(vertices,edges);\n        assert(bool(result)==bool(best));\n\
    \        if(result) {\n            unsigned mask=0;\n            for(int i:result->selected)\
    \ {assert(0<=i && i<n && !(mask>>i&1U));mask|=1U<<i;}\n            assert(cost(mask)==best\
    \ && result->cost==*best);\n        }\n    }\n    constexpr auto max=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<ForestDominationVertex> isolated{{max}},uncovered{ {1,true,DominationSite::Forbidden}\
    \ };\n    assert(minimum_weight_forest_domination(isolated,{})->cost==max);\n\
    \    assert(!minimum_weight_forest_domination(uncovered,{}));\n    constexpr int\
    \ n=170000;\n    std::vector<ForestDominationVertex> line(n,{1});\n    std::vector<std::pair<int,int>>\
    \ edges;\n    for(int i=0;i+1<n;++i) edges.emplace_back(i,i+1);\n    const auto\
    \ best=minimum_weight_forest_domination(line,edges);\n    assert(best->cost==(n+2)/3\
    \ && best->selected.size()==static_cast<std::size_t>((n+2)/3));\n}\n"
  dependsOn:
  - daily/tree/WeightedForestDomination.hpp
  isVerificationFile: false
  path: tests/daily_weighted_forest_domination.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_forest_domination.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_forest_domination.cpp
- /library/tests/daily_weighted_forest_domination.cpp.html
title: tests/daily_weighted_forest_domination.cpp
---

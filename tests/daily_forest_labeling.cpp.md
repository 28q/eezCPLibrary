---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/ForestLabeling.hpp
    title: "\u68EE\u306E\u30E9\u30D9\u30EB\u5272\u5F53\u3068\u56FA\u5B9A\u30E9\u30D9\
      \u30EB\u5225\u306E\u6700\u5C0F\u8CBB\u7528 (ForestLabeling)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/ForestLabeling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/ForestLabeling.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nusing ForestLabelCost=std::optional<std::int64_t>;\n\
    \nstruct ForestLabelEdge {\n    int u,v;\n    std::vector<std::vector<ForestLabelCost>>\
    \ cost; // Label at u, then label at v.\n};\nstruct ForestLabelingResult {\n \
    \   std::int64_t cost;\n    std::vector<std::size_t> labels;\n    std::vector<std::vector<ForestLabelCost>>\
    \ forced_cost;\n};\n\ninline std::optional<ForestLabelingResult> minimum_cost_forest_labeling(\n\
    \    std::span<const std::vector<ForestLabelCost>> unary,std::span<const ForestLabelEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Cost=ForestLabelCost;\n    if(unary.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"forest labeling vertex count\");\n    const\
    \ int n=static_cast<int>(unary.size());\n    constexpr U limit=std::numeric_limits<I>::max();\n\
    \    U magnitude=0;\n    auto abs=[](Cost x)->U {return !x?0:*x<0?U(-(*x+1))+1:U(*x);};\n\
    \    auto allow=[&](U factor) {\n        if(factor>limit-magnitude) throw std::overflow_error(\"\
    forest labeling factor magnitude\");\n        magnitude+=factor;\n    };\n   \
    \ for(const auto& row:unary) {\n        if(row.empty()) throw std::invalid_argument(\"\
    empty forest labeling domain\");\n        U bound=0;\n        for(Cost c:row)\
    \ bound=std::max(bound,abs(c));\n        allow(bound);\n    }\n\n    const Id\
    \ nil=edges.size();\n    struct Link {int vertex;Id id;unsigned side;};\n    std::vector<std::vector<Link>>\
    \ graph(n);\n    for(Id id=0;id<edges.size();++id) {\n        const auto& e=edges[id];\n\
    \        if(e.u<0 || e.u>=n || e.v<0 || e.v>=n) throw std::out_of_range(\"forest\
    \ labeling vertex\");\n        if(e.cost.size()!=unary[e.u].size()) throw std::invalid_argument(\"\
    forest labeling table height\");\n        U bound=0;\n        for(const auto&\
    \ row:e.cost) {\n            if(row.size()!=unary[e.v].size()) throw std::invalid_argument(\"\
    forest labeling table width\");\n            for(Cost c:row) bound=std::max(bound,abs(c));\n\
    \        }\n        allow(bound);\n        graph[e.u].push_back({e.v,id,0});graph[e.v].push_back({e.u,id,1});\n\
    \    }\n    auto pair_cost=[&](Link a,Id u,Id v)->const Cost& {\n        return\
    \ a.side?edges[a.id].cost[v][u]:edges[a.id].cost[u][v];\n    };\n    std::vector<Link>\
    \ parent(n,{-1,nil,0});\n    std::vector<int> order,roots,root_of(n,-1);\n   \
    \ for(int s=0;s<n;++s) if(root_of[s]<0) {\n        const Id start=order.size();\n\
    \        order.push_back(s);roots.push_back(s);root_of[s]=s;\n        for(Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for(auto a:graph[u]) if(a.id!=parent[u].id)\
    \ {\n                const int v=a.vertex;\n                if(root_of[v]>=0)\
    \ throw std::invalid_argument(\"labeling requires forest edges\");\n         \
    \       root_of[v]=s;parent[v]={u,a.id,a.side^1U};order.push_back(v);\n      \
    \      }\n        }\n    }\n\n    struct Aggregate {I total=0;Id missing=0;};\n\
    \    std::vector<std::array<std::vector<Cost>,2>> messages(edges.size());\n  \
    \  auto sum=[&](int u,bool all) {\n        std::vector<Aggregate> acc(unary[u].size());\n\
    \        for(Id i=0;i<acc.size();++i) {\n            if(unary[u][i]) acc[i].total=*unary[u][i];else\
    \ ++acc[i].missing;\n        }\n        for(auto a:graph[u]) if(all || a.id!=parent[u].id)\
    \ {\n            const auto& from=messages[a.id][a.side^1U];\n            for(Id\
    \ i=0;i<acc.size();++i) {\n                if(from[i]) acc[i].total+=*from[i];else\
    \ ++acc[i].missing;\n            }\n        }\n        return acc;\n    };\n \
    \   auto send=[&](const std::vector<Aggregate>& acc,Link a,bool exclude_neighbor)\
    \ {\n        auto& to=messages[a.id][a.side];\n        to.resize(unary[a.vertex].size());\n\
    \        for(Id i=0;i<acc.size();++i) {\n            auto [value,missing]=acc[i];\n\
    \            if(exclude_neighbor) {\n                const auto& excluded=messages[a.id][a.side^1U][i];\n\
    \                if(excluded) value-=*excluded;else --missing;\n            }\n\
    \            if(missing) continue;\n            for(Id j=0;j<to.size();++j) if(const\
    \ auto& c=pair_cost(a,i,j)) {\n                const I candidate=value+*c;\n \
    \               if(!to[j] || candidate<*to[j]) to[j]=candidate;\n            }\n\
    \        }\n    };\n    std::vector<std::vector<Cost>> down(n);\n    for(auto\
    \ it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n     \
    \   const auto acc=sum(u,false);\n        down[u].resize(acc.size());\n      \
    \  for(Id i=0;i<acc.size();++i) if(!acc[i].missing) down[u][i]=acc[i].total;\n\
    \        if(parent[u].id!=nil) send(acc,parent[u],false);\n    }\n    ForestLabelingResult\
    \ out{0,std::vector<Id>(n),std::vector<std::vector<Cost>>(n)};\n    std::vector<I>\
    \ component_cost(n);\n    for(int s:roots) {\n        Cost best;\n        for(Id\
    \ i=0;i<down[s].size();++i) if(down[s][i] && (!best || *down[s][i]<*best)) {\n\
    \            best=down[s][i];out.labels[s]=i;\n        }\n        if(!best) return\
    \ std::nullopt;\n        out.cost+=*best;component_cost[s]=*best;\n    }\n   \
    \ for(int u:order) {\n        const auto acc=sum(u,true);\n        const I outside=out.cost-component_cost[root_of[u]];\n\
    \        auto& values=out.forced_cost[u];values.resize(acc.size());\n        for(Id\
    \ i=0;i<acc.size();++i) if(!acc[i].missing) values[i]=outside+acc[i].total;\n\
    \        for(auto a:graph[u]) if(a.id!=parent[u].id) {\n            const int\
    \ v=a.vertex;\n            Cost best;\n            for(Id j=0;j<down[v].size();++j)\
    \ {\n                const auto& c=pair_cost(a,out.labels[u],j);\n           \
    \     if(c && down[v][j]) {\n                    const I candidate=*c+*down[v][j];\n\
    \                    if(!best || candidate<*best) {best=candidate;out.labels[v]=j;}\n\
    \                }\n            }\n            if(!best) throw std::logic_error(\"\
    forest labeling witness invariant\");\n            send(acc,a,true);\n       \
    \ }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_forest_labeling.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/daily_forest_labeling.cpp\"\n#include <random>\n\
    #line 9 \"tests/daily_forest_labeling.cpp\"\nusing namespace eez::daily;\n\nint\
    \ main() {\n    using I=std::int64_t;\n    using C=ForestLabelCost;\n    std::mt19937\
    \ gen(526449);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<2800;++it) {\n        const int n=r(9);\n        std::vector<std::vector<C>>\
    \ unary(n);\n        auto cost=[&]()->C {if(r(6)==0) return std::nullopt;return\
    \ r(29)-14;};\n        for(auto& row:unary) {\n            row.resize(1+r(4));\n\
    \            for(auto& c:row) c=cost();\n        }\n        std::vector<ForestLabelEdge>\
    \ edges;\n        for(int u=1;u<n;++u) if(r(4)) {\n            int a=u,b=r(u);\n\
    \            if(r(2)) std::swap(a,b);\n            ForestLabelEdge edge{a,b,std::vector<std::vector<C>>(unary[a].size(),std::vector<C>(unary[b].size()))};\n\
    \            for(auto& row:edge.cost) for(auto& c:row) c=cost();\n           \
    \ edges.push_back(std::move(edge));\n        }\n        auto evaluate=[&](const\
    \ std::vector<std::size_t>& a)->C {\n            I sum=0;\n            for(int\
    \ u=0;u<n;++u) {\n                const auto c=unary[u].at(a.at(u));if(!c) return\
    \ std::nullopt;sum+=*c;\n            }\n            for(const auto& e:edges) {\n\
    \                const auto c=e.cost.at(a[e.u]).at(a[e.v]);if(!c) return std::nullopt;sum+=*c;\n\
    \            }\n            return sum;\n        };\n        C best;\n       \
    \ std::vector<std::vector<C>> forced(n);\n        for(int u=0;u<n;++u) forced[u].resize(unary[u].size());\n\
    \        std::vector<std::size_t> assignment(n);\n        auto enumerate=[&](auto\
    \ self,int i)->void {\n            if(i==n) {\n                const C value=evaluate(assignment);\n\
    \                if(!value) return;\n                if(!best || *value<*best)\
    \ best=value;\n                for(int u=0;u<n;++u) {\n                    auto&\
    \ at=forced[u][assignment[u]];\n                    if(!at || *value<*at) at=value;\n\
    \                }\n                return;\n            }\n            for(std::size_t\
    \ j=0;j<unary[i].size();++j) {assignment[i]=j;self(self,i+1);}\n        };\n \
    \       enumerate(enumerate,0);\n        const auto answer=minimum_cost_forest_labeling(unary,edges);\n\
    \        assert(bool(answer)==bool(best));\n        if(answer) {\n           \
    \ assert(answer->cost==best && evaluate(answer->labels)==best && answer->forced_cost==forced);\n\
    \        }\n    }\n    const std::vector<std::vector<C>> large{{std::numeric_limits<I>::max()}};\n\
    \    assert(minimum_cost_forest_labeling(large,{})->cost==std::numeric_limits<I>::max());\n\
    \    constexpr int n=85000;\n    std::vector<std::vector<C>> unary(n,{0,1});\n\
    \    std::vector<ForestLabelEdge> edges;\n    for(int i=0;i+1<n;++i) edges.push_back({i,i+1,{{0,std::nullopt},{std::nullopt,0}}});\n\
    \    const auto line=minimum_cost_forest_labeling(unary,edges);\n    assert(line\
    \ && line->cost==0 && line->forced_cost[0][1]==n && line->forced_cost.back()[1]==n);\n\
    }\n"
  code: "#include \"../daily/tree/ForestLabeling.hpp\"\n#include <cassert>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <random>\n#include <vector>\nusing namespace eez::daily;\n\nint main() {\n \
    \   using I=std::int64_t;\n    using C=ForestLabelCost;\n    std::mt19937 gen(526449);\n\
    \    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<2800;++it)\
    \ {\n        const int n=r(9);\n        std::vector<std::vector<C>> unary(n);\n\
    \        auto cost=[&]()->C {if(r(6)==0) return std::nullopt;return r(29)-14;};\n\
    \        for(auto& row:unary) {\n            row.resize(1+r(4));\n           \
    \ for(auto& c:row) c=cost();\n        }\n        std::vector<ForestLabelEdge>\
    \ edges;\n        for(int u=1;u<n;++u) if(r(4)) {\n            int a=u,b=r(u);\n\
    \            if(r(2)) std::swap(a,b);\n            ForestLabelEdge edge{a,b,std::vector<std::vector<C>>(unary[a].size(),std::vector<C>(unary[b].size()))};\n\
    \            for(auto& row:edge.cost) for(auto& c:row) c=cost();\n           \
    \ edges.push_back(std::move(edge));\n        }\n        auto evaluate=[&](const\
    \ std::vector<std::size_t>& a)->C {\n            I sum=0;\n            for(int\
    \ u=0;u<n;++u) {\n                const auto c=unary[u].at(a.at(u));if(!c) return\
    \ std::nullopt;sum+=*c;\n            }\n            for(const auto& e:edges) {\n\
    \                const auto c=e.cost.at(a[e.u]).at(a[e.v]);if(!c) return std::nullopt;sum+=*c;\n\
    \            }\n            return sum;\n        };\n        C best;\n       \
    \ std::vector<std::vector<C>> forced(n);\n        for(int u=0;u<n;++u) forced[u].resize(unary[u].size());\n\
    \        std::vector<std::size_t> assignment(n);\n        auto enumerate=[&](auto\
    \ self,int i)->void {\n            if(i==n) {\n                const C value=evaluate(assignment);\n\
    \                if(!value) return;\n                if(!best || *value<*best)\
    \ best=value;\n                for(int u=0;u<n;++u) {\n                    auto&\
    \ at=forced[u][assignment[u]];\n                    if(!at || *value<*at) at=value;\n\
    \                }\n                return;\n            }\n            for(std::size_t\
    \ j=0;j<unary[i].size();++j) {assignment[i]=j;self(self,i+1);}\n        };\n \
    \       enumerate(enumerate,0);\n        const auto answer=minimum_cost_forest_labeling(unary,edges);\n\
    \        assert(bool(answer)==bool(best));\n        if(answer) {\n           \
    \ assert(answer->cost==best && evaluate(answer->labels)==best && answer->forced_cost==forced);\n\
    \        }\n    }\n    const std::vector<std::vector<C>> large{{std::numeric_limits<I>::max()}};\n\
    \    assert(minimum_cost_forest_labeling(large,{})->cost==std::numeric_limits<I>::max());\n\
    \    constexpr int n=85000;\n    std::vector<std::vector<C>> unary(n,{0,1});\n\
    \    std::vector<ForestLabelEdge> edges;\n    for(int i=0;i+1<n;++i) edges.push_back({i,i+1,{{0,std::nullopt},{std::nullopt,0}}});\n\
    \    const auto line=minimum_cost_forest_labeling(unary,edges);\n    assert(line\
    \ && line->cost==0 && line->forced_cost[0][1]==n && line->forced_cost.back()[1]==n);\n\
    }\n"
  dependsOn:
  - daily/tree/ForestLabeling.hpp
  isVerificationFile: false
  path: tests/daily_forest_labeling.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_forest_labeling.cpp
layout: document
redirect_from:
- /library/tests/daily_forest_labeling.cpp
- /library/tests/daily_forest_labeling.cpp.html
title: tests/daily_forest_labeling.cpp
---

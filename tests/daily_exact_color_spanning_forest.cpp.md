---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/graph/ExactColorSpanningForest.hpp
    title: "\u6307\u5B9A\u8272\u306E\u8FBA\u6570\u304C\u3061\u3087\u3046\u3069 K \u306E\
      \u6700\u5C0F\u5168\u57DF\u68EE (ExactColorSpanningForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/ExactColorSpanningForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactColorSpanningForest.hpp.html\n\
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
    namespace eez::daily { using ::UnionFind; }\n#line 4 \"daily/graph/ExactColorSpanningForest.hpp\"\
    \n#include <algorithm>\n#line 8 \"daily/graph/ExactColorSpanningForest.hpp\"\n\
    #include <optional>\n#include <span>\n#line 12 \"daily/graph/ExactColorSpanningForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct ColoredSpanningEdge { int u,v; std::int32_t\
    \ weight; bool marked; };\nstruct ExactColorSpanningForest { long long cost =\
    \ 0; std::vector<std::size_t> edge_ids; };\n\n// Span every original component\
    \ using exactly k marked edges in total.\ninline std::optional<ExactColorSpanningForest>\
    \ minimum_exact_color_spanning_forest(\n    int n,std::span<const ColoredSpanningEdge>\
    \ edges,int k) {\n    if (n < 0 || k < 0) throw std::invalid_argument(\"negative\
    \ spanning forest size or marked count\");\n    using Id = std::size_t;\n    std::vector<Id>\
    \ blue, red;\n    auto low = std::numeric_limits<std::int32_t>::max(), high =\
    \ std::numeric_limits<std::int32_t>::min();\n    for (Id i = 0; i < edges.size();\
    \ ++i) {\n        const auto [u,v,w,marked] = edges[i];\n        if (u < 0 ||\
    \ u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"colored spanning\
    \ forest endpoint\");\n        if (u != v) {\n            (marked ? red : blue).push_back(i);\n\
    \            low = std::min(low,w); high = std::max(high,w);\n        }\n    }\n\
    \    if (red.empty() && blue.empty())\n        return k == 0 ? std::optional{ExactColorSpanningForest{}}\
    \ : std::nullopt;\n    auto by_weight = [&](Id a,Id b) {\n        return edges[a].weight\
    \ != edges[b].weight ? edges[a].weight < edges[b].weight : a < b;\n    };\n  \
    \  std::sort(blue.begin(),blue.end(),by_weight);\n    std::sort(red.begin(),red.end(),by_weight);\n\
    \    auto weight = [&](Id e,long long penalty) -> long long {\n        return\
    \ static_cast<long long>(edges[e].weight)+(edges[e].marked ? penalty : 0);\n \
    \   };\n    auto each = [&](long long penalty,bool red_first,auto emit) {\n  \
    \      Id b = 0,r = 0;\n        while (b < blue.size() || r < red.size()) {\n\
    \            if (b == blue.size() || (r < red.size() &&\n                weight(red[r],penalty)-static_cast<int>(red_first)\
    \ < weight(blue[b],penalty)))\n                emit(red[r++]);\n            else\
    \ emit(blue[b++]);\n        }\n    };\n    auto count = [&](long long penalty,bool\
    \ red_first) {\n        UnionFind uf(n);\n        int total = 0;\n        each(penalty,red_first,[&](Id\
    \ i) {\n            const auto e = edges[i];\n            if (uf.merge(e.u,e.v)\
    \ && e.marked) ++total;\n        });\n        return total;\n    };\n    const\
    \ long long bound = static_cast<long long>(high)-low+1;\n    if (k < count(bound,false)\
    \ || k > count(-bound,true)) return std::nullopt;\n    long long l = -bound, r\
    \ = bound;\n    while (l < r) {\n        const long long mid = l+(r-l)/2;\n  \
    \      if (count(mid,false) <= k) r = mid;\n        else l = mid+1;\n    }\n \
    \   const long long penalty = l;\n    int extra = k-count(penalty,false);\n  \
    \  std::vector<Id> order;\n    order.reserve(blue.size()+red.size());\n    each(penalty,false,[&](Id\
    \ i) { order.push_back(i); });\n\n    UnionFind global(n);\n    std::vector<int>\
    \ local(n,-1), touched;\n    struct LocalEdge { int u,v; Id id; };\n    std::vector<LocalEdge>\
    \ batch, seed;\n    ExactColorSpanningForest answer;\n    for (Id begin = 0; begin\
    \ < order.size();) {\n        const auto w = weight(order[begin],penalty);\n \
    \       auto local_id = [&](int u) {\n            if (local[u] < 0) {\n      \
    \          local[u] = static_cast<int>(touched.size());\n                touched.push_back(u);\n\
    \            }\n            return local[u];\n        };\n        do {\n     \
    \       const Id e = order[begin++];\n            const int u = global.leader(edges[e].u),\
    \ v = global.leader(edges[e].v);\n            if (u != v) batch.push_back({local_id(u),local_id(v),e});\n\
    \        } while (begin < order.size() && weight(order[begin],penalty) == w);\n\
    \        UnionFind min_red(touched.size()), chosen(touched.size());\n        for\
    \ (auto [u,v,e] : batch) if (!edges[e].marked) min_red.merge(u,v);\n        for\
    \ (auto item : batch) if (edges[item.id].marked && min_red.merge(item.u,item.v))\n\
    \            seed.push_back(item);\n\n        auto append = [&](LocalEdge item)\
    \ {\n            if (!chosen.merge(item.u,item.v)) return false;\n           \
    \ const auto e = edges[item.id];\n            global.merge(e.u,e.v);\n       \
    \     answer.cost += e.weight;\n            answer.edge_ids.push_back(item.id);\n\
    \            return true;\n        };\n        // These red edges already connect\
    \ the blue-only components as much as possible.\n        // Extend them by more\
    \ independent red edges, then complete with blue edges.\n        for (auto item\
    \ : seed) append(item);\n        for (auto item : batch)\n            if (extra\
    \ > 0 && edges[item.id].marked && append(item)) --extra;\n        for (auto item\
    \ : batch) if (!edges[item.id].marked) append(item);\n        for (int u : touched)\
    \ local[u] = -1;\n        touched.clear(); batch.clear(); seed.clear();\n    }\n\
    \    if (extra) throw std::logic_error(\"missing marked spanning forest exchanges\"\
    );\n    return answer;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_exact_color_spanning_forest.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <tuple>\n\nusing namespace eez::daily;\n\
    int main() {\n    std::mt19937 rng(650680);\n    for (int trial=0;trial<4200;++trial)\
    \ {\n        int n=rng()%8;\n        std::vector<ColoredSpanningEdge> edges;\n\
    \        for(int m=n?rng()%13:0;m;--m) {\n            std::int32_t w=static_cast<int>(rng()%9)-4;\n\
    \            if (trial%40==0) w=rng()%2?INT32_MAX:INT32_MIN;\n            edges.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),w,bool(rng()%2)});\n\
    \        }\n        // Independent component labels by rescanning all n vertices\
    \ on each merge.\n        auto evaluate=[&](unsigned mask) {\n            std::vector<int>\
    \ labels(n);\n            for(int v=0;v<n;++v) labels[v]=v;\n            bool\
    \ forest=true;\n            int comps=n,red=0;\n            long long cost=0;\n\
    \            for(std::size_t e=0;e<edges.size();++e) if(mask>>e&1) {\n       \
    \         const auto [u,v,w,m]=edges[e];\n                const int a=labels[u],b=labels[v];\n\
    \                if(a==b) {forest=false;continue;}\n                for(auto&\
    \ c:labels) if(c==a) c=b;\n                --comps; red+=m; cost+=w;\n       \
    \     }\n            return std::tuple{forest,comps,red,cost};\n        };\n \
    \       auto [_,target,ignored,cost]=evaluate((1u<<edges.size())-1);\n       \
    \ std::vector<std::optional<long long>> expected(n+1);\n        for(unsigned s=0;s<(1u<<edges.size());++s)\
    \ {\n            const auto [ok,cc,k,w]=evaluate(s);\n            if(ok && cc==target\
    \ && (!expected[k] || *expected[k]>w)) expected[k]=w;\n        }\n        for(int\
    \ k=0;k<=n;++k) {\n            const auto a=minimum_exact_color_spanning_forest(n,edges,k);\n\
    \            assert(bool(a)==bool(expected[k]));\n            if(!a) continue;\n\
    \            unsigned mask=0;\n            for(auto i:a->edge_ids) {\n       \
    \         assert(i<edges.size() && !(mask>>i&1));\n                mask|=1u<<i;\n\
    \            }\n            const auto [ok,cc,red,sum]=evaluate(mask);\n     \
    \       assert(ok && cc==target && red==k && sum==*expected[k] && sum==a->cost);\n\
    \        }\n    }\n    constexpr int n=135000, k=54001;\n    std::vector<ColoredSpanningEdge>\
    \ line;\n    std::vector<int> delta;\n    for(int v=1;v<n;++v) {\n        const\
    \ int d=v%951-460;\n        line.push_back({v-1,v,23,false});\n        line.push_back({v-1,v,23+d,true});\n\
    \        delta.push_back(d);\n    }\n    std::sort(delta.begin(),delta.end());\n\
    \    long long expected=23LL*(n-1);\n    for(int i=0;i<k;++i) expected+=delta[i];\n\
    \    const auto a=minimum_exact_color_spanning_forest(n,line,k);\n    assert(a\
    \ && a->cost==expected && a->edge_ids.size()==n-1);\n}\n"
  code: "#include \"../daily/graph/ExactColorSpanningForest.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <tuple>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    std::mt19937 rng(650680);\n    for (int trial=0;trial<4200;++trial) {\n\
    \        int n=rng()%8;\n        std::vector<ColoredSpanningEdge> edges;\n   \
    \     for(int m=n?rng()%13:0;m;--m) {\n            std::int32_t w=static_cast<int>(rng()%9)-4;\n\
    \            if (trial%40==0) w=rng()%2?INT32_MAX:INT32_MIN;\n            edges.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),w,bool(rng()%2)});\n\
    \        }\n        // Independent component labels by rescanning all n vertices\
    \ on each merge.\n        auto evaluate=[&](unsigned mask) {\n            std::vector<int>\
    \ labels(n);\n            for(int v=0;v<n;++v) labels[v]=v;\n            bool\
    \ forest=true;\n            int comps=n,red=0;\n            long long cost=0;\n\
    \            for(std::size_t e=0;e<edges.size();++e) if(mask>>e&1) {\n       \
    \         const auto [u,v,w,m]=edges[e];\n                const int a=labels[u],b=labels[v];\n\
    \                if(a==b) {forest=false;continue;}\n                for(auto&\
    \ c:labels) if(c==a) c=b;\n                --comps; red+=m; cost+=w;\n       \
    \     }\n            return std::tuple{forest,comps,red,cost};\n        };\n \
    \       auto [_,target,ignored,cost]=evaluate((1u<<edges.size())-1);\n       \
    \ std::vector<std::optional<long long>> expected(n+1);\n        for(unsigned s=0;s<(1u<<edges.size());++s)\
    \ {\n            const auto [ok,cc,k,w]=evaluate(s);\n            if(ok && cc==target\
    \ && (!expected[k] || *expected[k]>w)) expected[k]=w;\n        }\n        for(int\
    \ k=0;k<=n;++k) {\n            const auto a=minimum_exact_color_spanning_forest(n,edges,k);\n\
    \            assert(bool(a)==bool(expected[k]));\n            if(!a) continue;\n\
    \            unsigned mask=0;\n            for(auto i:a->edge_ids) {\n       \
    \         assert(i<edges.size() && !(mask>>i&1));\n                mask|=1u<<i;\n\
    \            }\n            const auto [ok,cc,red,sum]=evaluate(mask);\n     \
    \       assert(ok && cc==target && red==k && sum==*expected[k] && sum==a->cost);\n\
    \        }\n    }\n    constexpr int n=135000, k=54001;\n    std::vector<ColoredSpanningEdge>\
    \ line;\n    std::vector<int> delta;\n    for(int v=1;v<n;++v) {\n        const\
    \ int d=v%951-460;\n        line.push_back({v-1,v,23,false});\n        line.push_back({v-1,v,23+d,true});\n\
    \        delta.push_back(d);\n    }\n    std::sort(delta.begin(),delta.end());\n\
    \    long long expected=23LL*(n-1);\n    for(int i=0;i<k;++i) expected+=delta[i];\n\
    \    const auto a=minimum_exact_color_spanning_forest(n,line,k);\n    assert(a\
    \ && a->cost==expected && a->edge_ids.size()==n-1);\n}\n"
  dependsOn:
  - daily/graph/ExactColorSpanningForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/daily_exact_color_spanning_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_color_spanning_forest.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_color_spanning_forest.cpp
- /library/tests/daily_exact_color_spanning_forest.cpp.html
title: tests/daily_exact_color_spanning_forest.cpp
---

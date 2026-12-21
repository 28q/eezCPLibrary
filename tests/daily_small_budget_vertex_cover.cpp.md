---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/SmallBudgetVertexCover.hpp
    title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u6700\u5C0F\u9802\u70B9\u88AB\u8986\
      \ (SmallBudgetVertexCover)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/SmallBudgetVertexCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallBudgetVertexCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Return a minimum-cardinality cover if it fits the supplied budget.\n\
    inline std::optional<std::vector<int>> minimum_vertex_cover_with_budget(\n   \
    \ int n, std::span<const std::pair<int,int>> input, int budget) {\n    if (n <\
    \ 0 || budget < 0) throw std::invalid_argument(\"negative vertex cover size or\
    \ budget\");\n    budget = std::min(n,budget);\n    if (budget > 64) throw std::length_error(\"\
    vertex cover budget above 64\");\n    std::vector<std::vector<int>> rows(n);\n\
    \    std::vector<int> forced;\n    std::vector<bool> picked(n);\n    for (auto\
    \ [u,v] : input) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n        \
    \    throw std::out_of_range(\"vertex cover endpoint\");\n        if (u == v)\
    \ {\n            if (!picked[u]) { picked[u] = true; forced.push_back(u); }\n\
    \        } else {\n            if (u > v) std::swap(u,v);\n            rows[u].push_back(v);\n\
    \        }\n    }\n    if (static_cast<int>(forced.size()) > budget) return std::nullopt;\n\
    \    std::vector<std::pair<int,int>> edges;\n    std::vector<int> seen(n,-1);\n\
    \    for (int u = 0; u < n; ++u) if (!picked[u]) {\n        for (int v : rows[u])\
    \ if (!picked[v] && seen[v] != u) {\n            seen[v] = u; edges.emplace_back(u,v);\n\
    \        }\n    }\n\n    std::vector<int> degree(n);\n    std::vector<bool> matched(n);\n\
    \    std::vector<int> chosen = forced;\n    auto search = [&](auto&& self,int\
    \ left) -> bool {\n        std::fill(degree.begin(),degree.end(),0);\n       \
    \ std::fill(matched.begin(),matched.end(),false);\n        int lower = 0;\n  \
    \      for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n            ++degree[u];\
    \ ++degree[v];\n            if (!matched[u] && !matched[v]) {\n              \
    \  matched[u] = matched[v] = true;\n                if (++lower > left) return\
    \ false;\n            }\n        }\n        if (!lower) return true;\n       \
    \ const int pivot = static_cast<int>(std::max_element(degree.begin(),degree.end())-degree.begin());\n\
    \        const int d = degree[pivot];\n        auto take_one = [&](int u) {\n\
    \            picked[u] = true; chosen.push_back(u);\n            if (self(self,left-1))\
    \ return true;\n            chosen.pop_back(); picked[u] = false;\n          \
    \  return false;\n        };\n        if (d > left) return take_one(pivot);\n\
    \        for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n          \
    \  if (degree[u] == 1) return take_one(v);\n            if (degree[v] == 1) return\
    \ take_one(u);\n        }\n        // Collect before the recursive branches overwrite\
    \ the shared scratch degree array.\n        std::vector<int> neighbors;\n    \
    \    for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {\n            if\
    \ (u == pivot) neighbors.push_back(v);\n            if (v == pivot) neighbors.push_back(u);\n\
    \        }\n        if (take_one(pivot)) return true;\n        for (int v : neighbors)\
    \ { picked[v] = true; chosen.push_back(v); }\n        if (self(self,left-d)) return\
    \ true;\n        for (int v : neighbors) picked[v] = false;\n        chosen.resize(chosen.size()-neighbors.size());\n\
    \        return false;\n    };\n\n    const auto reset = [&] {\n        for (std::size_t\
    \ i = forced.size(); i < chosen.size(); ++i) picked[chosen[i]] = false;\n    \
    \    chosen.resize(forced.size());\n    };\n    int lo = static_cast<int>(forced.size()),\
    \ hi = budget;\n    if (!search(search,hi-lo)) return std::nullopt;\n    auto\
    \ answer = chosen;\n    const int fixed = lo;\n    hi = static_cast<int>(answer.size());\n\
    \    while (lo < hi) {\n        const int mid = lo+(hi-lo)/2;\n        reset();\n\
    \        if (search(search,mid-fixed)) {\n            answer = chosen;\n     \
    \       hi = static_cast<int>(answer.size());\n        } else {\n            lo\
    \ = mid+1;\n        }\n    }\n    std::sort(answer.begin(),answer.end());\n  \
    \  return answer;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_small_budget_vertex_cover.cpp\"\
    \n#include <cassert>\n#include <bit>\n#include <random>\n\nusing namespace eez::daily;\n\
    int main() {\n    std::mt19937 rng(552860);\n    for (int trial=0;trial<6100;++trial)\
    \ {\n        int n=rng()%13;\n        std::vector<std::pair<int,int>> edges;\n\
    \        for (int i=0,m=n?rng()%33:0;i<m;++i) {\n            const int u=rng()%n,v=rng()%n;\n\
    \            if (u!=v || trial%3==0) edges.emplace_back(u,v);\n        }\n   \
    \     auto covers=[&](unsigned mask) {\n            for (auto [u,v]:edges) if\
    \ (!((mask>>u&1)||(mask>>v&1))) return false;\n            return true;\n    \
    \    };\n        int best=n;\n        for (unsigned mask=0;mask<(1u<<n);++mask)\n\
    \            if (std::popcount(mask)<best && covers(mask)) best=std::popcount(mask);\n\
    \        for (int budget=0; budget<=n; ++budget) {\n            const auto a=minimum_vertex_cover_with_budget(n,edges,budget);\n\
    \            assert(bool(a)==(best<=budget));\n            if (!a) continue;\n\
    \            assert(static_cast<int>(a->size())==best);\n            unsigned\
    \ cover=0;\n            for (int v:*a) { assert(v>=0 && v<n && !(cover>>v&1));\
    \ cover|=1u<<v; }\n            assert(covers(cover));\n        }\n    }\n    constexpr\
    \ int n=155000;\n    std::vector<std::pair<int,int>> edges;\n    for (int v=3;v<n;++v)\
    \ {\n        edges.emplace_back(v,v%3); edges.emplace_back(v%3,v);\n    }\n  \
    \  const auto a=minimum_vertex_cover_with_budget(n,edges,64);\n    assert(a &&\
    \ (*a==std::vector{0,1,2}));\n    assert(!minimum_vertex_cover_with_budget(n,edges,2));\n\
    \    const std::vector<std::pair<int,int>> loop{ {0,0}, {0,0} };\n    assert(minimum_vertex_cover_with_budget(1,loop,1)->size()==1);\n\
    }\n"
  code: "#include \"../daily/graph/SmallBudgetVertexCover.hpp\"\n#include <cassert>\n\
    #include <bit>\n#include <random>\n\nusing namespace eez::daily;\nint main() {\n\
    \    std::mt19937 rng(552860);\n    for (int trial=0;trial<6100;++trial) {\n \
    \       int n=rng()%13;\n        std::vector<std::pair<int,int>> edges;\n    \
    \    for (int i=0,m=n?rng()%33:0;i<m;++i) {\n            const int u=rng()%n,v=rng()%n;\n\
    \            if (u!=v || trial%3==0) edges.emplace_back(u,v);\n        }\n   \
    \     auto covers=[&](unsigned mask) {\n            for (auto [u,v]:edges) if\
    \ (!((mask>>u&1)||(mask>>v&1))) return false;\n            return true;\n    \
    \    };\n        int best=n;\n        for (unsigned mask=0;mask<(1u<<n);++mask)\n\
    \            if (std::popcount(mask)<best && covers(mask)) best=std::popcount(mask);\n\
    \        for (int budget=0; budget<=n; ++budget) {\n            const auto a=minimum_vertex_cover_with_budget(n,edges,budget);\n\
    \            assert(bool(a)==(best<=budget));\n            if (!a) continue;\n\
    \            assert(static_cast<int>(a->size())==best);\n            unsigned\
    \ cover=0;\n            for (int v:*a) { assert(v>=0 && v<n && !(cover>>v&1));\
    \ cover|=1u<<v; }\n            assert(covers(cover));\n        }\n    }\n    constexpr\
    \ int n=155000;\n    std::vector<std::pair<int,int>> edges;\n    for (int v=3;v<n;++v)\
    \ {\n        edges.emplace_back(v,v%3); edges.emplace_back(v%3,v);\n    }\n  \
    \  const auto a=minimum_vertex_cover_with_budget(n,edges,64);\n    assert(a &&\
    \ (*a==std::vector{0,1,2}));\n    assert(!minimum_vertex_cover_with_budget(n,edges,2));\n\
    \    const std::vector<std::pair<int,int>> loop{ {0,0}, {0,0} };\n    assert(minimum_vertex_cover_with_budget(1,loop,1)->size()==1);\n\
    }\n"
  dependsOn:
  - daily/graph/SmallBudgetVertexCover.hpp
  isVerificationFile: false
  path: tests/daily_small_budget_vertex_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_small_budget_vertex_cover.cpp
layout: document
redirect_from:
- /library/tests/daily_small_budget_vertex_cover.cpp
- /library/tests/daily_small_budget_vertex_cover.cpp.html
title: tests/daily_small_budget_vertex_cover.cpp
---

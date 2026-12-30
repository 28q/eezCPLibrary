---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/StarSwapPlan.hpp
    title: "\u56FA\u5B9A\u6DFB\u5B57\u3068\u306E\u4EA4\u63DB\u3060\u3051\u3067\u5217\
      \u3092\u5909\u63DB\u3059\u308B\u6700\u5C0F\u56DE\u6570\uFF08\u91CD\u8907\u53EF\
      \uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StarSwapPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StarSwapPlan.hpp.html\n\
    #line 2 \"daily/graph/EulerTrailCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ EulerGraph { directed, undirected };\n\nstruct EulerTrail {\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\ninline std::vector<EulerTrail>\
    \ minimum_euler_trail_cover(\n    int n, std::span<const std::pair<int, int>>\
    \ edges, EulerGraph graph) {\n    using Size = std::size_t;\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative Euler trail graph size\");\n    const int super\
    \ = n;\n    const bool directed = graph == EulerGraph::directed;\n    std::vector<std::vector<Size>>\
    \ adj(Size(n) + 1);\n    std::vector<Size> indegree(directed ? n : 0);\n    for\
    \ (Size id = 0; id < edges.size(); ++id) {\n        const auto [u, v] = edges[id];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    Euler trail vertex outside graph\");\n        adj[u].push_back(id);\n        if\
    \ (directed) ++indegree[v];\n        else adj[v].push_back(id);\n    }\n    if\
    \ (edges.empty()) return {};\n\n    std::vector<std::pair<int, int>> dummy;\n\
    \    const auto append = [&](int u, int v) {\n        if (dummy.size() >= std::numeric_limits<Size>::max()\
    \ - edges.size())\n            throw std::length_error(\"too many Euler trail\
    \ edges\");\n        const Size id = edges.size() + dummy.size();\n        dummy.emplace_back(u,\
    \ v);\n        adj[u].push_back(id);\n        if (!directed) adj[v].push_back(id);\n\
    \    };\n    for (int v = 0; v < n; ++v) {\n        const Size out = adj[v].size();\n\
    \        if (directed) {\n            if (out > indegree[v])\n               \
    \ for (Size k = indegree[v]; k < out; ++k) append(super, v);\n            else\n\
    \                for (Size k = out; k < indegree[v]; ++k) append(v, super);\n\
    \        } else if (out % 2) append(super, v);\n    }\n    std::vector<Size> cursor(Size(n)\
    \ + 1);\n    std::vector<bool> used(edges.size() + dummy.size());\n    std::vector<EulerTrail>\
    \ result;\n    struct Frame { int vertex; Size incoming; };\n    std::vector<Frame>\
    \ stack, reverse;\n    const auto has_next = [&](int u) {\n        while (cursor[u]\
    \ < adj[u].size() && used[adj[u][cursor[u]]]) ++cursor[u];\n        return cursor[u]\
    \ < adj[u].size();\n    };\n    const auto walk = [&](int start) {\n        stack.push_back({start,\
    \ 0});\n        while (!stack.empty()) {\n            const int u = stack.back().vertex;\n\
    \            if (!has_next(u)) {\n                reverse.push_back(stack.back());\n\
    \                stack.pop_back();\n                continue;\n            }\n\
    \            const Size id = adj[u][cursor[u]++];\n            used[id] = true;\n\
    \            const auto [a, b] = id < edges.size() ? edges[id] : dummy[id - edges.size()];\n\
    \            stack.push_back({a == u ? b : a, id});\n        }\n        EulerTrail\
    \ trail;\n        int prev = start;\n        reverse.pop_back(); // Initial frame\
    \ has no incoming edge.\n        for (auto it = reverse.rbegin(); it != reverse.rend();\
    \ ++it) {\n            if (it->incoming < edges.size()) {\n                if\
    \ (trail.edges.empty()) trail.vertices.push_back(prev);\n                trail.vertices.push_back(it->vertex);\n\
    \                trail.edges.push_back(it->incoming);\n            } else if (!trail.edges.empty())\
    \ {\n                result.push_back(std::move(trail));\n                trail\
    \ = EulerTrail{};\n            }\n            prev = it->vertex;\n        }\n\
    \        if (!trail.edges.empty()) result.push_back(std::move(trail));\n     \
    \   reverse.clear();\n    };\n    if (has_next(super)) walk(super);\n    for (int\
    \ v = 0; v < n; ++v)\n        if (has_next(v)) walk(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 4 \"daily/algorithm/StarSwapPlan.hpp\"\n\
    #include <algorithm>\n#line 7 \"daily/algorithm/StarSwapPlan.hpp\"\n#include <map>\n\
    #include <optional>\n#line 12 \"daily/algorithm/StarSwapPlan.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct StarSwapPlan {\n    int hub;\n    std::size_t wrong_leaves\
    \ = 0, external_color_components = 0;\n    std::vector<int> leaves; // swap(hub,\
    \ leaves[j]) in this order\n    std::size_t count() const { return leaves.size();\
    \ }\n};\n\n// The exact minimum for swapping through one fixed hub, including\
    \ equal values.\ntemplate<class Seq>\nstd::optional<StarSwapPlan> star_swap_plan(const\
    \ Seq& p, const Seq& q, int hub = 0) {\n    if (p.size() != q.size()) return std::nullopt;\n\
    \    if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many star vertices\");\n    const int n\
    \ = static_cast<int>(p.size());\n    if (hub < 0 || (n ? hub >= n : hub != 0))\
    \ throw std::out_of_range(\"star hub\");\n    StarSwapPlan out{hub,0,0,{}};\n\
    \    if (!n) return out;\n\n    std::map<typename Seq::value_type,int> ids;\n\
    \    std::vector<int> balance, leaf;\n    std::vector<std::pair<int,int>> arcs;\n\
    \    auto id = [&](const auto& value) {\n        auto [it,fresh] = ids.try_emplace(value,0);\n\
    \        if (fresh) {\n            if (balance.size() == static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \                throw std::length_error(\"too many distinct values\");\n    \
    \        it->second = static_cast<int>(balance.size()); balance.push_back(0);\n\
    \        }\n        return it->second;\n    };\n    auto arc = [&](int i) {\n\
    \        const int a = id(q[i]), b = id(p[i]);\n        arcs.emplace_back(a,b);\
    \ leaf.push_back(i);\n        ++balance[a]; --balance[b];\n    };\n    // If the\
    \ hub currently holds q[i], visiting i fixes that leaf and leaves\n    // p[i]\
    \ at the hub: this is a directed transition q[i] -> p[i].\n    arc(hub);  // artificial\
    \ arc 0 closes the circuit through the hub's color\n    for (int i=0; i<n; ++i)\
    \ if (i != hub && p[i] != q[i]) arc(i);\n    if (std::any_of(balance.begin(),balance.end(),[](int\
    \ x){return x!=0;}))\n        return std::nullopt;\n    out.wrong_leaves = arcs.size()-1;\n\
    \    auto trails = minimum_euler_trail_cover(static_cast<int>(ids.size()),arcs,EulerGraph::directed);\n\
    \    for (const auto& tr : trails) {\n        const auto& e=tr.edges;\n      \
    \  auto at = std::find(e.begin(),e.end(),std::size_t{0});\n        if (at != e.end())\
    \ {\n            // Start immediately after the artificial arc; never swap the\
    \ hub with itself.\n            for (auto it=at+1; it!=e.end(); ++it) out.leaves.push_back(leaf[*it]);\n\
    \            for (auto it=e.begin(); it!=at; ++it) out.leaves.push_back(leaf[*it]);\n\
    \        } else {\n            // Temporarily park the hub at the first leaf and\
    \ recover it last.\n            for (auto j:e) out.leaves.push_back(leaf[j]);\n\
    \            out.leaves.push_back(leaf[e.front()]);\n            ++out.external_color_components;\n\
    \        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 3 \"\
    tests/daily_star_swap_plan.cpp\"\n#include <cassert>\n#include <iostream>\n#line\
    \ 6 \"tests/daily_star_swap_plan.cpp\"\n#include <numeric>\n#include <queue>\n\
    #include <random>\n#include <string>\n#line 11 \"tests/daily_star_swap_plan.cpp\"\
    \nusing A=std::vector<int>;\nusing eez::daily::star_swap_plan;\nstatic std::size_t\
    \ checks=0;\nstatic std::vector<A> words(int n,int k) {\n    std::vector<A> w(1);\n\
    \    for (int i=0;i<n;++i) {\n        std::vector<A> next;\n        for (auto\
    \ a:w) for(int v=0;v<k;++v){a.push_back(v);next.push_back(a);a.pop_back();}\n\
    \        w=std::move(next);\n    }\n    return w;\n}\nstatic std::map<A,int> bfs(const\
    \ A& p,int h) {\n    std::map<A,int> d{{p,0}};std::queue<A> que;que.push(p);\n\
    \    while(!que.empty()) {\n        A x=que.front();que.pop();int l=d.at(x);\n\
    \        for(int i=0;i<int(p.size());++i) if(i!=h) {\n            std::swap(x[i],x[h]);\n\
    \            if(d.emplace(x,l+1).second) que.push(x);\n            std::swap(x[i],x[h]);\n\
    \        }\n    }\n    return d;\n}\nstatic void check(A p,const A& q,int hub,int\
    \ d) {\n    ++checks;\n    const auto r=star_swap_plan(p,q,hub); assert(bool(r)==(d>=0));\
    \ if(!r)return;\n    assert(r->hub==hub && r->count()==static_cast<std::size_t>(d));\n\
    \    std::size_t wrong=0;\n    for(int i=0;i<int(p.size());++i) if(i!=hub && p[i]!=q[i])\
    \ ++wrong;\n    assert(r->wrong_leaves==wrong && r->count()==wrong+r->external_color_components);\n\
    \    for(int v:r->leaves){assert(v!=hub);std::swap(p.at(v),p.at(hub));}\n    assert(p==q);\n\
    }\nint main(){\n    check({},{},0,0);check({1},{},0,-1);\n    for(int n=1;n<=6;++n)\
    \ {\n        auto w=words(n,n<=5?3:2);\n        for(const auto& p:w) for(int h=0;h<n;++h)\
    \ {\n            auto b=bfs(p,h);\n            if(n<=4 || n==6) for(const auto&\
    \ q:w) check(p,q,h,b.contains(q)?b.at(q):-1);\n            else for(const auto&\
    \ [q,d]:b)check(p,q,h,d);\n        }\n    }\n    std::mt19937 rng(124807);\n \
    \   for(int t=0;t<90;++t) {\n        A p(6+rng()%3); for(auto& c:p)c=int(rng()%6)-3;\n\
    \        int h=int(rng()%p.size()); auto b=bfs(p,h);\n        int quota=180;\n\
    \        for(const auto& [q,d]:b) {check(p,q,h,d);if(!--quota)break;}\n      \
    \  auto q=p; std::shuffle(q.begin(),q.end(),rng);check(p,q,h,b.at(q));\n    }\n\
    \    assert(star_swap_plan(std::string(\"aab\"),std::string(\"aba\"))->count()==2);\n\
    \    assert(star_swap_plan(std::vector<bool>{true,true,false},std::vector<bool>{true,false,true})->count()==2);\n\
    \    for(int h:{-1,2}){\n        bool threw=false;\n        try{(void)star_swap_plan(A{0,1},A{1,0},h);}catch(const\
    \ std::out_of_range&){threw=true;}\n        assert(threw);\n    }\n    constexpr\
    \ int n=200001;A p(n),q(n);std::iota(p.begin(),p.end(),0);q=p;\n    for(int i=1;i<n;i+=2)std::swap(q[i],q[i+1]);\n\
    \    auto large=star_swap_plan(p,q);assert(large && large->count()==300000);\n\
    \    for(int i:large->leaves) std::swap(p[0],p[i]);\n    assert(p==q);\n    std::cout<<\"\
    BFS cases \"<<checks<<\", large exact witness \"<<large->count()<<\" swaps\\n\"\
    ;\n}\n"
  code: "#include \"../daily/algorithm/StarSwapPlan.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <string>\n#include <vector>\nusing\
    \ A=std::vector<int>;\nusing eez::daily::star_swap_plan;\nstatic std::size_t checks=0;\n\
    static std::vector<A> words(int n,int k) {\n    std::vector<A> w(1);\n    for\
    \ (int i=0;i<n;++i) {\n        std::vector<A> next;\n        for (auto a:w) for(int\
    \ v=0;v<k;++v){a.push_back(v);next.push_back(a);a.pop_back();}\n        w=std::move(next);\n\
    \    }\n    return w;\n}\nstatic std::map<A,int> bfs(const A& p,int h) {\n   \
    \ std::map<A,int> d{{p,0}};std::queue<A> que;que.push(p);\n    while(!que.empty())\
    \ {\n        A x=que.front();que.pop();int l=d.at(x);\n        for(int i=0;i<int(p.size());++i)\
    \ if(i!=h) {\n            std::swap(x[i],x[h]);\n            if(d.emplace(x,l+1).second)\
    \ que.push(x);\n            std::swap(x[i],x[h]);\n        }\n    }\n    return\
    \ d;\n}\nstatic void check(A p,const A& q,int hub,int d) {\n    ++checks;\n  \
    \  const auto r=star_swap_plan(p,q,hub); assert(bool(r)==(d>=0)); if(!r)return;\n\
    \    assert(r->hub==hub && r->count()==static_cast<std::size_t>(d));\n    std::size_t\
    \ wrong=0;\n    for(int i=0;i<int(p.size());++i) if(i!=hub && p[i]!=q[i]) ++wrong;\n\
    \    assert(r->wrong_leaves==wrong && r->count()==wrong+r->external_color_components);\n\
    \    for(int v:r->leaves){assert(v!=hub);std::swap(p.at(v),p.at(hub));}\n    assert(p==q);\n\
    }\nint main(){\n    check({},{},0,0);check({1},{},0,-1);\n    for(int n=1;n<=6;++n)\
    \ {\n        auto w=words(n,n<=5?3:2);\n        for(const auto& p:w) for(int h=0;h<n;++h)\
    \ {\n            auto b=bfs(p,h);\n            if(n<=4 || n==6) for(const auto&\
    \ q:w) check(p,q,h,b.contains(q)?b.at(q):-1);\n            else for(const auto&\
    \ [q,d]:b)check(p,q,h,d);\n        }\n    }\n    std::mt19937 rng(124807);\n \
    \   for(int t=0;t<90;++t) {\n        A p(6+rng()%3); for(auto& c:p)c=int(rng()%6)-3;\n\
    \        int h=int(rng()%p.size()); auto b=bfs(p,h);\n        int quota=180;\n\
    \        for(const auto& [q,d]:b) {check(p,q,h,d);if(!--quota)break;}\n      \
    \  auto q=p; std::shuffle(q.begin(),q.end(),rng);check(p,q,h,b.at(q));\n    }\n\
    \    assert(star_swap_plan(std::string(\"aab\"),std::string(\"aba\"))->count()==2);\n\
    \    assert(star_swap_plan(std::vector<bool>{true,true,false},std::vector<bool>{true,false,true})->count()==2);\n\
    \    for(int h:{-1,2}){\n        bool threw=false;\n        try{(void)star_swap_plan(A{0,1},A{1,0},h);}catch(const\
    \ std::out_of_range&){threw=true;}\n        assert(threw);\n    }\n    constexpr\
    \ int n=200001;A p(n),q(n);std::iota(p.begin(),p.end(),0);q=p;\n    for(int i=1;i<n;i+=2)std::swap(q[i],q[i+1]);\n\
    \    auto large=star_swap_plan(p,q);assert(large && large->count()==300000);\n\
    \    for(int i:large->leaves) std::swap(p[0],p[i]);\n    assert(p==q);\n    std::cout<<\"\
    BFS cases \"<<checks<<\", large exact witness \"<<large->count()<<\" swaps\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/StarSwapPlan.hpp
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: tests/daily_star_swap_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_star_swap_plan.cpp
layout: document
redirect_from:
- /library/tests/daily_star_swap_plan.cpp
- /library/tests/daily_star_swap_plan.cpp.html
title: tests/daily_star_swap_plan.cpp
---

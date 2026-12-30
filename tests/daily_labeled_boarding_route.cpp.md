---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/LabeledBoardingRoute.hpp
    title: "\u8FBA\u30E9\u30D9\u30EB\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF\uFF08\u9023\
      \u7D9A\u4F7F\u7528\u306E\u958B\u59CB\u8CBB\u7528\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/LabeledBoardingRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/LabeledBoardingRoute.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct LabeledRideArc\
    \ { int from, to; long long label, cost; };\nstruct RouteBoarding { int vertex;\
    \ long long label; std::size_t first_arc; };\nstruct LabeledBoardingRoute {\n\
    \    long long cost;\n    std::vector<std::size_t> arc_ids;\n    std::vector<RouteBoarding>\
    \ boardings;\n};\n\n// boarding(vertex,label) gives a nonnegative fare, or nullopt\
    \ to forbid boarding.\ntemplate<class Boarding>\nstd::optional<LabeledBoardingRoute>\
    \ minimum_labeled_boarding_route(\n    int n,std::span<const LabeledRideArc> rides,int\
    \ source,int target,Boarding boarding) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative boarding graph size\");\n    auto check = [&](int v) {\n        if (v\
    \ < 0 || v >= n) throw std::out_of_range(\"boarding graph endpoint\");\n    };\n\
    \    check(source); check(target);\n    using State = std::pair<int,long long>;\n\
    \    std::vector<State> states;\n    if (rides.size() > states.max_size()/2) throw\
    \ std::length_error(\"too many ride arcs\");\n    states.reserve(2*rides.size());\n\
    \    for (auto [u,v,c,w] : rides) {\n        check(u); check(v);\n        if (w\
    \ < 0) throw std::invalid_argument(\"negative ride cost\");\n        states.emplace_back(u,c);\
    \ states.emplace_back(v,c);\n    }\n    std::sort(states.begin(),states.end());\n\
    \    states.erase(std::unique(states.begin(),states.end()),states.end());\n  \
    \  if (states.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()-n))\n\
    \        throw std::length_error(\"too many boarding states\");\n    struct Arc\
    \ { int to; long long cost; std::size_t id; };\n    std::vector<std::vector<Arc>>\
    \ graph(n+states.size());\n    const auto sentinel = rides.size();\n    auto state\
    \ = [&](int v,long long c) {\n        return n+static_cast<int>(std::lower_bound(states.begin(),states.end(),State{v,c})-states.begin());\n\
    \    };\n    for (std::size_t i = 0; i < rides.size(); ++i) {\n        const auto\
    \ [u,v,c,w] = rides[i];\n        graph[state(u,c)].push_back({state(v,c),w,i});\n\
    \    }\n    for (std::size_t i = 0; i < states.size(); ++i) {\n        const int\
    \ s = n+static_cast<int>(i);\n        auto [v,c] = states[i];\n        graph[s].push_back({v,0,sentinel});\
    \ // alighting is always allowed and free\n        const std::optional<long long>\
    \ fare = boarding(v,c);\n        if (fare) {\n            if (*fare < 0) throw\
    \ std::invalid_argument(\"negative boarding fare\");\n            graph[v].push_back({s,*fare,sentinel});\n\
    \        }\n    }\n\n    using U = unsigned long long;\n    using Item = std::pair<U,int>;\n\
    \    constexpr U large = static_cast<U>(std::numeric_limits<long long>::max())+1;\n\
    \    constexpr U none = std::numeric_limits<U>::max();\n    std::vector<U> dist(graph.size(),none);\n\
    \    std::vector<int> parent(graph.size(),-1);\n    std::vector<std::size_t> via(graph.size(),sentinel);\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n    dist[source]\
    \ = 0; q.emplace(0,source);\n    while (!q.empty()) {\n        auto [d,u] = q.top();\
    \ q.pop();\n        if (dist[u] != d) continue;\n        if (u == target) break;\n\
    \        for (auto [v,w,id] : graph[u]) {\n            const U dw = static_cast<U>(w)\
    \ >= large-d ? large : d+static_cast<U>(w);\n            if (dw < dist[v]) {\n\
    \                dist[v] = dw; parent[v] = u; via[v] = id; q.emplace(dw,v);\n\
    \            }\n        }\n    }\n    if (dist[target] == none) return std::nullopt;\n\
    \    if (dist[target] == large) throw std::overflow_error(\"minimum boarding route\
    \ cost overflow\");\n    LabeledBoardingRoute result{static_cast<long long>(dist[target]),{},{}};\n\
    \    for (int u = target; u != source; u = parent[u]) {\n        const int p =\
    \ parent[u];\n        if (via[u] != sentinel) result.arc_ids.push_back(via[u]);\n\
    \        else if (p < n && u >= n)\n            result.boardings.push_back({p,states[u-n].second,result.arc_ids.size()});\n\
    \    }\n    for (auto& b : result.boardings) b.first_arc = result.arc_ids.size()-b.first_arc;\n\
    \    std::reverse(result.arc_ids.begin(),result.arc_ids.end());\n    std::reverse(result.boardings.begin(),result.boardings.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_labeled_boarding_route.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <sstream>\n\nusing namespace\
    \ eez::daily;\nstatic void sample(const char* input,long long expect) {\n    std::istringstream\
    \ in(input);\n    int n,m;\n    in>>n>>m;\n    std::vector<LabeledRideArc> edges;\n\
    \    while(m--) {\n        int u,v,c; in>>u>>v>>c;\n        edges.push_back({--u,--v,c,0});\
    \ edges.push_back({v,u,c,0});\n    }\n    const auto x=minimum_labeled_boarding_route(n,edges,0,n-1,[](int,long\
    \ long){return 1;});\n    assert((x?x->cost:-1)==expect);\n}\nint main() {\n \
    \   std::mt19937 rng(9875);\n    for (int trial=0;trial<5800;++trial) {\n    \
    \    const int n=1+rng()%7, s=rng()%n,t=rng()%n;\n        std::vector<std::vector<int>>\
    \ fare(n,std::vector<int>(5));\n        std::vector<LabeledRideArc> rides;\n \
    \       for (auto& row:fare) for (int& f:row) f=static_cast<int>(rng()%9)-1;\n\
    \        for (int m=rng()%51;m;--m) rides.push_back({\n            static_cast<int>(rng()%n),static_cast<int>(rng()%n),\n\
    \            static_cast<long long>(rng()%5),static_cast<long long>(rng()%11)});\n\
    \        auto fee=[&](int v,long long c)->std::optional<long long>{\n        \
    \    return fare[v][c]<0?std::nullopt:std::optional<long long>{fare[v][c]};\n\
    \        };\n        // Independently relax each direct transition from previous\
    \ ride label.\n        constexpr int inf=999999;\n        std::vector<std::vector<int>>\
    \ d(n,std::vector<int>(6,inf));\n        d[s][5]=0;\n        for (int round=0;round<6*n;++round)\
    \ {\n            for (const auto [u,v,c,w]:rides) for (int prev=0;prev<6;++prev)\
    \ {\n                if (c!=prev && fare[u][c]<0) continue;\n                const\
    \ auto next=d[u][prev]+w+(c==prev?0:fare[u][c]);\n                if (next<d[v][c])\
    \ d[v][c]=static_cast<int>(next);\n            }\n        }\n        int expected=*std::min_element(d[t].begin(),d[t].end());\n\
    \        const auto a=minimum_labeled_boarding_route(n,rides,s,t,fee);\n     \
    \   assert(bool(a)==(expected<inf));\n        if (!a) continue;\n        int p=s;\n\
    \        long long cost=0, previous=-1;\n        std::size_t b=0;\n        for\
    \ (std::size_t i=0;i<a->arc_ids.size();++i) {\n            assert(a->arc_ids[i]<rides.size());\n\
    \            const auto [u,v,c,w]=rides[a->arc_ids[i]];\n            assert(u==p);\n\
    \            if (previous!=c) {\n                assert(b<a->boardings.size());\n\
    \                const auto pos=a->boardings[b++];\n                assert(pos.vertex==u\
    \ && pos.label==c && pos.first_arc==i && fee(u,c));\n                cost+=*fee(u,c);\n\
    \            }\n            cost+=w; previous=c; p=v;\n        }\n        assert(b==a->boardings.size()\
    \ && p==t && cost==expected && a->cost==expected);\n    }\n    sample(\"3 3 1\
    \ 2 1 2 3 1 3 1 2\",1);\n    sample(\"8 11 1 3 1 1 4 2 2 3 1 2 5 1 3 4 3 3 6 3\
    \ 3 7 3 4 8 4 5 6 1 6 7 5 7 8 5\",2);\n    sample(\"2 0\",-1);\n    constexpr\
    \ int n=100000;\n    std::vector<LabeledRideArc> line;\n    for(int v=1;v<n;++v)\
    \ line.push_back({v-1,v,123,2});\n    const auto a=minimum_labeled_boarding_route(n,line,0,n-1,[](int\
    \ v,long long)->std::optional<long long>{\n        if(v==0) return 10;\n     \
    \   return std::nullopt;\n    });\n    assert(a && a->cost==2LL*(n-1)+10 && a->arc_ids.size()==n-1\
    \ && a->boardings.size()==1);\n    const auto max=std::numeric_limits<long long>::max();\n\
    \    const std::vector<LabeledRideArc> wide{ {0,1,1,max} };\n    assert(minimum_labeled_boarding_route(2,wide,0,1,[](int,long\
    \ long){return 0;})->cost==max);\n    try {\n        (void)minimum_labeled_boarding_route(2,wide,0,1,[](int,long\
    \ long){return 1;});\n        assert(false);\n    } catch(const std::overflow_error&)\
    \ {}\n}\n"
  code: "#include \"../daily/graph/LabeledBoardingRoute.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <sstream>\n\nusing namespace eez::daily;\nstatic void\
    \ sample(const char* input,long long expect) {\n    std::istringstream in(input);\n\
    \    int n,m;\n    in>>n>>m;\n    std::vector<LabeledRideArc> edges;\n    while(m--)\
    \ {\n        int u,v,c; in>>u>>v>>c;\n        edges.push_back({--u,--v,c,0});\
    \ edges.push_back({v,u,c,0});\n    }\n    const auto x=minimum_labeled_boarding_route(n,edges,0,n-1,[](int,long\
    \ long){return 1;});\n    assert((x?x->cost:-1)==expect);\n}\nint main() {\n \
    \   std::mt19937 rng(9875);\n    for (int trial=0;trial<5800;++trial) {\n    \
    \    const int n=1+rng()%7, s=rng()%n,t=rng()%n;\n        std::vector<std::vector<int>>\
    \ fare(n,std::vector<int>(5));\n        std::vector<LabeledRideArc> rides;\n \
    \       for (auto& row:fare) for (int& f:row) f=static_cast<int>(rng()%9)-1;\n\
    \        for (int m=rng()%51;m;--m) rides.push_back({\n            static_cast<int>(rng()%n),static_cast<int>(rng()%n),\n\
    \            static_cast<long long>(rng()%5),static_cast<long long>(rng()%11)});\n\
    \        auto fee=[&](int v,long long c)->std::optional<long long>{\n        \
    \    return fare[v][c]<0?std::nullopt:std::optional<long long>{fare[v][c]};\n\
    \        };\n        // Independently relax each direct transition from previous\
    \ ride label.\n        constexpr int inf=999999;\n        std::vector<std::vector<int>>\
    \ d(n,std::vector<int>(6,inf));\n        d[s][5]=0;\n        for (int round=0;round<6*n;++round)\
    \ {\n            for (const auto [u,v,c,w]:rides) for (int prev=0;prev<6;++prev)\
    \ {\n                if (c!=prev && fare[u][c]<0) continue;\n                const\
    \ auto next=d[u][prev]+w+(c==prev?0:fare[u][c]);\n                if (next<d[v][c])\
    \ d[v][c]=static_cast<int>(next);\n            }\n        }\n        int expected=*std::min_element(d[t].begin(),d[t].end());\n\
    \        const auto a=minimum_labeled_boarding_route(n,rides,s,t,fee);\n     \
    \   assert(bool(a)==(expected<inf));\n        if (!a) continue;\n        int p=s;\n\
    \        long long cost=0, previous=-1;\n        std::size_t b=0;\n        for\
    \ (std::size_t i=0;i<a->arc_ids.size();++i) {\n            assert(a->arc_ids[i]<rides.size());\n\
    \            const auto [u,v,c,w]=rides[a->arc_ids[i]];\n            assert(u==p);\n\
    \            if (previous!=c) {\n                assert(b<a->boardings.size());\n\
    \                const auto pos=a->boardings[b++];\n                assert(pos.vertex==u\
    \ && pos.label==c && pos.first_arc==i && fee(u,c));\n                cost+=*fee(u,c);\n\
    \            }\n            cost+=w; previous=c; p=v;\n        }\n        assert(b==a->boardings.size()\
    \ && p==t && cost==expected && a->cost==expected);\n    }\n    sample(\"3 3 1\
    \ 2 1 2 3 1 3 1 2\",1);\n    sample(\"8 11 1 3 1 1 4 2 2 3 1 2 5 1 3 4 3 3 6 3\
    \ 3 7 3 4 8 4 5 6 1 6 7 5 7 8 5\",2);\n    sample(\"2 0\",-1);\n    constexpr\
    \ int n=100000;\n    std::vector<LabeledRideArc> line;\n    for(int v=1;v<n;++v)\
    \ line.push_back({v-1,v,123,2});\n    const auto a=minimum_labeled_boarding_route(n,line,0,n-1,[](int\
    \ v,long long)->std::optional<long long>{\n        if(v==0) return 10;\n     \
    \   return std::nullopt;\n    });\n    assert(a && a->cost==2LL*(n-1)+10 && a->arc_ids.size()==n-1\
    \ && a->boardings.size()==1);\n    const auto max=std::numeric_limits<long long>::max();\n\
    \    const std::vector<LabeledRideArc> wide{ {0,1,1,max} };\n    assert(minimum_labeled_boarding_route(2,wide,0,1,[](int,long\
    \ long){return 0;})->cost==max);\n    try {\n        (void)minimum_labeled_boarding_route(2,wide,0,1,[](int,long\
    \ long){return 1;});\n        assert(false);\n    } catch(const std::overflow_error&)\
    \ {}\n}\n"
  dependsOn:
  - daily/graph/LabeledBoardingRoute.hpp
  isVerificationFile: false
  path: tests/daily_labeled_boarding_route.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_labeled_boarding_route.cpp
layout: document
redirect_from:
- /library/tests/daily_labeled_boarding_route.cpp
- /library/tests/daily_labeled_boarding_route.cpp.html
title: tests/daily_labeled_boarding_route.cpp
---

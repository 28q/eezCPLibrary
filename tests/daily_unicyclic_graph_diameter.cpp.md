---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/UnicyclicGraphDiameter.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u5358\u9589\u8DEF\u30B0\u30E9\u30D5\u306E\u76F4\
      \u5F84 (UnicyclicGraphDiameter)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/UnicyclicGraphDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/UnicyclicGraphDiameter.hpp.html\n\
    #line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/graph/UnicyclicGraphDiameter.hpp\"\
    \n#include <cstddef>\n#line 7 \"daily/graph/UnicyclicGraphDiameter.hpp\"\n#include\
    \ <deque>\n#line 13 \"daily/graph/UnicyclicGraphDiameter.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UnicyclicGraphDiameter {\n    std::int64_t distance;\n    int from,to;\n\
    \    std::vector<int> vertices;\n    std::vector<std::size_t> edges;\n};\n\n//\
    \ The diameter is the maximum shortest-path distance, not the longest simple path.\n\
    inline UnicyclicGraphDiameter unicyclic_graph_diameter(int n,std::span<const TreeLengthEdge>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    if(n<=0 || edges.size()!=static_cast<Id>(n))\n        throw std::invalid_argument(\"\
    expected connected unicyclic graph\");\n    const Id nil=edges.size();\n    I\
    \ total=0;\n    std::vector<std::vector<Id>> adj(n);\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        auto [u,v,w]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n) throw\
    \ std::out_of_range(\"unicyclic graph endpoint\");\n        if(w<0) throw std::invalid_argument(\"\
    negative unicyclic length\");\n        if(w>std::numeric_limits<I>::max()-total)\
    \ throw std::overflow_error(\"unicyclic edge length sum\");\n        total+=w;\n\
    \        adj[u].push_back(i);adj[v].push_back(i);\n    }\n    auto other=[&](Id\
    \ e,int v){return edges[e].u==v?edges[e].v:edges[e].u;};\n    std::vector<bool>\
    \ seen(n);\n    std::vector<int> queue{0};seen[0]=true;\n    for(Id j=0;j<queue.size();++j)\
    \ for(Id e:adj[queue[j]]) {\n        const int v=other(e,queue[j]);\n        if(!seen[v])\
    \ {seen[v]=true;queue.push_back(v);}\n    }\n    if(queue.size()!=static_cast<Id>(n))\
    \ throw std::invalid_argument(\"unicyclic graph disconnected\");\n    UnicyclicGraphDiameter\
    \ out{0,0,0,{},{}};\n    auto take=[&](I d,int a,int b) {\n        if(a>b) std::swap(a,b);\n\
    \        if(d>out.distance || (d==out.distance && std::pair{a,b}<std::pair{out.from,out.to}))\
    \ {\n            out.distance=d;out.from=a;out.to=b;\n        }\n    };\n    queue.clear();\n\
    \    std::vector<Id> degree(n),toward(n,nil);\n    std::vector<bool> removed(n);\n\
    \    std::vector<I> height(n);\n    std::vector<int> high_point(n);\n    for(int\
    \ v=0;v<n;++v) {\n        high_point[v]=v;degree[v]=adj[v].size();\n        if(degree[v]==1)\
    \ queue.push_back(v);\n    }\n    for(Id i=0;i<queue.size();++i) {\n        const\
    \ int u=queue[i];removed[u]=true;\n        for(Id e:adj[u]) {\n            const\
    \ int v=other(e,u);\n            if(removed[v]) continue;\n            toward[u]=e;\n\
    \            const I ray=height[u]+edges[e].length;\n            take(ray+height[v],high_point[u],high_point[v]);\n\
    \            if(ray>height[v] || (ray==height[v] && high_point[u]<high_point[v]))\
    \ {\n                height[v]=ray;high_point[v]=high_point[u];\n            }\n\
    \            if(--degree[v]==1) queue.push_back(v);\n        }\n    }\n    const\
    \ int start=static_cast<int>(std::find(removed.begin(),removed.end(),false)-removed.begin());\n\
    \    std::vector<int> cycle,position(n,-1);\n    std::vector<Id> cycle_edge;\n\
    \    std::vector<U> prefix{0};\n    int u=start;Id previous=nil;\n    do {\n \
    \       position[u]=static_cast<int>(cycle.size());cycle.push_back(u);\n     \
    \   for(Id e:adj[u]) if(e!=previous && !removed[other(e,u)]) {\n            cycle_edge.push_back(e);prefix.push_back(prefix.back()+static_cast<U>(edges[e].length));\n\
    \            previous=e;u=other(e,u);break;\n        }\n    } while(u!=start);\n\
    \    const Id count=cycle.size();\n    const U perimeter=prefix.back();\n    std::deque<Id>\
    \ best;\n    auto key=[&](Id i){return std::pair{height[cycle[i]]-static_cast<I>(prefix[i]),-high_point[cycle[i]]};};\n\
    \    for(Id j=1;j<2*count-1;++j) {\n        if(j<=count) {\n            const\
    \ Id i=j-1;\n            while(!best.empty() && key(best.back())<=key(i)) best.pop_back();\n\
    \            best.push_back(i);\n        }\n        const U x=prefix[j%count]+(j>=count?perimeter:0);\n\
    \        while(!best.empty() && (best.front()+count<=j || x-prefix[best.front()]>perimeter/2))\n\
    \            best.pop_front();\n        if(!best.empty()) {\n            const\
    \ Id i=best.front();\n            const int a=cycle[i],b=cycle[j%count];\n   \
    \         take(height[a]+height[b]+static_cast<I>(x-prefix[i]),high_point[a],high_point[b]);\n\
    \        }\n    }\n\n    std::vector<bool> ancestors(n);\n    int a=out.from,b=out.to;\n\
    \    for(int v=a;;v=other(toward[v],v)) {\n        ancestors[v]=true;\n      \
    \  if(toward[v]==nil) break;\n    }\n    std::vector<Id> tail;\n    while(!ancestors[b]\
    \ && toward[b]!=nil) {\n        tail.push_back(toward[b]);b=other(toward[b],b);\n\
    \    }\n    if(ancestors[b]) {\n        while(a!=b) {out.edges.push_back(toward[a]);a=other(toward[a],a);}\n\
    \    } else {\n        while(toward[a]!=nil) {out.edges.push_back(toward[a]);a=other(toward[a],a);}\n\
    \        Id i=position[a],j=position[b];\n        const U forward=i<=j?prefix[j]-prefix[i]:perimeter-(prefix[i]-prefix[j]);\n\
    \        if(forward<=perimeter-forward)\n            while(i!=j) {out.edges.push_back(cycle_edge[i]);i=(i+1)%count;}\n\
    \        else while(i!=j) {i=(i+count-1)%count;out.edges.push_back(cycle_edge[i]);}\n\
    \    }\n    for(auto it=tail.rbegin();it!=tail.rend();++it) out.edges.push_back(*it);\n\
    \    out.vertices.push_back(out.from);\n    for(Id e:out.edges) out.vertices.push_back(other(e,out.vertices.back()));\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 3 \"tests/daily_unicyclic_graph_diameter.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_unicyclic_graph_diameter.cpp\"\n#include\
    \ <random>\n#line 10 \"tests/daily_unicyclic_graph_diameter.cpp\"\nusing namespace\
    \ eez::daily;\n\nint main() {\n    using I=std::int64_t;\n    std::mt19937 gen(423562);\n\
    \    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<6400;++it)\
    \ {\n        const int n=1+r(16);\n        std::vector<TreeLengthEdge> edges;\n\
    \        for(int i=1;i<n;++i) edges.push_back({i,r(i),r(25)});\n        edges.push_back({r(n),r(n),r(25)});\n\
    \        std::shuffle(edges.begin(),edges.end(),gen);\n        std::vector<std::vector<I>>\
    \ d(n,std::vector<I>(n,100000));\n        for(int u=0;u<n;++u) d[u][u]=0;\n  \
    \      for(auto [a,b,w]:edges) d[a][b]=d[b][a]=std::min(d[a][b],w);\n        for(int\
    \ k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        I opt=-1;\n        std::pair<int,int> endpoints;\n        for(int u=0;u<n;++u)\
    \ for(int v=u;v<n;++v) if(d[u][v]>opt) {\n            opt=d[u][v];endpoints={u,v};\n\
    \        }\n        const auto got=unicyclic_graph_diameter(n,edges);\n      \
    \  assert(got.distance==opt && (std::pair{got.from,got.to}==endpoints));\n   \
    \     assert(got.vertices.front()==got.from && got.vertices.back()==got.to &&\
    \ got.vertices.size()==got.edges.size()+1);\n        std::vector<bool> seen(n);\n\
    \        for(int v:got.vertices) {assert(!seen.at(v));seen[v]=true;}\n       \
    \ I path=0;\n        for(std::size_t i=0;i<got.edges.size();++i) {\n         \
    \   auto [u,v,w]=edges.at(got.edges[i]);\n            assert((u==got.vertices[i]\
    \ && v==got.vertices[i+1]) || (v==got.vertices[i] && u==got.vertices[i+1]));\n\
    \            path+=w;\n        }\n        assert(path==got.distance);\n    }\n\
    \    const std::vector<TreeLengthEdge> parallel{ {0,1,2}, {0,1,9}, {1,2,3} };\n\
    \    assert(unicyclic_graph_diameter(3,parallel).distance==5);\n    const std::vector<TreeLengthEdge>\
    \ max{ {0,0,0}, {0,1,std::numeric_limits<I>::max()} };\n    assert(unicyclic_graph_diameter(2,max).distance==std::numeric_limits<I>::max());\n\
    \    const std::vector<TreeLengthEdge> disconnected{ {0,0,1}, {1,1,1} };\n   \
    \ try { (void)unicyclic_graph_diameter(2,disconnected);assert(false); }\n    catch(const\
    \ std::invalid_argument&) {}\n    constexpr int n=170000;\n    std::vector<TreeLengthEdge>\
    \ ring;\n    for(int v=0;v<n;++v) ring.push_back({v,(v+1)%n,1});\n    const auto\
    \ diameter=unicyclic_graph_diameter(n,ring);\n    assert(diameter.distance==n/2\
    \ && diameter.from==0 && diameter.to==n/2);\n    assert(diameter.edges.size()==static_cast<std::size_t>(n/2));\n\
    }\n"
  code: "#include \"../daily/graph/UnicyclicGraphDiameter.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nint main() {\n    using I=std::int64_t;\n    std::mt19937 gen(423562);\n   \
    \ auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<6400;++it)\
    \ {\n        const int n=1+r(16);\n        std::vector<TreeLengthEdge> edges;\n\
    \        for(int i=1;i<n;++i) edges.push_back({i,r(i),r(25)});\n        edges.push_back({r(n),r(n),r(25)});\n\
    \        std::shuffle(edges.begin(),edges.end(),gen);\n        std::vector<std::vector<I>>\
    \ d(n,std::vector<I>(n,100000));\n        for(int u=0;u<n;++u) d[u][u]=0;\n  \
    \      for(auto [a,b,w]:edges) d[a][b]=d[b][a]=std::min(d[a][b],w);\n        for(int\
    \ k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        I opt=-1;\n        std::pair<int,int> endpoints;\n        for(int u=0;u<n;++u)\
    \ for(int v=u;v<n;++v) if(d[u][v]>opt) {\n            opt=d[u][v];endpoints={u,v};\n\
    \        }\n        const auto got=unicyclic_graph_diameter(n,edges);\n      \
    \  assert(got.distance==opt && (std::pair{got.from,got.to}==endpoints));\n   \
    \     assert(got.vertices.front()==got.from && got.vertices.back()==got.to &&\
    \ got.vertices.size()==got.edges.size()+1);\n        std::vector<bool> seen(n);\n\
    \        for(int v:got.vertices) {assert(!seen.at(v));seen[v]=true;}\n       \
    \ I path=0;\n        for(std::size_t i=0;i<got.edges.size();++i) {\n         \
    \   auto [u,v,w]=edges.at(got.edges[i]);\n            assert((u==got.vertices[i]\
    \ && v==got.vertices[i+1]) || (v==got.vertices[i] && u==got.vertices[i+1]));\n\
    \            path+=w;\n        }\n        assert(path==got.distance);\n    }\n\
    \    const std::vector<TreeLengthEdge> parallel{ {0,1,2}, {0,1,9}, {1,2,3} };\n\
    \    assert(unicyclic_graph_diameter(3,parallel).distance==5);\n    const std::vector<TreeLengthEdge>\
    \ max{ {0,0,0}, {0,1,std::numeric_limits<I>::max()} };\n    assert(unicyclic_graph_diameter(2,max).distance==std::numeric_limits<I>::max());\n\
    \    const std::vector<TreeLengthEdge> disconnected{ {0,0,1}, {1,1,1} };\n   \
    \ try { (void)unicyclic_graph_diameter(2,disconnected);assert(false); }\n    catch(const\
    \ std::invalid_argument&) {}\n    constexpr int n=170000;\n    std::vector<TreeLengthEdge>\
    \ ring;\n    for(int v=0;v<n;++v) ring.push_back({v,(v+1)%n,1});\n    const auto\
    \ diameter=unicyclic_graph_diameter(n,ring);\n    assert(diameter.distance==n/2\
    \ && diameter.from==0 && diameter.to==n/2);\n    assert(diameter.edges.size()==static_cast<std::size_t>(n/2));\n\
    }\n"
  dependsOn:
  - daily/graph/UnicyclicGraphDiameter.hpp
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: tests/daily_unicyclic_graph_diameter.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_unicyclic_graph_diameter.cpp
layout: document
redirect_from:
- /library/tests/daily_unicyclic_graph_diameter.cpp
- /library/tests/daily_unicyclic_graph_diameter.cpp.html
title: tests/daily_unicyclic_graph_diameter.cpp
---

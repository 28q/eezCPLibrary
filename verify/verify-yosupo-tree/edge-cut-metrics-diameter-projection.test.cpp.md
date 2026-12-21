---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeEdgeCutMetrics.hpp
    title: "\u6728\u306E\u5404\u8FBA\u3092\u5207\u3063\u305F\u4E21\u5074\u306E\u76F4\
      \u5F84\u3068\u30B5\u30A4\u30BA (TreeEdgeCutMetrics)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/tree_diameter
    links:
    - https://judge.yosupo.jp/problem/tree_diameter
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/tree_diameter\"\n#line 2 \"\
    daily/tree/TreeEdgeCutMetrics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeEdgeCutMetrics.hpp.html\n\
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
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 4 \"daily/tree/TreeEdgeCutMetrics.hpp\"\
    \n#include <array>\n#include <cstddef>\n#line 12 \"daily/tree/TreeEdgeCutMetrics.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeCutSideMetrics {\n    std::size_t vertex_count;\n\
    \    std::int64_t eccentricity,diameter;\n    int farthest,diameter_start,diameter_end;\n\
    };\n\ninline std::vector<std::array<TreeCutSideMetrics,2>> tree_edge_cut_metrics(\n\
    \    int n,std::span<const TreeLengthEdge> edges) {\n    using Id=std::size_t;\n\
    \    using I=std::int64_t;\n    using Side=TreeCutSideMetrics;\n    if(n<0) throw\
    \ std::invalid_argument(\"negative edge-cut forest size\");\n    struct Arc {int\
    \ to;Id edge;unsigned at;};\n    std::vector<std::vector<Arc>> graph(n);\n   \
    \ for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];\n        if(u<0\
    \ || u>=n || v<0 || v>=n) throw std::out_of_range(\"edge-cut forest endpoint\"\
    );\n        if(w<0) throw std::invalid_argument(\"negative edge-cut length\");\n\
    \        graph[u].push_back({v,i,0});graph[v].push_back({u,i,1});\n    }\n   \
    \ auto add=[](I a,I b) {\n        if(a>std::numeric_limits<I>::max()-b) throw\
    \ std::overflow_error(\"edge-cut path length\");\n        return a+b;\n    };\n\
    \    auto base=[](int u){return Side{1,0,0,u,u,u};};\n    auto candidate=[](Side&\
    \ a,I d,int u,int v) {\n        if(u>v) std::swap(u,v);\n        if(d>a.diameter\
    \ || (d==a.diameter && std::pair{u,v}<std::pair{a.diameter_start,a.diameter_end}))\
    \ {\n            a.diameter=d;a.diameter_start=u;a.diameter_end=v;\n        }\n\
    \    };\n    auto farthest=[](Side& a,I d,int v) {\n        if(d>a.eccentricity\
    \ || (d==a.eccentricity && v<a.farthest)) {\n            a.eccentricity=d;a.farthest=v;\n\
    \        }\n    };\n    // The two inputs share just the center vertex. Cross\
    \ paths go through it.\n    auto combine=[&](Side a,const Side& b) {\n       \
    \ candidate(a,b.diameter,b.diameter_start,b.diameter_end);\n        candidate(a,add(a.eccentricity,b.eccentricity),a.farthest,b.farthest);\n\
    \        farthest(a,b.eccentricity,b.farthest);\n        a.vertex_count+=b.vertex_count-1;\n\
    \        return a;\n    };\n    auto extend=[&](Side a,int center,I length) {\n\
    \        ++a.vertex_count;\n        a.eccentricity=add(a.eccentricity,length);\n\
    \        candidate(a,a.eccentricity,a.farthest,center);\n        candidate(a,0,center,center);\n\
    \        farthest(a,0,center);\n        return a;\n    };\n    std::vector<int>\
    \ order;\n    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<unsigned>\
    \ parent_side(n);\n    std::vector<bool> seen(n);\n    for(int s=0;s<n;++s) if(!seen[s])\
    \ {\n        const Id start=order.size();\n        seen[s]=true;order.push_back(s);\n\
    \        for(Id i=start;i<order.size();++i) {\n            const int u=order[i];\n\
    \            for(auto [v,e,side]:graph[u]) if(e!=parent_edge[u]) {\n         \
    \       if(seen[v]) throw std::invalid_argument(\"edge-cut input must be a forest\"\
    );\n                seen[v]=true;\n                parent_edge[v]=e;parent_side[v]=side^1U;order.push_back(v);\n\
    \            }\n        }\n    }\n    std::vector<std::array<Side,2>> out(edges.size());\n\
    \    auto neighbor=[&](int u,Arc a) {\n        return extend(out[a.edge][a.at^1U],u,edges[a.edge].length);\n\
    \    };\n    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const\
    \ int u=*it;\n        if(parent_edge[u]==edges.size()) continue;\n        auto\
    \ side=base(u);\n        for(auto a:graph[u]) if(a.edge!=parent_edge[u]) side=combine(side,neighbor(u,a));\n\
    \        out[parent_edge[u]][parent_side[u]]=side;\n    }\n    std::vector<Side>\
    \ prefix;\n    for(int u:order) {\n        const auto& row=graph[u];\n       \
    \ prefix.resize(row.size()+1);\n        prefix[0]=base(u);\n        for(Id i=0;i<row.size();++i)\
    \ prefix[i+1]=combine(prefix[i],neighbor(u,row[i]));\n        auto suffix=base(u);\n\
    \        for(Id i=row.size();i-->0;) {\n            const auto a=row[i];\n   \
    \         out[a.edge][a.at]=combine(prefix[i],suffix);\n            suffix=combine(neighbor(u,a),suffix);\n\
    \        }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n#line 4 \"\
    verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp\"\n#include\
    \ <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n;\n    if(!(std::cin>>n)) return 0;\n    if(n==1) {std::cout<<\"0 1\\\
    n0\\n\";return 0;}\n    std::vector<eez::daily::TreeLengthEdge> edges(n-1);\n\
    \    std::vector<std::vector<int>> g(n);\n    for(auto& [u,v,w]:edges) {\n   \
    \     std::cin>>u>>v>>w;g[u].push_back(v);g[v].push_back(u);\n    }\n    const\
    \ auto cut=eez::daily::tree_edge_cut_metrics(n,edges);\n    const auto a=cut[0][0],b=cut[0][1];\n\
    \    std::int64_t length=a.eccentricity+b.eccentricity+edges[0].length;\n    int\
    \ s=a.farthest,t=b.farthest;\n    for(const auto& x:cut[0]) if(x.diameter>length)\
    \ {\n        length=x.diameter;s=x.diameter_start;t=x.diameter_end;\n    }\n \
    \   std::vector<int> parent(n,-2),q{s},path;\n    parent[s]=-1;\n    for(std::size_t\
    \ i=0;i<q.size();++i) for(int v:g[q[i]]) if(parent[v]==-2) {\n        parent[v]=q[i];q.push_back(v);\n\
    \    }\n    for(int v=t;v!=-1;v=parent[v]) path.push_back(v);\n    std::reverse(path.begin(),path.end());\n\
    \    std::cout<<length<<' '<<path.size()<<'\\n';\n    for(int v:path) std::cout<<v<<'\
    \ ';\n    std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/tree_diameter\"\n#include\
    \ \"../../daily/tree/TreeEdgeCutMetrics.hpp\"\n#include <algorithm>\n#include\
    \ <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n;\n    if(!(std::cin>>n)) return 0;\n    if(n==1) {std::cout<<\"0 1\\\
    n0\\n\";return 0;}\n    std::vector<eez::daily::TreeLengthEdge> edges(n-1);\n\
    \    std::vector<std::vector<int>> g(n);\n    for(auto& [u,v,w]:edges) {\n   \
    \     std::cin>>u>>v>>w;g[u].push_back(v);g[v].push_back(u);\n    }\n    const\
    \ auto cut=eez::daily::tree_edge_cut_metrics(n,edges);\n    const auto a=cut[0][0],b=cut[0][1];\n\
    \    std::int64_t length=a.eccentricity+b.eccentricity+edges[0].length;\n    int\
    \ s=a.farthest,t=b.farthest;\n    for(const auto& x:cut[0]) if(x.diameter>length)\
    \ {\n        length=x.diameter;s=x.diameter_start;t=x.diameter_end;\n    }\n \
    \   std::vector<int> parent(n,-2),q{s},path;\n    parent[s]=-1;\n    for(std::size_t\
    \ i=0;i<q.size();++i) for(int v:g[q[i]]) if(parent[v]==-2) {\n        parent[v]=q[i];q.push_back(v);\n\
    \    }\n    for(int v=t;v!=-1;v=parent[v]) path.push_back(v);\n    std::reverse(path.begin(),path.end());\n\
    \    std::cout<<length<<' '<<path.size()<<'\\n';\n    for(int v:path) std::cout<<v<<'\
    \ ';\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/tree/TreeEdgeCutMetrics.hpp
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
- /verify/verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp.html
title: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
---

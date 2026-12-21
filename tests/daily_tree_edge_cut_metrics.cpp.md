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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreeEdgeCutMetrics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeEdgeCutMetrics.hpp.html\n\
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
    \        }\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n#line 3 \"\
    tests/daily_tree_edge_cut_metrics.cpp\"\n#include <cassert>\n#line 7 \"tests/daily_tree_edge_cut_metrics.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_tree_edge_cut_metrics.cpp\"\nusing\
    \ namespace eez::daily;\nusing I=std::int64_t;\n\nint main() {\n    std::mt19937\
    \ gen(784209);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<3700;++it) {\n        const int n=r(16);\n        std::vector<TreeLengthEdge>\
    \ edges;\n        for(int u=1;u<n;++u) if(r(5)) {\n            int p=r(u);\n \
    \           if(r(2)) edges.push_back({u,p,r(13)});\n            else edges.push_back({p,u,r(13)});\n\
    \        }\n        const auto actual=tree_edge_cut_metrics(n,edges);\n      \
    \  assert(actual.size()==edges.size());\n        for(std::size_t e=0;e<edges.size();++e)\
    \ {\n            auto visit=[&](int source) {\n                std::vector<I>\
    \ dist(n,-1);dist[source]=0;\n                std::vector<int> queue{source};\n\
    \                for(std::size_t j=0;j<queue.size();++j) for(std::size_t id=0;id<edges.size();++id)\
    \ {\n                    if(id==e) continue;\n                    auto [u,v,w]=edges[id];\n\
    \                    if(v==queue[j]) std::swap(u,v);\n                    if(u==queue[j]\
    \ && dist[v]<0) {dist[v]=dist[u]+w;queue.push_back(v);}\n                }\n \
    \               return dist;\n            };\n            for(int side=0;side<2;++side)\
    \ {\n                const int from=side?edges[e].v:edges[e].u;\n            \
    \    const auto d=visit(from);\n                const I eccentricity=*std::max_element(d.begin(),d.end());\n\
    \                const auto far=std::find(d.begin(),d.end(),eccentricity)-d.begin();\n\
    \                I diameter=-1;\n                std::pair<int,int> ends{n,n};\n\
    \                std::size_t size=0;\n                for(int u=0;u<n;++u) if(d[u]>=0)\
    \ {\n                    ++size;\n                    const auto dd=visit(u);\n\
    \                    for(int v=u;v<n;++v) if(dd[v]>=0 &&\n                   \
    \     (dd[v]>diameter || (dd[v]==diameter && std::pair{u,v}<ends))) {\n      \
    \                  diameter=dd[v];ends={u,v};\n                    }\n       \
    \         }\n                const auto x=actual[e][side];\n                assert(x.vertex_count==size\
    \ && x.farthest==far && x.eccentricity==eccentricity);\n                assert(x.diameter==diameter\
    \ && (std::pair{x.diameter_start,x.diameter_end}==ends));\n            }\n   \
    \     }\n    }\n    const auto hi=std::numeric_limits<I>::max();\n    const std::vector<TreeLengthEdge>\
    \ max{ {0,1,hi}, {1,2,0} };\n    assert(tree_edge_cut_metrics(3,max)[1][0].diameter==hi);\n\
    \    const std::vector<TreeLengthEdge> over{ {0,1,hi}, {1,2,1} };\n    try { (void)tree_edge_cut_metrics(3,over);assert(false);\
    \ }\n    catch(const std::overflow_error&) {}\n    constexpr int n=150000;\n \
    \   std::vector<TreeLengthEdge> line;\n    for(int i=0;i+1<n;++i) line.push_back({i,i+1});\n\
    \    const auto cut=tree_edge_cut_metrics(n,line);\n    for(int i=0;i+1<n;++i)\
    \ {\n        assert(cut[i][0].vertex_count==static_cast<std::size_t>(i+1) && cut[i][0].diameter==i);\n\
    \        assert(cut[i][1].vertex_count==static_cast<std::size_t>(n-i-1) && cut[i][1].diameter==n-i-2);\n\
    \    }\n}\n"
  code: "#include \"../daily/tree/TreeEdgeCutMetrics.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\nint main() {\n    std::mt19937 gen(784209);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<3700;++it)\
    \ {\n        const int n=r(16);\n        std::vector<TreeLengthEdge> edges;\n\
    \        for(int u=1;u<n;++u) if(r(5)) {\n            int p=r(u);\n          \
    \  if(r(2)) edges.push_back({u,p,r(13)});\n            else edges.push_back({p,u,r(13)});\n\
    \        }\n        const auto actual=tree_edge_cut_metrics(n,edges);\n      \
    \  assert(actual.size()==edges.size());\n        for(std::size_t e=0;e<edges.size();++e)\
    \ {\n            auto visit=[&](int source) {\n                std::vector<I>\
    \ dist(n,-1);dist[source]=0;\n                std::vector<int> queue{source};\n\
    \                for(std::size_t j=0;j<queue.size();++j) for(std::size_t id=0;id<edges.size();++id)\
    \ {\n                    if(id==e) continue;\n                    auto [u,v,w]=edges[id];\n\
    \                    if(v==queue[j]) std::swap(u,v);\n                    if(u==queue[j]\
    \ && dist[v]<0) {dist[v]=dist[u]+w;queue.push_back(v);}\n                }\n \
    \               return dist;\n            };\n            for(int side=0;side<2;++side)\
    \ {\n                const int from=side?edges[e].v:edges[e].u;\n            \
    \    const auto d=visit(from);\n                const I eccentricity=*std::max_element(d.begin(),d.end());\n\
    \                const auto far=std::find(d.begin(),d.end(),eccentricity)-d.begin();\n\
    \                I diameter=-1;\n                std::pair<int,int> ends{n,n};\n\
    \                std::size_t size=0;\n                for(int u=0;u<n;++u) if(d[u]>=0)\
    \ {\n                    ++size;\n                    const auto dd=visit(u);\n\
    \                    for(int v=u;v<n;++v) if(dd[v]>=0 &&\n                   \
    \     (dd[v]>diameter || (dd[v]==diameter && std::pair{u,v}<ends))) {\n      \
    \                  diameter=dd[v];ends={u,v};\n                    }\n       \
    \         }\n                const auto x=actual[e][side];\n                assert(x.vertex_count==size\
    \ && x.farthest==far && x.eccentricity==eccentricity);\n                assert(x.diameter==diameter\
    \ && (std::pair{x.diameter_start,x.diameter_end}==ends));\n            }\n   \
    \     }\n    }\n    const auto hi=std::numeric_limits<I>::max();\n    const std::vector<TreeLengthEdge>\
    \ max{ {0,1,hi}, {1,2,0} };\n    assert(tree_edge_cut_metrics(3,max)[1][0].diameter==hi);\n\
    \    const std::vector<TreeLengthEdge> over{ {0,1,hi}, {1,2,1} };\n    try { (void)tree_edge_cut_metrics(3,over);assert(false);\
    \ }\n    catch(const std::overflow_error&) {}\n    constexpr int n=150000;\n \
    \   std::vector<TreeLengthEdge> line;\n    for(int i=0;i+1<n;++i) line.push_back({i,i+1});\n\
    \    const auto cut=tree_edge_cut_metrics(n,line);\n    for(int i=0;i+1<n;++i)\
    \ {\n        assert(cut[i][0].vertex_count==static_cast<std::size_t>(i+1) && cut[i][0].diameter==i);\n\
    \        assert(cut[i][1].vertex_count==static_cast<std::size_t>(n-i-1) && cut[i][1].diameter==n-i-2);\n\
    \    }\n}\n"
  dependsOn:
  - daily/tree/TreeEdgeCutMetrics.hpp
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: tests/daily_tree_edge_cut_metrics.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_edge_cut_metrics.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_edge_cut_metrics.cpp
- /library/tests/daily_tree_edge_cut_metrics.cpp.html
title: tests/daily_tree_edge_cut_metrics.cpp
---

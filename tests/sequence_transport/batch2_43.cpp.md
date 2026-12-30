---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
    title: "\u6709\u5411\u8FBA\u8FFD\u52A0\u5217\u3067\u3061\u3087\u3046\u3069 K \u6B69\
      \u3067\u5230\u9054\u53EF\u80FD\u3068\u306A\u308B\u6700\u65E9\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/FastestSlalomEquipment.hpp
    title: "\u6A2A\u79FB\u52D5\u901F\u5EA6\u5236\u7D04\u4ED8\u304D\u533A\u9593\u5217\
      \u306E\u6700\u5927\u79FB\u52D5\u901F\u5EA6"
  - icon: ':warning:'
    path: daily/algorithm/IncrementalAirportTripDistanceSum.hpp
    title: "\u8FBA\u304A\u3088\u3073\u7279\u6B8A\u9802\u70B9\u306E\u9010\u6B21\u8FFD\
      \u52A0\u306B\u3088\u308B\u5168\u9802\u70B9\u5BFE\u6700\u77ED\u8DDD\u96E2\u548C\
      \u66F4\u65B0"
  - icon: ':warning:'
    path: daily/algorithm/IncrementalClosestCityGroupMerges.hpp
    title: "\u70B9\u306E\u8FFD\u52A0\u3068\u6700\u8FD1\u63A5\u8DDD\u96E2\u3092\u6301\
      \u3064\u5168\u9023\u7D50\u6210\u5206\u306E\u540C\u6642\u4F75\u5408"
  - icon: ':warning:'
    path: daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
    title: "\u5168\u90E8\u5206\u6728\u3092\u6700\u5C0F\u5EA7\u6A19\u5E45\u3067\u8868\
      \u73FE\u3059\u308B\u533A\u9593\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/OrientedSegmentPlotterTour.hpp
    title: "\u5411\u304D\u3092\u9078\u3079\u308B\u5168\u7DDA\u5206\u306E\u8A2A\u554F\
      \u9806\u6700\u77ED\u7DCF\u79FB\u52D5\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
    title: "\u8FBA\u306E\u9010\u6B21\u524A\u9664\u5F8C\u306B\u6307\u5B9A\u9802\u70B9\
      \u96C6\u5408\u3068\u9023\u7D50\u3059\u308B\u4E00\u822C\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedExactTreeJumpDistances.hpp
    title: "\u6728\u8DDD\u96E2 K \u306E\u9077\u79FB\u306E\u307F\u3067\u5404\u9802\u70B9\
      \u3078\u5230\u9054\u3059\u308B\u6700\u5C11\u9077\u79FB\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SimpleTripViaOneRequiredStation.hpp
    title: "\u4E09\u6307\u5B9A\u9802\u70B9\u306B\u5BFE\u3059\u308B\u4E2D\u9593\u9802\
      \u70B9\u3092\u7D4C\u7531\u3059\u308B\u5358\u7D14\u8DEF\u306E\u5B58\u5728\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/WeightedNetworkRelabelingEdits.hpp
    title: "\u9802\u70B9\u306E\u7F6E\u63DB\u3068\u91CD\u307F\u4ED8\u304D\u8FBA\u7DE8\
      \u96C6\u306B\u3088\u308B\u30B0\u30E9\u30D5\u4E00\u81F4\u306E\u6700\u5C0F\u8CBB\
      \u7528"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ExactLengthRoadOpeningThresholds.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExactLengthRoadOpeningThresholds.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct ExactLengthRoadOpeningThresholds\
    \ {\n    static std::vector<int> first(int n,const std::vector<std::pair<int,int>>&\
    \ arcs,int s,std::uint64_t len){\n        using transport_detail::check;check(s>=0&&s<n);int\
    \ m=transport_detail::size(arcs.size());check(m<std::numeric_limits<int>::max());int\
    \ inf=m+1;\n        using Matrix=std::vector<std::vector<int>>;Matrix a(n,std::vector<int>(n,inf));std::vector<int>\
    \ v(n,inf);v[s]=0;\n        for(int i=0;i<m;++i){auto[u,w]=arcs[i];check(u>=0&&u<n&&w>=0&&w<n);a[u][w]=std::min(a[u][w],i+1);}\n\
    \        while(len){if(len&1){std::vector<int> next(n,inf);for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)next[j]=std::min(next[j],std::max(v[i],a[i][j]));v.swap(next);}\n\
    \            len>>=1;if(!len)break;Matrix b(n,std::vector<int>(n,inf));for(int\
    \ i=0;i<n;++i)for(int k=0;k<n;++k)if(a[i][k]!=inf)\n                for(int j=0;j<n;++j)b[i][j]=std::min(b[i][j],std::max(a[i][k],a[k][j]));\n\
    \            a.swap(b);}\n        for(auto&x:v)if(x==inf)x=-1;\n        return\
    \ v;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PoweredCitiesAfterLineRetirements.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind\
    \ {\n    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n)\
    \ {}\n\n    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/PoweredCitiesAfterLineRetirements.hpp\"\
    \n\nnamespace eez::daily {\nstruct PoweredCitiesAfterLineRetirements {\n    static\
    \ std::vector<int> counts(int cities,int plants,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<int>& removals){\n        using transport_detail::check;check(cities>=0&&plants>=0&&std::int64_t(cities)+plants<=std::numeric_limits<int>::max()&&cities<std::numeric_limits<int>::max());\n\
    \        int n=cities+plants,m=transport_detail::size(edges.size());for(auto[u,v]:edges)check(u>=0&&v>=0&&u<n&&v<n);\n\
    \        std::vector<bool> gone(m);for(int i:removals){check(i>=0&&i<m&&!gone[i]);gone[i]=true;}\n\
    \        UnionFind uf(cities+1);auto link=[&](int i){auto[u,v]=edges[i];uf.merge(std::min(u,cities),std::min(v,cities));};\n\
    \        for(int i=0;i<m;++i)if(!gone[i])link(i);\n        std::vector<int> out(removals.size());for(std::size_t\
    \ i=out.size();i-->0;){out[i]=uf.size(cities)-1;link(removals[i]);}return out;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SimpleTripViaOneRequiredStation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SimpleTripViaOneRequiredStation.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #line 6 \"daily/graph/MaxFlow.hpp\"\n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\
    \n\nnamespace eez::daily {\n\n// Dinic's algorithm with an explicit DFS stack.\n\
    class MaxFlow {\n    struct Arc { int to; long long cap; };\n    std::vector<std::vector<std::size_t>>\
    \ adj_;\n    std::vector<Arc> arcs_;\n\n    void check(int v) const {\n      \
    \  if (v < 0 || static_cast<std::size_t>(v) >= adj_.size())\n            throw\
    \ std::out_of_range(\"max-flow vertex\");\n    }\n\npublic:\n    struct Edge {\
    \ int from, to; long long capacity, flow; };\n\n    explicit MaxFlow(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n  \
    \      adj_.resize(n);\n    }\n\n    std::size_t add_edge(int u, int v, long long\
    \ cap) {\n        check(u); check(v);\n        if (cap < 0) throw std::invalid_argument(\"\
    negative capacity\");\n        const auto i = arcs_.size();\n        adj_[u].push_back(i);\
    \ adj_[v].push_back(i + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u,\
    \ 0});\n        return i / 2;\n    }\n\n    std::size_t edge_count() const { return\
    \ arcs_.size() / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >=\
    \ edge_count()) throw std::out_of_range(\"max-flow edge\");\n        const auto\
    \ &a = arcs_[2 * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap\
    \ + b.cap, b.cap};\n    }\n\n    // Returns the additional flow, up to limit,\
    \ in the current residual network.\n    long long flow(int s, int t, long long\
    \ limit = std::numeric_limits<long long>::max()) {\n        check(s); check(t);\n\
    \        if (s == t || limit < 0) throw std::invalid_argument(\"invalid max-flow\
    \ terminals or limit\");\n        std::vector<int> level(adj_.size());\n     \
    \   std::vector<std::size_t> next(adj_.size()), path;\n        std::vector<long\
    \ long> cap;\n        long long sent = 0;\n        while (sent < limit) {\n  \
    \          std::fill(level.begin(), level.end(), -1);\n            std::queue<int>\
    \ q;\n            q.push(s); level[s] = 0;\n            while (!q.empty()) {\n\
    \                const int u = q.front(); q.pop();\n                for (auto\
    \ i : adj_[u]) {\n                    auto [v, c] = arcs_[i];\n              \
    \      if (c > 0 && level[v] == -1) {\n                        level[v] = level[u]\
    \ + 1;\n                        q.push(v);\n                    }\n          \
    \      }\n            }\n            if (level[t] == -1) break;\n            std::fill(next.begin(),\
    \ next.end(), 0);\n            while (sent < limit) {\n                path.clear();\
    \ cap.clear(); cap.push_back(limit - sent);\n                int u = s;\n    \
    \            while (u != t) {\n                    auto& p = next[u];\n      \
    \              while (p < adj_[u].size()) {\n                        auto [v,\
    \ c] = arcs_[adj_[u][p]];\n                        if (c > 0 && level[v] == level[u]\
    \ + 1) break;\n                        ++p;\n                    }\n         \
    \           if (p == adj_[u].size()) {\n                        if (path.empty())\
    \ break;\n                        u = arcs_[path.back() ^ 1].to;\n           \
    \             path.pop_back(); cap.pop_back();\n                        ++next[u];\n\
    \                    } else {\n                        auto i = adj_[u][p];\n\
    \                        path.push_back(i);\n                        cap.push_back(std::min(cap.back(),\
    \ arcs_[i].cap));\n                        u = arcs_[i].to;\n                \
    \    }\n                }\n                if (u != t) break;\n              \
    \  const auto f = cap.back();\n                for (auto i : path) {\n       \
    \             arcs_[i].cap -= f;\n                    arcs_[i ^ 1].cap += f;\n\
    \                }\n                sent += f;\n            }\n        }\n   \
    \     return sent;\n    }\n\n    // Source-side reachability in the current residual\
    \ graph.\n    std::vector<bool> min_cut(int s) const {\n        check(s);\n  \
    \      std::vector<bool> reachable(adj_.size());\n        std::queue<int> q;\n\
    \        q.push(s); reachable[s] = true;\n        while (!q.empty()) {\n     \
    \       int u = q.front(); q.pop();\n            for (auto i : adj_[u]) {\n  \
    \              auto [v, c] = arcs_[i];\n                if (c > 0 && !reachable[v])\
    \ {\n                    reachable[v] = true;\n                    q.push(v);\n\
    \                }\n            }\n        }\n        return reachable;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/SimpleTripViaOneRequiredStation.hpp\"\
    \n\nnamespace eez::daily {\nstruct SimpleTripViaOneRequiredStation {\n    static\
    \ bool exists(int n,const std::vector<std::pair<int,int>>& edges,int a,int b,int\
    \ c){\n        using transport_detail::check;auto legal=[n](int x){return x>=0&&x<n;};check(legal(a)&&legal(b)&&legal(c)&&a!=b&&a!=c&&b!=c&&n<(std::numeric_limits<int>::max()-1)/2);\n\
    \        int sink=2*n;MaxFlow flow(sink+1);\n        for(int i=0;i<n;++i)if(i!=b)flow.add_edge(2*i,2*i+1,1);\n\
    \        for(auto[u,v]:edges){check(legal(u)&&legal(v));flow.add_edge(2*u+1,2*v,1);flow.add_edge(2*v+1,2*u,1);}\n\
    \        flow.add_edge(2*a+1,sink,1);flow.add_edge(2*c+1,sink,1);return flow.flow(2*b+1,sink,2)==2;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightedNetworkRelabelingEdits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNetworkRelabelingEdits.hpp.html\n\
    #line 4 \"daily/algorithm/WeightedNetworkRelabelingEdits.hpp\"\n#include <numeric>\n\
    #line 6 \"daily/algorithm/WeightedNetworkRelabelingEdits.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedNetworkRelabelingEdits {\n    struct Result{std::uint64_t\
    \ cost;std::vector<int> mapping;std::vector<std::pair<int,int>> edits;};\n   \
    \ static Result solve(const std::vector<std::vector<int>>& target,const std::vector<std::vector<int>>&\
    \ editable,\n                        const std::vector<std::vector<std::uint32_t>>&\
    \ cost){\n        using transport_detail::check;int n=transport_detail::size(target.size());check(n<=10&&editable.size()==target.size()&&cost.size()==target.size());\n\
    \        for(int i=0;i<n;++i){check(target[i].size()==target.size()&&editable[i].size()==target.size()&&cost[i].size()==target.size());\n\
    \            transport_detail::bits(target[i]);transport_detail::bits(editable[i]);check(target[i][i]==0&&editable[i][i]==0);}\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<i;++j)check(target[i][j]==target[j][i]&&editable[i][j]==editable[j][i]&&cost[i][j]==cost[j][i]);\n\
    \        std::vector<int> a(n);std::iota(a.begin(),a.end(),0);Result best{std::numeric_limits<std::uint64_t>::max(),{},{}};\n\
    \        do{std::uint64_t sum=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[a[i]][a[j]])sum+=cost[a[i]][a[j]];\n\
    \            if(sum<best.cost){best.cost=sum;best.mapping=a;}}while(std::next_permutation(a.begin(),a.end()));\n\
    \        auto& p=best.mapping;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[p[i]][p[j]])best.edits.emplace_back(p[i],p[j]);\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrientedSegmentPlotterTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrientedSegmentPlotterTour.hpp.html\n\
    #line 4 \"daily/algorithm/OrientedSegmentPlotterTour.hpp\"\n#include <cmath>\n\
    #include <array>\n#line 7 \"daily/algorithm/OrientedSegmentPlotterTour.hpp\"\n\
    \nnamespace eez::daily {\nstruct OrientedSegmentPlotterTour {\n    using Point=std::pair<int,int>;struct\
    \ Segment{Point a,b;};\n    static long double minimum(Point start,const std::vector<Segment>&\
    \ seg,long double travel,long double draw){\n        using transport_detail::check;check(travel>0&&draw>0&&std::isfinite(travel)&&std::isfinite(draw)&&seg.size()<=16);\n\
    \        int n=int(seg.size());if(!n)return 0;\n        using F=long double;auto\
    \ dist=[](Point p,Point q){return std::hypot(F(p.first)-q.first,F(p.second)-q.second);};\n\
    \        std::vector<Point> end;F fixed=0;for(auto x:seg){end.push_back(x.a);end.push_back(x.b);fixed+=dist(x.a,x.b)/draw;}\n\
    \        int lanes=2*n,m=1<<n;std::vector<std::vector<F>> link(lanes,std::vector<F>(lanes));\n\
    \        for(int i=0;i<lanes;++i)for(int j=0;j<lanes;++j)link[i][j]=dist(end[i],end[j^1]);\n\
    \        std::vector<F>d(std::size_t(m)*lanes,std::numeric_limits<F>::infinity());\n\
    \        auto at=[&](int mask,int j)->F&{return d[std::size_t(mask)*lanes+j];};\n\
    \        for(int i=0;i<lanes;++i)at(1<<(i/2),i)=dist(start,end[i^1]);\n      \
    \  for(int mask=1;mask<m;++mask)for(int i=0;i<lanes;++i)if(mask>>(i/2)&1)\n  \
    \          for(int j=0;j<lanes;++j)if(!(mask>>(j/2)&1)){auto& to=at(mask|(1<<(j/2)),j);to=std::min(to,at(mask,i)+link[i][j]);}\n\
    \        return fixed+*std::min_element(d.end()-lanes,d.end())/travel;\n    }\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IncrementalClosestCityGroupMerges.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalClosestCityGroupMerges.hpp.html\n\
    #line 5 \"daily/algorithm/IncrementalClosestCityGroupMerges.hpp\"\n#include <tuple>\n\
    #line 7 \"daily/algorithm/IncrementalClosestCityGroupMerges.hpp\"\n#include <optional>\n\
    #include <functional>\n#include <cstdlib>\n\nnamespace eez::daily {\nclass IncrementalClosestCityGroupMerges\
    \ {\n    using I=std::int64_t;using E=std::tuple<I,int,int>;int cap;UnionFind\
    \ uf;std::vector<std::pair<int,int>> p;\n    std::priority_queue<E,std::vector<E>,std::greater<E>>\
    \ q;\npublic:\n    explicit IncrementalClosestCityGroupMerges(int capacity):cap(capacity),uf(capacity>=0?capacity:0){transport_detail::check(cap>=0);}\n\
    \    int add(int x,int y){int n=transport_detail::size(p.size());transport_detail::check(n<cap);\n\
    \        for(int i=0;i<n;++i)q.emplace(std::abs(I(x)-p[i].first)+std::abs(I(y)-p[i].second),i,n);\n\
    \        p.emplace_back(x,y);return n;}\n    bool same(int a,int b){transport_detail::check(a>=0&&b>=0&&std::size_t(a)<p.size()&&std::size_t(b)<p.size());return\
    \ uf.same(a,b);}\n    std::optional<I> join_nearest(){\n        while(!q.empty()){auto\
    \ [d,a,b]=q.top();q.pop();if(!uf.merge(a,b))continue;\n            while(!q.empty()&&std::get<0>(q.top())==d){auto\
    \ [w,u,v]=q.top();(void)w;q.pop();uf.merge(u,v);}return d;}\n        return std::nullopt;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RepeatedExactTreeJumpDistances.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedExactTreeJumpDistances.hpp.html\n\
    #line 5 \"daily/algorithm/RepeatedExactTreeJumpDistances.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RepeatedExactTreeJumpDistances {\n    static std::vector<int> minimum(const\
    \ std::vector<int>& p,int s,int k){\n        transport_detail::Tree t(p);int n=t.n;transport_detail::check(s>=0&&s<n&&k>0);\n\
    \        std::vector<int> ans(n,-1);ans[s]=0;if(k>=n)return ans;\n        std::vector<std::vector<int>>\
    \ g(n);for(int u:t.order)if(p[u]>=0){g[u].push_back(p[u]);g[p[u]].push_back(u);}\n\
    \        struct State{int v,from,step,jumps;};std::queue<State> q;q.push({s,-1,0,0});\n\
    \        std::vector<std::vector<int>> first(n,std::vector<int>(k,-2));\n    \
    \    while(!q.empty()){auto [u,from,r,jumps]=q.front();q.pop();int& old=first[u][r];\n\
    \            auto push=[&](int x){bool end=r+1==k;q.push({x,u,end?0:r+1,jumps+int(end)});};\n\
    \            if(old==-2){old=(r?from:-3);if(!r)ans[u]=jumps;\n               \
    \ for(int v:g[u])if(!r||v!=from)push(v);}\n            else if(old>=0&&old!=from){int\
    \ v=old;old=-3;push(v);}\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/IncrementalAirportTripDistanceSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalAirportTripDistanceSum.hpp.html\n\
    #line 5 \"daily/algorithm/IncrementalAirportTripDistanceSum.hpp\"\n\nnamespace\
    \ eez::daily {\nclass IncrementalAirportTripDistanceSum {\n    using U=std::uint64_t;static\
    \ constexpr U inf=std::numeric_limits<U>::max();int n;U fare;std::vector<std::vector<U>>\
    \ d;\n    void arc(int a,int b,U w){if(d[a][b]<=w)return;\n        for(int i=0;i<=n;++i)if(d[i][a]<=inf-w)for(int\
    \ j=0;j<=n;++j)\n            if(d[b][j]<=inf-w-d[i][a])d[i][j]=std::min(d[i][j],d[i][a]+w+d[b][j]);}\n\
    \    void vertex(int v)const{transport_detail::check(v>=0&&v<n);}\npublic:\n \
    \   struct Road{int u,v;std::uint32_t cost;};\n    IncrementalAirportTripDistanceSum(int\
    \ cities,const std::vector<Road>& roads,const std::vector<int>& airports,std::uint32_t\
    \ flight)\n        :n(cities),fare(flight){transport_detail::check(n>=0&&n<std::numeric_limits<int>::max());d.assign(n+1,std::vector<U>(n+1,inf));\n\
    \        for(int i=0;i<=n;++i)d[i][i]=0;\n        for(auto[u,v,w]:roads){vertex(u);vertex(v);d[u][v]=d[v][u]=std::min(d[u][v],U(w));}\n\
    \        for(int v:airports){vertex(v);d[v][n]=fare;d[n][v]=0;}\n        for(int\
    \ k=0;k<=n;++k)for(int i=0;i<=n;++i)if(d[i][k]!=inf)for(int j=0;j<=n;++j)if(d[k][j]<=inf-d[i][k])d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);}\n\
    \    void road(int u,int v,std::uint32_t w){vertex(u);vertex(v);arc(u,v,w);arc(v,u,w);}\n\
    \    void airport(int v){vertex(v);arc(v,n,fare);arc(n,v,0);}\n    U sum()const{U\
    \ total=0;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]!=inf)total=transport_detail::add(total,d[i][j]);return\
    \ total;}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct MinimumWidthLeafSubtreeIntervals {\n    static std::vector<std::pair<int,int>>\
    \ assign(const std::vector<int>& p){\n        transport_detail::Tree t(p);transport_detail::Preorder\
    \ e(t);int count=0;std::vector<std::pair<int,int>> a(t.n);\n        for(int v:e.at)if(t.child[v].empty()){++count;a[v]={count,count};}\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(!t.child[v].empty())a[v]={a[t.child[v].front()].first,a[t.child[v].back()].second};}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FastestSlalomEquipment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FastestSlalomEquipment.hpp.html\n\
    #line 5 \"daily/algorithm/FastestSlalomEquipment.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FastestSlalomEquipment {\n    struct Gate{int left,height;};\n   \
    \ static std::optional<int> choose(const std::vector<Gate>& gates,int width,int\
    \ horizontal,std::vector<int> speeds){\n        using transport_detail::check;using\
    \ I=std::int64_t;check(width>=0&&width<=100000000&&horizontal>=0&&horizontal<=1000000);\n\
    \        for(std::size_t j=0;j<gates.size();++j){auto g=gates[j];check(g.left>=-100000000&&g.left<=100000000&&g.height>=-100000000&&g.height<=100000000&&(!j||g.height>gates[j-1].height));}\n\
    \        for(int x:speeds)check(x>0&&x<=1000000);\n        std::sort(speeds.begin(),speeds.end());\n\
    \        auto valid=[&](int speed){if(gates.empty())return true;I lo=I(speed)*gates[0].left,hi=lo+I(speed)*width;\n\
    \            for(std::size_t j=1;j<gates.size();++j){I move=I(horizontal)*(gates[j].height-gates[j-1].height),a=I(speed)*gates[j].left;\n\
    \                lo=std::max(lo-move,a);hi=std::min(hi+move,a+I(speed)*width);if(lo>hi)return\
    \ false;}return true;};\n        auto it=std::partition_point(speeds.begin(),speeds.end(),valid);if(it==speeds.begin())return\
    \ std::nullopt;return *--it;\n    }\n};\n} // namespace eez::daily\n#line 11 \"\
    tests/sequence_transport/batch2_43.cpp\"\n#include <iostream>\n#include <cassert>\n\
    #include <random>\n#line 15 \"tests/sequence_transport/batch2_43.cpp\"\n#include\
    \ <bit>\nusing namespace std;using namespace eez::daily;int checks=0;void ck(bool\
    \ b){++checks;assert(b);}\nmt19937 rng(86111);int R(int n){return int(rng()%n);}using\
    \ E=pair<int,int>;using M=vector<vector<int>>;const int inf=100000;\nM floyd(M\
    \ d){int n=int(d.size());for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return\
    \ d;}\nvoid thresholds(){for(int it=0;it<650;it++){int n=1+R(7),s=R(n),steps=R(10);vector<E>e;for(int\
    \ j=R(15);j--;)e.emplace_back(R(n),R(n));vector<int>want(n,-1);\n    for(size_t\
    \ k=0;k<=e.size();k++){vector<bool>at(n);at[s]=true;for(int j=0;j<steps;j++){vector<bool>b(n);for(size_t\
    \ i=0;i<k;i++)if(at[e[i].first])b[e[i].second]=true;at.swap(b);}for(int v=0;v<n;v++)if(at[v]&&want[v]<0)want[v]=int(k);}\n\
    \    ck(ExactLengthRoadOpeningThresholds::first(n,e,s,steps)==want);}}\nvoid outage(){for(int\
    \ it=0;it<550;it++){int cities=R(7),plants=1+R(3),n=cities+plants;vector<E>e;for(int\
    \ j=R(14);j--;)e.emplace_back(R(n),R(n));vector<int>rem(e.size());iota(rem.begin(),rem.end(),0);shuffle(rem.begin(),rem.end(),rng);rem.resize(R(int(rem.size())+1));vector<bool>off(e.size());vector<int>w;\n\
    \    for(int j:rem){off[j]=true;vector<bool>at(n);for(int v=cities;v<n;v++)at[v]=true;for(int\
    \ k=0;k<n;k++)for(size_t i=0;i<e.size();i++)if(!off[i]){auto[a,b]=e[i];if(at[a]||at[b])at[a]=at[b]=true;}w.push_back(count(at.begin(),at.begin()+cities,true));}\n\
    \    ck(PoweredCitiesAfterLineRetirements::counts(cities,plants,e,rem)==w);}}\n\
    void middle(){for(int it=0;it<520;it++){int n=3+R(6);vector<E>e;vector<vector<int>>g(n);for(int\
    \ i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}\n\
    \    vector<int>v(n);iota(v.begin(),v.end(),0);shuffle(v.begin(),v.end(),rng);auto\
    \ go=[&](auto&&self,int u,int mask)->bool{if(u==v[2])return mask>>v[1]&1;for(int\
    \ w:g[u])if(!(mask>>w&1)&&self(self,w,mask|(1<<w)))return true;return false;};\n\
    \    ck(SimpleTripViaOneRequiredStation::exists(n,e,v[0],v[1],v[2])==go(go,v[0],1<<v[0]));}}\n\
    void edits(){for(int it=0;it<165;it++){int n=1+R(5);vector<E>pairs;M a(n,vector<int>(n)),b=a;vector<vector<uint32_t>>cost(n,vector<uint32_t>(n));\n\
    \    for(int i=0;i<n;i++)for(int j=0;j<i;j++){pairs.emplace_back(i,j);a[i][j]=a[j][i]=R(2);b[i][j]=b[j][i]=R(2);cost[i][j]=cost[j][i]=R(10);}\n\
    \    auto z=WeightedNetworkRelabelingEdits::solve(a,b,cost);M got=b;uint64_t used=0;for(auto[i,j]:z.edits){used+=cost[i][j];got[i][j]^=1;got[j][i]^=1;}ck(used==z.cost);for(auto[i,j]:pairs)ck(got[z.mapping[i]][z.mapping[j]]==a[i][j]);\n\
    \    vector<int>p(n);iota(p.begin(),p.end(),0);vector<bool>images(1u<<pairs.size());do{unsigned\
    \ mask=0;for(size_t j=0;j<pairs.size();j++){auto[u,v]=pairs[j];mask|=unsigned(a[p[u]][p[v]])<<j;}images[mask]=true;}while(next_permutation(p.begin(),p.end()));\n\
    \    unsigned original=0;for(size_t j=0;j<pairs.size();j++)original|=unsigned(b[pairs[j].first][pairs[j].second])<<j;\n\
    \    unsigned best=inf;for(size_t mask=0;mask<images.size();mask++)if(images[mask]){unsigned\
    \ c=0;for(size_t j=0;j<pairs.size();j++)if((mask^original)>>j&1)c+=cost[pairs[j].first][pairs[j].second];best=min(best,c);}ck(z.cost==best);}}\n\
    void plotting(){using A=OrientedSegmentPlotterTour;for(int it=0;it<125;it++){int\
    \ n=R(6),s=1+R(3),d=1+R(5);auto point=[](){return A::Point{R(12),R(12)};};auto\
    \ start=point();vector<A::Segment>a(n);for(auto&x:a)x={point(),point()};\n   \
    \ auto len=[](A::Point x,A::Point y){return hypotl(x.first-y.first,x.second-y.second);};vector<int>ord(n);iota(ord.begin(),ord.end(),0);long\
    \ double best=1e20L;\n    do{for(int mask=0;mask<(1<<n);mask++){long double time=0;auto\
    \ at=start;for(int j:ord){auto[x,y]=a[j];if(mask>>j&1)swap(x,y);time+=len(at,x)/s+len(x,y)/d;at=y;}best=min(best,time);}}while(next_permutation(ord.begin(),ord.end()));\n\
    \    ck(abs(best-A::minimum(start,a,s,d))<1e-10L);}}\nvoid groups(){for(int it=0;it<380;it++){int\
    \ cap=1+R(12);IncrementalClosestCityGroupMerges q(cap);vector<E>p;vector<int>id;\n\
    \    for(int step=0;step<40;step++){int n=int(p.size());if(n<cap&&(!n||R(3)==0)){int\
    \ x=R(11)-5,y=R(11)-5;ck(q.add(x,y)==n);p.emplace_back(x,y);id.push_back(n);continue;}\n\
    \        if(R(2)){int a=R(n),b=R(n);ck(q.same(a,b)==(id[a]==id[b]));continue;}\n\
    \        int best=inf;vector<E>pairs;for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(id[i]!=id[j]){int\
    \ d=abs(p[i].first-p[j].first)+abs(p[i].second-p[j].second);if(d<best){best=d;pairs.clear();}if(d==best)pairs.emplace_back(i,j);}\n\
    \        for(auto[u,v]:pairs){int old=id[u],target=id[v];for(int& x:id)if(x==old)x=target;}\n\
    \        auto z=q.join_nearest();ck(z?*z==best:best==inf);}}}\nvoid trees(){for(int\
    \ it=0;it<550;it++){int n=1+R(15),k=1+R(n+1),s=R(n);vector<int>p(n,-1);M d(n,vector<int>(n,inf));vector<bool>leaf(n,true);for(int\
    \ i=0;i<n;i++){d[i][i]=0;if(i){p[i]=R(i);leaf[p[i]]=false;d[i][p[i]]=d[p[i]][i]=1;}}d=floyd(d);M\
    \ hop(n,vector<int>(n,inf));for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i==j)hop[i][j]=0;else\
    \ if(d[i][j]==k)hop[i][j]=1;hop=floyd(hop);\n    auto z=RepeatedExactTreeJumpDistances::minimum(p,s,k);for(int\
    \ i=0;i<n;i++)ck(z[i]==(hop[s][i]==inf?-1:hop[s][i]));auto range=MinimumWidthLeafSubtreeIntervals::assign(p);int\
    \ w=count(leaf.begin(),leaf.end(),true);\n    for(int i=0;i<n;i++){auto[a,b]=range[i];ck(a>=1&&a<=b&&b<=w);for(int\
    \ j=0;j<i;j++){int v=i;while(v>=0&&v!=j)v=p[v];auto[c,f]=range[j];if(v==j)ck(c<=a&&b<=f);else\
    \ ck(b<c||f<a);}}\n}}\nvoid network(){using A=IncrementalAirportTripDistanceSum;for(int\
    \ it=0;it<370;it++){int n=1+R(8),fare=R(9);vector<A::Road>e;vector<int>h;A a(n,e,h,fare);for(int\
    \ j=0;j<19;j++){int u=R(n),v=R(n);if(R(3)==0){a.airport(u);h.push_back(u);}else{int\
    \ w=R(15);a.road(u,v,w);e.push_back({u,v,unsigned(w)});}\n    M d(n,vector<int>(n,inf));for(int\
    \ i=0;i<n;i++)d[i][i]=0;for(auto[x,y,w]:e)d[x][y]=d[y][x]=min(d[x][y],int(w));for(int\
    \ x:h)for(int y:h)if(x!=y)d[x][y]=min(d[x][y],fare);d=floyd(d);uint64_t sum=0;for(auto&row:d)for(int\
    \ x:row)if(x!=inf)sum+=x;ck(a.sum()==sum);}}}\nvoid slalom(){using A=FastestSlalomEquipment;for(int\
    \ it=0;it<550;it++){int n=1+R(6),width=R(5),vh=R(6),h=-8;vector<A::Gate>g;for(int\
    \ j=0;j<n;j++){h+=1+R(4);g.push_back({R(13)-6,h});}\n    vector<int>skis;for(int\
    \ j=R(7);j--;)skis.push_back(1+R(7));int best=-1;\n    for(int k:skis){vector<int>prev;for(int\
    \ x=g[0].left*k;x<=(g[0].left+width)*k;x++)prev.push_back(x);\n        for(int\
    \ j=1;j<n;j++){vector<int>next;for(int x=g[j].left*k;x<=(g[j].left+width)*k;x++){for(int\
    \ y:prev)if(abs(x-y)<=vh*(g[j].height-g[j-1].height)){next.push_back(x);break;}}prev.swap(next);}if(!prev.empty())best=max(best,k);}\n\
    \    ck(A::choose(g,width,vh,skis).value_or(-1)==best);}}\nint main(){thresholds();outage();middle();edits();plotting();groups();trees();network();slalom();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/ExactLengthRoadOpeningThresholds.hpp\"\n#include\
    \ \"daily/algorithm/PoweredCitiesAfterLineRetirements.hpp\"\n#include \"daily/algorithm/SimpleTripViaOneRequiredStation.hpp\"\
    \n#include \"daily/algorithm/WeightedNetworkRelabelingEdits.hpp\"\n#include \"\
    daily/algorithm/OrientedSegmentPlotterTour.hpp\"\n#include \"daily/algorithm/IncrementalClosestCityGroupMerges.hpp\"\
    \n#include \"daily/algorithm/RepeatedExactTreeJumpDistances.hpp\"\n#include \"\
    daily/algorithm/IncrementalAirportTripDistanceSum.hpp\"\n#include \"daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp\"\
    \n#include \"daily/algorithm/FastestSlalomEquipment.hpp\"\n#include <iostream>\n\
    #include <cassert>\n#include <random>\n#include <numeric>\n#include <bit>\nusing\
    \ namespace std;using namespace eez::daily;int checks=0;void ck(bool b){++checks;assert(b);}\n\
    mt19937 rng(86111);int R(int n){return int(rng()%n);}using E=pair<int,int>;using\
    \ M=vector<vector<int>>;const int inf=100000;\nM floyd(M d){int n=int(d.size());for(int\
    \ k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return\
    \ d;}\nvoid thresholds(){for(int it=0;it<650;it++){int n=1+R(7),s=R(n),steps=R(10);vector<E>e;for(int\
    \ j=R(15);j--;)e.emplace_back(R(n),R(n));vector<int>want(n,-1);\n    for(size_t\
    \ k=0;k<=e.size();k++){vector<bool>at(n);at[s]=true;for(int j=0;j<steps;j++){vector<bool>b(n);for(size_t\
    \ i=0;i<k;i++)if(at[e[i].first])b[e[i].second]=true;at.swap(b);}for(int v=0;v<n;v++)if(at[v]&&want[v]<0)want[v]=int(k);}\n\
    \    ck(ExactLengthRoadOpeningThresholds::first(n,e,s,steps)==want);}}\nvoid outage(){for(int\
    \ it=0;it<550;it++){int cities=R(7),plants=1+R(3),n=cities+plants;vector<E>e;for(int\
    \ j=R(14);j--;)e.emplace_back(R(n),R(n));vector<int>rem(e.size());iota(rem.begin(),rem.end(),0);shuffle(rem.begin(),rem.end(),rng);rem.resize(R(int(rem.size())+1));vector<bool>off(e.size());vector<int>w;\n\
    \    for(int j:rem){off[j]=true;vector<bool>at(n);for(int v=cities;v<n;v++)at[v]=true;for(int\
    \ k=0;k<n;k++)for(size_t i=0;i<e.size();i++)if(!off[i]){auto[a,b]=e[i];if(at[a]||at[b])at[a]=at[b]=true;}w.push_back(count(at.begin(),at.begin()+cities,true));}\n\
    \    ck(PoweredCitiesAfterLineRetirements::counts(cities,plants,e,rem)==w);}}\n\
    void middle(){for(int it=0;it<520;it++){int n=3+R(6);vector<E>e;vector<vector<int>>g(n);for(int\
    \ i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}\n\
    \    vector<int>v(n);iota(v.begin(),v.end(),0);shuffle(v.begin(),v.end(),rng);auto\
    \ go=[&](auto&&self,int u,int mask)->bool{if(u==v[2])return mask>>v[1]&1;for(int\
    \ w:g[u])if(!(mask>>w&1)&&self(self,w,mask|(1<<w)))return true;return false;};\n\
    \    ck(SimpleTripViaOneRequiredStation::exists(n,e,v[0],v[1],v[2])==go(go,v[0],1<<v[0]));}}\n\
    void edits(){for(int it=0;it<165;it++){int n=1+R(5);vector<E>pairs;M a(n,vector<int>(n)),b=a;vector<vector<uint32_t>>cost(n,vector<uint32_t>(n));\n\
    \    for(int i=0;i<n;i++)for(int j=0;j<i;j++){pairs.emplace_back(i,j);a[i][j]=a[j][i]=R(2);b[i][j]=b[j][i]=R(2);cost[i][j]=cost[j][i]=R(10);}\n\
    \    auto z=WeightedNetworkRelabelingEdits::solve(a,b,cost);M got=b;uint64_t used=0;for(auto[i,j]:z.edits){used+=cost[i][j];got[i][j]^=1;got[j][i]^=1;}ck(used==z.cost);for(auto[i,j]:pairs)ck(got[z.mapping[i]][z.mapping[j]]==a[i][j]);\n\
    \    vector<int>p(n);iota(p.begin(),p.end(),0);vector<bool>images(1u<<pairs.size());do{unsigned\
    \ mask=0;for(size_t j=0;j<pairs.size();j++){auto[u,v]=pairs[j];mask|=unsigned(a[p[u]][p[v]])<<j;}images[mask]=true;}while(next_permutation(p.begin(),p.end()));\n\
    \    unsigned original=0;for(size_t j=0;j<pairs.size();j++)original|=unsigned(b[pairs[j].first][pairs[j].second])<<j;\n\
    \    unsigned best=inf;for(size_t mask=0;mask<images.size();mask++)if(images[mask]){unsigned\
    \ c=0;for(size_t j=0;j<pairs.size();j++)if((mask^original)>>j&1)c+=cost[pairs[j].first][pairs[j].second];best=min(best,c);}ck(z.cost==best);}}\n\
    void plotting(){using A=OrientedSegmentPlotterTour;for(int it=0;it<125;it++){int\
    \ n=R(6),s=1+R(3),d=1+R(5);auto point=[](){return A::Point{R(12),R(12)};};auto\
    \ start=point();vector<A::Segment>a(n);for(auto&x:a)x={point(),point()};\n   \
    \ auto len=[](A::Point x,A::Point y){return hypotl(x.first-y.first,x.second-y.second);};vector<int>ord(n);iota(ord.begin(),ord.end(),0);long\
    \ double best=1e20L;\n    do{for(int mask=0;mask<(1<<n);mask++){long double time=0;auto\
    \ at=start;for(int j:ord){auto[x,y]=a[j];if(mask>>j&1)swap(x,y);time+=len(at,x)/s+len(x,y)/d;at=y;}best=min(best,time);}}while(next_permutation(ord.begin(),ord.end()));\n\
    \    ck(abs(best-A::minimum(start,a,s,d))<1e-10L);}}\nvoid groups(){for(int it=0;it<380;it++){int\
    \ cap=1+R(12);IncrementalClosestCityGroupMerges q(cap);vector<E>p;vector<int>id;\n\
    \    for(int step=0;step<40;step++){int n=int(p.size());if(n<cap&&(!n||R(3)==0)){int\
    \ x=R(11)-5,y=R(11)-5;ck(q.add(x,y)==n);p.emplace_back(x,y);id.push_back(n);continue;}\n\
    \        if(R(2)){int a=R(n),b=R(n);ck(q.same(a,b)==(id[a]==id[b]));continue;}\n\
    \        int best=inf;vector<E>pairs;for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(id[i]!=id[j]){int\
    \ d=abs(p[i].first-p[j].first)+abs(p[i].second-p[j].second);if(d<best){best=d;pairs.clear();}if(d==best)pairs.emplace_back(i,j);}\n\
    \        for(auto[u,v]:pairs){int old=id[u],target=id[v];for(int& x:id)if(x==old)x=target;}\n\
    \        auto z=q.join_nearest();ck(z?*z==best:best==inf);}}}\nvoid trees(){for(int\
    \ it=0;it<550;it++){int n=1+R(15),k=1+R(n+1),s=R(n);vector<int>p(n,-1);M d(n,vector<int>(n,inf));vector<bool>leaf(n,true);for(int\
    \ i=0;i<n;i++){d[i][i]=0;if(i){p[i]=R(i);leaf[p[i]]=false;d[i][p[i]]=d[p[i]][i]=1;}}d=floyd(d);M\
    \ hop(n,vector<int>(n,inf));for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i==j)hop[i][j]=0;else\
    \ if(d[i][j]==k)hop[i][j]=1;hop=floyd(hop);\n    auto z=RepeatedExactTreeJumpDistances::minimum(p,s,k);for(int\
    \ i=0;i<n;i++)ck(z[i]==(hop[s][i]==inf?-1:hop[s][i]));auto range=MinimumWidthLeafSubtreeIntervals::assign(p);int\
    \ w=count(leaf.begin(),leaf.end(),true);\n    for(int i=0;i<n;i++){auto[a,b]=range[i];ck(a>=1&&a<=b&&b<=w);for(int\
    \ j=0;j<i;j++){int v=i;while(v>=0&&v!=j)v=p[v];auto[c,f]=range[j];if(v==j)ck(c<=a&&b<=f);else\
    \ ck(b<c||f<a);}}\n}}\nvoid network(){using A=IncrementalAirportTripDistanceSum;for(int\
    \ it=0;it<370;it++){int n=1+R(8),fare=R(9);vector<A::Road>e;vector<int>h;A a(n,e,h,fare);for(int\
    \ j=0;j<19;j++){int u=R(n),v=R(n);if(R(3)==0){a.airport(u);h.push_back(u);}else{int\
    \ w=R(15);a.road(u,v,w);e.push_back({u,v,unsigned(w)});}\n    M d(n,vector<int>(n,inf));for(int\
    \ i=0;i<n;i++)d[i][i]=0;for(auto[x,y,w]:e)d[x][y]=d[y][x]=min(d[x][y],int(w));for(int\
    \ x:h)for(int y:h)if(x!=y)d[x][y]=min(d[x][y],fare);d=floyd(d);uint64_t sum=0;for(auto&row:d)for(int\
    \ x:row)if(x!=inf)sum+=x;ck(a.sum()==sum);}}}\nvoid slalom(){using A=FastestSlalomEquipment;for(int\
    \ it=0;it<550;it++){int n=1+R(6),width=R(5),vh=R(6),h=-8;vector<A::Gate>g;for(int\
    \ j=0;j<n;j++){h+=1+R(4);g.push_back({R(13)-6,h});}\n    vector<int>skis;for(int\
    \ j=R(7);j--;)skis.push_back(1+R(7));int best=-1;\n    for(int k:skis){vector<int>prev;for(int\
    \ x=g[0].left*k;x<=(g[0].left+width)*k;x++)prev.push_back(x);\n        for(int\
    \ j=1;j<n;j++){vector<int>next;for(int x=g[j].left*k;x<=(g[j].left+width)*k;x++){for(int\
    \ y:prev)if(abs(x-y)<=vh*(g[j].height-g[j-1].height)){next.push_back(x);break;}}prev.swap(next);}if(!prev.empty())best=max(best,k);}\n\
    \    ck(A::choose(g,width,vh,skis).value_or(-1)==best);}}\nint main(){thresholds();outage();middle();edits();plotting();groups();trees();network();slalom();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/SimpleTripViaOneRequiredStation.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/WeightedNetworkRelabelingEdits.hpp
  - daily/algorithm/OrientedSegmentPlotterTour.hpp
  - daily/algorithm/IncrementalClosestCityGroupMerges.hpp
  - daily/algorithm/RepeatedExactTreeJumpDistances.hpp
  - daily/algorithm/IncrementalAirportTripDistanceSum.hpp
  - daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/FastestSlalomEquipment.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_43.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_43.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_43.cpp
- /library/tests/sequence_transport/batch2_43.cpp.html
title: tests/sequence_transport/batch2_43.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DestinationDecreasingWalks.hpp
    title: "\u76EE\u7684\u5730\u307E\u3067\u306E\u6700\u77ED\u8DDD\u96E2\u304C\u6BCE\
      \u56DE\u7E2E\u3080\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DirectedArcClosureDetours.hpp
    title: "\u6709\u5411\u9053\u8DEF\u3092\u54041\u672C\u9589\u9396\u3057\u305F\u3068\
      \u304D\u306E\u4EE3\u66FF\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/DownhillEnjoymentTrip.hpp
    title: "\u4E0A\u6607\u3068\u4E0B\u964D\u306E\u8FBA\u8A55\u4FA1\u304C\u7570\u306A\
      \u308B\u30B0\u30E9\u30D5\u3067\u6700\u5927\u5F97\u70B9\u306E\u7D42\u70B9\u3092\
      \u9078\u629E"
  - icon: ':warning:'
    path: daily/algorithm/ExactNearestBeaconPaint.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3078\u306E\u6700\u8FD1\u508D\u8DDD\
      \u96E2\u304C\u6307\u5B9A\u5024\u3068\u306A\u308B\u9ED2\u9802\u70B9\u96C6\u5408\
      \u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/ForestDegreeRoadCompletion.hpp
    title: "\u65E2\u5B58\u68EE\u6797\u3092\u6307\u5B9A\u6B21\u6570\u5217\u306E\u6728\
      \u306B\u88DC\u5B8C\u3059\u308B\u8FBA\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/FullTankRefuelHops.hpp
    title: "\u6307\u5B9A\u8DDD\u96E2\u4EE5\u5185\u306E\u6B69\u9053\u3092\u4E00\u9077\
      \u79FB\u3068\u3059\u308B\u30B0\u30E9\u30D5\u6700\u77ED\u9077\u79FB\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ResidueFareNetwork.hpp
    title: "\u91CD\u307F (A_i+B_j) mod M \u306E\u5B8C\u5168\u6709\u5411\u30B0\u30E9\
      \u30D5\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RestartDieRoad.hpp
    title: "\u6307\u5B9A\u4F4D\u7F6E\u30670\u306B\u623B\u308B\u4E00\u69D8\u6B63\u6574\
      \u6570\u52A0\u7B97\u306E\u95BE\u5024\u5230\u9054\u671F\u5F85\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SubdividedRoadBudget.hpp
    title: "\u8FBA\u3054\u3068\u306E\u5206\u5272\u70B9\u6570\u304C\u5927\u304D\u3044\
      \u30B0\u30E9\u30D5\u306E\u6B69\u6570\u5236\u9650\u5185\u5230\u9054\u9802\u70B9\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/TargetShortestRoadSigns.hpp
    title: "\u91CD\u307F\u672A\u5B9A\u8FBA\u306B\u6574\u6570\u91CD\u307F\u3092\u5272\
      \u308A\u5F53\u3066\u3066\u6307\u5B9A\u6700\u77ED\u8DDD\u96E2\u3092\u5B9F\u73FE\
      \u3059\u308B\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SubdividedRoadBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubdividedRoadBudget.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SubdividedRoadBudget.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct SubdividedRoad {int u,v;std::uint32_t stops;};\ninline std::uint64_t\
    \ subdivided_road_budget(int n,std::span<const SubdividedRoad> roads,int s,std::uint64_t\
    \ budget){\n    using namespace transport_detail;check(s>=0&&s<n);size(roads.size());\n\
    \    std::vector<std::vector<std::pair<int,U>>> adj(n);\n    for(auto [u,v,k]:roads){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].emplace_back(v,U(k)+1);adj[v].emplace_back(u,U(k)+1);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();using P=std::pair<U,int>;\n\
    \    std::priority_queue<P,std::vector<P>,std::greater<>> q;std::vector<U>d(n,inf);d[s]=0;q.emplace(0,s);\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;\n     \
    \   for(auto [v,w]:adj[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}\n    U count=0;for(U\
    \ x:d)count+=x!=inf&&x<=budget;\n    for(auto [u,v,k]:roads){\n        auto reach=[&](int\
    \ i)->U{return d[i]!=inf&&d[i]<=budget?std::min<U>(k,budget-d[i]):0;};\n     \
    \   count+=std::min<U>(k,reach(u)+reach(v));\n    }return count;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DestinationDecreasingWalks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DestinationDecreasingWalks.hpp.html\n\
    #line 5 \"daily/algorithm/DestinationDecreasingWalks.hpp\"\n#include <numeric>\n\
    #line 8 \"daily/algorithm/DestinationDecreasingWalks.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DistanceWalkRoad{int u,v;std::uint32_t w;};\ninline std::uint32_t\
    \ destination_decreasing_walks(int n,std::span<const DistanceWalkRoad> roads,int\
    \ s,int t,std::uint32_t mod){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&mod>0);\n\
    \    std::vector<std::vector<std::pair<int,std::uint32_t>>> g(n);\n    for(auto\
    \ [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n&&w>0);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>>\
    \ q;\n    std::vector<U>d(n,std::numeric_limits<U>::max());d[t]=0;q.emplace(0,t);std::vector<int>\
    \ order;\n    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;order.push_back(u);\n\
    \        for(auto [v,w]:g[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}\n    std::vector<std::uint32_t>\
    \ ways(n);ways[t]=1%mod;\n    for(int u:order)for(auto [v,w]:g[u]){(void)w;if(d[v]<d[u])ways[u]=(U(ways[u])+ways[v])%mod;}\n\
    \    return ways[s];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExactNearestBeaconPaint.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactNearestBeaconPaint.hpp.html\n\
    #line 4 \"daily/algorithm/ExactNearestBeaconPaint.hpp\"\n#include <optional>\n\
    #line 7 \"daily/algorithm/ExactNearestBeaconPaint.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> exact_nearest_beacons(int n,std::span<const\
    \ std::pair<int,int>> roads,\n                                   std::span<const\
    \ std::pair<int,int>> requirements){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);\n\
    \    for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    auto bfs=[&](const std::vector<int>& seeds){std::vector<int>d(n,-1);std::queue<int>q;\n\
    \        for(int s:seeds){q.push(s);d[s]=0;}\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}\n        return d;};\n    std::vector<int>\
    \ black(n,1),seeds;\n    for(auto [s,k]:requirements){check(s>=0&&s<n&&k>=0);auto\
    \ d=bfs({s});\n        for(int i=0;i<n;++i)if(d[i]>=0&&d[i]<k)black[i]=0;}\n \
    \   for(int i=0;i<n;++i)if(black[i])seeds.push_back(i);\n    if(seeds.empty())return\
    \ {};\n    auto nearest=bfs(seeds);for(auto [s,k]:requirements)if(nearest[s]!=k)return\
    \ {};\n    return black;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ResidueFareNetwork.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueFareNetwork.hpp.html\n\
    #line 7 \"daily/algorithm/ResidueFareNetwork.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> residue_fares(std::span<const std::uint32_t>a,std::span<const\
    \ std::uint32_t>b,std::uint32_t mod,int source){\n    using namespace transport_detail;int\
    \ n=size(a.size());check(a.size()==b.size()&&mod>0&&source>=0&&source<n);\n  \
    \  std::vector<U>x;for(int i=0;i<n;++i){x.push_back((U(mod)-a[i]%mod)%mod);x.push_back(b[i]%mod);}\n\
    \    std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    int h=size(x.size());check(n<=std::numeric_limits<int>::max()-h);\n    std::vector<std::vector<std::pair<int,U>>>\
    \ g(n+h);\n    auto id=[&](U v){return n+static_cast<int>(std::lower_bound(x.begin(),x.end(),v)-x.begin());};\n\
    \    for(int i=0;i<n;++i){g[i].push_back({id((U(mod)-a[i]%mod)%mod),0});g[id(b[i]%mod)].push_back({i,0});}\n\
    \    for(int i=0;i<h;++i){int j=(i+1==h?0:i+1);g[n+i].push_back({n+j,(i+1==h?U(mod):0)+x[j]-x[i]});}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<U>d(n+h,std::numeric_limits<U>::max());d[source]=0;q.emplace(0,source);\n\
    \    while(!q.empty()){auto [v,u]=q.top();q.pop();if(v!=d[u])continue;\n     \
    \   for(auto [w,c]:g[u])if(v+c<d[w]){d[w]=v+c;q.emplace(d[w],w);}}\n    d.resize(n);return\
    \ d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TargetShortestRoadSigns.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetShortestRoadSigns.hpp.html\n\
    #line 8 \"daily/algorithm/TargetShortestRoadSigns.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AdjustableRoad { int u,v; std::uint32_t fare; };\ninline std::optional<std::vector<std::uint64_t>>\
    \ fit_shortest_road_length(int n,std::span<const AdjustableRoad>roads,int s,int\
    \ t,std::uint32_t target){\n    using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);\n\
    \    int m=size(roads.size());U high=U(target)+1;std::vector<U>w;std::vector<std::vector<std::pair<int,int>>>g(n);\n\
    \    for(int i=0;i<m;++i){auto [u,v,c]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,i});g[v].push_back({u,i});w.push_back(c?U(c):high);}\n\
    \    auto dist=[&](){using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \        std::vector<U>d(n,high);d[s]=0;q.emplace(0,s);while(!q.empty()){auto\
    \ [v,u]=q.top();q.pop();\n            if(v!=d[u])continue;\n            if(u==t)break;\n\
    \            for(auto [z,id]:g[u])if(v+w[id]<d[z]){d[z]=v+w[id];q.emplace(d[z],z);}}\n\
    \        return d[t];};\n    auto first=dist();if(first<target)return {};if(first==target)return\
    \ w;\n    for(int i=0;i<m;++i)if(!roads[i].fare){w[i]=1;auto d=dist();if(d<=target){w[i]+=U(target)-d;return\
    \ w;}}\n    return {};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ForestDegreeRoadCompletion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForestDegreeRoadCompletion.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 7 \"daily/algorithm/ForestDegreeRoadCompletion.hpp\"\
    \n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ complete_road_forest(std::span<const int> degree,std::span<const std::pair<int,int>>\
    \ roads){\n    using namespace transport_detail;int n=size(degree.size());check(n>0);\n\
    \    std::vector<int>d(degree.begin(),degree.end());std::int64_t sum=0;\n    for(int\
    \ x:d){check(x>=0);sum+=x;}\n    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);\n\
    \    if(sum!=2LL*(n-1)||roads.size()>std::size_t(n-1))return {};\n    UnionFind\
    \ uf(n);for(auto [u,v]:roads){if(!uf.merge(u,v)||--d[u]<0||--d[v]<0)return {};}\n\
    \    std::vector<std::pair<int,int>> ans;if(uf.component_count()==1)return ans;\n\
    \    std::vector<std::vector<int>>stubs(n);for(int v=0;v<n;++v)stubs[uf.leader(v)].insert(stubs[uf.leader(v)].end(),d[v],v);\n\
    \    std::vector<int> one,many;for(int i=0;i<n;++i)if(uf.leader(i)==i){\n    \
    \    if(stubs[i].empty())return {};\n        (stubs[i].size()==1?one:many).push_back(i);}\n\
    \    auto take=[&](int i){int v=stubs[i].back();stubs[i].pop_back();return v;};\n\
    \    while(!many.empty()){int u=one.back(),v=many.back();one.pop_back();ans.emplace_back(take(u),take(v));\n\
    \        if(stubs[v].size()==1){many.pop_back();one.push_back(v);}}\n    ans.emplace_back(take(one[0]),take(one[1]));return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DownhillEnjoymentTrip.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillEnjoymentTrip.hpp.html\n\
    #line 7 \"daily/algorithm/DownhillEnjoymentTrip.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,int> best_downhill_trip(std::span<const std::int32_t>\
    \ h,std::span<const std::pair<int,int>> roads,int start){\n    using namespace\
    \ transport_detail;int n=size(h.size());check(start>=0&&start<n);\n    std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    using I=std::int64_t;using P=std::pair<I,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<I>d(n,std::numeric_limits<I>::max());d[start]=0;q.emplace(0,start);\n\
    \    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;for(int\
    \ v:g[u]){I step=std::max<I>(0,I(h[v])-h[u]);\n        if(x+step<d[v]){d[v]=x+step;q.emplace(d[v],v);}}}\n\
    \    P ans{0,start};for(int v=0;v<n;++v)if(d[v]!=std::numeric_limits<I>::max()){\n\
    \        I score=I(h[start])-h[v]-d[v];if(score>ans.first||(score==ans.first&&v<ans.second))ans={score,v};}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DirectedArcClosureDetours.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedArcClosureDetours.hpp.html\n\
    #line 6 \"daily/algorithm/DirectedArcClosureDetours.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> directed_arc_detours(int n,std::span<const std::pair<int,int>>\
    \ arcs,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int\
    \ m=size(arcs.size());\n    std::vector<std::vector<int>> g(n);for(int i=0;i<m;++i){auto\
    \ [u,v]=arcs[i];check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(i);}\n    std::vector<int>via(n,-1);\n\
    \    auto bfs=[&](int ban){std::vector<int>d(n,-1);std::queue<int>q;d[s]=0;q.push(s);\n\
    \        while(!q.empty()){int u=q.front();q.pop();if(u==t)break;\n          \
    \  for(int i:g[u]){int v=arcs[i].second;if(i!=ban&&d[v]<0){d[v]=d[u]+1;if(ban==-1)via[v]=i;q.push(v);}}}return\
    \ d[t];};\n    int original=bfs(-1);std::vector<int>ans(m,original);\n    if(original>=0)for(int\
    \ v=t;v!=s;v=arcs[via[v]].first)ans[via[v]]=bfs(via[v]);\n    return ans;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/RestartDieRoad.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/RestartDieRoad.hpp.html\n\
    #line 5 \"daily/algorithm/RestartDieRoad.hpp\"\n#include <cmath>\n#include <array>\n\
    \nnamespace eez::daily {\ninline std::optional<long double> restart_die_road(std::span<const\
    \ int> trap,int faces){\n    using namespace transport_detail;int n=size(trap.size());check(faces>0);bits(trap);\n\
    \    if(!n)return 0.L;\n    check(trap[0]==0);int run=0;for(int x:trap){run=x?run+1:0;if(run>=faces)return\
    \ {};}\n    using P=std::array<long double,2>;struct Node{P x,sum;};std::vector<Node>\
    \ in,out;\n    auto total=[](const auto& stack){return stack.empty()?P{}:stack.back().sum;};\n\
    \    auto push=[&](auto& stack,P x){P y=total(stack);stack.push_back({x,{x[0]+y[0],x[1]+y[1]}});};\n\
    \    auto pop=[&](){if(out.empty())while(!in.empty()){P x=in.back().x;in.pop_back();push(out,x);}out.pop_back();};\n\
    \    P cur{};for(int i=n-1;i>=0;--i){int avail=std::min(faces,n-1-i);P a=total(in),b=total(out);\n\
    \        cur=trap[i]?P{}:P{1+(a[0]+b[0])/faces,(a[1]+b[1]+(faces-avail))/faces};\n\
    \        if(avail==faces)pop();\n        push(in,cur);}\n    long double answer=cur[0]/cur[1];if(!std::isfinite(answer))throw\
    \ std::overflow_error(\"finite expected length outside numeric range\");\n   \
    \ return answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FullTankRefuelHops.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FullTankRefuelHops.hpp.html\n\
    #line 5 \"daily/algorithm/FullTankRefuelHops.hpp\"\n\nnamespace eez::daily {\n\
    struct TankRoad{int u,v;std::uint32_t liters;};\ninline std::vector<std::vector<int>>\
    \ full_tank_refuels(int n,std::span<const TankRoad>roads,std::uint32_t capacity){\n\
    \    using namespace transport_detail;check(n>=0);U inf=U(capacity)+1;\n    std::vector<std::vector<U>>d(n,std::vector<U>(n,inf));for(int\
    \ u=0;u<n;++u)d[u][u]=0;\n    for(auto [u,v,c]:roads){check(u>=0&&u<n&&v>=0&&v<n);d[u][v]=d[v][u]=std::min<U>(d[u][v],c);}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]<inf)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \    std::vector<std::vector<int>>ans(n,std::vector<int>(n,-1));for(int s=0;s<n;++s){std::queue<int>q;q.push(s);auto&\
    \ a=ans[s];a[s]=0;\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v=0;v<n;++v)if(a[v]==-1&&d[u][v]<inf){a[v]=a[u]+1;q.push(v);}}\n        for(int&\
    \ x:a)if(x>0)--x;}\n    return ans;\n}\n} // namespace eez::daily\n#line 11 \"\
    tests/sequence_transport/batch2_03.cpp\"\n#include <bit>\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <tuple>\n#include <set>\nusing\
    \ namespace std;\nusing namespace eez::daily;\nusing E=pair<int,int>;\nusing V=vector<int>;\n\
    const int inf=1000000;\nvector<V> fw(int n,vector<tuple<int,int,int>> e,bool undir){\n\
    \    vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;\n    for(auto [a,b,w]:e){d[a][b]=min(d[a][b],w);if(undir)d[b][a]=min(d[b][a],w);}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \    return d;\n}\nint main(){\n    mt19937 rng(72031);int checks=0;auto ok=[&](bool\
    \ v){assert(v);++checks;};auto roll=[&](int n){return int(rng()%n);};\n    for(int\
    \ trial=0;trial<1200;++trial){\n        int n=1+roll(7),s=roll(n),t=roll(n),moves=roll(10),mod=1+roll(11);\n\
    \        vector<E>edges;vector<SubdividedRoad>sub;vector<DistanceWalkRoad>weighted;vector<TankRoad>fuels;\n\
    \        vector<tuple<int,int,int>> e,unw,split;\n        int sz=n;\n        for(int\
    \ i=0;i<11;++i){int u=roll(n),v=roll(n),w=1+roll(5),k=roll(4);if(u==v)continue;\n\
    \            edges.emplace_back(u,v);e.emplace_back(u,v,w);unw.emplace_back(u,v,1);\n\
    \            weighted.push_back({u,v,unsigned(w)});fuels.push_back({u,v,unsigned(w)});sub.push_back({u,v,unsigned(k)});\n\
    \            int z=u;for(int j=0;j<k;++j){split.emplace_back(z,sz,1);z=sz++;}\n\
    \            split.emplace_back(z,v,1);}\n        auto dsub=fw(sz,split,true);ok(subdivided_road_budget(n,sub,s,moves)==size_t(count_if(dsub[s].begin(),dsub[s].end(),[&](int\
    \ f){return f<=moves;})));\n        auto d=fw(n,e,true);\n        auto count=[&](auto&&self,int\
    \ u)->int{if(u==t)return 1;int sum=0;for(auto [a,b]:edges){\n            if(b==u)swap(a,b);\n\
    \            if(a==u&&d[b][t]<d[u][t])sum+=self(self,b);}\n            return\
    \ sum;};\n        ok(destination_decreasing_walks(n,weighted,s,t,mod)==unsigned(count(count,s)%mod));\n\
    \        auto hop=fw(n,unw,true);vector<E>req;for(int i=roll(5);i--;){req.emplace_back(roll(n),roll(n));}\n\
    \        auto valid=[&](int mask){if(!mask)return false;for(auto [u,k]:req){int\
    \ best=inf;\n            for(int i=0;i<n;++i)if(mask>>i&1)best=min(best,hop[u][i]);\n\
    \            if(best!=k)return false;}return true;};\n        bool exists=false;for(int\
    \ mask=1;mask<(1<<n);++mask)exists|=valid(mask);\n        auto marked=exact_nearest_beacons(n,edges,req);ok(exists==bool(marked));if(marked){int\
    \ m=0;for(int i=0;i<n;++i)m|=(*marked)[i]<<i;ok(valid(m));}\n        vector<uint32_t>a(n),b(n);for(int\
    \ i=0;i<n;++i){a[i]=rng();b[i]=rng();}\n        vector<tuple<int,int,int>>complete;for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)complete.emplace_back(i,j,(uint64_t(a[i])+b[j])%mod);\n\
    \        auto fares=residue_fares(a,b,mod,s);auto ref=fw(n,complete,false);\n\
    \        for(int i=0;i<n;++i)ok(fares[i]==unsigned(ref[s][i]));\n        vector<int32_t>\
    \ h(n);for(auto& x:h)x=roll(15)-7;vector<tuple<int,int,int>>joy;\n        for(auto\
    \ [u,v]:edges){auto wt=[&](int a0,int b0){int delta=h[b0]-h[a0];return delta>0?2*delta:delta;};joy.emplace_back(u,v,wt(u,v));joy.emplace_back(v,u,wt(v,u));}\n\
    \        auto score=fw(n,joy,false);int who=min_element(score[s].begin(),score[s].end())-score[s].begin();auto\
    \ best=best_downhill_trip(h,edges,s);\n        ok(best.first==-score[s][who]&&best.second==who);\n\
    \        auto detour=directed_arc_detours(n,edges,s,t);\n        for(int i=0;i<int(edges.size());++i){auto\
    \ f=unw;f.erase(f.begin()+i);int distance=fw(n,f,false)[s][t];ok(detour[i]==(distance>=inf?-1:distance));}\n\
    \        int cap=roll(8);auto got=full_tank_refuels(n,fuels,cap);vector<V>state(n,V(cap+1,inf));state[s][cap]=0;\n\
    \        for(int iter=0;iter<n*(cap+1);++iter){bool change=false;\n          \
    \  auto relax=[&](int&x,int y){if(y<x){x=y;change=true;}};\n            for(int\
    \ u=0;u<n;++u)for(int f=0;f<=cap;++f){relax(state[u][cap],state[u][f]+1);\n  \
    \              for(auto [a0,b0,w]:e){if(b0==u)swap(a0,b0);if(a0==u&&f>=w)relax(state[b0][f-w],state[u][f]);}}\n\
    \            if(!change)break;}\n        for(int i=0;i<n;++i){int v=*min_element(state[i].begin(),state[i].end());ok(got[s][i]==(v==inf?-1:v));}\n\
    \    }\n    for(int trial=0;trial<800;++trial){\n        int n=1+roll(5),s=roll(n),t=roll(n),target=roll(7);vector<AdjustableRoad>\
    \ e;int unknown=0;\n        for(int i=0;i<5;++i){int w=(unknown<3&&roll(2)==0)?0:1+roll(8);unknown+=w==0;e.push_back({roll(n),roll(n),unsigned(w)});}\n\
    \        auto calc=[&](const vector<uint64_t>&w){vector<tuple<int,int,int>>x;for(int\
    \ i=0;i<int(e.size());++i)x.emplace_back(e[i].u,e[i].v,w[i]);return fw(n,x,true)[s][t];};\n\
    \        vector<uint64_t>w(e.size());auto search=[&](auto&& self,int i)->bool{if(i==int(e.size()))return\
    \ calc(w)==target;\n            if(e[i].fare){w[i]=e[i].fare;return self(self,i+1);}for(int\
    \ k=1;k<=target+1;++k){w[i]=k;if(self(self,i+1))return true;}return false;};\n\
    \        bool can=search(search,0);auto answer=fit_shortest_road_length(n,e,s,t,target);ok(can==bool(answer));if(answer){ok(calc(*answer)==target);for(int\
    \ i=0;i<int(e.size());++i)ok((*answer)[i]>0&&(!e[i].fare||(*answer)[i]==e[i].fare));}\n\
    \    }\n    for(int trial=0;trial<800;++trial){\n        int n=1+roll(5);vector<E>\
    \ all,e;V degree(n);\n        for(int i=0;i<n;++i)for(int j=0;j<i;++j)all.emplace_back(j,i);\n\
    \        int fixed=all.empty()?0:(roll(1<<all.size())&roll(1<<all.size()));\n\
    \        for(int i=0;i<int(all.size());++i)if(fixed>>i&1)e.push_back(all[i]);\n\
    \        for(int i=0;i<2*(n-1);++i)++degree[roll(n)];\n        auto valid=[&](const\
    \ vector<E>&edges){if(int(edges.size())!=n-1)return false;V got(n);vector<tuple<int,int,int>>x;\n\
    \            for(auto [u,v]:edges){++got[u];++got[v];x.emplace_back(u,v,1);}\n\
    \            auto d=fw(n,x,true);return got==degree&&count(d[0].begin(),d[0].end(),inf)==0;};\n\
    \        bool exists=false;for(int mask=0;mask<(1<<all.size());++mask)if((mask&fixed)==fixed&&std::popcount(unsigned(mask))==n-1){\n\
    \            vector<E>z;for(int i=0;i<int(all.size());++i)if(mask>>i&1)z.push_back(all[i]);if(valid(z)){exists=true;break;}}\n\
    \        auto built=complete_road_forest(degree,e);ok(exists==bool(built));if(built){e.insert(e.end(),built->begin(),built->end());ok(valid(e));}\n\
    \    }\n    for(int n=1;n<=9;++n)for(int mask=0;mask<(1<<(n-1));++mask)for(int\
    \ f=1;f<=n+2;++f){\n        V trap(n);for(int i=1;i<n;++i)trap[i]=(mask>>(i-1))&1;\n\
    \        // Solve the original expectation equations by dense Gaussian elimination,\n\
    \        // not the excursion recurrence used by the implementation.\n       \
    \ vector<vector<long double>>a(n,vector<long double>(n+1));\n        for(int i=0;i<n;++i){a[i][i]=1;if(trap[i]){a[i][0]-=1;continue;}\n\
    \            a[i][n]=1;for(int j=1;j<=f&&i+j<n;++j)a[i][i+j]-=1.L/f;}\n      \
    \  bool sing=false;for(int j=0;j<n;++j){int p=j;for(int k=j+1;k<n;++k)if(abs(a[k][j])>abs(a[p][j]))p=k;\n\
    \            if(abs(a[p][j])<1e-15L){sing=true;break;}swap(a[p],a[j]);long double\
    \ v=a[j][j];for(int k=j;k<=n;++k)a[j][k]/=v;\n            for(int i=0;i<n;++i)if(i!=j){v=a[i][j];for(int\
    \ k=j;k<=n;++k)a[i][k]-=v*a[j][k];}}\n        auto val=restart_die_road(trap,f);ok(sing==!val);if(val)ok(abs(*val-a[0][n])<1e-9L*max(1.L,*val));\n\
    \    }\n    cout<<checks<<\" independent checks\\n\";\n}\n"
  code: "#include \"daily/algorithm/SubdividedRoadBudget.hpp\"\n#include \"daily/algorithm/DestinationDecreasingWalks.hpp\"\
    \n#include \"daily/algorithm/ExactNearestBeaconPaint.hpp\"\n#include \"daily/algorithm/ResidueFareNetwork.hpp\"\
    \n#include \"daily/algorithm/TargetShortestRoadSigns.hpp\"\n#include \"daily/algorithm/ForestDegreeRoadCompletion.hpp\"\
    \n#include \"daily/algorithm/DownhillEnjoymentTrip.hpp\"\n#include \"daily/algorithm/DirectedArcClosureDetours.hpp\"\
    \n#include \"daily/algorithm/RestartDieRoad.hpp\"\n#include \"daily/algorithm/FullTankRefuelHops.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    #include <tuple>\n#include <set>\nusing namespace std;\nusing namespace eez::daily;\n\
    using E=pair<int,int>;\nusing V=vector<int>;\nconst int inf=1000000;\nvector<V>\
    \ fw(int n,vector<tuple<int,int,int>> e,bool undir){\n    vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;\n    for(auto [a,b,w]:e){d[a][b]=min(d[a][b],w);if(undir)d[b][a]=min(d[b][a],w);}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \    return d;\n}\nint main(){\n    mt19937 rng(72031);int checks=0;auto ok=[&](bool\
    \ v){assert(v);++checks;};auto roll=[&](int n){return int(rng()%n);};\n    for(int\
    \ trial=0;trial<1200;++trial){\n        int n=1+roll(7),s=roll(n),t=roll(n),moves=roll(10),mod=1+roll(11);\n\
    \        vector<E>edges;vector<SubdividedRoad>sub;vector<DistanceWalkRoad>weighted;vector<TankRoad>fuels;\n\
    \        vector<tuple<int,int,int>> e,unw,split;\n        int sz=n;\n        for(int\
    \ i=0;i<11;++i){int u=roll(n),v=roll(n),w=1+roll(5),k=roll(4);if(u==v)continue;\n\
    \            edges.emplace_back(u,v);e.emplace_back(u,v,w);unw.emplace_back(u,v,1);\n\
    \            weighted.push_back({u,v,unsigned(w)});fuels.push_back({u,v,unsigned(w)});sub.push_back({u,v,unsigned(k)});\n\
    \            int z=u;for(int j=0;j<k;++j){split.emplace_back(z,sz,1);z=sz++;}\n\
    \            split.emplace_back(z,v,1);}\n        auto dsub=fw(sz,split,true);ok(subdivided_road_budget(n,sub,s,moves)==size_t(count_if(dsub[s].begin(),dsub[s].end(),[&](int\
    \ f){return f<=moves;})));\n        auto d=fw(n,e,true);\n        auto count=[&](auto&&self,int\
    \ u)->int{if(u==t)return 1;int sum=0;for(auto [a,b]:edges){\n            if(b==u)swap(a,b);\n\
    \            if(a==u&&d[b][t]<d[u][t])sum+=self(self,b);}\n            return\
    \ sum;};\n        ok(destination_decreasing_walks(n,weighted,s,t,mod)==unsigned(count(count,s)%mod));\n\
    \        auto hop=fw(n,unw,true);vector<E>req;for(int i=roll(5);i--;){req.emplace_back(roll(n),roll(n));}\n\
    \        auto valid=[&](int mask){if(!mask)return false;for(auto [u,k]:req){int\
    \ best=inf;\n            for(int i=0;i<n;++i)if(mask>>i&1)best=min(best,hop[u][i]);\n\
    \            if(best!=k)return false;}return true;};\n        bool exists=false;for(int\
    \ mask=1;mask<(1<<n);++mask)exists|=valid(mask);\n        auto marked=exact_nearest_beacons(n,edges,req);ok(exists==bool(marked));if(marked){int\
    \ m=0;for(int i=0;i<n;++i)m|=(*marked)[i]<<i;ok(valid(m));}\n        vector<uint32_t>a(n),b(n);for(int\
    \ i=0;i<n;++i){a[i]=rng();b[i]=rng();}\n        vector<tuple<int,int,int>>complete;for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)complete.emplace_back(i,j,(uint64_t(a[i])+b[j])%mod);\n\
    \        auto fares=residue_fares(a,b,mod,s);auto ref=fw(n,complete,false);\n\
    \        for(int i=0;i<n;++i)ok(fares[i]==unsigned(ref[s][i]));\n        vector<int32_t>\
    \ h(n);for(auto& x:h)x=roll(15)-7;vector<tuple<int,int,int>>joy;\n        for(auto\
    \ [u,v]:edges){auto wt=[&](int a0,int b0){int delta=h[b0]-h[a0];return delta>0?2*delta:delta;};joy.emplace_back(u,v,wt(u,v));joy.emplace_back(v,u,wt(v,u));}\n\
    \        auto score=fw(n,joy,false);int who=min_element(score[s].begin(),score[s].end())-score[s].begin();auto\
    \ best=best_downhill_trip(h,edges,s);\n        ok(best.first==-score[s][who]&&best.second==who);\n\
    \        auto detour=directed_arc_detours(n,edges,s,t);\n        for(int i=0;i<int(edges.size());++i){auto\
    \ f=unw;f.erase(f.begin()+i);int distance=fw(n,f,false)[s][t];ok(detour[i]==(distance>=inf?-1:distance));}\n\
    \        int cap=roll(8);auto got=full_tank_refuels(n,fuels,cap);vector<V>state(n,V(cap+1,inf));state[s][cap]=0;\n\
    \        for(int iter=0;iter<n*(cap+1);++iter){bool change=false;\n          \
    \  auto relax=[&](int&x,int y){if(y<x){x=y;change=true;}};\n            for(int\
    \ u=0;u<n;++u)for(int f=0;f<=cap;++f){relax(state[u][cap],state[u][f]+1);\n  \
    \              for(auto [a0,b0,w]:e){if(b0==u)swap(a0,b0);if(a0==u&&f>=w)relax(state[b0][f-w],state[u][f]);}}\n\
    \            if(!change)break;}\n        for(int i=0;i<n;++i){int v=*min_element(state[i].begin(),state[i].end());ok(got[s][i]==(v==inf?-1:v));}\n\
    \    }\n    for(int trial=0;trial<800;++trial){\n        int n=1+roll(5),s=roll(n),t=roll(n),target=roll(7);vector<AdjustableRoad>\
    \ e;int unknown=0;\n        for(int i=0;i<5;++i){int w=(unknown<3&&roll(2)==0)?0:1+roll(8);unknown+=w==0;e.push_back({roll(n),roll(n),unsigned(w)});}\n\
    \        auto calc=[&](const vector<uint64_t>&w){vector<tuple<int,int,int>>x;for(int\
    \ i=0;i<int(e.size());++i)x.emplace_back(e[i].u,e[i].v,w[i]);return fw(n,x,true)[s][t];};\n\
    \        vector<uint64_t>w(e.size());auto search=[&](auto&& self,int i)->bool{if(i==int(e.size()))return\
    \ calc(w)==target;\n            if(e[i].fare){w[i]=e[i].fare;return self(self,i+1);}for(int\
    \ k=1;k<=target+1;++k){w[i]=k;if(self(self,i+1))return true;}return false;};\n\
    \        bool can=search(search,0);auto answer=fit_shortest_road_length(n,e,s,t,target);ok(can==bool(answer));if(answer){ok(calc(*answer)==target);for(int\
    \ i=0;i<int(e.size());++i)ok((*answer)[i]>0&&(!e[i].fare||(*answer)[i]==e[i].fare));}\n\
    \    }\n    for(int trial=0;trial<800;++trial){\n        int n=1+roll(5);vector<E>\
    \ all,e;V degree(n);\n        for(int i=0;i<n;++i)for(int j=0;j<i;++j)all.emplace_back(j,i);\n\
    \        int fixed=all.empty()?0:(roll(1<<all.size())&roll(1<<all.size()));\n\
    \        for(int i=0;i<int(all.size());++i)if(fixed>>i&1)e.push_back(all[i]);\n\
    \        for(int i=0;i<2*(n-1);++i)++degree[roll(n)];\n        auto valid=[&](const\
    \ vector<E>&edges){if(int(edges.size())!=n-1)return false;V got(n);vector<tuple<int,int,int>>x;\n\
    \            for(auto [u,v]:edges){++got[u];++got[v];x.emplace_back(u,v,1);}\n\
    \            auto d=fw(n,x,true);return got==degree&&count(d[0].begin(),d[0].end(),inf)==0;};\n\
    \        bool exists=false;for(int mask=0;mask<(1<<all.size());++mask)if((mask&fixed)==fixed&&std::popcount(unsigned(mask))==n-1){\n\
    \            vector<E>z;for(int i=0;i<int(all.size());++i)if(mask>>i&1)z.push_back(all[i]);if(valid(z)){exists=true;break;}}\n\
    \        auto built=complete_road_forest(degree,e);ok(exists==bool(built));if(built){e.insert(e.end(),built->begin(),built->end());ok(valid(e));}\n\
    \    }\n    for(int n=1;n<=9;++n)for(int mask=0;mask<(1<<(n-1));++mask)for(int\
    \ f=1;f<=n+2;++f){\n        V trap(n);for(int i=1;i<n;++i)trap[i]=(mask>>(i-1))&1;\n\
    \        // Solve the original expectation equations by dense Gaussian elimination,\n\
    \        // not the excursion recurrence used by the implementation.\n       \
    \ vector<vector<long double>>a(n,vector<long double>(n+1));\n        for(int i=0;i<n;++i){a[i][i]=1;if(trap[i]){a[i][0]-=1;continue;}\n\
    \            a[i][n]=1;for(int j=1;j<=f&&i+j<n;++j)a[i][i+j]-=1.L/f;}\n      \
    \  bool sing=false;for(int j=0;j<n;++j){int p=j;for(int k=j+1;k<n;++k)if(abs(a[k][j])>abs(a[p][j]))p=k;\n\
    \            if(abs(a[p][j])<1e-15L){sing=true;break;}swap(a[p],a[j]);long double\
    \ v=a[j][j];for(int k=j;k<=n;++k)a[j][k]/=v;\n            for(int i=0;i<n;++i)if(i!=j){v=a[i][j];for(int\
    \ k=j;k<=n;++k)a[i][k]-=v*a[j][k];}}\n        auto val=restart_die_road(trap,f);ok(sing==!val);if(val)ok(abs(*val-a[0][n])<1e-9L*max(1.L,*val));\n\
    \    }\n    cout<<checks<<\" independent checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SubdividedRoadBudget.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/DestinationDecreasingWalks.hpp
  - daily/algorithm/ExactNearestBeaconPaint.hpp
  - daily/algorithm/ResidueFareNetwork.hpp
  - daily/algorithm/TargetShortestRoadSigns.hpp
  - daily/algorithm/ForestDegreeRoadCompletion.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/DownhillEnjoymentTrip.hpp
  - daily/algorithm/DirectedArcClosureDetours.hpp
  - daily/algorithm/RestartDieRoad.hpp
  - daily/algorithm/FullTankRefuelHops.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_03.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_03.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_03.cpp
- /library/tests/sequence_transport/batch2_03.cpp.html
title: tests/sequence_transport/batch2_03.cpp
---

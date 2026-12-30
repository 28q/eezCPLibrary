---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BestAdditionalServiceDepot.hpp
    title: "\u4E00\u62E0\u70B9\u8FFD\u52A0\u3067\u5168\u9802\u70B9\u304B\u3089\u6700\
      \u8FD1\u508D\u62E0\u70B9\u3078\u306E\u6700\u5927\u8DDD\u96E2\u3092\u6700\u5C0F\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
    title: "\u901A\u904E\u53EF\u80FD\u9802\u70B9\u30FB\u8DDD\u96E2\u5236\u9650\u4ED8\
      \u304D\u7121\u6599\u9077\u79FB\u56DE\u6570\u4E0A\u9650\u306E\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/DifferentInitialWordTransferRoute.hpp
    title: "\u9023\u7D9A\u8FBA\u306E\u5148\u982D\u6587\u5B57\u304C\u7570\u306A\u308B\
      \u30E9\u30D9\u30EB\u4ED8\u304D\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u7DCF\u30E9\
      \u30D9\u30EB\u9577"
  - icon: ':warning:'
    path: daily/algorithm/HighestSingleTollWithinTripBudget.hpp
    title: "\u7DCF\u8FBA\u91CD\u307F\u4E0A\u9650\u306E\u59CB\u70B9\u7D42\u70B9\u9593\
      \u6B69\u9053\u306B\u542B\u3081\u3089\u308C\u308B\u6700\u5927\u8FBA\u91CD\u307F"
  - icon: ':warning:'
    path: daily/algorithm/InterchangeElevatorTravelTime.hpp
    title: "\u8907\u6570\u306E\u505C\u6B62\u5EA7\u6A19\u5217\u3068\u5171\u901A\u5207\
      \u66FF\u8CBB\u7528\u4ED8\u304D\u6700\u77ED\u79FB\u52D5\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/OvernightOnlyScheduledTransfers.hpp
    title: "\u591C\u9593\u306E\u307F\u306E\u5468\u671F\u6642\u523B\u4ED8\u304D\u8FBA\
      \u3092\u901A\u308B\u6700\u5C11\u5468\u671F\u8DE8\u304E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RoadCostsPlusLargestStationFee.hpp
    title: "\u8FBA\u91CD\u307F\u548C\uFF0B\u6700\u5927\u9802\u70B9\u91CD\u307F\u306E\
      \u5168\u9802\u70B9\u5BFE\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/RouteExcludingEveryShortestRoad.hpp
    title: "\u5168\u6700\u77ED\u8DEF\u306B\u542B\u307E\u308C\u308B\u8FBA\u3092\u9664\
      \u3044\u305F\u6700\u77ED\u8FC2\u56DE\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SeparateRoadSystemMeetingStations.hpp
    title: "\u5225\u3005\u306E\u30B0\u30E9\u30D5\u306E\u4E8C\u59CB\u70B9\u304B\u3089\
      \u306E\u8DDD\u96E2\u548C\u304C\u6700\u5C0F\u306E\u5168\u9802\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u3067\u7D2F\u7A4D\u9802\u70B9\u91CD\u307F\
      \u3092\u5E38\u306B\u6B63\u306B\u4FDD\u3064\u5230\u9054\u6027"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SeparateRoadSystemMeetingStations.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparateRoadSystemMeetingStations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/ShortestPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n#line\
    \ 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
    \n#include <deque>\n#include <functional>\n#line 9 \"daily/graph/ShortestPath.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 12 \"daily/graph/ShortestPath.hpp\"\
    \n#include <utility>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
    \ = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths {\n    std::vector<std::optional<std::int64_t>>\
    \ dist;\n    std::vector<int> parent; // -1 at sources and unreachable vertices\n\
    \    std::vector<int> path(int to) const {\n        if (!dist.at(to)) return {};\n\
    \        std::vector<int> vs;\n        for (int v = to; v != -1; v = parent[v])\
    \ vs.push_back(v);\n        std::reverse(vs.begin(), vs.end()); return vs;\n \
    \   }\n};\n\ninline ShortestPaths bfs(const std::vector<std::vector<int>>& g,\
    \ const std::vector<int>& sources) {\n    ShortestPaths r; r.dist.resize(g.size());\
    \ r.parent.assign(g.size(), -1);\n    std::queue<int> q;\n    for (int s : sources)\
    \ if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }\n    while (!q.empty()) {\n\
    \        int v = q.front(); q.pop();\n        for (int u : g[v]) if (!r.dist.at(u))\
    \ {\n            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);\n     \
    \   }\n    }\n    return r;\n}\ninline ShortestPaths bfs(const std::vector<std::vector<int>>&\
    \ g, int source) {\n    return bfs(g, std::vector<int>{source});\n}\n\nnamespace\
    \ shortest_path_detail {\nusing Item = std::pair<std::int64_t,int>;\ntemplate<class\
    \ Push, class Pop, class Empty>\nShortestPaths search(const WeightedDigraph& g,\
    \ const std::vector<int>& sources,\n                     bool binary, Push push,\
    \ Pop pop, Empty empty) {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(),\
    \ -1);\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s},\
    \ 0); }\n    while (!empty()) {\n        auto [d,v] = pop();\n        if (d !=\
    \ *r.dist[v]) continue;\n        for (auto [w,c] : g[v]) {\n            auto&\
    \ best = r.dist.at(w);\n            if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"\
    edge cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() -\
    \ d) continue;\n            if (!best || d+c < *best) {\n                best\
    \ = d+c; r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n\
    \    }\n    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 6 \"daily/algorithm/SeparateRoadSystemMeetingStations.hpp\"\
    \n\nnamespace eez::daily {\nstruct SeparateRoadSystemMeetingStations {\n    struct\
    \ Arc{int from,to;std::uint32_t cost;};struct Result{std::uint64_t cost;std::vector<int>\
    \ stations;};\n    static std::optional<Result> best(int n,const std::vector<Arc>&\
    \ first,const std::vector<Arc>& second,int s,int t) {\n        using namespace\
    \ transport_detail;check(n>0&&0<=s&&s<n&&0<=t&&t<n);\n        auto reach=[&](const\
    \ auto& e,int start){WeightedDigraph g(n);for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});}return\
    \ dijkstra(g,start).dist;};\n        auto a=reach(first,s),b=reach(second,t);std::optional<Result>best;for(int\
    \ v=0;v<n;++v)if(a[v]&&b[v]){U cost=U(*a[v])+U(*b[v]);\n            if(!best||cost<best->cost)best=Result{cost,{v}};else\
    \ if(cost==best->cost)best->stations.push_back(v);}\n        return best;\n  \
    \  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StrictlyPositiveEnergyItinerary.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp.html\n\
    #line 5 \"daily/algorithm/StrictlyPositiveEnergyItinerary.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StrictlyPositiveEnergyItinerary {\n    static bool can(const std::vector<std::int32_t>&\
    \ gain,const std::vector<std::pair<int,int>>& arcs,int s,int t,std::uint32_t initial)\
    \ {\n        using namespace transport_detail;int n=size(gain.size());check(s>=0&&s<n&&t>=0&&t<n&&initial>0);std::vector<std::vector<int>>rev(n);for(auto[u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);rev[v].push_back(u);}\n\
    \        std::vector<bool>to(n);std::vector<int>q{t};to[t]=true;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:rev[q[i]])if(!to[u]){to[u]=true;q.push_back(u);}\n\
    \        std::vector<std::int64_t>d(n);d[s]=initial;for(int k=0;k<n;++k){if(d[t])return\
    \ true;auto nxt=d;bool changed=false;\n            for(auto [u,v]:arcs)if(to[v]&&d[u]>0){auto\
    \ w=d[u]+gain[v];if(w>nxt[v]){nxt[v]=w;changed=true;}}\n            if(!changed)return\
    \ false;\n            if(k==n-1)return true;\n            d.swap(nxt);}\n    \
    \    return false;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RoadCostsPlusLargestStationFee.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadCostsPlusLargestStationFee.hpp.html\n\
    #line 4 \"daily/algorithm/RoadCostsPlusLargestStationFee.hpp\"\n#include <numeric>\n\
    \nnamespace eez::daily {\nstruct RoadCostsPlusLargestStationFee {\n    struct\
    \ Road{int u,v;std::uint32_t cost;};\n    static std::vector<std::vector<std::int64_t>>\
    \ costs(const std::vector<std::uint32_t>& fee,const std::vector<Road>& e) {\n\
    \        using namespace transport_detail;using I=std::int64_t;int n=size(fee.size());std::vector<std::vector<I>>d(n,std::vector<I>(n,-1)),ans=d;\n\
    \        for(int i=0;i<n;++i){d[i][i]=0;ans[i][i]=fee[i];}for(auto[u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(d[u][v]<0||w<d[u][v])d[u][v]=d[v][u]=w;}\n\
    \        std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return fee[a]<fee[b];});\n        for(int h:order){for(int i=0;i<n;++i)if(d[i][h]>=0)for(int\
    \ j=0;j<n;++j)if(d[h][j]>=0){\n                    U z=U(d[i][h])+U(d[h][j]);if(z<=U(std::numeric_limits<I>::max())&&(d[i][j]<0||z<U(d[i][j])))d[i][j]=I(z);}\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto w=std::max({fee[i],fee[j],fee[h]});U\
    \ val=U(d[i][j])+w;\n                    if(val<=U(std::numeric_limits<I>::max())&&(ans[i][j]<0||val<U(ans[i][j])))ans[i][j]=I(val);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HighestSingleTollWithinTripBudget.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HighestSingleTollWithinTripBudget.hpp.html\n\
    #line 6 \"daily/algorithm/HighestSingleTollWithinTripBudget.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct HighestSingleTollWithinTripBudget {\n    struct Arc{int\
    \ u,v;std::uint32_t cost;};struct Result{std::uint32_t cost;int road;};\n    static\
    \ std::optional<Result> best(int n,const std::vector<Arc>& arcs,int s,int t,std::uint64_t\
    \ budget) {\n        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);int\
    \ m=size(arcs.size());WeightedDigraph g(n),rev(n);\n        for(auto[u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});rev[v].push_back({u,w});}auto\
    \ a=dijkstra(g,s).dist,b=dijkstra(rev,t).dist;\n        std::optional<Result>ans;for(int\
    \ i=0;i<m;++i){auto[u,v,w]=arcs[i];if(!a[u]||!b[v]||U(*a[u])>budget||w>budget-U(*a[u])||U(*b[v])>budget-U(*a[u])-w)continue;\n\
    \            if(!ans||w>ans->cost)ans=Result{w,i};}return ans;\n    }\n};\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/InterchangeElevatorTravelTime.hpp.html\n\
    #line 5 \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\n#include <map>\n\
    #line 7 \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct InterchangeElevatorTravelTime {\n    struct Lift{std::uint16_t seconds_per_floor;std::vector<std::uint16_t>\
    \ stops;};\n    static std::optional<std::int64_t> minimum(std::vector<Lift> lifts,std::uint16_t\
    \ from,std::uint16_t to,std::uint32_t transfer=60) {\n        if(from==to)return\
    \ 0;\n        using namespace transport_detail;WeightedDigraph g;std::map<std::uint16_t,int>\
    \ hub;std::vector<int>sources;\n        auto node=[&](){if(g.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"elevator states\");int i=size(g.size());g.emplace_back();return\
    \ i;};\n        for(auto& [sec,stops]:lifts){std::sort(stops.begin(),stops.end());stops.erase(std::unique(stops.begin(),stops.end()),stops.end());\n\
    \            int previous=-1;std::uint16_t last=0;for(auto level:stops){auto h=hub.find(level);if(h==hub.end())h=hub.emplace(level,node()).first;\n\
    \                int v=node();g[v].push_back({h->second,0});g[h->second].push_back({v,transfer});if(level==from)sources.push_back(v);\n\
    \                if(previous>=0){std::int64_t time=std::int64_t(level-last)*sec;g[previous].push_back({v,time});g[v].push_back({previous,time});}last=level;previous=v;}}\n\
    \        auto it=hub.find(to);if(it==hub.end())return std::nullopt;\n        return\
    \ dijkstra(g,sources).dist[it->second];\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/BestAdditionalServiceDepot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestAdditionalServiceDepot.hpp.html\n\
    #line 6 \"daily/algorithm/BestAdditionalServiceDepot.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BestAdditionalServiceDepot {\n    struct Road{int u,v;std::uint32_t\
    \ length;};struct Plan{int station;std::int64_t radius;};\n    static std::optional<Plan>\
    \ choose(int n,const std::vector<Road>& roads,const std::vector<int>& existing)\
    \ {\n        using namespace transport_detail;check(n>0);WeightedDigraph g(n);\n\
    \        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}for(int\
    \ v:existing)check(v>=0&&v<n);\n        auto base=dijkstra(g,existing).dist;std::optional<Plan>best;\n\
    \        for(int c=0;c<n;++c){auto d=dijkstra(g,c).dist;std::int64_t radius=0;bool\
    \ ok=true;for(int v=0;v<n;++v){\n                if(base[v]&&(!d[v]||*base[v]<*d[v]))d[v]=base[v];\n\
    \                if(!d[v]){ok=false;break;}radius=std::max(radius,*d[v]);}\n \
    \           if(ok&&(!best||radius<best->radius))best=Plan{c,radius};}\n      \
    \  return best;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp.html\n\
    #line 5 \"daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct BoundedFreeRidesThroughAllowedStops {\n    struct Road{int\
    \ u,v;std::uint32_t length;};\n    static std::optional<std::uint64_t> minimum(const\
    \ std::vector<int>& through,const std::vector<Road>& roads,int s,int t,std::uint64_t\
    \ range,int tickets) {\n        using namespace transport_detail;int n=size(through.size());bits(through);check(s>=0&&s<n&&t>=0&&t<n&&tickets>=0);\n\
    \        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>paid(n,std::vector<U>(n,inf));for(int\
    \ i=0;i<n;++i)paid[i][i]=0;\n        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);paid[u][v]=paid[v][u]=std::min(paid[u][v],U(w));}auto\
    \ single=paid;\n        auto step=[&](auto& d,int k){for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int\
    \ j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);};\n \
    \       for(int v=0;v<n;++v){step(paid,v);if(through[v])step(single,v);}auto d=paid[s];\n\
    \        for(int k=0;k<std::min(n-1,tickets);++k){auto jumped=d;for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)\n                if(single[i][j]!=inf&&single[i][j]<=range)jumped[j]=std::min(jumped[j],d[i]);\n\
    \            auto next=jumped;for(int i=0;i<n;++i)if(jumped[i]!=inf)for(int j=0;j<n;++j)if(paid[i][j]!=inf)next[j]=std::min(next[j],jumped[i]+paid[i][j]);\n\
    \            if(next==d)break;\n            d.swap(next);}\n        if(d[t]==inf)return\
    \ std::nullopt;\n        return d[t];\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DifferentInitialWordTransferRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DifferentInitialWordTransferRoute.hpp.html\n\
    #line 6 \"daily/algorithm/DifferentInitialWordTransferRoute.hpp\"\n#include <tuple>\n\
    #line 8 \"daily/algorithm/DifferentInitialWordTransferRoute.hpp\"\n#include <string>\n\
    \nnamespace eez::daily {\nstruct DifferentInitialWordTransferRoute {\n    struct\
    \ Word{int u,v;std::string text;};\n    static std::optional<std::uint64_t> minimum(int\
    \ n,const std::vector<Word>& words,int s,int t) {\n        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct\
    \ Link{int to,tag,length;};std::vector<std::vector<Link>>g(n);\n        for(const\
    \ auto& w:words){check(0<=w.u&&w.u<n&&0<=w.v&&w.v<n&&!w.text.empty());for(char\
    \ c:w.text)check(c>='a'&&c<='z');\n            int a=w.text.front()-'a',l=size(w.text.size());g[w.u].push_back({w.v,a,l});g[w.v].push_back({w.u,a,l});}\n\
    \        using S=std::tuple<U,int,int>;std::priority_queue<S,std::vector<S>,std::greater<S>>q;q.emplace(0,s,26);std::vector<int>first(n,-1);std::vector<bool>done(n);\n\
    \        while(!q.empty()){auto [d,v,tag]=q.top();q.pop();if(done[v]||first[v]==tag)continue;if(v==t)return\
    \ d;\n            bool initial=first[v]<0;if(initial)first[v]=tag;else done[v]=true;\n\
    \            for(auto arc:g[v])if(initial?arc.tag!=tag:arc.tag==first[v])q.emplace(d+unsigned(arc.length),arc.to,arc.tag);}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/RouteExcludingEveryShortestRoad.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RouteExcludingEveryShortestRoad.hpp.html\n\
    #line 6 \"daily/algorithm/RouteExcludingEveryShortestRoad.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RouteExcludingEveryShortestRoad {\n    struct Arc{int u,v;std::uint32_t\
    \ length;};struct Result{std::vector<int>removed;std::optional<std::int64_t>distance;};\n\
    \    static Result solve(int n,const std::vector<Arc>& arcs,int s,int t){\n  \
    \      using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);int m=size(arcs.size());WeightedDigraph\
    \ g(n),rev(n);\n        for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});rev[v].push_back({u,w});}\n\
    \        auto a=dijkstra(g,s).dist;if(!a[t])return {{},std::nullopt};auto b=dijkstra(rev,t).dist;Result\
    \ r;WeightedDigraph keep(n);\n        for(int i=0;i<m;++i){auto [u,v,w]=arcs[i];if(a[u]&&b[v]&&*a[u]<=*a[t]&&w<=*a[t]-*a[u]&&*b[v]==*a[t]-*a[u]-w)r.removed.push_back(i);\n\
    \            else keep[u].push_back({v,w});}\n        r.distance=dijkstra(keep,s).dist[t];return\
    \ r;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OvernightOnlyScheduledTransfers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OvernightOnlyScheduledTransfers.hpp.html\n\
    #line 8 \"daily/algorithm/OvernightOnlyScheduledTransfers.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct OvernightOnlyScheduledTransfers {\n    struct Trip{int u,v,departure,duration;};\n\
    \    static std::optional<int> minimum(int n,const std::vector<Trip>& trips,int\
    \ s,int t) {\n        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct\
    \ Ride{int to,dep,arr;};std::vector<std::vector<Ride>>g(n);\n        for(auto\
    \ [u,v,depart,duration]:trips){check(u>=0&&u<n&&v>=0&&v<n&&depart>=0&&depart<=24&&duration>0);int\
    \ phase=(depart+6)%24;\n            if(phase<=12&&duration<=12-phase)g[u].push_back({v,phase,phase+duration});}\n\
    \        using Label=std::pair<int,int>;using State=std::tuple<int,int,int>;std::vector<std::optional<Label>>best(n);\n\
    \        std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,0,s);best[s]=Label{0,0};\n\
    \        while(!q.empty()){auto [nights,clock,u]=q.top();q.pop();if(*best[u]!=Label{nights,clock})continue;if(u==t)return\
    \ nights;\n            for(auto [v,dep,arr]:g[u]){Label x{nights+(dep<clock),arr};if(!best[v]||x<*best[v]){best[v]=x;q.emplace(x.first,x.second,v);}}}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n#line 11\
    \ \"tests/sequence_transport/batch2_39.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;\nmt19937 rng(39071);int\
    \ checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}\n\
    constexpr int inf=1000000;G floyd(G d){int n=int(d.size());for(int k=0;k<n;++k)for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return\
    \ d;}\nvoid meet_and_energy(){for(int trial=0;trial<730;++trial){int n=1+R(8),s=R(n),t=R(n);G\
    \ dx(n,vector<int>(n,inf)),dy=dx;vector<SeparateRoadSystemMeetingStations::Arc>x,y;vector<E>e;vector<int32_t>gain(n);\n\
    \    for(int i=0;i<n;++i){gain[i]=R(13)-7;dx[i][i]=dy[i][i]=0;for(int j=0;j<n;++j){if(R(5)==0){unsigned\
    \ c=R(8);dx[i][j]=min(dx[i][j],int(c));x.push_back({i,j,c});e.emplace_back(i,j);}if(R(5)==0){unsigned\
    \ c=R(8);dy[i][j]=min(dy[i][j],int(c));y.push_back({i,j,c});}}}\n    dx=floyd(dx);dy=floyd(dy);int\
    \ best=inf;vector<int>ties;for(int i=0;i<n;++i){int v=dx[s][i]+dy[t][i];if(v<best){best=v;ties.clear();}if(v==best&&best<inf)ties.push_back(i);}auto\
    \ a=SeparateRoadSystemMeetingStations::best(n,x,y,s,t);ck(a?(int(a->cost)==best&&a->stations==ties):ties.empty());\n\
    \    int start=1+R(10),limit=1+7*n;vector<vector<bool>>seen(n,vector<bool>(limit+1));vector<E>q{{s,min(start,limit)}};seen[s][min(start,limit)]=true;\n\
    \    for(size_t i=0;i<q.size();++i){auto [v,w]=q[i];for(auto [u,j]:e)if(v==u){int\
    \ nw=min(limit,w+gain[j]);if(nw>0&&!seen[j][nw]){seen[j][nw]=true;q.emplace_back(j,nw);}}}\n\
    \    ck(StrictlyPositiveEnergyItinerary::can(gain,e,s,t,start)==(find(seen[t].begin(),seen[t].end(),true)!=seen[t].end()));\n\
    }}\nvoid fee_depot(){for(int k=0;k<450;++k){int n=1+R(8);vector<uint32_t>cost(n);G\
    \ len(n,vector<int>(n,inf));vector<RoadCostsPlusLargestStationFee::Road>e;vector<BestAdditionalServiceDepot::Road>roads;vector<int>depots;\n\
    \    for(int i=0;i<n;++i){len[i][i]=0;cost[i]=R(12);if(R(4)==0)depots.push_back(i);for(int\
    \ j=0;j<i;++j)if(R(3)==0){unsigned w=R(9);e.push_back({i,j,w});roads.push_back({i,j,w});len[i][j]=len[j][i]=int(w);}}\n\
    \    auto ans=RoadCostsPlusLargestStationFee::costs(cost,e);for(int s=0;s<n;++s){vector<int>best(n,inf);auto\
    \ walk=[&](auto&&self,int v,int mask,int w,int highest)->void{best[v]=min(best[v],w+highest);for(int\
    \ j=0;j<n;++j)if(!(mask>>j&1)&&len[v][j]<inf)self(self,j,mask|(1<<j),w+len[v][j],max(highest,int(cost[j])));};walk(walk,s,1<<s,0,int(cost[s]));for(int\
    \ j=0;j<n;++j)ck(ans[s][j]==(best[j]>=inf?-1:best[j]));}\n    auto d=floyd(len);int\
    \ radius=inf,loc=-1;for(int i=0;i<n;++i){int r=0;for(int j=0;j<n;++j){int m=d[i][j];for(int\
    \ v:depots)m=min(m,d[v][j]);r=max(r,m);}if(r<radius){radius=r;loc=i;}}auto z=BestAdditionalServiceDepot::choose(n,roads,depots);ck(z?(z->station==loc&&z->radius==radius):loc<0);\n\
    }}\nvoid directed(){for(int t=0;t<520;++t){int n=2+R(6),s=R(n),goal=R(n),budget=R(18);using\
    \ H=HighestSingleTollWithinTripBudget;using D=RouteExcludingEveryShortestRoad;vector<H::Arc>r;vector<D::Arc>e;vector<vector<int>>g(n);\n\
    \    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(R(5)==0){unsigned w=1+R(5);g[i].push_back(int(e.size()));e.push_back({i,j,w});r.push_back({i,j,w});}\n\
    \    vector<vector<int>>pay(budget+1,vector<int>(n,-1));pay[0][s]=0;int best=0;for(int\
    \ c=0;c<=budget;++c){best=max(best,pay[c][goal]);for(int v=0;v<n;++v)if(pay[c][v]>=0)for(int\
    \ id:g[v]){auto z=e[id];int next=c+int(z.length);if(next<=budget)pay[next][z.v]=max(pay[next][z.v],max(pay[c][v],int(z.length)));}}\n\
    \    auto hi=H::best(n,r,s,goal,budget);ck(hi?(int(hi->cost)==best&&r[hi->road].cost==hi->cost):!best);\n\
    \    vector<int>used(e.size());int shortest=inf;set<int>removed;auto visit=[&](auto&&f,int\
    \ u,int m,int cost,bool skip)->void{if(u==goal){if(cost<shortest){shortest=cost;if(!skip)removed.clear();}if(cost==shortest&&!skip)for(size_t\
    \ i=0;i<used.size();++i)if(used[i])removed.insert(int(i));return;}\n        for(int\
    \ id:g[u]){auto z=e[id];if(m>>z.v&1||(skip&&removed.count(id)))continue;used[id]=1;f(f,z.v,m|(1<<z.v),cost+int(z.length),skip);used[id]=0;}};visit(visit,s,1<<s,0,false);shortest=inf;visit(visit,s,1<<s,0,true);auto\
    \ z=D::solve(n,e,s,goal);ck(set<int>(z.removed.begin(),z.removed.end())==removed&&z.distance.value_or(-1)==(shortest==inf?-1:shortest));\n\
    }}\nvoid lifts(){for(int trial=0;trial<370;++trial){using A=InterchangeElevatorTravelTime;int\
    \ k=1+R(4),floors=2+R(5),s=R(floors),t=R(floors),penalty=R(7);vector<A::Lift>l(k);int\
    \ m=k*floors;G d(m,vector<int>(m,inf));for(int i=0;i<m;++i)d[i][i]=0;\n    for(int\
    \ i=0;i<k;++i){l[i].seconds_per_floor=1+R(5);for(int j=0;j<floors;++j)if(R(2))l[i].stops.push_back(j);for(int\
    \ a:l[i].stops)for(int b:l[i].stops)d[i*floors+a][i*floors+b]=abs(a-b)*l[i].seconds_per_floor;}\n\
    \    for(int i=0;i<k;++i)for(int j=0;j<i;++j)for(int a:l[i].stops)for(int b:l[j].stops)if(a==b)d[i*floors+a][j*floors+b]=d[j*floors+b][i*floors+a]=penalty;\n\
    \    d=floyd(d);int best=inf;for(int i=0;i<k;++i)if(find(l[i].stops.begin(),l[i].stops.end(),s)!=l[i].stops.end())for(int\
    \ j=0;j<k;++j)if(find(l[j].stops.begin(),l[j].stops.end(),t)!=l[j].stops.end())best=min(best,d[i*floors+s][j*floors+t]);if(s==t)best=0;\n\
    \    ck(A::minimum(l,s,t,penalty).value_or(-1)==(best==inf?-1:best));}}\nvoid\
    \ passes(){for(int tr=0;tr<460;++tr){using A=BoundedFreeRidesThroughAllowedStops;int\
    \ n=1+R(7),s=R(n),t=R(n),tickets=R(4),range=R(9);vector<int>allow(n);vector<A::Road>r;vector<vector<E>>g(n);for(int\
    \ i=0;i<n;++i){allow[i]=R(2);for(int j=0;j<i;++j)if(R(3)==0){int w=R(6);g[i].emplace_back(j,w);g[j].emplace_back(i,w);r.push_back({i,j,unsigned(w)});}}\n\
    \    vector<vector<int>>free(n);for(int start=0;start<n;++start){auto walk=[&](auto&&self,int\
    \ v,int seen,int length)->void{if(v!=start){free[start].push_back(v);if(!allow[v])return;}for(auto\
    \ [u,w]:g[v])if(!(seen>>u&1)&&length+w<=range)self(self,u,seen|(1<<u),length+w);};walk(walk,start,1<<start,0);}\n\
    \    int m=n*(tickets+1);G d(m,vector<int>(m,inf));for(int k=0;k<=tickets;++k)for(int\
    \ v=0;v<n;++v){int i=k*n+v;d[i][i]=0;for(auto [u,w]:g[v])d[i][k*n+u]=w;if(k<tickets)for(int\
    \ u:free[v])d[i][(k+1)*n+u]=0;}d=floyd(d);int best=inf;for(int k=0;k<=tickets;++k)best=min(best,d[s][k*n+t]);auto\
    \ z=A::minimum(allow,r,s,t,range,tickets);ck(z?*z==unsigned(best):best==inf);\n\
    }}\nvoid words_nights(){for(int tr=0;tr<500;++tr){int n=1+R(7),s=R(n),t=R(n);using\
    \ W=DifferentInitialWordTransferRoute;vector<W::Word>w;vector<vector<E>>g(n);using\
    \ N=OvernightOnlyScheduledTransfers;vector<N::Trip>ride;\n    for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)if(R(6)==0){int a=R(4),len=1+R(5),id=int(w.size());w.push_back({i,j,string(len,char('a'+a))});g[i].emplace_back(j,id);g[j].emplace_back(i,id);ride.push_back({i,j,R(25),1+R(20)});}\n\
    \    vector<vector<int>>best(n,vector<int>(5,inf));best[s][4]=0;for(int h=0;h<5*n;++h)for(int\
    \ v=0;v<n;++v)for(auto[u,id]:g[v]){int a=w[id].text[0]-'a',l=int(w[id].text.size());for(int\
    \ b=0;b<5;++b)if(a!=b)best[u][a]=min(best[u][a],best[v][b]+l);}\n    int expected=*min_element(best[t].begin(),best[t].end());auto\
    \ wz=W::minimum(n,w,s,t);ck(wz?*wz==unsigned(expected):expected==inf);\n    vector<vector<char>>at(24*n+13,vector<char>(n));at[0][s]=true;for(int\
    \ h=0;h<24*n+12;++h){for(int v=0;v<n;++v)at[h+1][v]|=at[h][v];for(auto[a,b,dep,len]:ride){int\
    \ d=(dep+6)%24;if(d==h%24&&d+len<=12&&h+len<int(at.size())&&at[h][a])at[h+len][b]=1;}}\n\
    \    int minnight=-1;for(int h=0;h<int(at.size());++h)if(at[h][t]){minnight=h/24;break;}ck(N::minimum(n,ride,s,t).value_or(-1)==minnight);\n\
    }}\nint main(){meet_and_energy();fee_depot();directed();lifts();passes();words_nights();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/SeparateRoadSystemMeetingStations.hpp\"\n#include\
    \ \"daily/algorithm/StrictlyPositiveEnergyItinerary.hpp\"\n#include \"daily/algorithm/RoadCostsPlusLargestStationFee.hpp\"\
    \n#include \"daily/algorithm/HighestSingleTollWithinTripBudget.hpp\"\n#include\
    \ \"daily/algorithm/InterchangeElevatorTravelTime.hpp\"\n#include \"daily/algorithm/BestAdditionalServiceDepot.hpp\"\
    \n#include \"daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp\"\n#include\
    \ \"daily/algorithm/DifferentInitialWordTransferRoute.hpp\"\n#include \"daily/algorithm/RouteExcludingEveryShortestRoad.hpp\"\
    \n#include \"daily/algorithm/OvernightOnlyScheduledTransfers.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace std;using\
    \ namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;using\
    \ U=uint64_t;\nmt19937 rng(39071);int checks=0;int R(int n){return int(rng()%n);}void\
    \ ck(bool v){assert(v);++checks;}\nconstexpr int inf=1000000;G floyd(G d){int\
    \ n=int(d.size());for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return\
    \ d;}\nvoid meet_and_energy(){for(int trial=0;trial<730;++trial){int n=1+R(8),s=R(n),t=R(n);G\
    \ dx(n,vector<int>(n,inf)),dy=dx;vector<SeparateRoadSystemMeetingStations::Arc>x,y;vector<E>e;vector<int32_t>gain(n);\n\
    \    for(int i=0;i<n;++i){gain[i]=R(13)-7;dx[i][i]=dy[i][i]=0;for(int j=0;j<n;++j){if(R(5)==0){unsigned\
    \ c=R(8);dx[i][j]=min(dx[i][j],int(c));x.push_back({i,j,c});e.emplace_back(i,j);}if(R(5)==0){unsigned\
    \ c=R(8);dy[i][j]=min(dy[i][j],int(c));y.push_back({i,j,c});}}}\n    dx=floyd(dx);dy=floyd(dy);int\
    \ best=inf;vector<int>ties;for(int i=0;i<n;++i){int v=dx[s][i]+dy[t][i];if(v<best){best=v;ties.clear();}if(v==best&&best<inf)ties.push_back(i);}auto\
    \ a=SeparateRoadSystemMeetingStations::best(n,x,y,s,t);ck(a?(int(a->cost)==best&&a->stations==ties):ties.empty());\n\
    \    int start=1+R(10),limit=1+7*n;vector<vector<bool>>seen(n,vector<bool>(limit+1));vector<E>q{{s,min(start,limit)}};seen[s][min(start,limit)]=true;\n\
    \    for(size_t i=0;i<q.size();++i){auto [v,w]=q[i];for(auto [u,j]:e)if(v==u){int\
    \ nw=min(limit,w+gain[j]);if(nw>0&&!seen[j][nw]){seen[j][nw]=true;q.emplace_back(j,nw);}}}\n\
    \    ck(StrictlyPositiveEnergyItinerary::can(gain,e,s,t,start)==(find(seen[t].begin(),seen[t].end(),true)!=seen[t].end()));\n\
    }}\nvoid fee_depot(){for(int k=0;k<450;++k){int n=1+R(8);vector<uint32_t>cost(n);G\
    \ len(n,vector<int>(n,inf));vector<RoadCostsPlusLargestStationFee::Road>e;vector<BestAdditionalServiceDepot::Road>roads;vector<int>depots;\n\
    \    for(int i=0;i<n;++i){len[i][i]=0;cost[i]=R(12);if(R(4)==0)depots.push_back(i);for(int\
    \ j=0;j<i;++j)if(R(3)==0){unsigned w=R(9);e.push_back({i,j,w});roads.push_back({i,j,w});len[i][j]=len[j][i]=int(w);}}\n\
    \    auto ans=RoadCostsPlusLargestStationFee::costs(cost,e);for(int s=0;s<n;++s){vector<int>best(n,inf);auto\
    \ walk=[&](auto&&self,int v,int mask,int w,int highest)->void{best[v]=min(best[v],w+highest);for(int\
    \ j=0;j<n;++j)if(!(mask>>j&1)&&len[v][j]<inf)self(self,j,mask|(1<<j),w+len[v][j],max(highest,int(cost[j])));};walk(walk,s,1<<s,0,int(cost[s]));for(int\
    \ j=0;j<n;++j)ck(ans[s][j]==(best[j]>=inf?-1:best[j]));}\n    auto d=floyd(len);int\
    \ radius=inf,loc=-1;for(int i=0;i<n;++i){int r=0;for(int j=0;j<n;++j){int m=d[i][j];for(int\
    \ v:depots)m=min(m,d[v][j]);r=max(r,m);}if(r<radius){radius=r;loc=i;}}auto z=BestAdditionalServiceDepot::choose(n,roads,depots);ck(z?(z->station==loc&&z->radius==radius):loc<0);\n\
    }}\nvoid directed(){for(int t=0;t<520;++t){int n=2+R(6),s=R(n),goal=R(n),budget=R(18);using\
    \ H=HighestSingleTollWithinTripBudget;using D=RouteExcludingEveryShortestRoad;vector<H::Arc>r;vector<D::Arc>e;vector<vector<int>>g(n);\n\
    \    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(R(5)==0){unsigned w=1+R(5);g[i].push_back(int(e.size()));e.push_back({i,j,w});r.push_back({i,j,w});}\n\
    \    vector<vector<int>>pay(budget+1,vector<int>(n,-1));pay[0][s]=0;int best=0;for(int\
    \ c=0;c<=budget;++c){best=max(best,pay[c][goal]);for(int v=0;v<n;++v)if(pay[c][v]>=0)for(int\
    \ id:g[v]){auto z=e[id];int next=c+int(z.length);if(next<=budget)pay[next][z.v]=max(pay[next][z.v],max(pay[c][v],int(z.length)));}}\n\
    \    auto hi=H::best(n,r,s,goal,budget);ck(hi?(int(hi->cost)==best&&r[hi->road].cost==hi->cost):!best);\n\
    \    vector<int>used(e.size());int shortest=inf;set<int>removed;auto visit=[&](auto&&f,int\
    \ u,int m,int cost,bool skip)->void{if(u==goal){if(cost<shortest){shortest=cost;if(!skip)removed.clear();}if(cost==shortest&&!skip)for(size_t\
    \ i=0;i<used.size();++i)if(used[i])removed.insert(int(i));return;}\n        for(int\
    \ id:g[u]){auto z=e[id];if(m>>z.v&1||(skip&&removed.count(id)))continue;used[id]=1;f(f,z.v,m|(1<<z.v),cost+int(z.length),skip);used[id]=0;}};visit(visit,s,1<<s,0,false);shortest=inf;visit(visit,s,1<<s,0,true);auto\
    \ z=D::solve(n,e,s,goal);ck(set<int>(z.removed.begin(),z.removed.end())==removed&&z.distance.value_or(-1)==(shortest==inf?-1:shortest));\n\
    }}\nvoid lifts(){for(int trial=0;trial<370;++trial){using A=InterchangeElevatorTravelTime;int\
    \ k=1+R(4),floors=2+R(5),s=R(floors),t=R(floors),penalty=R(7);vector<A::Lift>l(k);int\
    \ m=k*floors;G d(m,vector<int>(m,inf));for(int i=0;i<m;++i)d[i][i]=0;\n    for(int\
    \ i=0;i<k;++i){l[i].seconds_per_floor=1+R(5);for(int j=0;j<floors;++j)if(R(2))l[i].stops.push_back(j);for(int\
    \ a:l[i].stops)for(int b:l[i].stops)d[i*floors+a][i*floors+b]=abs(a-b)*l[i].seconds_per_floor;}\n\
    \    for(int i=0;i<k;++i)for(int j=0;j<i;++j)for(int a:l[i].stops)for(int b:l[j].stops)if(a==b)d[i*floors+a][j*floors+b]=d[j*floors+b][i*floors+a]=penalty;\n\
    \    d=floyd(d);int best=inf;for(int i=0;i<k;++i)if(find(l[i].stops.begin(),l[i].stops.end(),s)!=l[i].stops.end())for(int\
    \ j=0;j<k;++j)if(find(l[j].stops.begin(),l[j].stops.end(),t)!=l[j].stops.end())best=min(best,d[i*floors+s][j*floors+t]);if(s==t)best=0;\n\
    \    ck(A::minimum(l,s,t,penalty).value_or(-1)==(best==inf?-1:best));}}\nvoid\
    \ passes(){for(int tr=0;tr<460;++tr){using A=BoundedFreeRidesThroughAllowedStops;int\
    \ n=1+R(7),s=R(n),t=R(n),tickets=R(4),range=R(9);vector<int>allow(n);vector<A::Road>r;vector<vector<E>>g(n);for(int\
    \ i=0;i<n;++i){allow[i]=R(2);for(int j=0;j<i;++j)if(R(3)==0){int w=R(6);g[i].emplace_back(j,w);g[j].emplace_back(i,w);r.push_back({i,j,unsigned(w)});}}\n\
    \    vector<vector<int>>free(n);for(int start=0;start<n;++start){auto walk=[&](auto&&self,int\
    \ v,int seen,int length)->void{if(v!=start){free[start].push_back(v);if(!allow[v])return;}for(auto\
    \ [u,w]:g[v])if(!(seen>>u&1)&&length+w<=range)self(self,u,seen|(1<<u),length+w);};walk(walk,start,1<<start,0);}\n\
    \    int m=n*(tickets+1);G d(m,vector<int>(m,inf));for(int k=0;k<=tickets;++k)for(int\
    \ v=0;v<n;++v){int i=k*n+v;d[i][i]=0;for(auto [u,w]:g[v])d[i][k*n+u]=w;if(k<tickets)for(int\
    \ u:free[v])d[i][(k+1)*n+u]=0;}d=floyd(d);int best=inf;for(int k=0;k<=tickets;++k)best=min(best,d[s][k*n+t]);auto\
    \ z=A::minimum(allow,r,s,t,range,tickets);ck(z?*z==unsigned(best):best==inf);\n\
    }}\nvoid words_nights(){for(int tr=0;tr<500;++tr){int n=1+R(7),s=R(n),t=R(n);using\
    \ W=DifferentInitialWordTransferRoute;vector<W::Word>w;vector<vector<E>>g(n);using\
    \ N=OvernightOnlyScheduledTransfers;vector<N::Trip>ride;\n    for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)if(R(6)==0){int a=R(4),len=1+R(5),id=int(w.size());w.push_back({i,j,string(len,char('a'+a))});g[i].emplace_back(j,id);g[j].emplace_back(i,id);ride.push_back({i,j,R(25),1+R(20)});}\n\
    \    vector<vector<int>>best(n,vector<int>(5,inf));best[s][4]=0;for(int h=0;h<5*n;++h)for(int\
    \ v=0;v<n;++v)for(auto[u,id]:g[v]){int a=w[id].text[0]-'a',l=int(w[id].text.size());for(int\
    \ b=0;b<5;++b)if(a!=b)best[u][a]=min(best[u][a],best[v][b]+l);}\n    int expected=*min_element(best[t].begin(),best[t].end());auto\
    \ wz=W::minimum(n,w,s,t);ck(wz?*wz==unsigned(expected):expected==inf);\n    vector<vector<char>>at(24*n+13,vector<char>(n));at[0][s]=true;for(int\
    \ h=0;h<24*n+12;++h){for(int v=0;v<n;++v)at[h+1][v]|=at[h][v];for(auto[a,b,dep,len]:ride){int\
    \ d=(dep+6)%24;if(d==h%24&&d+len<=12&&h+len<int(at.size())&&at[h][a])at[h+len][b]=1;}}\n\
    \    int minnight=-1;for(int h=0;h<int(at.size());++h)if(at[h][t]){minnight=h/24;break;}ck(N::minimum(n,ride,s,t).value_or(-1)==minnight);\n\
    }}\nint main(){meet_and_energy();fee_depot();directed();lifts();passes();words_nights();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/SeparateRoadSystemMeetingStations.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  - daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
  - daily/algorithm/RoadCostsPlusLargestStationFee.hpp
  - daily/algorithm/HighestSingleTollWithinTripBudget.hpp
  - daily/algorithm/InterchangeElevatorTravelTime.hpp
  - daily/algorithm/BestAdditionalServiceDepot.hpp
  - daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
  - daily/algorithm/DifferentInitialWordTransferRoute.hpp
  - daily/algorithm/RouteExcludingEveryShortestRoad.hpp
  - daily/algorithm/OvernightOnlyScheduledTransfers.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_39.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_39.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_39.cpp
- /library/tests/sequence_transport/batch2_39.cpp.html
title: tests/sequence_transport/batch2_39.cpp
---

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
    \ \"tests/sequence_transport/official2_39.cpp\"\n#include <iostream>\n#line 13\
    \ \"tests/sequence_transport/official2_39.cpp\"\n#include <sstream>\n#line 15\
    \ \"tests/sequence_transport/official2_39.cpp\"\nusing namespace std;using namespace\
    \ eez::daily;int I(){int x;cin>>x;return x;}string S(){string x;cin>>x;return\
    \ x;}\nint main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int\
    \ n;\nif(id==\"uva10171\"){while(cin>>n&&n){vector<SeparateRoadSystemMeetingStations::Arc>a,b;while(n--){char\
    \ c,f,u,v;int w;cin>>c>>f>>u>>v>>w;auto& e=c=='Y'?a:b;e.push_back({u-'A',v-'A',unsigned(w)});if(f=='B')e.push_back({v-'A',u-'A',unsigned(w)});}char\
    \ u,v;cin>>u>>v;auto r=SeparateRoadSystemMeetingStations::best(26,a,b,u-'A',v-'A');if(!r)cout<<\"\
    You will never meet.\\n\";else{cout<<r->cost;for(int j:r->stations)cout<<' '<<char('A'+j);cout<<'\\\
    n';}}}\nelse if(id==\"uva10557\"){while(cin>>n&&n!=-1){vector<int32_t>v(n);vector<pair<int,int>>e;for(int\
    \ i=0;i<n;++i){int k;cin>>v[i]>>k;while(k--)e.emplace_back(i,I()-1);}cout<<(StrictlyPositiveEnergyItinerary::can(v,e,0,n-1,100)?\"\
    winnable\":\"hopeless\")<<'\\n';}}\nelse if(id==\"uva10246\"){int m,q,tc=0;while(cin>>n>>m>>q&&n){vector<uint32_t>w(n);for(auto&x:w)cin>>x;vector<RoadCostsPlusLargestStationFee::Road>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}auto\
    \ z=RoadCostsPlusLargestStationFee::costs(w,e);cout<<\"Case #\"<<++tc<<'\\n';while(q--){int\
    \ a=I()-1,b=I()-1;cout<<z[a][b]<<'\\n';}}}\nelse if(id==\"uva12047\"){int tc=I();while(tc--){int\
    \ v=I(),m=I(),s=I()-1,t=I()-1,lim=I();vector<HighestSingleTollWithinTripBudget::Arc>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}auto\
    \ z=HighestSingleTollWithinTripBudget::best(v,e,s,t,unsigned(lim));cout<<(z?int64_t(z->cost):-1)<<'\\\
    n';}}\nelse if(id==\"uva10801\"){int k;while(cin>>n>>k){vector<InterchangeElevatorTravelTime::Lift>l(n);for(auto&\
    \ x:l)cin>>x.seconds_per_floor;string row;getline(cin,row);for(auto&x:l){getline(cin,row);istringstream\
    \ in(row);uint16_t f;while(in>>f)x.stops.push_back(f);}auto z=InterchangeElevatorTravelTime::minimum(l,0,static_cast<uint16_t>(k));if(z)cout<<*z<<'\\\
    n';else cout<<\"IMPOSSIBLE\\n\";}}\nelse if(id==\"uva10278\"){int tc=I();string\
    \ line;getline(cin,line);while(tc--){while(getline(cin,line)&&line.empty()){}istringstream\
    \ h(line);int f,v;h>>f>>v;vector<int>already;while(f--){getline(cin,line);already.push_back(stoi(line)-1);}vector<BestAdditionalServiceDepot::Road>e;while(getline(cin,line)&&!line.empty()){istringstream\
    \ read(line);int a,b;uint32_t w;read>>a>>b>>w;e.push_back({a-1,b-1,w});}auto z=BestAdditionalServiceDepot::choose(v,e,already);if(!z)return\
    \ 1;cout<<z->station+1<<'\\n';}}\nelse if(id==\"uva10269\"){int tc=I();while(tc--){int\
    \ villages=I(),castles=I(),m=I(),l=I(),k=I();vector<int>through(villages+castles);for(int\
    \ i=0;i<villages;++i)through[i]=1;vector<BoundedFreeRidesThroughAllowedStops::Road>e(m);for(auto&[a,b,d]:e){a=I()-1;b=I()-1;cin>>d;}auto\
    \ z=BoundedFreeRidesThroughAllowedStops::minimum(through,e,villages+castles-1,0,l,k);if(!z)return\
    \ 1;cout<<*z<<'\\n';}}\nelse if(id==\"uva11492\"){while(cin>>n&&n){map<string,int>\
    \ ids;auto put=[&](const string& name){return ids.emplace(name,int(ids.size())).first->second;};int\
    \ s=put(S()),t=put(S());vector<DifferentInitialWordTransferRoute::Word>e;while(n--){int\
    \ u=put(S()),v=put(S());e.push_back({u,v,S()});}auto z=DifferentInitialWordTransferRoute::minimum(int(ids.size()),e,s,t);if(z)cout<<*z<<'\\\
    n';else cout<<\"impossivel\\n\";}}\nelse if(id==\"uva12144\"){int m;while(cin>>n>>m&&n){int\
    \ s=I(),t=I();vector<RouteExcludingEveryShortestRoad::Arc>e(m);for(auto&[a,b,w]:e){a=I();b=I();cin>>w;}cout<<RouteExcludingEveryShortestRoad::solve(n,e,s,t).distance.value_or(-1)<<'\\\
    n';}}\nelse if(id==\"uva10187\"){int tc=I();for(int j=1;j<=tc;++j){int m=I();map<string,int>ids;auto\
    \ put=[&](const string& name){return ids.emplace(name,int(ids.size())).first->second;};vector<OvernightOnlyScheduledTransfers::Trip>e;while(m--){int\
    \ a=put(S()),b=put(S()),h=I(),d=I();e.push_back({a,b,h,d});}int s=put(S()),t=put(S());auto\
    \ z=OvernightOnlyScheduledTransfers::minimum(int(ids.size()),e,s,t);cout<<\"Test\
    \ Case \"<<j<<\".\\n\";if(!z)cout<<\"There is no route Vladimir can take.\\n\"\
    ;else cout<<\"Vladimir needs \"<<*z<<\" litre(s) of blood.\\n\";}}\nelse return\
    \ 3;\n}\n"
  code: '#include "daily/algorithm/SeparateRoadSystemMeetingStations.hpp"

    #include "daily/algorithm/StrictlyPositiveEnergyItinerary.hpp"

    #include "daily/algorithm/RoadCostsPlusLargestStationFee.hpp"

    #include "daily/algorithm/HighestSingleTollWithinTripBudget.hpp"

    #include "daily/algorithm/InterchangeElevatorTravelTime.hpp"

    #include "daily/algorithm/BestAdditionalServiceDepot.hpp"

    #include "daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp"

    #include "daily/algorithm/DifferentInitialWordTransferRoute.hpp"

    #include "daily/algorithm/RouteExcludingEveryShortestRoad.hpp"

    #include "daily/algorithm/OvernightOnlyScheduledTransfers.hpp"

    #include <iostream>

    #include <string>

    #include <sstream>

    #include <map>

    using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}string
    S(){string x;cin>>x;return x;}

    int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n;

    if(id=="uva10171"){while(cin>>n&&n){vector<SeparateRoadSystemMeetingStations::Arc>a,b;while(n--){char
    c,f,u,v;int w;cin>>c>>f>>u>>v>>w;auto& e=c==''Y''?a:b;e.push_back({u-''A'',v-''A'',unsigned(w)});if(f==''B'')e.push_back({v-''A'',u-''A'',unsigned(w)});}char
    u,v;cin>>u>>v;auto r=SeparateRoadSystemMeetingStations::best(26,a,b,u-''A'',v-''A'');if(!r)cout<<"You
    will never meet.\n";else{cout<<r->cost;for(int j:r->stations)cout<<'' ''<<char(''A''+j);cout<<''\n'';}}}

    else if(id=="uva10557"){while(cin>>n&&n!=-1){vector<int32_t>v(n);vector<pair<int,int>>e;for(int
    i=0;i<n;++i){int k;cin>>v[i]>>k;while(k--)e.emplace_back(i,I()-1);}cout<<(StrictlyPositiveEnergyItinerary::can(v,e,0,n-1,100)?"winnable":"hopeless")<<''\n'';}}

    else if(id=="uva10246"){int m,q,tc=0;while(cin>>n>>m>>q&&n){vector<uint32_t>w(n);for(auto&x:w)cin>>x;vector<RoadCostsPlusLargestStationFee::Road>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}auto
    z=RoadCostsPlusLargestStationFee::costs(w,e);cout<<"Case #"<<++tc<<''\n'';while(q--){int
    a=I()-1,b=I()-1;cout<<z[a][b]<<''\n'';}}}

    else if(id=="uva12047"){int tc=I();while(tc--){int v=I(),m=I(),s=I()-1,t=I()-1,lim=I();vector<HighestSingleTollWithinTripBudget::Arc>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}auto
    z=HighestSingleTollWithinTripBudget::best(v,e,s,t,unsigned(lim));cout<<(z?int64_t(z->cost):-1)<<''\n'';}}

    else if(id=="uva10801"){int k;while(cin>>n>>k){vector<InterchangeElevatorTravelTime::Lift>l(n);for(auto&
    x:l)cin>>x.seconds_per_floor;string row;getline(cin,row);for(auto&x:l){getline(cin,row);istringstream
    in(row);uint16_t f;while(in>>f)x.stops.push_back(f);}auto z=InterchangeElevatorTravelTime::minimum(l,0,static_cast<uint16_t>(k));if(z)cout<<*z<<''\n'';else
    cout<<"IMPOSSIBLE\n";}}

    else if(id=="uva10278"){int tc=I();string line;getline(cin,line);while(tc--){while(getline(cin,line)&&line.empty()){}istringstream
    h(line);int f,v;h>>f>>v;vector<int>already;while(f--){getline(cin,line);already.push_back(stoi(line)-1);}vector<BestAdditionalServiceDepot::Road>e;while(getline(cin,line)&&!line.empty()){istringstream
    read(line);int a,b;uint32_t w;read>>a>>b>>w;e.push_back({a-1,b-1,w});}auto z=BestAdditionalServiceDepot::choose(v,e,already);if(!z)return
    1;cout<<z->station+1<<''\n'';}}

    else if(id=="uva10269"){int tc=I();while(tc--){int villages=I(),castles=I(),m=I(),l=I(),k=I();vector<int>through(villages+castles);for(int
    i=0;i<villages;++i)through[i]=1;vector<BoundedFreeRidesThroughAllowedStops::Road>e(m);for(auto&[a,b,d]:e){a=I()-1;b=I()-1;cin>>d;}auto
    z=BoundedFreeRidesThroughAllowedStops::minimum(through,e,villages+castles-1,0,l,k);if(!z)return
    1;cout<<*z<<''\n'';}}

    else if(id=="uva11492"){while(cin>>n&&n){map<string,int> ids;auto put=[&](const
    string& name){return ids.emplace(name,int(ids.size())).first->second;};int s=put(S()),t=put(S());vector<DifferentInitialWordTransferRoute::Word>e;while(n--){int
    u=put(S()),v=put(S());e.push_back({u,v,S()});}auto z=DifferentInitialWordTransferRoute::minimum(int(ids.size()),e,s,t);if(z)cout<<*z<<''\n'';else
    cout<<"impossivel\n";}}

    else if(id=="uva12144"){int m;while(cin>>n>>m&&n){int s=I(),t=I();vector<RouteExcludingEveryShortestRoad::Arc>e(m);for(auto&[a,b,w]:e){a=I();b=I();cin>>w;}cout<<RouteExcludingEveryShortestRoad::solve(n,e,s,t).distance.value_or(-1)<<''\n'';}}

    else if(id=="uva10187"){int tc=I();for(int j=1;j<=tc;++j){int m=I();map<string,int>ids;auto
    put=[&](const string& name){return ids.emplace(name,int(ids.size())).first->second;};vector<OvernightOnlyScheduledTransfers::Trip>e;while(m--){int
    a=put(S()),b=put(S()),h=I(),d=I();e.push_back({a,b,h,d});}int s=put(S()),t=put(S());auto
    z=OvernightOnlyScheduledTransfers::minimum(int(ids.size()),e,s,t);cout<<"Test
    Case "<<j<<".\n";if(!z)cout<<"There is no route Vladimir can take.\n";else cout<<"Vladimir
    needs "<<*z<<" litre(s) of blood.\n";}}

    else return 3;

    }

    '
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
  path: tests/sequence_transport/official2_39.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_39.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_39.cpp
- /library/tests/sequence_transport/official2_39.cpp.html
title: tests/sequence_transport/official2_39.cpp
---

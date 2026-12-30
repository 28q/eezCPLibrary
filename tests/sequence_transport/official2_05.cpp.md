---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/OrderedColorLineTour.hpp
    title: "\u30E9\u30D9\u30EB\u6607\u9806\u306B\u5168\u6307\u5B9A\u70B9\u3092\u8A2A\
      \u554F\u3059\u308B\u4E00\u6B21\u5143\u6700\u77ED\u5DE1\u56DE"
  - icon: ':warning:'
    path: daily/algorithm/PalindromeLabeledItinerary.hpp
    title: "\u8FBA\u30E9\u30D9\u30EB\u5217\u304C\u56DE\u6587\u3068\u306A\u308B\u30B0\
      \u30E9\u30D5\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/PipelineTransitCompletion.hpp
    title: "\u76F4\u5217\u5DE5\u7A0B\u306E\u5358\u4F4D\u6642\u523B\u5BB9\u91CF\u30FB\
      \u51E6\u7406\u6642\u9593\u4ED8\u304D\u306E\u6700\u7D42\u5B8C\u4E86\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/QuadraticDayReturnEarnings.hpp
    title: "\u9589\u6B69\u9053\u306E\u9802\u70B9\u5229\u5F97\u548C\u304B\u3089\u6B69\
      \u6570\u4E8C\u4E57\u8CBB\u7528\u3092\u5F15\u3044\u305F\u6700\u5927\u5024"
  - icon: ':warning:'
    path: daily/algorithm/RequiredTransferHubRoutes.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u306E\u5C11\u306A\u304F\u3068\u3082\
      \u4E00\u9802\u70B9\u3092\u7D4C\u7531\u3059\u308B\u6700\u77ED\u8DDD\u96E2\u30AF\
      \u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/SafeLandingDiceRoute.hpp
    title: "\u7981\u6B62\u6DFB\u5B57\u3092\u907F\u3051\u308B 1\u301CM \u306E\u52A0\
      \u7B97\u3067\u6307\u5B9A\u4F4D\u7F6E\u306B\u5230\u9054\u3059\u308B\u6700\u77ED\
      \u5217"
  - icon: ':warning:'
    path: daily/algorithm/SharedCommuteShortcut.hpp
    title: "\u56FA\u5B9A\u6700\u77ED\u8DEF\u6728\u306E\u4E00\u9802\u70B9\u304B\u3089\
      \u7D42\u70B9\u3078\u306E\u77ED\u7D61\u3067\u7DCF\u8DDD\u96E2\u3092\u6700\u5C0F\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/SingleReversedArcRoundtrip.hpp
    title: "\u4E00\u5EA6\u306E\u8FBA\u9006\u8D70\u3092\u8A31\u3059\u6709\u5411\u30B0\
      \u30E9\u30D5\u306E\u6700\u5927\u7570\u306A\u308B\u9802\u70B9\u6570\u306E\u9589\
      \u6B69\u9053"
  - icon: ':warning:'
    path: daily/algorithm/SkybridgeElevatorRoutes.hpp
    title: "\u90E8\u5206\u9AD8\u3055\u533A\u9593\u306E\u5782\u76F4\u79FB\u52D5\u3092\
      \u8A31\u3059\u591A\u5C64\u5B8C\u5168\u30B0\u30E9\u30D5\u6700\u77ED\u8DDD\u96E2\
      \u7167\u4F1A"
  - icon: ':warning:'
    path: daily/algorithm/StationTrackModeSwitches.hpp
    title: "\u8FBA\u8272\u4E8C\u7A2E\u985E\u30FB\u6307\u5B9A\u9802\u70B9\u3067\u306E\
      \u5229\u7528\u53EF\u80FD\u8272\u53CD\u8EE2\u4ED8\u304D\u30B0\u30E9\u30D5\u6700\
      \u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OrderedColorLineTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedColorLineTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedColorLineTour.hpp\"\
    \n#include <map>\n#include <utility>\n\nnamespace eez::daily {\nstruct LineColorItem{std::int32_t\
    \ coordinate,color;};\ninline std::uint64_t ordered_color_line_tour(std::span<const\
    \ LineColorItem>items,std::int32_t start,std::int32_t finish){\n    using namespace\
    \ transport_detail;size(items.size());using I=std::int32_t;std::map<I,std::pair<I,I>>\
    \ ext;\n    for(auto [x,c]:items){auto [it,fresh]=ext.emplace(c,std::pair{x,x});if(!fresh){auto&\
    \ [l,r]=it->second;l=std::min(l,x);r=std::max(r,x);}}\n    auto gap=[](I a,I b)->U{return\
    \ a<b?std::int64_t(b)-a:std::int64_t(a)-b;};I from_l=start,from_r=start;U x=0,y=0;\n\
    \    for(auto [color,p]:ext){(void)color;auto [l,r]=p;U width=gap(l,r);\n    \
    \    U end_l=std::min(x+gap(from_l,r),y+gap(from_r,r))+width;\n        U end_r=std::min(x+gap(from_l,l),y+gap(from_r,l))+width;\n\
    \        x=end_l;y=end_r;from_l=l;from_r=r;}\n    return std::min(x+gap(from_l,finish),y+gap(from_r,finish));\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SafeLandingDiceRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SafeLandingDiceRoute.hpp.html\n\
    #line 4 \"daily/algorithm/SafeLandingDiceRoute.hpp\"\n#include <optional>\n\n\
    namespace eez::daily {\ninline std::optional<std::vector<int>> safe_landing_dice_route(std::span<const\
    \ int> safe,int max_step){\n    using namespace transport_detail;int n=size(safe.size());check(n>0&&max_step>0);bits(safe);if(!safe.front()||!safe.back())return\
    \ {};\n    std::vector<int>jumps;int cur=n-1;\n    while(cur){int p=std::max(0,cur-max_step);while(p<cur&&!safe[p])++p;\n\
    \        if(p==cur)return {};\n        jumps.push_back(cur-p);cur=p;}\n    std::reverse(jumps.begin(),jumps.end());return\
    \ jumps;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StationTrackModeSwitches.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationTrackModeSwitches.hpp.html\n\
    #line 4 \"daily/algorithm/StationTrackModeSwitches.hpp\"\n#include <deque>\n#line\
    \ 6 \"daily/algorithm/StationTrackModeSwitches.hpp\"\n\nnamespace eez::daily {\n\
    struct SwitchRail{int u,v,mode;};\ninline std::vector<int> track_mode_rides(int\
    \ n,std::span<const SwitchRail>roads,std::span<const int> switches,int s,int mode){\n\
    \    using namespace transport_detail;check(s>=0&&s<n&&n<=std::numeric_limits<int>::max()/2&&(mode==0||mode==1));\n\
    \    std::vector<std::vector<std::pair<int,int>>>g(2*n);\n    for(auto [a,b,m]:roads){check(a>=0&&a<n&&b>=0&&b<n&&(m==0||m==1));a+=m*n;b+=m*n;g[a].emplace_back(b,1);g[b].emplace_back(a,1);}\n\
    \    for(int v:switches){check(v>=0&&v<n);g[v].emplace_back(v+n,0);g[v+n].emplace_back(v,0);}\n\
    \    constexpr int inf=std::numeric_limits<int>::max();std::vector<int>d(2*n,inf);std::deque<std::pair<int,int>>q;q.emplace_back(s+mode*n,0);d[s+mode*n]=0;\n\
    \    while(!q.empty()){auto [u,x]=q.front();q.pop_front();if(d[u]!=x)continue;\n\
    \        for(auto [v,c]:g[u])if(x+c<d[v]){d[v]=x+c;if(c)q.emplace_back(v,x+c);else\
    \ q.emplace_front(v,x);}}\n    for(int v=0;v<n;++v){d[v]=std::min(d[v],d[n+v]);if(d[v]==inf)d[v]=-1;}d.resize(n);return\
    \ d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PalindromeLabeledItinerary.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromeLabeledItinerary.hpp.html\n\
    #line 5 \"daily/algorithm/PalindromeLabeledItinerary.hpp\"\n#include <queue>\n\
    #line 7 \"daily/algorithm/PalindromeLabeledItinerary.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MarkedArc{int from,to;std::uint32_t label;};\ninline std::optional<std::uint64_t>\
    \ palindrome_itinerary_length(int n,std::span<const MarkedArc>arcs,int s,int t,std::size_t\
    \ state_limit=4000000){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);if(std::size_t(n)>state_limit/std::size_t(n))throw\
    \ std::length_error(\"palindrome itinerary state cap\");\n    using P=std::pair<int,std::uint32_t>;std::vector<std::vector<P>>in(n),out(n);for(auto\
    \ [u,v,c]:arcs){check(u>=0&&u<n&&v>=0&&v<n);out[u].emplace_back(v,c);in[v].emplace_back(u,c);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(std::size_t(n)*n,inf);std::queue<std::pair<int,int>>q;\n\
    \    auto insert=[&](int u,int v,U k){auto& f=d[std::size_t(u)*n+v];if(f==inf){f=k;q.emplace(u,v);}};\n\
    \    for(int v=0;v<n;++v)insert(v,v,0);\n    for(auto [u,v,c]:arcs){(void)c;insert(u,v,1);}\n\
    \    while(!q.empty()){auto [u,v]=q.front();q.pop();U x=d[std::size_t(u)*n+v];if(u==s&&v==t)return\
    \ x;\n        for(auto [a,c]:in[u])for(auto [b,f]:out[v])if(c==f)insert(a,b,x+2);}\n\
    \    return {};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PipelineTransitCompletion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PipelineTransitCompletion.hpp.html\n\
    #line 5 \"daily/algorithm/PipelineTransitCompletion.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PipelineStage{std::uint64_t seats,transit;};\ninline std::optional<std::uint64_t>\
    \ pipeline_completion(std::uint64_t people,std::span<const PipelineStage> stages){\n\
    \    using namespace transport_detail;if(!people||stages.empty())return 0;\n \
    \   U cap=std::numeric_limits<U>::max();for(auto e:stages)cap=std::min(cap,e.seats);if(!cap)return\
    \ {};\n    U t=(people-1)/cap;for(auto e:stages)t=add(t,e.transit);return t;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/QuadraticDayReturnEarnings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticDayReturnEarnings.hpp.html\n\
    #line 6 \"daily/algorithm/QuadraticDayReturnEarnings.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t,std::uint64_t> quadratic_day_return(std::span<const\
    \ std::uint32_t>reward,\n        std::span<const std::pair<int,int>>arcs,int s,std::uint32_t\
    \ c,std::uint64_t day_limit=1000000){\n    using namespace transport_detail;int\
    \ n=size(reward.size());check(s>=0&&s<n&&c>0);for(auto [u,v]:arcs)check(u>=0&&u<n&&v>=0&&v<n);\n\
    \    U days=*std::max_element(reward.begin(),reward.end())/c;if(days>day_limit)throw\
    \ std::length_error(\"quadratic return day cap\");\n    std::vector<std::optional<U>>d(n),next(n);d[s]=0;std::pair<U,U>ans{0,0};for(U\
    \ day=1;day<=days;++day){\n        std::fill(next.begin(),next.end(),std::nullopt);for(auto\
    \ [u,v]:arcs)if(d[u]){U x=*d[u]+reward[v];if(!next[v]||x>*next[v])next[v]=x;}\n\
    \        d.swap(next);U penalty=U(c)*day*day;if(d[s]&&*d[s]>penalty&&*d[s]-penalty>ans.first)ans={*d[s]-penalty,day};}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SharedCommuteShortcut.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedCommuteShortcut.hpp.html\n\
    #line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 7 \"daily/graph/ShortestPath.hpp\"\
    \n#include <functional>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/SharedCommuteShortcut.hpp\"\n\
    #include <numeric>\n#line 7 \"daily/algorithm/SharedCommuteShortcut.hpp\"\n\n\
    namespace eez::daily {\nstruct CommuteRoad{int u,v;std::uint32_t length;};\ninline\
    \ std::pair<std::uint64_t,int> shared_commute_shortcut(std::span<const std::uint32_t>demand,std::span<const\
    \ CommuteRoad>roads,int home,std::uint32_t time){\n    using namespace transport_detail;int\
    \ n=size(demand.size());check(home>=0&&home<n);WeightedDigraph g(n);\n    for(auto\
    \ [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \    auto d=dijkstra(g,home).dist;std::vector<int> order;std::vector<U> mass(demand.begin(),demand.end());\n\
    \    for(int i=0;i<n;++i){check(d[i]||!demand[i]);if(d[i])order.push_back(i);}\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return *d[a]>*d[b];});std::pair<U,int>ans{0,0};\n\
    \    for(int u:order){if(U(*d[u])>time){U cut=U(*d[u])-time;if(mass[u]>std::numeric_limits<U>::max()/cut)throw\
    \ std::overflow_error(\"commute savings\");\n            U value=mass[u]*cut;if(value>ans.first||(value==ans.first&&u<ans.second))ans={value,u};}\n\
    \        if(u==home)continue;\n        int parent=n;for(auto [v,w]:g[u])if(d[v]&&*d[u]-w==*d[v])parent=std::min(parent,v);\n\
    \        mass[parent]+=mass[u];}\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/SkybridgeElevatorRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeElevatorRoutes.hpp.html\n\
    #line 6 \"daily/algorithm/SkybridgeElevatorRoutes.hpp\"\n#include <bit>\n\nnamespace\
    \ eez::daily {\nstruct LiftSpan{int building;std::int32_t low,high;};\nclass SkybridgeElevatorRoutes{\n\
    \    using I=std::int32_t;using U=std::uint64_t;using P=std::pair<I,I>;\n    std::vector<std::vector<P>>\
    \ local_;std::vector<I> starts_,upper_,ends_;std::vector<std::vector<int>> jump_;\n\
    \    P reach(int a,I x)const{const auto& row=local_[a];auto it=std::upper_bound(row.begin(),row.end(),P{x,std::numeric_limits<I>::max()});\n\
    \        if(it!=row.begin()){--it;if(x<=it->second)return *it;}return {x,x};}\n\
    \    std::optional<I> advance(I x)const{auto it=std::upper_bound(starts_.begin(),starts_.end(),x);if(it==starts_.begin())return\
    \ {};\n        I y=upper_[std::size_t(it-starts_.begin()-1)];return y>x?std::optional<I>(y):std::nullopt;}\n\
    public:\n    SkybridgeElevatorRoutes(int n,std::span<const LiftSpan> lifts){using\
    \ namespace transport_detail;check(n>=0);size(lifts.size());local_.resize(n);\n\
    \        for(auto [a,l,r]:lifts){check(a>=0&&a<n&&l<=r);local_[a].emplace_back(l,r);}std::vector<P>ranges;\n\
    \        for(auto& row:local_){std::sort(row.begin(),row.end());std::vector<P>\
    \ v;\n            for(auto [l,r]:row){if(v.empty()||v.back().second<l)v.emplace_back(l,r);else\
    \ v.back().second=std::max(v.back().second,r);}\n            row.swap(v);ranges.insert(ranges.end(),row.begin(),row.end());}\n\
    \        std::sort(ranges.begin(),ranges.end());for(auto [l,r]:ranges){starts_.push_back(l);upper_.push_back(upper_.empty()?r:std::max(upper_.back(),r));ends_.push_back(r);}\n\
    \        std::sort(ends_.begin(),ends_.end());ends_.erase(std::unique(ends_.begin(),ends_.end()),ends_.end());int\
    \ h=size(ends_.size());\n        if(!h)return;\n        jump_.assign(std::bit_width(unsigned(h)),std::vector<int>(h));\n\
    \        for(int i=0;i<h;++i){auto y=advance(ends_[i]);jump_[0][i]=y?int(std::lower_bound(ends_.begin(),ends_.end(),*y)-ends_.begin()):i;}\n\
    \        for(std::size_t k=1;k<jump_.size();++k)for(int i=0;i<h;++i)jump_[k][i]=jump_[k-1][jump_[k-1][i]];\n\
    \    }\n    std::optional<U> travel(int a,I y,int b,I w)const{using namespace\
    \ transport_detail;check(a>=0&&std::size_t(a)<local_.size()&&b>=0&&std::size_t(b)<local_.size());\n\
    \        if(y>w){std::swap(a,b);std::swap(y,w);}U vertical=U(std::int64_t(w)-y);I\
    \ x=reach(a,y).second;\n        if(a==b&&x>=w)return vertical;\n        I goal=reach(b,w).first;if(x>=goal)return\
    \ vertical+1;\n        auto first=advance(x);if(!first)return {};U inside=1;int\
    \ i=int(std::lower_bound(ends_.begin(),ends_.end(),*first)-ends_.begin());\n \
    \       if(ends_[i]<goal){for(int k=int(jump_.size())-1;k>=0;--k){int j=jump_[k][i];if(j!=i&&ends_[j]<goal){i=j;inside+=U(1)<<k;}}\n\
    \            if(ends_[jump_[0][i]]<goal)return {};\n            ++inside;}\n \
    \       return vertical+inside+1;\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/SingleReversedArcRoundtrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleReversedArcRoundtrip.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/SingleReversedArcRoundtrip.hpp\"\
    \n\nnamespace eez::daily {\ninline int single_reverse_roundtrip(int n,std::span<const\
    \ std::pair<int,int>>arcs,int s){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}auto\
    \ sc=strongly_connected_components(g);\n    int k=size(sc.groups.size()),home=sc.id[s];std::vector<int>p(k,-1),q(k,-1);p[home]=q[home]=size(sc.groups[home].size());\n\
    \    for(int u=0;u<k;++u)if(p[u]>=0)for(int v:sc.dag[u])p[v]=std::max(p[v],p[u]+size(sc.groups[v].size()));\n\
    \    for(int u=k-1;u>=0;--u)for(int v:sc.dag[u])if(q[v]>=0)q[u]=std::max(q[u],q[v]+size(sc.groups[u].size()));\n\
    \    int ans=p[home];for(int u=0;u<k;++u)for(int v:sc.dag[u])if(q[u]>=0&&p[v]>=0)ans=std::max(ans,q[u]-q[home]+p[v]);return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RequiredTransferHubRoutes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredTransferHubRoutes.hpp.html\n\
    #line 6 \"daily/algorithm/RequiredTransferHubRoutes.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct HubFareArc{int from,to;std::uint32_t cost;};\nclass RequiredTransferHubRoutes{\n\
    \    int n_;using I=std::optional<std::int64_t>;\n    std::vector<std::vector<I>>from_,to_;\n\
    public:\n    RequiredTransferHubRoutes(int n,std::span<const HubFareArc>arcs,std::span<const\
    \ int>hubs):n_(n){using namespace transport_detail;check(n>=0);\n        WeightedDigraph\
    \ g(n),r(n);for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});r[v].push_back({u,w});}\n\
    \        std::vector<int>h(hubs.begin(),hubs.end());for(int v:h)check(v>=0&&v<n);std::sort(h.begin(),h.end());h.erase(std::unique(h.begin(),h.end()),h.end());\n\
    \        for(int v:h){from_.push_back(dijkstra(g,v).dist);to_.push_back(dijkstra(r,v).dist);}}\n\
    \    std::optional<std::uint64_t> fare(int s,int t)const{using namespace transport_detail;check(s>=0&&s<n_&&t>=0&&t<n_);std::optional<U>best;\n\
    \        for(std::size_t i=0;i<from_.size();++i)if(to_[i][s]&&from_[i][t]){U val=U(*to_[i][s])+U(*from_[i][t]);if(!best||val<*best)best=val;}\n\
    \        return best;}\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_05.cpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace std;using namespace\
    \ eez::daily;\nint main(int argc,char**argv){if(argc!=2)return 1;string mode=argv[1];uint64_t\
    \ count;cin>>count;\n    if(mode==\"abc123_c\"){vector<PipelineStage>st(5);for(auto&\
    \ e:st){e.transit=1;cin>>e.seats;}cout<<pipeline_completion(count,st).value()<<\"\
    \\n\";return 0;}\n    int n=count,m,k;auto pairs=[&](int len){vector<pair<int,int>>e(len);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return\
    \ e;};\n    if(mode==\"abc197_e\"){vector<LineColorItem>x(n);for(auto&[p,c]:x)cin>>p>>c;cout<<ordered_color_line_tour(x,0,0)<<\"\
    \\n\";}\n    else if(mode==\"abc146_f\"){cin>>m;string s;cin>>s;vector<int>safe;for(char\
    \ c:s)safe.push_back(c=='0');auto a=safe_landing_dice_route(safe,m);if(a){for(int\
    \ j:*a)cout<<j<<\" \";cout<<\"\\n\";}else cout<<\"-1\\n\";}\n    else if(mode==\"\
    abc277_e\"){cin>>m>>k;vector<SwitchRail>e(m);for(auto&[u,v,z]:e){cin>>u>>v>>z;--u;--v;}vector<int>sw(k);for(int&u:sw){cin>>u;--u;}cout<<track_mode_rides(n,e,sw,0,1).back()<<\"\
    \\n\";}\n    else if(mode==\"abc197_f\"){cin>>m;vector<MarkedArc>e;while(m--){int\
    \ u,v;char c;cin>>u>>v>>c;--u;--v;e.push_back({u,v,unsigned(c)});e.push_back({v,u,unsigned(c)});}\n\
    \        auto r=palindrome_itinerary_length(n,e,0,n-1);if(r)cout<<*r<<\"\\n\"\
    ;else cout<<\"-1\\n\";}\n    else if(mode==\"abc254_g\"){int q;cin>>m>>q;vector<LiftSpan>lifts(m);for(auto&[b,x,y]:lifts){cin>>b>>x>>y;--b;}SkybridgeElevatorRoutes\
    \ board(n,lifts);\n        while(q--){int a,b,y,w;cin>>a>>y>>b>>w;auto v=board.travel(a-1,y,b-1,w);if(v)cout<<*v<<\"\
    \\n\";else cout<<\"-1\\n\";}}\n    else if(mode==\"usaco_time\"){uint32_t c;cin>>m>>c;vector<uint32_t>p(n);for(auto&x:p)cin>>x;cout<<quadratic_day_return(p,pairs(m),0,c).first<<\"\
    \\n\";}\n    else if(mode==\"usaco_shortcut\"){uint32_t t;cin>>m>>t;vector<uint32_t>p(n);for(auto&x:p)cin>>x;vector<CommuteRoad>r(m);for(auto&[a,b,w]:r){cin>>a>>b>>w;--a;--b;}cout<<shared_commute_shortcut(p,r,0,t).first<<\"\
    \\n\";}\n    else if(mode==\"usaco_grass\"){cin>>m;cout<<single_reverse_roundtrip(n,pairs(m),0)<<\"\
    \\n\";}\n    else if(mode==\"usaco_vacation\"){int q;cin>>m>>k>>q;vector<HubFareArc>e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}vector<int>h(k);for(auto&x:h){cin>>x;--x;}RequiredTransferHubRoutes\
    \ r(n,e,h);uint64_t sum=0;int valid=0;\n        while(q--){int u,v;cin>>u>>v;auto\
    \ cost=r.fare(u-1,v-1);if(cost){++valid;sum+=*cost;}}cout<<valid<<\"\\n\"<<sum<<\"\
    \\n\";}\n    else return 1;\n}\n"
  code: "#include \"daily/algorithm/OrderedColorLineTour.hpp\"\n#include \"daily/algorithm/SafeLandingDiceRoute.hpp\"\
    \n#include \"daily/algorithm/StationTrackModeSwitches.hpp\"\n#include \"daily/algorithm/PalindromeLabeledItinerary.hpp\"\
    \n#include \"daily/algorithm/PipelineTransitCompletion.hpp\"\n#include \"daily/algorithm/QuadraticDayReturnEarnings.hpp\"\
    \n#include \"daily/algorithm/SharedCommuteShortcut.hpp\"\n#include \"daily/algorithm/SkybridgeElevatorRoutes.hpp\"\
    \n#include \"daily/algorithm/SingleReversedArcRoundtrip.hpp\"\n#include \"daily/algorithm/RequiredTransferHubRoutes.hpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace std;using namespace\
    \ eez::daily;\nint main(int argc,char**argv){if(argc!=2)return 1;string mode=argv[1];uint64_t\
    \ count;cin>>count;\n    if(mode==\"abc123_c\"){vector<PipelineStage>st(5);for(auto&\
    \ e:st){e.transit=1;cin>>e.seats;}cout<<pipeline_completion(count,st).value()<<\"\
    \\n\";return 0;}\n    int n=count,m,k;auto pairs=[&](int len){vector<pair<int,int>>e(len);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return\
    \ e;};\n    if(mode==\"abc197_e\"){vector<LineColorItem>x(n);for(auto&[p,c]:x)cin>>p>>c;cout<<ordered_color_line_tour(x,0,0)<<\"\
    \\n\";}\n    else if(mode==\"abc146_f\"){cin>>m;string s;cin>>s;vector<int>safe;for(char\
    \ c:s)safe.push_back(c=='0');auto a=safe_landing_dice_route(safe,m);if(a){for(int\
    \ j:*a)cout<<j<<\" \";cout<<\"\\n\";}else cout<<\"-1\\n\";}\n    else if(mode==\"\
    abc277_e\"){cin>>m>>k;vector<SwitchRail>e(m);for(auto&[u,v,z]:e){cin>>u>>v>>z;--u;--v;}vector<int>sw(k);for(int&u:sw){cin>>u;--u;}cout<<track_mode_rides(n,e,sw,0,1).back()<<\"\
    \\n\";}\n    else if(mode==\"abc197_f\"){cin>>m;vector<MarkedArc>e;while(m--){int\
    \ u,v;char c;cin>>u>>v>>c;--u;--v;e.push_back({u,v,unsigned(c)});e.push_back({v,u,unsigned(c)});}\n\
    \        auto r=palindrome_itinerary_length(n,e,0,n-1);if(r)cout<<*r<<\"\\n\"\
    ;else cout<<\"-1\\n\";}\n    else if(mode==\"abc254_g\"){int q;cin>>m>>q;vector<LiftSpan>lifts(m);for(auto&[b,x,y]:lifts){cin>>b>>x>>y;--b;}SkybridgeElevatorRoutes\
    \ board(n,lifts);\n        while(q--){int a,b,y,w;cin>>a>>y>>b>>w;auto v=board.travel(a-1,y,b-1,w);if(v)cout<<*v<<\"\
    \\n\";else cout<<\"-1\\n\";}}\n    else if(mode==\"usaco_time\"){uint32_t c;cin>>m>>c;vector<uint32_t>p(n);for(auto&x:p)cin>>x;cout<<quadratic_day_return(p,pairs(m),0,c).first<<\"\
    \\n\";}\n    else if(mode==\"usaco_shortcut\"){uint32_t t;cin>>m>>t;vector<uint32_t>p(n);for(auto&x:p)cin>>x;vector<CommuteRoad>r(m);for(auto&[a,b,w]:r){cin>>a>>b>>w;--a;--b;}cout<<shared_commute_shortcut(p,r,0,t).first<<\"\
    \\n\";}\n    else if(mode==\"usaco_grass\"){cin>>m;cout<<single_reverse_roundtrip(n,pairs(m),0)<<\"\
    \\n\";}\n    else if(mode==\"usaco_vacation\"){int q;cin>>m>>k>>q;vector<HubFareArc>e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}vector<int>h(k);for(auto&x:h){cin>>x;--x;}RequiredTransferHubRoutes\
    \ r(n,e,h);uint64_t sum=0;int valid=0;\n        while(q--){int u,v;cin>>u>>v;auto\
    \ cost=r.fare(u-1,v-1);if(cost){++valid;sum+=*cost;}}cout<<valid<<\"\\n\"<<sum<<\"\
    \\n\";}\n    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/OrderedColorLineTour.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/SafeLandingDiceRoute.hpp
  - daily/algorithm/StationTrackModeSwitches.hpp
  - daily/algorithm/PalindromeLabeledItinerary.hpp
  - daily/algorithm/PipelineTransitCompletion.hpp
  - daily/algorithm/QuadraticDayReturnEarnings.hpp
  - daily/algorithm/SharedCommuteShortcut.hpp
  - daily/graph/ShortestPath.hpp
  - daily/algorithm/SkybridgeElevatorRoutes.hpp
  - daily/algorithm/SingleReversedArcRoundtrip.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/algorithm/RequiredTransferHubRoutes.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_05.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_05.cpp
- /library/tests/sequence_transport/official2_05.cpp.html
title: tests/sequence_transport/official2_05.cpp
---

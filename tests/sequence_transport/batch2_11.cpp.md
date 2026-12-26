---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdversarialSpecialCityShortcut.hpp
    title: "\u6307\u5B9A\u90FD\u5E02\u540C\u58EB\u306B\u4E00\u672C\u65B0\u8A2D\u3057\
      \u305F\u3042\u3068\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u3067\u304D\u308B\u3060\
      \u3051\u9577\u304F\u4FDD\u3064"
  - icon: ':warning:'
    path: daily/algorithm/BlockedStationDepartureTimes.hpp
    title: "\u5404\u99C5\u3067\u767A\u8ECA\u3092\u7981\u3058\u308B\u96E2\u6563\u6642\
      \u523B\u3092\u907F\u3051\u3066\u6700\u65E9\u5230\u7740\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComplementaryRoadRailPair.hpp
    title: "\u88DC\u8DEF\u7DDA\u540C\u58EB\u3092\u4E8C\u4EBA\u304C\u540C\u6642\u306B\
      \u901A\u3063\u3066\u65E9\u304F\u7D42\u70B9\u3078\u7740\u304F"
  - icon: ':warning:'
    path: daily/algorithm/ExtremeRoadWeightAdjustments.hpp
    title: "\u65C5\u7A0B\u306E\u6700\u91CD\u8FBA\u3092\u7121\u6599\u30FB\u6700\u8EFD\
      \u8FBA\u3092\u500D\u984D\u306B\u3057\u3066\u6700\u5B89\u5024\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenThreeStopRoute.hpp
    title: "\u6307\u5B9A\u306E\u4E09\u90FD\u5E02\u9023\u7D9A\u8A2A\u554F\u3092\u907F\
      \u3051\u308B\u6700\u77ED\u306E\u65C5\u7A0B"
  - icon: ':warning:'
    path: daily/algorithm/MandatoryShortestRoadDiscounts.hpp
    title: "\u5FC5\u9808\u306E\u6700\u77ED\u8DEF\u8FBA\u3068\u8CBB\u7528\u3092\u4E0B\
      \u3052\u308C\u3070\u5FC5\u9808\u306B\u3067\u304D\u308B\u8FBA\u3092\u5206\u985E\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneBinaryTreeRoutes.hpp
    title: "0\u8272\u306E\u9053\u306E\u3042\u3068\u306B\u3060\u30511\u8272\u306E\u9053\
      \u3092\u4F7F\u3048\u308B\u9802\u70B9\u5BFE\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NavigationRecalculationRange.hpp
    title: "\u8A18\u9332\u3057\u305F\u65C5\u7A0B\u3067\u6848\u5185\u304C\u518D\u8A08\
      \u7B97\u3055\u308C\u305F\u56DE\u6570\u306E\u6700\u5C0F\u30FB\u6700\u5927\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PairedEdgeSquareFares.hpp
    title: "\u9023\u7D9A\u3059\u308B\u4E8C\u8FBA\u306E\u91CD\u307F\u548C\u306E\u4E8C\
      \u4E57\u3092\u6255\u3046\u5076\u6570\u8FBA\u306E\u6700\u5B89\u65C5\u7A0B"
  - icon: ':warning:'
    path: daily/algorithm/RedundantCapitalExpressTrains.hpp
    title: "\u5168\u90FD\u5E02\u3078\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u5909\u3048\
      \u305A\u53D6\u308A\u6B62\u3081\u3089\u308C\u308B\u9996\u90FD\u7279\u6025\u306E\
      \u6700\u5927\u96C6\u5408"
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
  bundledCode: "#line 2 \"daily/algorithm/ComplementaryRoadRailPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryRoadRailPair.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ComplementaryRoadRailPair.hpp\"\
    \n#include <list>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct RoadRailJourney{int hours;std::vector<int>rail,road;};\n\
    inline std::optional<RoadRailJourney> complementary_road_rail_pair(int n,const\
    \ std::vector<std::pair<int,int>>&rail,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>g(n);bool\
    \ direct=false;\n    for(auto[a,b]:rail){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);direct|=(a==s&&b==t)||(b==s&&a==t);}\n\
    \    if(s==t)return RoadRailJourney{0,{s},{s}};\n    std::queue<int>q;std::vector<int>prev(n,-1),tag(n,-1);prev[s]=s;q.push(s);std::list<int>remaining;\n\
    \    if(direct)for(int i=0;i<n;++i)if(i!=s)remaining.push_back(i);\n    while(!q.empty()&&prev[t]<0){int\
    \ u=q.front();q.pop();if(!direct){for(int v:g[u])if(prev[v]<0){prev[v]=u;q.push(v);}}\n\
    \        else{for(int v:g[u])tag[v]=u;\n            for(auto i=remaining.begin();i!=remaining.end();){int\
    \ v=*i;if(tag[v]==u){++i;continue;}i=remaining.erase(i);prev[v]=u;q.push(v);}}}\n\
    \    if(prev[t]<0)return std::nullopt;\n    std::vector<int>p{t};while(p.back()!=s)p.push_back(prev[p.back()]);std::reverse(p.begin(),p.end());int\
    \ h=size(p.size())-1;\n    if(direct)return RoadRailJourney{h,{s,t},std::move(p)};\n\
    \    return RoadRailJourney{h,std::move(p),{s,t}};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenThreeStopRoute.hpp.html\n\
    #line 4 \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::vector<int>> forbidden_three_stop_route(int n,const\
    \ std::vector<std::pair<int,int>>& roads,\n    std::vector<std::array<int,3>>\
    \ forbidden,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>neighbors(n);\n\
    \    for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);neighbors[a].push_back(b);neighbors[b].push_back(a);}\n\
    \    for(auto tr:forbidden)for(int v:tr)check(v>=0&&v<n);\n    std::sort(forbidden.begin(),forbidden.end());std::vector<std::list<int>>unseen(n);\n\
    \    for(int i=0;i<n;++i){auto& a=neighbors[i];std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());unseen[i].assign(a.begin(),a.end());}\n\
    \    struct Rec{int prev,u;std::size_t parent;};constexpr auto none=std::numeric_limits<std::size_t>::max();std::vector<Rec>visit{{-1,s,none}};\n\
    \    for(std::size_t j=0;j<visit.size();++j){auto [p,u,parent]=visit[j];(void)parent;if(u==t){std::vector<int>route;\n\
    \            for(auto i=j;i!=none;i=visit[i].parent)route.push_back(visit[i].u);\n\
    \            std::reverse(route.begin(),route.end());return route;}\n        for(auto\
    \ it=unseen[u].begin();it!=unseen[u].end();){int v=*it;\n            if(std::binary_search(forbidden.begin(),forbidden.end(),std::array<int,3>{p,u,v})){++it;continue;}\n\
    \            it=unseen[u].erase(it);visit.push_back({u,v,j});}}\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantCapitalExpressTrains.hpp.html\n\
    #line 4 \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\n#include <functional>\n\
    #line 7 \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ExpressRoad{int a,b;std::uint32_t weight;};\ninline std::vector<int>\
    \ redundant_capital_express_trains(int n,const std::vector<ExpressRoad>&roads,const\
    \ std::vector<std::pair<int,std::uint32_t>>&trains,int capital){\n    using namespace\
    \ transport_detail;check(capital>=0&&capital<n);int k=size(trains.size());\n \
    \   std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.weight);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);d[capital]=0;using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;q.emplace(0,capital);\n\
    \    auto relax=[&](int v,U val){if(val<d[v]){d[v]=val;q.emplace(val,v);}};\n\
    \    for(auto[v,w]:trains){check(v>=0&&v<n);relax(v,w);}while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[u,w]:g[v])relax(u,x+w);}\n\
    \    std::vector<bool>covered(n);covered[capital]=true;for(auto[a,b,w]:roads){if(d[a]!=hi&&d[a]+w==d[b])covered[b]=true;if(d[b]!=hi&&d[b]+w==d[a])covered[a]=true;}\n\
    \    std::vector<int>removed;for(int i=0;i<k;++i){auto[v,w]=trains[i];if(!covered[v]&&w==d[v])covered[v]=true;else\
    \ removed.push_back(i);}return removed;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/MandatoryShortestRoadDiscounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryShortestRoadDiscounts.hpp.html\n\
    #line 8 \"daily/algorithm/MandatoryShortestRoadDiscounts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MandatoryRoad{int from,to;std::uint32_t weight;};\nstruct MandatoryRoadClass{bool\
    \ required=false;std::optional<std::uint32_t>discount;};\ninline std::vector<MandatoryRoadClass>\
    \ mandatory_shortest_road_discounts(int n,const std::vector<MandatoryRoad>&road,int\
    \ s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(road.size());using\
    \ E=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<E>>g(n),rev(n);for(auto\
    \ e:road){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.weight);g[e.from].emplace_back(e.to,e.weight);rev[e.to].emplace_back(e.from,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;auto\
    \ shortest=[&](auto&graph,int src){\n        std::vector<U>d(n,hi);std::priority_queue<P,std::vector<P>,std::greater<P>>q;d[src]=0;q.emplace(0,src);\n\
    \        while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,c]:graph[v])if(x+c<d[w]){d[w]=x+c;q.emplace(d[w],w);}}return\
    \ d;};\n    auto d=shortest(g,s),h=shortest(rev,t);std::vector<MandatoryRoadClass>r(road.size());if(d[t]==hi)return\
    \ r;\n    std::vector<U>x=d;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());std::vector<int>level(n),diff(x.size());\n\
    \    for(int v=0;v<n;++v)level[v]=static_cast<int>(std::lower_bound(x.begin(),x.end(),d[v])-x.begin());\n\
    \    for(auto e:road)if(d[e.from]!=hi&&h[e.to]!=hi&&d[e.from]+e.weight+h[e.to]==d[t]){++diff[level[e.from]];--diff[level[e.to]];}\n\
    \    for(std::size_t i=1;i<diff.size();++i)diff[i]+=diff[i-1];\n    for(std::size_t\
    \ i=0;i<road.size();++i){auto e=road[i];if(d[e.from]==hi||h[e.to]==hi)continue;U\
    \ via=d[e.from]+e.weight+h[e.to];\n        if(via==d[t]&&diff[level[e.from]]==1){r[i].required=true;continue;}\n\
    \        U cut=via-d[t]+1;if(cut<e.weight)r[i].discount=static_cast<std::uint32_t>(cut);}\n\
    \    return r;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BlockedStationDepartureTimes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedStationDepartureTimes.hpp.html\n\
    #line 8 \"daily/algorithm/BlockedStationDepartureTimes.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BlockedDepartureRoad{int a,b;std::uint32_t minutes;};\ninline std::optional<std::uint64_t>\
    \ blocked_station_departure_times(std::vector<std::vector<std::uint32_t>> banned,\n\
    \    const std::vector<BlockedDepartureRoad>&roads,int src,int dest,std::uint32_t\
    \ begin=0){\n    using namespace transport_detail;int n=size(banned.size());check(src>=0&&src<n&&dest>=0&&dest<n);using\
    \ R=std::pair<U,U>;\n    std::vector<std::vector<R>>runs(n);for(int v=0;v<n;++v){auto&a=banned[v];std::sort(a.begin(),a.end());auto&r=runs[v];for(U\
    \ t:a){\n            if(r.empty()||r.back().second+1<t)r.emplace_back(t,t);else\
    \ r.back().second=std::max(r.back().second,t);}}\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    d[src]=begin;q.emplace(begin,src);while(!q.empty()){auto[time,v]=q.top();q.pop();if(time!=d[v])continue;if(v==dest)return\
    \ time;\n        auto&r=runs[v];auto it=std::upper_bound(r.begin(),r.end(),R{time,hi});if(it!=r.begin()){--it;if(it->second>=time)time=it->second+1;}\n\
    \        for(auto[w,c]:g[v])if(time+c<d[w]){d[w]=time+c;q.emplace(d[w],w);}}\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeRoadWeightAdjustments.hpp.html\n\
    #line 8 \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\n#include <tuple>\n\
    #line 10 \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ExtremeFareRoad{int a,b;std::uint32_t weight;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ extreme_road_weight_adjustments(int n,const std::vector<ExtremeFareRoad>&road,int\
    \ s){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:road){\n        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,4>>d(n,{hi,hi,hi,hi});using\
    \ S=std::tuple<U,int,int>;\n    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);while(!q.empty()){\n\
    \        auto[x,v,mask]=q.top();q.pop();if(x!=d[v][mask])continue;\n        for(auto[w,fee]:g[v])for(int\
    \ use=0;use<4;++use)if(!(mask&use)){U extra=U(fee)*(1-(use&1)+((use>>1)&1));auto&curr=d[w][mask|use];\n\
    \            if(extra<=hi-x&&x+extra<curr){curr=x+extra;q.emplace(curr,w,mask|use);}}}\n\
    \    std::vector<std::optional<U>>r(n);for(int i=0;i<n;++i)if(d[i][3]!=hi)r[i]=d[i][3];\n\
    \    r[s]=0;return r;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonotoneBinaryTreeRoutes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneBinaryTreeRoutes.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/MonotoneBinaryTreeRoutes.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t monotone_binary_tree_routes(const\
    \ std::vector<int>&parent,const std::vector<int>&edge_to_parent){\n    using namespace\
    \ transport_detail;check(parent.size()==edge_to_parent.size());if(parent.empty())return\
    \ 0;Tree t(parent);UnionFind zero(t.n),one(t.n);\n    for(int v:t.order)if(parent[v]>=0){int\
    \ c=edge_to_parent[v];check(c==0||c==1);(c?one:zero).merge(v,parent[v]);}\n  \
    \  U total=0;for(int v=0;v<t.n;++v){U a=zero.size(v)-1,b=one.size(v)-1;total+=a+b+a*b;}return\
    \ total;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NavigationRecalculationRange.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NavigationRecalculationRange.hpp.html\n\
    #line 6 \"daily/algorithm/NavigationRecalculationRange.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<int,int> navigation_recalculation_range(int n,const std::vector<std::pair<int,int>>&arc,const\
    \ std::vector<int>&path){\n    using namespace transport_detail;check(n>0&&!path.empty());std::vector<std::vector<int>>out(n),rev(n);for(auto[a,b]:arc){\n\
    \        check(a>=0&&a<n&&b>=0&&b<n);out[a].push_back(b);rev[b].push_back(a);}\n\
    \    std::vector<bool>used(n);for(int v:path){check(v>=0&&v<n&&!used[v]);used[v]=true;}\n\
    \    std::vector<int>d(n,-1);std::queue<int>q;d[path.back()]=0;q.push(path.back());while(!q.empty()){int\
    \ v=q.front();q.pop();\n        for(int u:rev[v])if(d[u]<0){d[u]=d[v]+1;q.push(u);}}\n\
    \    int lo=0,hi=0;for(std::size_t i=1;i<path.size();++i){int a=path[i-1],b=path[i];bool\
    \ actual=false,alternative=false;\n        for(int v:out[a]){actual|=v==b;alternative|=v!=b&&d[v]>=0&&d[a]-1==d[v];}check(actual);\n\
    \        if(d[a]-1!=d[b]){++lo;++hi;}else if(alternative)++hi;}\n    return {lo,hi};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PairedEdgeSquareFares.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedEdgeSquareFares.hpp.html\n\
    #line 8 \"daily/algorithm/PairedEdgeSquareFares.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SquaredPairRoad{int a,b;std::uint8_t weight;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ paired_edge_square_fares(int n,const std::vector<SquaredPairRoad>&roads,int\
    \ s,std::size_t max_states=8000000){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,unsigned>>>g(n);unsigned\
    \ w=0;\n    for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);w=std::max(w,unsigned(e.weight));}\n\
    \    std::size_t width=w+2;if(std::size_t(n)>max_states/width)throw std::length_error(\"\
    paired fare states\");\n    constexpr U inf=std::numeric_limits<U>::max();using\
    \ P=std::pair<U,std::size_t>;std::vector<U>d(std::size_t(n)*width,inf);\n    std::priority_queue<P,std::vector<P>,std::greater<P>>q;auto\
    \ push=[&](int v,unsigned hold,U x){auto key=std::size_t(v)*width+hold;if(x<d[key]){d[key]=x;q.emplace(x,key);}};\n\
    \    push(s,0,0);while(!q.empty()){auto[x,key]=q.top();q.pop();if(x!=d[key])continue;auto\
    \ v=key/width;auto hold=unsigned(key%width);\n        for(auto[to,c]:g[v]){if(!hold)push(to,c+1,x);else{U\
    \ sum=hold-1+c;push(to,0,x+sum*sum);}}}\n    std::vector<std::optional<U>>a(n);for(int\
    \ v=0;v<n;++v)if(d[std::size_t(v)*width]!=inf)a[v]=d[std::size_t(v)*width];return\
    \ a;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AdversarialSpecialCityShortcut.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialSpecialCityShortcut.hpp.html\n\
    #line 6 \"daily/algorithm/AdversarialSpecialCityShortcut.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SpecialCityRoad{int distance,a,b;};\ninline SpecialCityRoad adversarial_special_city_shortcut(int\
    \ n,const std::vector<std::pair<int,int>>&roads,std::vector<int>special,int s,int\
    \ t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&special.size()>=2);std::vector<bool>seen(n);\n\
    \    for(int v:special){check(v>=0&&v<n&&!seen[v]);seen[v]=true;}std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){\n\
    \        check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n \
    \   auto bfs=[&](int st){std::vector<int>d(n,-1),q{st};d[st]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}return\
    \ d;};\n    auto a=bfs(s),b=bfs(t);for(int x:a)check(x>=0);\n    std::sort(special.begin(),special.end(),[&](int\
    \ x,int y){int dx=a[x]-b[x],dy=a[y]-b[y];return dx!=dy?dx<dy:x<y;});\n    int\
    \ top=special[0];SpecialCityRoad out{-1,-1,-1};for(std::size_t i=1;i<special.size();++i){int\
    \ v=special[i];int val=static_cast<int>(std::min<std::int64_t>(a[t],std::int64_t(a[top])+1+b[v]));\n\
    \        if(val>out.distance)out={val,top,v};\n        if(a[v]>a[top])top=v;}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_11.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using P=pair<int,int>;using U=uint64_t;\nint main(){mt19937 rng(27110);auto\
    \ rr=[&](int n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const\
    \ int inf=100000;\n    auto floyd=[](vector<V>&d){int n=int(d.size());for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);};\n\
    \    for(int rep=0;rep<460;++rep){int n=2+rr(6),src=rr(n),dst=rr(n);vector<P>roads;vector<V>rail(n,V(n)),g(n);for(int\
    \ i=1;i<n;++i)for(int j=0;j<i;++j)if(rr(2)){\n            roads.emplace_back(i,j);rail[i][j]=rail[j][i]=1;g[i].push_back(j);g[j].push_back(i);}\n\
    \        vector<V>d(n,V(n,-1));d[src][src]=0;queue<P>q;q.emplace(src,src);while(!q.empty()){auto[a,b]=q.front();q.pop();\n\
    \            for(int u=0;u<n;++u)if(a==dst?u==dst:rail[a][u])for(int v=0;v<n;++v)if((b==dst?v==dst:v!=b&&!rail[b][v])&&(u!=v||u==dst)&&d[u][v]<0){\n\
    \                d[u][v]=d[a][b]+1;q.emplace(u,v);}}\n        auto pairroute=complementary_road_rail_pair(n,roads,src,dst);ok((!pairroute&&d[dst][dst]<0)||(pairroute&&pairroute->hours==d[dst][dst]));\n\
    \        if(pairroute){for(int layer=0;layer<2;++layer){const auto&route=layer?pairroute->road:pairroute->rail;\n\
    \                ok(route.front()==src&&route.back()==dst);for(size_t i=1;i<route.size();++i)ok(rail[route[i-1]][route[i]]==int(!layer));}}\n\
    \        vector<array<int,3>>ban;for(int j=0;j<12;++j)ban.push_back({rr(n),rr(n),rr(n)});set<array<int,3>>denied(ban.begin(),ban.end());\n\
    \        vector<V>paths(n+1,V(n,-1));paths[n][src]=0;q.emplace(n,src);while(!q.empty()){auto[p,u]=q.front();q.pop();for(int\
    \ v:g[u])if(!denied.count({p,u,v})&&paths[u][v]<0){\n                paths[u][v]=paths[p][u]+1;q.emplace(u,v);}}\n\
    \        int best=inf;for(int i=0;i<=n;++i)if(paths[i][dst]>=0)best=min(best,paths[i][dst]);\n\
    \        auto r=forbidden_three_stop_route(n,roads,ban,src,dst);ok((best==inf&&!r)||(r&&int(r->size())==best+1));if(r){\n\
    \            for(size_t i=1;i<r->size();++i)ok(rail[(*r)[i-1]][(*r)[i]]&&(i==1||!denied.count({(*r)[i-2],(*r)[i-1],(*r)[i]})));}\n\
    \        vector<ExpressRoad>ex;for(auto[a,b]:roads)ex.push_back({a,b,1+unsigned(rr(6))});int\
    \ nt=rr(7);vector<pair<int,uint32_t>>train;\n        for(int i=0;i<nt;++i)train.emplace_back(rr(n),rr(7));\n\
    \        auto train_dist=[&](int mask){vector<V>v(n,V(n,inf));for(int i=0;i<n;++i)v[i][i]=0;\n\
    \            for(auto[a,b,w]:ex)v[a][b]=v[b][a]=min(v[a][b],int(w));\n       \
    \     for(int i=0;i<nt;++i)if(mask>>i&1){auto[x,w]=train[i];v[src][x]=min(v[src][x],int(w));}\n\
    \            floyd(v);return v[src];};\n        int full=(1<<nt)-1;auto all=train_dist(full);int\
    \ mn=nt;for(int m=0;m<=full;++m)if(train_dist(m)==all)mn=min(mn,popcount(unsigned(m)));\n\
    \        auto removed=redundant_capital_express_trains(n,ex,train,src);int keep=full;\n\
    \        for(int id:removed){ok(id>=0&&id<nt&&(keep>>id&1));keep^=1<<id;}\n  \
    \      ok(train_dist(keep)==all&&int(removed.size())==nt-mn);\n        vector<MandatoryRoad>mr;int\
    \ m=rr(13);for(int i=0;i<m;++i)mr.push_back({rr(n),rr(n),1+unsigned(rr(6))});\n\
    \        auto shortcost=[&](int skip,int change,int new_w){vector<V>v(n,V(n,inf));for(int\
    \ i=0;i<n;++i)v[i][i]=0;\n            for(int j=0;j<m;++j)if(j!=skip){auto[a,b,w]=mr[j];v[a][b]=min(v[a][b],j==change?new_w:int(w));}\n\
    \            floyd(v);return v[src][dst];};\n        auto cls=mandatory_shortest_road_discounts(n,mr,src,dst);int\
    \ normal=shortcost(-1,-1,0);\n        for(int i=0;i<m;++i){bool required=normal<shortcost(i,-1,0);ok(cls[i].required==required);optional<uint32_t>want;\n\
    \            if(!required)for(int amount=1;amount<int(mr[i].weight);++amount)if(shortcost(-1,i,int(mr[i].weight)-amount)<shortcost(i,-1,0)){want=amount;break;}\n\
    \            ok(cls[i].discount==want);}\n        vector<vector<uint32_t>>blocked(n);for(int\
    \ i=0;i<n;++i)for(int t=0;t<8;++t)if(rr(3)==0)blocked[i].push_back(t);\n     \
    \   vector<BlockedDepartureRoad>br;for(auto[a,b,w]:ex)br.push_back({a,b,w});int\
    \ begin=rr(5),maxT=60;\n        vector<V>can(maxT+1,V(n));can[begin][src]=1;int\
    \ first=-1;\n        for(int t=begin;t<maxT;++t){if(can[t][dst]){first=t;break;}for(int\
    \ u=0;u<n;++u)if(can[t][u]){can[t+1][u]=1;\n                if(find(blocked[u].begin(),blocked[u].end(),unsigned(t))!=blocked[u].end())continue;\n\
    \                for(auto[a,b,w]:br)if((a==u||b==u)&&t+int(w)<=maxT)can[t+w][a==u?b:a]=1;}}\n\
    \        auto bt=blocked_station_departure_times(blocked,br,src,dst,begin);ok((!bt&&first<0)||(bt&&*bt==U(first)));\n\
    \        vector<ExtremeFareRoad>er;vector<SquaredPairRoad>sq;vector<vector<P>>wg(n);for(auto[a,b]:roads){int\
    \ w=rr(5);wg[a].emplace_back(b,w);wg[b].emplace_back(a,w);er.push_back({a,b,unsigned(w)});sq.push_back({a,b,uint8_t(w)});}\n\
    \        using T=tuple<int,int,int,int>;map<T,int> dist;priority_queue<T,vector<T>,greater<T>>heap;heap.emplace(0,src,5,-1);\n\
    \        V extreme(n,inf);extreme[src]=0;while(!heap.empty()){auto[sum,v,low,high]=heap.top();heap.pop();T\
    \ key={v,low,high,0};\n            if(dist.count(key))continue;\n            dist[key]=sum;if(high>=0)extreme[v]=min(extreme[v],sum-high+low);\n\
    \            for(auto[w,c]:wg[v])if(!dist.count({w,min(low,c),max(high,c),0}))heap.emplace(sum+c,w,min(low,c),max(high,c));}\n\
    \        auto fee=extreme_road_weight_adjustments(n,er,src);vector<V>cost(n,V(n,inf));for(int\
    \ i=0;i<n;++i){cost[i][i]=0;for(auto[v,c]:wg[i])for(auto[w,z]:wg[v])cost[i][w]=min(cost[i][w],(c+z)*(c+z));}\n\
    \        floyd(cost);auto ps=paired_edge_square_fares(n,sq,src);for(int i=0;i<n;++i){ok((!fee[i]&&extreme[i]==inf)||(fee[i]&&*fee[i]==U(extreme[i])));\n\
    \            ok((!ps[i]&&cost[src][i]==inf)||(ps[i]&&*ps[i]==U(cost[src][i])));}\n\
    \        V parent(n,-1),color(n);vector<vector<P>>tree(n);for(int i=1;i<n;++i){parent[i]=rr(i);color[i]=rr(2);tree[i].emplace_back(parent[i],color[i]);tree[parent[i]].emplace_back(i,color[i]);}\n\
    \        int cnt=0;for(int i=0;i<n;++i){auto walk=[&](auto&&self,int p,int v,int\
    \ last)->void{for(auto[w,c]:tree[v])if(w!=p&&c>=last){++cnt;self(self,v,w,c);}};walk(walk,-1,i,0);}\n\
    \        ok(monotone_binary_tree_routes(parent,color)==U(cnt));\n        vector<P>direct;vector<V>nav(n);V\
    \ path(n);iota(path.begin(),path.end(),0);shuffle(path.begin(),path.end(),rng);path.resize(1+rr(n));\n\
    \        set<P>arcs;for(size_t i=1;i<path.size();++i)arcs.emplace(path[i-1],path[i]);for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j&&!rr(4))arcs.emplace(i,j);\n       \
    \ vector<V>dd(n,V(n,inf));for(int i=0;i<n;++i)dd[i][i]=0;for(auto[a,b]:arcs){direct.emplace_back(a,b);nav[a].push_back(b);dd[a][b]=1;}floyd(dd);\n\
    \        auto simulate=[&](auto&&self,int at)->P{if(at+1==int(path.size()))return\
    \ {0,0};int a=inf,b=-1;V proposed{path[at]};int end=path.back();\n           \
    \ auto enumerate=[&](auto&&rec,int v)->void{if(v==end){int j=at;for(size_t h=1;h<proposed.size();++h){++j;if(proposed[h]!=path[j]){\n\
    \                                auto [lo,hi]=self(self,j);a=min(a,1+lo);b=max(b,1+hi);return;}}\n\
    \                        a=min(a,0);b=max(b,0);return;}\n                for(int\
    \ w:nav[v])if(dd[v][end]==1+dd[w][end]){proposed.push_back(w);rec(rec,w);proposed.pop_back();}};\n\
    \            enumerate(enumerate,path[at]);return {a,b};};ok(navigation_recalculation_range(n,direct,path)==simulate(simulate,0));\n\
    \        vector<P>connected=roads;for(int i=1;i<n;++i)connected.emplace_back(i,parent[i]);V\
    \ special(n);iota(special.begin(),special.end(),0);shuffle(special.begin(),special.end(),rng);special.resize(2+rr(n-1));\n\
    \        auto roadval=[&](int u,int v){vector<V> mat(n,V(n,inf));for(int i=0;i<n;++i)mat[i][i]=0;\n\
    \            for(auto[a,b]:connected)mat[a][b]=mat[b][a]=1;\n            mat[u][v]=mat[v][u]=1;floyd(mat);return\
    \ mat[src][dst];};\n        int opt=-1;for(int u:special)for(int v:special)if(u!=v)opt=max(opt,roadval(u,v));\n\
    \        auto sc=adversarial_special_city_shortcut(n,connected,special,src,dst);\n\
    \        ok(sc.distance==opt&&sc.a!=sc.b&&roadval(sc.a,sc.b)==opt&&find(special.begin(),special.end(),sc.a)!=special.end()&&find(special.begin(),special.end(),sc.b)!=special.end());}\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ComplementaryRoadRailPair.hpp\"\n#include \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\
    \n#include \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\n#include \"\
    daily/algorithm/MandatoryShortestRoadDiscounts.hpp\"\n#include \"daily/algorithm/BlockedStationDepartureTimes.hpp\"\
    \n#include \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\n#include \"daily/algorithm/MonotoneBinaryTreeRoutes.hpp\"\
    \n#include \"daily/algorithm/NavigationRecalculationRange.hpp\"\n#include \"daily/algorithm/PairedEdgeSquareFares.hpp\"\
    \n#include \"daily/algorithm/AdversarialSpecialCityShortcut.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <numeric>\n#include <random>\n#include\
    \ <set>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using U=uint64_t;\nint main(){mt19937 rng(27110);auto rr=[&](int\
    \ n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const\
    \ int inf=100000;\n    auto floyd=[](vector<V>&d){int n=int(d.size());for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);};\n\
    \    for(int rep=0;rep<460;++rep){int n=2+rr(6),src=rr(n),dst=rr(n);vector<P>roads;vector<V>rail(n,V(n)),g(n);for(int\
    \ i=1;i<n;++i)for(int j=0;j<i;++j)if(rr(2)){\n            roads.emplace_back(i,j);rail[i][j]=rail[j][i]=1;g[i].push_back(j);g[j].push_back(i);}\n\
    \        vector<V>d(n,V(n,-1));d[src][src]=0;queue<P>q;q.emplace(src,src);while(!q.empty()){auto[a,b]=q.front();q.pop();\n\
    \            for(int u=0;u<n;++u)if(a==dst?u==dst:rail[a][u])for(int v=0;v<n;++v)if((b==dst?v==dst:v!=b&&!rail[b][v])&&(u!=v||u==dst)&&d[u][v]<0){\n\
    \                d[u][v]=d[a][b]+1;q.emplace(u,v);}}\n        auto pairroute=complementary_road_rail_pair(n,roads,src,dst);ok((!pairroute&&d[dst][dst]<0)||(pairroute&&pairroute->hours==d[dst][dst]));\n\
    \        if(pairroute){for(int layer=0;layer<2;++layer){const auto&route=layer?pairroute->road:pairroute->rail;\n\
    \                ok(route.front()==src&&route.back()==dst);for(size_t i=1;i<route.size();++i)ok(rail[route[i-1]][route[i]]==int(!layer));}}\n\
    \        vector<array<int,3>>ban;for(int j=0;j<12;++j)ban.push_back({rr(n),rr(n),rr(n)});set<array<int,3>>denied(ban.begin(),ban.end());\n\
    \        vector<V>paths(n+1,V(n,-1));paths[n][src]=0;q.emplace(n,src);while(!q.empty()){auto[p,u]=q.front();q.pop();for(int\
    \ v:g[u])if(!denied.count({p,u,v})&&paths[u][v]<0){\n                paths[u][v]=paths[p][u]+1;q.emplace(u,v);}}\n\
    \        int best=inf;for(int i=0;i<=n;++i)if(paths[i][dst]>=0)best=min(best,paths[i][dst]);\n\
    \        auto r=forbidden_three_stop_route(n,roads,ban,src,dst);ok((best==inf&&!r)||(r&&int(r->size())==best+1));if(r){\n\
    \            for(size_t i=1;i<r->size();++i)ok(rail[(*r)[i-1]][(*r)[i]]&&(i==1||!denied.count({(*r)[i-2],(*r)[i-1],(*r)[i]})));}\n\
    \        vector<ExpressRoad>ex;for(auto[a,b]:roads)ex.push_back({a,b,1+unsigned(rr(6))});int\
    \ nt=rr(7);vector<pair<int,uint32_t>>train;\n        for(int i=0;i<nt;++i)train.emplace_back(rr(n),rr(7));\n\
    \        auto train_dist=[&](int mask){vector<V>v(n,V(n,inf));for(int i=0;i<n;++i)v[i][i]=0;\n\
    \            for(auto[a,b,w]:ex)v[a][b]=v[b][a]=min(v[a][b],int(w));\n       \
    \     for(int i=0;i<nt;++i)if(mask>>i&1){auto[x,w]=train[i];v[src][x]=min(v[src][x],int(w));}\n\
    \            floyd(v);return v[src];};\n        int full=(1<<nt)-1;auto all=train_dist(full);int\
    \ mn=nt;for(int m=0;m<=full;++m)if(train_dist(m)==all)mn=min(mn,popcount(unsigned(m)));\n\
    \        auto removed=redundant_capital_express_trains(n,ex,train,src);int keep=full;\n\
    \        for(int id:removed){ok(id>=0&&id<nt&&(keep>>id&1));keep^=1<<id;}\n  \
    \      ok(train_dist(keep)==all&&int(removed.size())==nt-mn);\n        vector<MandatoryRoad>mr;int\
    \ m=rr(13);for(int i=0;i<m;++i)mr.push_back({rr(n),rr(n),1+unsigned(rr(6))});\n\
    \        auto shortcost=[&](int skip,int change,int new_w){vector<V>v(n,V(n,inf));for(int\
    \ i=0;i<n;++i)v[i][i]=0;\n            for(int j=0;j<m;++j)if(j!=skip){auto[a,b,w]=mr[j];v[a][b]=min(v[a][b],j==change?new_w:int(w));}\n\
    \            floyd(v);return v[src][dst];};\n        auto cls=mandatory_shortest_road_discounts(n,mr,src,dst);int\
    \ normal=shortcost(-1,-1,0);\n        for(int i=0;i<m;++i){bool required=normal<shortcost(i,-1,0);ok(cls[i].required==required);optional<uint32_t>want;\n\
    \            if(!required)for(int amount=1;amount<int(mr[i].weight);++amount)if(shortcost(-1,i,int(mr[i].weight)-amount)<shortcost(i,-1,0)){want=amount;break;}\n\
    \            ok(cls[i].discount==want);}\n        vector<vector<uint32_t>>blocked(n);for(int\
    \ i=0;i<n;++i)for(int t=0;t<8;++t)if(rr(3)==0)blocked[i].push_back(t);\n     \
    \   vector<BlockedDepartureRoad>br;for(auto[a,b,w]:ex)br.push_back({a,b,w});int\
    \ begin=rr(5),maxT=60;\n        vector<V>can(maxT+1,V(n));can[begin][src]=1;int\
    \ first=-1;\n        for(int t=begin;t<maxT;++t){if(can[t][dst]){first=t;break;}for(int\
    \ u=0;u<n;++u)if(can[t][u]){can[t+1][u]=1;\n                if(find(blocked[u].begin(),blocked[u].end(),unsigned(t))!=blocked[u].end())continue;\n\
    \                for(auto[a,b,w]:br)if((a==u||b==u)&&t+int(w)<=maxT)can[t+w][a==u?b:a]=1;}}\n\
    \        auto bt=blocked_station_departure_times(blocked,br,src,dst,begin);ok((!bt&&first<0)||(bt&&*bt==U(first)));\n\
    \        vector<ExtremeFareRoad>er;vector<SquaredPairRoad>sq;vector<vector<P>>wg(n);for(auto[a,b]:roads){int\
    \ w=rr(5);wg[a].emplace_back(b,w);wg[b].emplace_back(a,w);er.push_back({a,b,unsigned(w)});sq.push_back({a,b,uint8_t(w)});}\n\
    \        using T=tuple<int,int,int,int>;map<T,int> dist;priority_queue<T,vector<T>,greater<T>>heap;heap.emplace(0,src,5,-1);\n\
    \        V extreme(n,inf);extreme[src]=0;while(!heap.empty()){auto[sum,v,low,high]=heap.top();heap.pop();T\
    \ key={v,low,high,0};\n            if(dist.count(key))continue;\n            dist[key]=sum;if(high>=0)extreme[v]=min(extreme[v],sum-high+low);\n\
    \            for(auto[w,c]:wg[v])if(!dist.count({w,min(low,c),max(high,c),0}))heap.emplace(sum+c,w,min(low,c),max(high,c));}\n\
    \        auto fee=extreme_road_weight_adjustments(n,er,src);vector<V>cost(n,V(n,inf));for(int\
    \ i=0;i<n;++i){cost[i][i]=0;for(auto[v,c]:wg[i])for(auto[w,z]:wg[v])cost[i][w]=min(cost[i][w],(c+z)*(c+z));}\n\
    \        floyd(cost);auto ps=paired_edge_square_fares(n,sq,src);for(int i=0;i<n;++i){ok((!fee[i]&&extreme[i]==inf)||(fee[i]&&*fee[i]==U(extreme[i])));\n\
    \            ok((!ps[i]&&cost[src][i]==inf)||(ps[i]&&*ps[i]==U(cost[src][i])));}\n\
    \        V parent(n,-1),color(n);vector<vector<P>>tree(n);for(int i=1;i<n;++i){parent[i]=rr(i);color[i]=rr(2);tree[i].emplace_back(parent[i],color[i]);tree[parent[i]].emplace_back(i,color[i]);}\n\
    \        int cnt=0;for(int i=0;i<n;++i){auto walk=[&](auto&&self,int p,int v,int\
    \ last)->void{for(auto[w,c]:tree[v])if(w!=p&&c>=last){++cnt;self(self,v,w,c);}};walk(walk,-1,i,0);}\n\
    \        ok(monotone_binary_tree_routes(parent,color)==U(cnt));\n        vector<P>direct;vector<V>nav(n);V\
    \ path(n);iota(path.begin(),path.end(),0);shuffle(path.begin(),path.end(),rng);path.resize(1+rr(n));\n\
    \        set<P>arcs;for(size_t i=1;i<path.size();++i)arcs.emplace(path[i-1],path[i]);for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j&&!rr(4))arcs.emplace(i,j);\n       \
    \ vector<V>dd(n,V(n,inf));for(int i=0;i<n;++i)dd[i][i]=0;for(auto[a,b]:arcs){direct.emplace_back(a,b);nav[a].push_back(b);dd[a][b]=1;}floyd(dd);\n\
    \        auto simulate=[&](auto&&self,int at)->P{if(at+1==int(path.size()))return\
    \ {0,0};int a=inf,b=-1;V proposed{path[at]};int end=path.back();\n           \
    \ auto enumerate=[&](auto&&rec,int v)->void{if(v==end){int j=at;for(size_t h=1;h<proposed.size();++h){++j;if(proposed[h]!=path[j]){\n\
    \                                auto [lo,hi]=self(self,j);a=min(a,1+lo);b=max(b,1+hi);return;}}\n\
    \                        a=min(a,0);b=max(b,0);return;}\n                for(int\
    \ w:nav[v])if(dd[v][end]==1+dd[w][end]){proposed.push_back(w);rec(rec,w);proposed.pop_back();}};\n\
    \            enumerate(enumerate,path[at]);return {a,b};};ok(navigation_recalculation_range(n,direct,path)==simulate(simulate,0));\n\
    \        vector<P>connected=roads;for(int i=1;i<n;++i)connected.emplace_back(i,parent[i]);V\
    \ special(n);iota(special.begin(),special.end(),0);shuffle(special.begin(),special.end(),rng);special.resize(2+rr(n-1));\n\
    \        auto roadval=[&](int u,int v){vector<V> mat(n,V(n,inf));for(int i=0;i<n;++i)mat[i][i]=0;\n\
    \            for(auto[a,b]:connected)mat[a][b]=mat[b][a]=1;\n            mat[u][v]=mat[v][u]=1;floyd(mat);return\
    \ mat[src][dst];};\n        int opt=-1;for(int u:special)for(int v:special)if(u!=v)opt=max(opt,roadval(u,v));\n\
    \        auto sc=adversarial_special_city_shortcut(n,connected,special,src,dst);\n\
    \        ok(sc.distance==opt&&sc.a!=sc.b&&roadval(sc.a,sc.b)==opt&&find(special.begin(),special.end(),sc.a)!=special.end()&&find(special.begin(),special.end(),sc.b)!=special.end());}\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ComplementaryRoadRailPair.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ForbiddenThreeStopRoute.hpp
  - daily/algorithm/RedundantCapitalExpressTrains.hpp
  - daily/algorithm/MandatoryShortestRoadDiscounts.hpp
  - daily/algorithm/BlockedStationDepartureTimes.hpp
  - daily/algorithm/ExtremeRoadWeightAdjustments.hpp
  - daily/algorithm/MonotoneBinaryTreeRoutes.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/NavigationRecalculationRange.hpp
  - daily/algorithm/PairedEdgeSquareFares.hpp
  - daily/algorithm/AdversarialSpecialCityShortcut.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_11.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_11.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_11.cpp
- /library/tests/sequence_transport/batch2_11.cpp.html
title: tests/sequence_transport/batch2_11.cpp
---

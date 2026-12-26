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
    \    return out;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_11.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\n#include <string>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ U=uint64_t;\nint main(int argc,char**argv){if(argc!=2)return 1;string s=argv[1];int\
    \ n,m,k;auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return\
    \ e;};\n    if(s==\"cf601a\"){cin>>n>>m;auto r=complementary_road_rail_pair(n,edges(m),0,n-1);cout<<(r?r->hours:-1);}\n\
    \    else if(s==\"cf59e\"){cin>>n>>m>>k;auto e=edges(m);vector<array<int,3>>b(k);for(auto&z:b)for(int&i:z){cin>>i;--i;}auto\
    \ r=forbidden_three_stop_route(n,e,b,0,n-1);\n        if(!r)cout<<-1;else{assert(r->front()==0&&r->back()==n-1);set<P>g;for(auto[a,v]:e){g.emplace(a,v);g.emplace(v,a);}set<array<int,3>>bad(b.begin(),b.end());\n\
    \            for(size_t i=1;i<r->size();++i){assert(g.count({(*r)[i-1],(*r)[i]}));if(i>=2)assert(!bad.count({(*r)[i-2],(*r)[i-1],(*r)[i]}));}\n\
    \            cout<<r->size()-1;}}\n    else if(s==\"cf449b\"){cin>>n>>m>>k;vector<ExpressRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.weight;--v.a;--v.b;}vector<pair<int,uint32_t>>t(k);for(auto&[v,w]:t){cin>>v>>w;--v;}cout<<redundant_capital_express_trains(n,e,t,0).size();}\n\
    \    else if(s==\"cf567e\"){int src,t;cin>>n>>m>>src>>t;vector<MandatoryRoad>e(m);for(auto&v:e){cin>>v.from>>v.to>>v.weight;--v.from;--v.to;}\n\
    \        for(auto q:mandatory_shortest_road_discounts(n,e,src-1,t-1)){if(q.required)cout<<\"\
    YES\";else if(q.discount)cout<<\"CAN \"<<*q.discount;else cout<<\"NO\";cout<<\"\
    \\n\";}}\n    else if(s==\"cf229b\"){cin>>n>>m;vector<BlockedDepartureRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.minutes;--v.a;--v.b;}vector<vector<uint32_t>>ban(n);for(auto&r:ban){cin>>k;r.resize(k);for(auto&x:r)cin>>x;}\n\
    \        auto a=blocked_station_departure_times(ban,e,0,n-1);if(a)cout<<*a;else\
    \ cout<<-1;}\n    else if(s==\"cf1473e\"){cin>>n>>m;vector<ExtremeFareRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.weight;--v.a;--v.b;}auto\
    \ r=extreme_road_weight_adjustments(n,e,0);\n        for(int v=1;v<n;++v){if(r[v])cout<<*r[v];else\
    \ cout<<-1;cout<<\" \";}}\n    else if(s==\"cf1156d\"){cin>>n;vector<vector<P>>g(n);for(int\
    \ i=1;i<n;++i){int a,b,c;cin>>a>>b>>c;--a;--b;g[a].emplace_back(b,c);g[b].emplace_back(a,c);}\n\
    \        V p(n,-1),q{0},color(n);for(size_t i=0;i<q.size();++i)for(auto[w,c]:g[q[i]])if(w!=p[q[i]]){p[w]=q[i];color[w]=c;q.push_back(w);}\n\
    \        cout<<monotone_binary_tree_routes(p,color);}\n    else if(s==\"cf1320b\"\
    ){cin>>n>>m;auto e=edges(m);cin>>k;V p(k);for(auto&v:p){cin>>v;--v;}auto r=navigation_recalculation_range(n,e,p);cout<<r.first<<\"\
    \ \"<<r.second;}\n    else if(s==\"cf1486e\"){cin>>n>>m;vector<SquaredPairRoad>e(m);for(auto&v:e){unsigned\
    \ w;cin>>v.a>>v.b>>w;--v.a;--v.b;v.weight=static_cast<uint8_t>(w);}\n        for(auto\
    \ r:paired_edge_square_fares(n,e,0)){if(r)cout<<*r;else cout<<-1;cout<<\" \";}}\n\
    \    else if(s==\"cf1307d\"){cin>>n>>m>>k;V sp(k);for(int&v:sp){cin>>v;--v;}cout<<adversarial_special_city_shortcut(n,edges(m),sp,0,n-1).distance;}\n\
    \    else return 1;\n}\n"
  code: "#include \"daily/algorithm/ComplementaryRoadRailPair.hpp\"\n#include \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\
    \n#include \"daily/algorithm/RedundantCapitalExpressTrains.hpp\"\n#include \"\
    daily/algorithm/MandatoryShortestRoadDiscounts.hpp\"\n#include \"daily/algorithm/BlockedStationDepartureTimes.hpp\"\
    \n#include \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\n#include \"daily/algorithm/MonotoneBinaryTreeRoutes.hpp\"\
    \n#include \"daily/algorithm/NavigationRecalculationRange.hpp\"\n#include \"daily/algorithm/PairedEdgeSquareFares.hpp\"\
    \n#include \"daily/algorithm/AdversarialSpecialCityShortcut.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <set>\n#include <string>\nusing namespace std;using\
    \ namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using U=uint64_t;\n\
    int main(int argc,char**argv){if(argc!=2)return 1;string s=argv[1];int n,m,k;auto\
    \ edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};\n\
    \    if(s==\"cf601a\"){cin>>n>>m;auto r=complementary_road_rail_pair(n,edges(m),0,n-1);cout<<(r?r->hours:-1);}\n\
    \    else if(s==\"cf59e\"){cin>>n>>m>>k;auto e=edges(m);vector<array<int,3>>b(k);for(auto&z:b)for(int&i:z){cin>>i;--i;}auto\
    \ r=forbidden_three_stop_route(n,e,b,0,n-1);\n        if(!r)cout<<-1;else{assert(r->front()==0&&r->back()==n-1);set<P>g;for(auto[a,v]:e){g.emplace(a,v);g.emplace(v,a);}set<array<int,3>>bad(b.begin(),b.end());\n\
    \            for(size_t i=1;i<r->size();++i){assert(g.count({(*r)[i-1],(*r)[i]}));if(i>=2)assert(!bad.count({(*r)[i-2],(*r)[i-1],(*r)[i]}));}\n\
    \            cout<<r->size()-1;}}\n    else if(s==\"cf449b\"){cin>>n>>m>>k;vector<ExpressRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.weight;--v.a;--v.b;}vector<pair<int,uint32_t>>t(k);for(auto&[v,w]:t){cin>>v>>w;--v;}cout<<redundant_capital_express_trains(n,e,t,0).size();}\n\
    \    else if(s==\"cf567e\"){int src,t;cin>>n>>m>>src>>t;vector<MandatoryRoad>e(m);for(auto&v:e){cin>>v.from>>v.to>>v.weight;--v.from;--v.to;}\n\
    \        for(auto q:mandatory_shortest_road_discounts(n,e,src-1,t-1)){if(q.required)cout<<\"\
    YES\";else if(q.discount)cout<<\"CAN \"<<*q.discount;else cout<<\"NO\";cout<<\"\
    \\n\";}}\n    else if(s==\"cf229b\"){cin>>n>>m;vector<BlockedDepartureRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.minutes;--v.a;--v.b;}vector<vector<uint32_t>>ban(n);for(auto&r:ban){cin>>k;r.resize(k);for(auto&x:r)cin>>x;}\n\
    \        auto a=blocked_station_departure_times(ban,e,0,n-1);if(a)cout<<*a;else\
    \ cout<<-1;}\n    else if(s==\"cf1473e\"){cin>>n>>m;vector<ExtremeFareRoad>e(m);for(auto&v:e){cin>>v.a>>v.b>>v.weight;--v.a;--v.b;}auto\
    \ r=extreme_road_weight_adjustments(n,e,0);\n        for(int v=1;v<n;++v){if(r[v])cout<<*r[v];else\
    \ cout<<-1;cout<<\" \";}}\n    else if(s==\"cf1156d\"){cin>>n;vector<vector<P>>g(n);for(int\
    \ i=1;i<n;++i){int a,b,c;cin>>a>>b>>c;--a;--b;g[a].emplace_back(b,c);g[b].emplace_back(a,c);}\n\
    \        V p(n,-1),q{0},color(n);for(size_t i=0;i<q.size();++i)for(auto[w,c]:g[q[i]])if(w!=p[q[i]]){p[w]=q[i];color[w]=c;q.push_back(w);}\n\
    \        cout<<monotone_binary_tree_routes(p,color);}\n    else if(s==\"cf1320b\"\
    ){cin>>n>>m;auto e=edges(m);cin>>k;V p(k);for(auto&v:p){cin>>v;--v;}auto r=navigation_recalculation_range(n,e,p);cout<<r.first<<\"\
    \ \"<<r.second;}\n    else if(s==\"cf1486e\"){cin>>n>>m;vector<SquaredPairRoad>e(m);for(auto&v:e){unsigned\
    \ w;cin>>v.a>>v.b>>w;--v.a;--v.b;v.weight=static_cast<uint8_t>(w);}\n        for(auto\
    \ r:paired_edge_square_fares(n,e,0)){if(r)cout<<*r;else cout<<-1;cout<<\" \";}}\n\
    \    else if(s==\"cf1307d\"){cin>>n>>m>>k;V sp(k);for(int&v:sp){cin>>v;--v;}cout<<adversarial_special_city_shortcut(n,edges(m),sp,0,n-1).distance;}\n\
    \    else return 1;\n}\n"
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
  path: tests/sequence_transport/official2_11.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_11.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_11.cpp
- /library/tests/sequence_transport/official2_11.cpp.html
title: tests/sequence_transport/official2_11.cpp
---

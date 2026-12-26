---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/FewestCyclicBusBoardings.hpp
    title: "\u74B0\u72B6\u30D0\u30B9\u8DEF\u7DDA\u3092\u4E57\u308A\u7D99\u3044\u3067\
      \u76EE\u7684\u505C\u7559\u6240\u3078\u884C\u304F\u6700\u5C11\u4E57\u8ECA\u56DE\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/IndependentTreeTripDiscounts.hpp
    title: "\u96A3\u63A5\u3057\u306A\u3044\u90FD\u5E02\u306B\u5272\u5F15\u3092\u9069\
      \u7528\u3057\u3066\u6728\u306E\u5168\u65C5\u7A0B\u3092\u6700\u5B89\u306B\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/LastPeriodicTrainDepartures.hpp
    title: "\u671F\u9650\u307E\u3067\u306B\u76EE\u7684\u99C5\u3078\u7740\u3051\u308B\
      \u5404\u99C5\u306E\u6700\u7D42\u4E57\u8ECA\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/LeftReachBowlConsolidation.hpp
    title: "\u5404\u6900\u304B\u3089\u5DE6\u306E\u8A31\u5BB9\u533A\u9593\u3078\u8C46\
      \u3092\u79FB\u3057\u3066\u5168\u91CF\u3092\u5148\u982D\u3078\u96C6\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumCableEndRewires.hpp
    title: "\u65E2\u8A2D\u30B1\u30FC\u30D6\u30EB\u306E\u7247\u7AEF\u3092\u6700\u5C11\
      \u56DE\u3064\u306A\u304E\u66FF\u3048\u3066\u5168\u4F53\u3092\u9023\u7D50\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedLeagueMatchDays.hpp
    title: "\u5404\u9078\u624B\u306E\u5BFE\u6226\u9806\u3092\u5B88\u308B\u7DCF\u5F53\
      \u305F\u308A\u306E\u6700\u77ED\u958B\u50AC\u65E5\u7A0B"
  - icon: ':warning:'
    path: daily/algorithm/TimeBudgetedCityTolls.hpp
    title: "\u5236\u9650\u6642\u9593\u5185\u306B\u901A\u904E\u90FD\u5E02\u6599\u91D1\
      \u304C\u6700\u5C0F\u3068\u306A\u308B\u65C5\u7A0B\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/TimetableConnectionDelay.hpp
    title: "\u6642\u523B\u8868\u306E\u4E57\u7D99\u3092\u3059\u3079\u3066\u4FDD\u5B58\
      \u3059\u308B\u6700\u5C0F\u9045\u5EF6\u5217"
  - icon: ':warning:'
    path: daily/algorithm/TwoHandRingInstructions.hpp
    title: "\u4E8C\u3064\u306E\u624B\u3092\u885D\u7A81\u3055\u305B\u305A\u5186\u5468\
      \u306E\u6307\u5B9A\u4F4D\u7F6E\u3078\u9806\u306B\u5230\u9054\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WholeNetworkDirectionFlips.hpp
    title: "\u9053\u8DEF\u5168\u4F53\u306E\u5411\u304D\u3092\u4E00\u62EC\u53CD\u8EE2\
      \u3057\u306A\u304C\u3089\u6700\u5C11\u8CBB\u7528\u3067\u79FB\u52D5\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u68EE\u306E\u4E00\u62EC\u6700\u5C0F\u5171\u901A\u7956\u5148"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/WholeNetworkDirectionFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WholeNetworkDirectionFlips.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WholeNetworkDirectionFlips.hpp\"\
    \n#include <array>\n#include <functional>\n#include <optional>\n#include <queue>\n\
    #include <tuple>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ whole_network_direction_flips(int n,const std::vector<std::pair<int,int>>& edges,int\
    \ s,int t,std::uint32_t flip_cost){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);\n\
    \    std::vector<std::array<std::vector<int>,2>>g(n);for(auto [u,v]:edges){check(u>=0&&u<n&&v>=0&&v<n);g[u][0].push_back(v);g[v][1].push_back(u);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>d(n,{hi,hi});using\
    \ S=std::tuple<U,int,int>;\n    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);\n\
    \    auto relax=[&](int v,int p,U x){if(x<d[v][p]){d[v][p]=x;q.emplace(x,v,p);}};\n\
    \    while(!q.empty()){auto [x,v,p]=q.top();q.pop();if(x!=d[v][p])continue;if(v==t)return\
    \ x;\n        relax(v,p^1,x+flip_cost);for(int w:g[v][p])relax(w,p,x+1);}\n  \
    \  return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LastPeriodicTrainDepartures.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastPeriodicTrainDepartures.hpp.html\n\
    #line 7 \"daily/algorithm/LastPeriodicTrainDepartures.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RepeatingTrain{int from,to;std::uint32_t first,period,count,ride;};\n\
    inline std::vector<std::optional<std::uint64_t>> last_periodic_train_departures(int\
    \ n,const std::vector<RepeatingTrain>& schedules,int target,\n    std::uint64_t\
    \ deadline=std::numeric_limits<std::uint64_t>::max()){\n    using namespace transport_detail;check(target>=0&&target<n);std::vector<std::vector<RepeatingTrain>>in(n);\n\
    \    for(auto e:schedules){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);if(e.count)in[e.to].push_back(e);}\n\
    \    std::vector<std::optional<U>>d(n);d[target]=deadline;std::priority_queue<std::pair<U,int>>q;q.emplace(deadline,target);\n\
    \    while(!q.empty()){auto [time,v]=q.top();q.pop();if(d[v]!=time)continue;\n\
    \        for(auto e:in[v]){if(U(e.first)+e.ride>time)continue;\n            U\
    \ idx=e.period?std::min<U>(e.count-1,(time-e.ride-e.first)/e.period):0;\n    \
    \        U depart=U(e.first)+idx*e.period;if(!d[e.from]||*d[e.from]<depart){d[e.from]=depart;q.emplace(depart,e.from);}}}\n\
    \    return d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TimetableConnectionDelay.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimetableConnectionDelay.hpp.html\n\
    #line 5 \"daily/algorithm/TimetableConnectionDelay.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DelayProtectedTrip{int from,to;std::uint32_t departure,arrival,min_delay;};\n\
    inline std::vector<std::uint64_t> timetable_connection_delay(int n,const std::vector<DelayProtectedTrip>&\
    \ trips){\n    using namespace transport_detail;check(n>=0);std::vector<std::tuple<std::uint32_t,bool,std::size_t>>\
    \ events;\n    for(std::size_t i=0;i<trips.size();++i){auto e=trips[i];check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.departure<e.arrival);\n\
    \        events.emplace_back(e.departure,true,i);events.emplace_back(e.arrival,false,i);}\n\
    \    std::sort(events.begin(),events.end());std::vector<U>latest(n),delay(trips.size());\n\
    \    for(auto [t,depart,i]:events){auto e=trips[i];if(depart)delay[i]=std::max(U(t)+e.min_delay,latest[e.from])-t;\n\
    \        else latest[e.to]=std::max(latest[e.to],U(t)+delay[i]);}\n    return\
    \ delay;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumCableEndRewires.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumCableEndRewires.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 7 \"daily/algorithm/MinimumCableEndRewires.hpp\"\
    \n\nnamespace eez::daily {\nstruct CableEndRewire{int edge,old_end,new_end;};\n\
    inline std::optional<std::vector<CableEndRewire>> minimum_cable_end_rewires(int\
    \ n,const std::vector<std::pair<int,int>>& cables){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(cables.size());UnionFind uf(n);std::vector<int>extra;\n    for(int i=0;i<m;++i){auto[u,v]=cables[i];check(u>=0&&u<n&&v>=0&&v<n);if(!uf.merge(u,v))extra.push_back(i);}\n\
    \    std::vector<CableEndRewire>out;if(n<=1)return out;\n    if(m<n-1)return std::nullopt;\n\
    \    std::vector<std::vector<int>>pool(n);for(int id:extra)pool[uf.leader(cables[id].first)].push_back(id);\n\
    \    std::vector<int>rich,bare;for(int v=0;v<n;++v)if(uf.leader(v)==v)(pool[v].empty()?bare:rich).push_back(v);\n\
    \    if(rich.empty())return out;\n    std::vector<int>stock=std::move(pool[rich[0]]);\n\
    \    auto connect=[&](int dest){int id=stock.back();stock.pop_back();out.push_back({id,cables[id].second,dest});};\n\
    \    for(std::size_t i=1;i<rich.size();++i){int v=rich[i];connect(v);stock.insert(stock.end(),pool[v].begin(),pool[v].end());}\n\
    \    for(int v:bare)connect(v);\n    return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TwoHandRingInstructions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHandRingInstructions.hpp.html\n\
    #line 5 \"daily/algorithm/TwoHandRingInstructions.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t two_hand_ring_instructions(int n,int left,int right,const\
    \ std::vector<std::pair<int,int>>& orders){\n    using namespace transport_detail;check(n>=3&&left>=0&&left<n&&right>=0&&right<n&&left!=right);size(orders.size());\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(n,hi),next(n,hi);dp[right]=0;int\
    \ last_hand=0,last_pos=left;\n    auto steps=[n](int a,int b,int dir){int x=dir==1?b-a:a-b;return\
    \ x<0?x+n:x;};\n    for(auto [hand,target]:orders){check((hand==0||hand==1)&&target>=0&&target<n);std::fill(next.begin(),next.end(),hi);\n\
    \        for(int i=0;i<n;++i)if(dp[i]!=hi){int a=last_hand==hand?last_pos:i,b=last_hand==hand?i:last_pos;\n\
    \            for(int dir:{1,-1}){int go=steps(a,target,dir),block=steps(a,b,dir),p=b;U\
    \ extra=0;\n                if(block<=go){p=dir==1?(target+1==n?0:target+1):(target?target-1:n-1);extra=U(go-block)+1;}\n\
    \                next[p]=std::min(next[p],dp[i]+go+extra);}}\n        dp.swap(next);last_hand=hand;last_pos=target;}\n\
    \    return *std::min_element(dp.begin(),dp.end());\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/LeftReachBowlConsolidation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftReachBowlConsolidation.hpp.html\n\
    #line 5 \"daily/algorithm/LeftReachBowlConsolidation.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<int> left_reach_bowl_consolidation(const std::vector<int>&\
    \ reach,const std::vector<int>& occupied){\n    using namespace transport_detail;check(reach.size()==occupied.size());bits(occupied);int\
    \ n=size(reach.size()),prev=0,ans=0;\n    for(int i=0;i<n;++i){check(reach[i]>=0&&reach[i]<=i);if(!i||!occupied[i])continue;\n\
    \        int lo=i,hi=i;while(lo>prev){int next=lo;for(int v=lo;v<=hi;++v)next=std::min(next,v-reach[v]);\n\
    \            if(next==lo)return std::nullopt;\n            hi=lo-1;lo=std::max(next,prev);++ans;}prev=i;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedLeagueMatchDays.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLeagueMatchDays.hpp.html\n\
    #line 6 \"daily/algorithm/OrderedLeagueMatchDays.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::vector<std::pair<int,int>>>> ordered_league_match_days(const\
    \ std::vector<std::vector<int>>& order){\n    using namespace transport_detail;int\
    \ n=size(order.size());std::vector<int>seen(n,-1),pos(n);\n    for(int i=0;i<n;++i){check(size(order[i].size())==n-1);for(int\
    \ v:order[i]){check(v>=0&&v<n&&v!=i&&seen[v]!=i);seen[v]=i;}}\n    using P=std::pair<int,int>;std::vector<std::vector<P>>days;std::vector<P>today;std::vector<bool>booked(n);\n\
    \    auto ready=[&](int u){if(booked[u]||pos[u]==n-1)return;int v=order[u][pos[u]];\n\
    \        if(pos[v]<n-1&&order[v][pos[v]]==u){booked[u]=booked[v]=true;today.emplace_back(std::min(u,v),std::max(u,v));}};\n\
    \    for(int i=0;i<n;++i)ready(i);\n    while(!today.empty()){days.push_back(std::move(today));today.clear();\n\
    \        for(auto[u,v]:days.back()){++pos[u];++pos[v];booked[u]=booked[v]=false;}\n\
    \        for(auto[u,v]:days.back()){ready(u);ready(v);}}\n    for(int x:pos)if(x!=n-1)return\
    \ std::nullopt;\n    return days;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FewestCyclicBusBoardings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestCyclicBusBoardings.hpp.html\n\
    #line 4 \"daily/algorithm/FewestCyclicBusBoardings.hpp\"\n#include <map>\n#line\
    \ 7 \"daily/algorithm/FewestCyclicBusBoardings.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::vector<int>> fewest_cyclic_bus_boardings(const std::vector<std::vector<int>>&\
    \ routes,int source,int target){\n    using namespace transport_detail;if(source==target)return\
    \ std::vector<int>{};int n=size(routes.size());\n    std::map<int,std::vector<int>>at;for(int\
    \ i=0;i<n;++i)for(int v:routes[i])at[v].push_back(i);\n    std::queue<int>q;std::vector<int>parent(n,-2);\n\
    \    auto board=[&](int stop,int prev){auto it=at.find(stop);if(it==at.end())return;\n\
    \        for(int bus:it->second)if(parent[bus]==-2){parent[bus]=prev;q.push(bus);}\n\
    \        at.erase(it);};\n    board(source,-1);while(!q.empty()){int b=q.front();q.pop();for(int\
    \ s:routes[b]){\n        if(s==target){std::vector<int>path;for(int i=b;i>=0;i=parent[i])path.push_back(i);std::reverse(path.begin(),path.end());return\
    \ path;}\n        board(s,b);}}\n    return std::nullopt;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TimeBudgetedCityTolls.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimeBudgetedCityTolls.hpp.html\n\
    #line 6 \"daily/algorithm/TimeBudgetedCityTolls.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TimedTollRoad{int a,b;std::uint32_t minutes;};\ninline std::optional<std::uint64_t>\
    \ time_budgeted_city_tolls(const std::vector<std::uint32_t>& fee,const std::vector<TimedTollRoad>&\
    \ roads,\n    int s,int t,int time_limit,std::size_t max_cells=8000000){\n   \
    \ using namespace transport_detail;int n=size(fee.size());check(s>=0&&s<n&&t>=0&&t<n&&time_limit>=0);std::size_t\
    \ times=std::size_t(time_limit)+1;\n    if(times>max_cells/std::size_t(n))throw\
    \ std::length_error(\"city toll states\");\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){\n        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.minutes>0);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(times*n,hi);dp[s]=fee[s];U\
    \ best=hi;\n    for(std::size_t time=0;time<times;++time){for(int u=0;u<n;++u){auto\
    \ x=dp[time*n+u];if(x==hi)continue;\n        for(auto[v,dt]:g[u])if(dt<times-time){auto&\
    \ a=dp[(time+dt)*n+v];a=std::min(a,x+fee[v]);}}\n        best=std::min(best,dp[time*n+t]);}\n\
    \    if(best==hi)return std::nullopt;\n    return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/IndependentTreeTripDiscounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentTreeTripDiscounts.hpp.html\n\
    #line 2 \"daily/tree/OfflineLCA.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n\
    #line 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1\
    \ denotes a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 7 \"daily/algorithm/IndependentTreeTripDiscounts.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreeTripDiscountResult{std::uint64_t cost;std::vector<int>discounted;};\n\
    inline TreeTripDiscountResult independent_tree_trip_discounts(const std::vector<int>&parent,const\
    \ std::vector<std::uint32_t>& fee,const std::vector<std::pair<int,int>>&trips){\n\
    \    using namespace transport_detail;check(parent.size()==fee.size());Tree tree(parent);int\
    \ q=size(trips.size());auto lca=offline_lca(parent,trips);\n    std::vector<std::int64_t>count(tree.n);for(int\
    \ i=0;i<q;++i){auto[a,b]=trips[i];int v=lca[i];++count[a];++count[b];--count[v];if(parent[v]>=0)--count[parent[v]];}\n\
    \    std::vector<std::array<U,2>>cost(tree.n);for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int\
    \ v=*it;if(parent[v]>=0)count[parent[v]]+=count[v];\n        cost[v]={U(count[v])*fee[v],U(count[v])*(fee[v]/2)};for(int\
    \ w:tree.child[v]){\n            cost[v][0]=add(cost[v][0],std::min(cost[w][0],cost[w][1]));cost[v][1]=add(cost[v][1],cost[w][0]);}}\n\
    \    TreeTripDiscountResult r{std::min(cost[tree.root][0],cost[tree.root][1]),{}};std::vector<bool>use(tree.n);\n\
    \    for(int v:tree.order)use[v]=(parent[v]<0||!use[parent[v]])&&cost[v][1]<cost[v][0];\n\
    \    for(int v=0;v<tree.n;++v)if(use[v])r.discounted.push_back(v);\n    return\
    \ r;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_09.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using U=uint64_t;\nint main(){mt19937 rnd(27901);auto rr=[&](int\
    \ n){return int(rnd()%n);};int checks=0;\n    auto ok=[&](bool f){assert(f);++checks;};const\
    \ int inf=100000;\n    for(int it=0;it<650;++it){int n=1+rr(7),s=rr(n),target=rr(n),m=rr(15),x=rr(9);vector<P>g;vector<V>d(2*n,V(2*n,inf));\n\
    \        for(int i=0;i<2*n;++i){d[i][i]=0;d[i][(i+n)%(2*n)]=x;}\n        for(int\
    \ i=0;i<m;++i){int a=rr(n),b=rr(n);g.emplace_back(a,b);if(a!=b){d[a][b]=1;d[b+n][a+n]=1;}}\n\
    \        for(int k=0;k<2*n;++k)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \        int best=min(d[s][target],d[s][target+n]);auto f=whole_network_direction_flips(n,g,s,target,x);\n\
    \        ok((best==inf&&!f)||(f&&*f==U(best)));\n        vector<RepeatingTrain>r;vector<tuple<int,int,int,int>>list;for(auto[a,b]:g){int\
    \ first=rr(8),period=rr(5),count=rr(4),ride=rr(5);r.push_back({a,b,unsigned(first),unsigned(period),unsigned(count),unsigned(ride)});\n\
    \            for(int j=0;j<count;++j){int time=first+j*period;list.emplace_back(a,b,time,time+ride);}}\n\
    \        int deadline=rr(15);auto latest=last_periodic_train_departures(n,r,target,deadline);\n\
    \        for(int u=0;u<n;++u){int want=-1;for(int start=0;start<=deadline;++start){V\
    \ ear(n,inf);ear[u]=start;\n                for(int k=0;k<n;++k)for(auto[a,b,dep,arr]:list)if(ear[a]<=dep)ear[b]=min(ear[b],arr);\n\
    \                if(ear[target]<=deadline)want=start;}\n            ok((want<0&&!latest[u])||(latest[u]&&*latest[u]==U(want)));}\n\
    \        vector<DelayProtectedTrip>tr;vector<U>wanted;for(auto[a,b]:g){unsigned\
    \ st=rr(8),delay=rr(7);tr.push_back({a,b,st,st+1+unsigned(rr(5)),delay});wanted.push_back(delay);}\n\
    \        for(int rep=0;rep<m;++rep)for(int i=0;i<m;++i)for(int j=0;j<m;++j)if(tr[i].to==tr[j].from&&tr[i].arrival<=tr[j].departure){\n\
    \            U arrive=tr[i].arrival+wanted[i];if(arrive>tr[j].departure)wanted[j]=max(wanted[j],arrive-tr[j].departure);}\n\
    \        ok(timetable_connection_delay(n,tr)==wanted);\n        V comp(n);iota(comp.begin(),comp.end(),0);auto\
    \ merge=[&](int a,int b){int prev=comp[b];for(int&v:comp)if(v==prev)v=comp[a];};\n\
    \        for(auto[a,b]:g)merge(a,b);\n        int count=int(set<int>(comp.begin(),comp.end()).size());auto\
    \ rew=minimum_cable_end_rewires(n,g);\n        ok(bool(rew)==(m>=n-1));if(rew){ok(int(rew->size())==count-1);auto\
    \ e=g;for(auto [id,old,dest]:*rew){\n                ok(id>=0&&id<m&&dest>=0&&dest<n&&dest!=old&&(e[id].first==old||e[id].second==old));\n\
    \                if(e[id].first==old)e[id].first=dest;else e[id].second=dest;}\n\
    \            iota(comp.begin(),comp.end(),0);for(auto[a,b]:e)merge(a,b);ok(set<int>(comp.begin(),comp.end()).size()==1);}\n\
    \        int nn=3+rr(5),q=rr(7),l=rr(nn),ri=(l+1+rr(nn-1))%nn;vector<P>orders;for(int\
    \ j=0;j<q;++j)orders.emplace_back(rr(2),rr(nn));\n        auto finish=[&](int\
    \ a,int b,int j){while(j<q&&(orders[j].first?b:a)==orders[j].second)++j;return\
    \ j;};\n        using S=tuple<int,int,int>;queue<S> qu;map<S,int>depth;S first{l,ri,finish(l,ri,0)};qu.push(first);depth[first]=0;int\
    \ goal=-1;\n        while(!qu.empty()){auto curr=qu.front();qu.pop();auto[a,b,k]=curr;int\
    \ dist=depth[curr];if(k==q){goal=dist;break;}\n            for(int hand=0;hand<2;++hand)for(int\
    \ step:{-1,1}){int al=hand?a:(a+nn+step)%nn,be=hand?(b+nn+step)%nn:b;if(al==be)continue;\n\
    \                S next{al,be,finish(al,be,k)};if(!depth.count(next)){depth[next]=dist+1;qu.push(next);}}}\n\
    \        ok(goal>=0&&two_hand_ring_instructions(nn,l,ri,orders)==U(goal));\n \
    \       vector<V>ord(n);for(int i=0;i<n;++i){for(int j=0;j<n;++j)if(i!=j)ord[i].push_back(j);shuffle(ord[i].begin(),ord[i].end(),rnd);}\n\
    \        auto id=[&](int a,int b){return min(a,b)*n+max(a,b);};vector<V>after(n*n);V\
    \ incoming(n*n),day(n*n,1),todo;\n        for(int i=0;i<n;++i)for(int j=1;j<n-1;++j){int\
    \ a=id(i,ord[i][j-1]),b=id(i,ord[i][j]);after[a].push_back(b);++incoming[b];}\n\
    \        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!incoming[id(i,j)])todo.push_back(id(i,j));\n\
    \        int maxDay=0;for(size_t i=0;i<todo.size();++i){int v=todo[i];maxDay=max(maxDay,day[v]);for(int\
    \ w:after[v]){\n                day[w]=max(day[w],day[v]+1);if(!--incoming[w])todo.push_back(w);}}\n\
    \        auto league=ordered_league_match_days(ord);ok(bool(league)==(int(todo.size())==n*(n-1)/2));\n\
    \        if(league){ok(int(league->size())==maxDay);V pos(n);for(auto&batch:*league){set<int>used;\n\
    \                for(auto[a,b]:batch){ok(used.insert(a).second&&used.insert(b).second&&ord[a][pos[a]++]==b&&ord[b][pos[b]++]==a);}}\n\
    \            for(int z:pos)ok(z==n-1);}\n        vector<V>lines(rr(8));for(auto&line:lines){int\
    \ len=rr(6);while(len--)line.push_back(rr(n));}\n        vector<V>h(n,V(n,inf));for(int\
    \ i=0;i<n;++i)h[i][i]=0;\n        for(auto&line:lines)for(int u:line)for(int v:line)if(u!=v)h[u][v]=1;\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)h[i][j]=min(h[i][j],h[i][k]+h[k][j]);\n\
    \        auto via=fewest_cyclic_bus_boardings(lines,s,target);ok((!via&&h[s][target]==inf)||(via&&int(via->size())==h[s][target]));\n\
    \        if(via){set<int>at{s};for(int i:*via){ok(i>=0&&i<int(lines.size())&&any_of(lines[i].begin(),lines[i].end(),[&](int\
    \ v){return at.count(v);}));\n                at=set<int>(lines[i].begin(),lines[i].end());}ok(at.count(target));}\n\
    \        vector<TimedTollRoad>roads;vector<uint32_t>fees(n);for(auto&v:fees)v=rr(10);for(auto[a,b]:g)roads.push_back({a,b,1+unsigned(rr(5))});\n\
    \        int lim=rr(11),val=inf;auto dfs=[&](auto&&self,int u,int rem,int cost,int\
    \ vis)->void{cost+=fees[u];if(u==target){val=min(val,cost);return;}\n        \
    \    for(auto[a,b,dt]:roads)if((a==u||b==u)&&int(dt)<=rem){int w=a==u?b:a;if(!(vis&(1<<w)))self(self,w,rem-int(dt),cost,vis|(1<<w));}};\n\
    \        dfs(dfs,s,lim,0,1<<s);auto toll=time_budgeted_city_tolls(fees,roads,s,target,lim);ok((val==inf&&!toll)||(toll&&*toll==U(val)));\n\
    \        V parent(n,-1),visits(n);vector<V>tree(n);for(int i=1;i<n;++i){parent[i]=rr(i);tree[i].push_back(parent[i]);tree[parent[i]].push_back(i);}\n\
    \        for(auto[a,b]:g){V path{a},prev(n,-2);prev[a]=-1;for(size_t i=0;i<path.size();++i)for(int\
    \ z:tree[path[i]])if(prev[z]==-2){prev[z]=path[i];path.push_back(z);}\n      \
    \      for(int v=b;v>=0;v=prev[v])++visits[v];}\n        auto cost=[&](int mask){int\
    \ c=0;for(int i=0;i<n;++i){if((mask>>i&1)&&parent[i]>=0&&(mask>>parent[i]&1))return\
    \ inf;\n                c+=int((mask>>i&1)?fees[i]/2:fees[i])*visits[i];}return\
    \ c;};\n        int minCost=inf;for(int mask=0;mask<(1<<n);++mask)minCost=min(minCost,cost(mask));\n\
    \        auto td=independent_tree_trip_discounts(parent,fees,g);int mask=0;for(int\
    \ j:td.discounted){ok(j>=0&&j<n&&!(mask>>j&1));mask|=1<<j;}\n        ok(td.cost==U(minCost)&&cost(mask)==minCost);\n\
    \    }\n    for(int it=0;it<800;++it){int n=1+rr(5);V reach(n),beans(n);for(int\
    \ i=0;i<n;++i){reach[i]=rr(i+1);beans[i]=rr(2);}\n        queue<V>q;map<V,int>dist;q.push(beans);dist[beans]=0;int\
    \ ans=-1;while(!q.empty()){auto v=q.front();q.pop();int d=dist[v];bool done=true;\n\
    \            for(int p=1;p<n;++p)if(v[p]){done=false;if(!reach[p])continue;auto\
    \ w=v;w[p]=0;\n                auto distribute=[&](auto&&self,int dest,int left)->void{if(dest==p){w[p]=left;if(w!=v&&!dist.count(w)){dist[w]=d+1;q.push(w);}return;}\n\
    \                    for(int count=0;count<=left;++count){w[dest]+=count;self(self,dest+1,left-count);w[dest]-=count;}};\n\
    \                distribute(distribute,p-reach[p],v[p]);}\n            if(done){ans=d;break;}}\n\
    \        auto result=left_reach_bowl_consolidation(reach,beans);ok((ans<0&&!result)||(result&&*result==ans));}\n\
    \    ok(!minimum_cable_end_rewires(4,{}));ok(last_periodic_train_departures(2,{{0,1,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX}},1)[0]==U(UINT32_MAX)*UINT32_MAX);\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/WholeNetworkDirectionFlips.hpp\"\n#include \"\
    daily/algorithm/LastPeriodicTrainDepartures.hpp\"\n#include \"daily/algorithm/TimetableConnectionDelay.hpp\"\
    \n#include \"daily/algorithm/MinimumCableEndRewires.hpp\"\n#include \"daily/algorithm/TwoHandRingInstructions.hpp\"\
    \n#include \"daily/algorithm/LeftReachBowlConsolidation.hpp\"\n#include \"daily/algorithm/OrderedLeagueMatchDays.hpp\"\
    \n#include \"daily/algorithm/FewestCyclicBusBoardings.hpp\"\n#include \"daily/algorithm/TimeBudgetedCityTolls.hpp\"\
    \n#include \"daily/algorithm/IndependentTreeTripDiscounts.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing\
    \ namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ U=uint64_t;\nint main(){mt19937 rnd(27901);auto rr=[&](int n){return int(rnd()%n);};int\
    \ checks=0;\n    auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;\n\
    \    for(int it=0;it<650;++it){int n=1+rr(7),s=rr(n),target=rr(n),m=rr(15),x=rr(9);vector<P>g;vector<V>d(2*n,V(2*n,inf));\n\
    \        for(int i=0;i<2*n;++i){d[i][i]=0;d[i][(i+n)%(2*n)]=x;}\n        for(int\
    \ i=0;i<m;++i){int a=rr(n),b=rr(n);g.emplace_back(a,b);if(a!=b){d[a][b]=1;d[b+n][a+n]=1;}}\n\
    \        for(int k=0;k<2*n;++k)for(int i=0;i<2*n;++i)for(int j=0;j<2*n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \        int best=min(d[s][target],d[s][target+n]);auto f=whole_network_direction_flips(n,g,s,target,x);\n\
    \        ok((best==inf&&!f)||(f&&*f==U(best)));\n        vector<RepeatingTrain>r;vector<tuple<int,int,int,int>>list;for(auto[a,b]:g){int\
    \ first=rr(8),period=rr(5),count=rr(4),ride=rr(5);r.push_back({a,b,unsigned(first),unsigned(period),unsigned(count),unsigned(ride)});\n\
    \            for(int j=0;j<count;++j){int time=first+j*period;list.emplace_back(a,b,time,time+ride);}}\n\
    \        int deadline=rr(15);auto latest=last_periodic_train_departures(n,r,target,deadline);\n\
    \        for(int u=0;u<n;++u){int want=-1;for(int start=0;start<=deadline;++start){V\
    \ ear(n,inf);ear[u]=start;\n                for(int k=0;k<n;++k)for(auto[a,b,dep,arr]:list)if(ear[a]<=dep)ear[b]=min(ear[b],arr);\n\
    \                if(ear[target]<=deadline)want=start;}\n            ok((want<0&&!latest[u])||(latest[u]&&*latest[u]==U(want)));}\n\
    \        vector<DelayProtectedTrip>tr;vector<U>wanted;for(auto[a,b]:g){unsigned\
    \ st=rr(8),delay=rr(7);tr.push_back({a,b,st,st+1+unsigned(rr(5)),delay});wanted.push_back(delay);}\n\
    \        for(int rep=0;rep<m;++rep)for(int i=0;i<m;++i)for(int j=0;j<m;++j)if(tr[i].to==tr[j].from&&tr[i].arrival<=tr[j].departure){\n\
    \            U arrive=tr[i].arrival+wanted[i];if(arrive>tr[j].departure)wanted[j]=max(wanted[j],arrive-tr[j].departure);}\n\
    \        ok(timetable_connection_delay(n,tr)==wanted);\n        V comp(n);iota(comp.begin(),comp.end(),0);auto\
    \ merge=[&](int a,int b){int prev=comp[b];for(int&v:comp)if(v==prev)v=comp[a];};\n\
    \        for(auto[a,b]:g)merge(a,b);\n        int count=int(set<int>(comp.begin(),comp.end()).size());auto\
    \ rew=minimum_cable_end_rewires(n,g);\n        ok(bool(rew)==(m>=n-1));if(rew){ok(int(rew->size())==count-1);auto\
    \ e=g;for(auto [id,old,dest]:*rew){\n                ok(id>=0&&id<m&&dest>=0&&dest<n&&dest!=old&&(e[id].first==old||e[id].second==old));\n\
    \                if(e[id].first==old)e[id].first=dest;else e[id].second=dest;}\n\
    \            iota(comp.begin(),comp.end(),0);for(auto[a,b]:e)merge(a,b);ok(set<int>(comp.begin(),comp.end()).size()==1);}\n\
    \        int nn=3+rr(5),q=rr(7),l=rr(nn),ri=(l+1+rr(nn-1))%nn;vector<P>orders;for(int\
    \ j=0;j<q;++j)orders.emplace_back(rr(2),rr(nn));\n        auto finish=[&](int\
    \ a,int b,int j){while(j<q&&(orders[j].first?b:a)==orders[j].second)++j;return\
    \ j;};\n        using S=tuple<int,int,int>;queue<S> qu;map<S,int>depth;S first{l,ri,finish(l,ri,0)};qu.push(first);depth[first]=0;int\
    \ goal=-1;\n        while(!qu.empty()){auto curr=qu.front();qu.pop();auto[a,b,k]=curr;int\
    \ dist=depth[curr];if(k==q){goal=dist;break;}\n            for(int hand=0;hand<2;++hand)for(int\
    \ step:{-1,1}){int al=hand?a:(a+nn+step)%nn,be=hand?(b+nn+step)%nn:b;if(al==be)continue;\n\
    \                S next{al,be,finish(al,be,k)};if(!depth.count(next)){depth[next]=dist+1;qu.push(next);}}}\n\
    \        ok(goal>=0&&two_hand_ring_instructions(nn,l,ri,orders)==U(goal));\n \
    \       vector<V>ord(n);for(int i=0;i<n;++i){for(int j=0;j<n;++j)if(i!=j)ord[i].push_back(j);shuffle(ord[i].begin(),ord[i].end(),rnd);}\n\
    \        auto id=[&](int a,int b){return min(a,b)*n+max(a,b);};vector<V>after(n*n);V\
    \ incoming(n*n),day(n*n,1),todo;\n        for(int i=0;i<n;++i)for(int j=1;j<n-1;++j){int\
    \ a=id(i,ord[i][j-1]),b=id(i,ord[i][j]);after[a].push_back(b);++incoming[b];}\n\
    \        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!incoming[id(i,j)])todo.push_back(id(i,j));\n\
    \        int maxDay=0;for(size_t i=0;i<todo.size();++i){int v=todo[i];maxDay=max(maxDay,day[v]);for(int\
    \ w:after[v]){\n                day[w]=max(day[w],day[v]+1);if(!--incoming[w])todo.push_back(w);}}\n\
    \        auto league=ordered_league_match_days(ord);ok(bool(league)==(int(todo.size())==n*(n-1)/2));\n\
    \        if(league){ok(int(league->size())==maxDay);V pos(n);for(auto&batch:*league){set<int>used;\n\
    \                for(auto[a,b]:batch){ok(used.insert(a).second&&used.insert(b).second&&ord[a][pos[a]++]==b&&ord[b][pos[b]++]==a);}}\n\
    \            for(int z:pos)ok(z==n-1);}\n        vector<V>lines(rr(8));for(auto&line:lines){int\
    \ len=rr(6);while(len--)line.push_back(rr(n));}\n        vector<V>h(n,V(n,inf));for(int\
    \ i=0;i<n;++i)h[i][i]=0;\n        for(auto&line:lines)for(int u:line)for(int v:line)if(u!=v)h[u][v]=1;\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)h[i][j]=min(h[i][j],h[i][k]+h[k][j]);\n\
    \        auto via=fewest_cyclic_bus_boardings(lines,s,target);ok((!via&&h[s][target]==inf)||(via&&int(via->size())==h[s][target]));\n\
    \        if(via){set<int>at{s};for(int i:*via){ok(i>=0&&i<int(lines.size())&&any_of(lines[i].begin(),lines[i].end(),[&](int\
    \ v){return at.count(v);}));\n                at=set<int>(lines[i].begin(),lines[i].end());}ok(at.count(target));}\n\
    \        vector<TimedTollRoad>roads;vector<uint32_t>fees(n);for(auto&v:fees)v=rr(10);for(auto[a,b]:g)roads.push_back({a,b,1+unsigned(rr(5))});\n\
    \        int lim=rr(11),val=inf;auto dfs=[&](auto&&self,int u,int rem,int cost,int\
    \ vis)->void{cost+=fees[u];if(u==target){val=min(val,cost);return;}\n        \
    \    for(auto[a,b,dt]:roads)if((a==u||b==u)&&int(dt)<=rem){int w=a==u?b:a;if(!(vis&(1<<w)))self(self,w,rem-int(dt),cost,vis|(1<<w));}};\n\
    \        dfs(dfs,s,lim,0,1<<s);auto toll=time_budgeted_city_tolls(fees,roads,s,target,lim);ok((val==inf&&!toll)||(toll&&*toll==U(val)));\n\
    \        V parent(n,-1),visits(n);vector<V>tree(n);for(int i=1;i<n;++i){parent[i]=rr(i);tree[i].push_back(parent[i]);tree[parent[i]].push_back(i);}\n\
    \        for(auto[a,b]:g){V path{a},prev(n,-2);prev[a]=-1;for(size_t i=0;i<path.size();++i)for(int\
    \ z:tree[path[i]])if(prev[z]==-2){prev[z]=path[i];path.push_back(z);}\n      \
    \      for(int v=b;v>=0;v=prev[v])++visits[v];}\n        auto cost=[&](int mask){int\
    \ c=0;for(int i=0;i<n;++i){if((mask>>i&1)&&parent[i]>=0&&(mask>>parent[i]&1))return\
    \ inf;\n                c+=int((mask>>i&1)?fees[i]/2:fees[i])*visits[i];}return\
    \ c;};\n        int minCost=inf;for(int mask=0;mask<(1<<n);++mask)minCost=min(minCost,cost(mask));\n\
    \        auto td=independent_tree_trip_discounts(parent,fees,g);int mask=0;for(int\
    \ j:td.discounted){ok(j>=0&&j<n&&!(mask>>j&1));mask|=1<<j;}\n        ok(td.cost==U(minCost)&&cost(mask)==minCost);\n\
    \    }\n    for(int it=0;it<800;++it){int n=1+rr(5);V reach(n),beans(n);for(int\
    \ i=0;i<n;++i){reach[i]=rr(i+1);beans[i]=rr(2);}\n        queue<V>q;map<V,int>dist;q.push(beans);dist[beans]=0;int\
    \ ans=-1;while(!q.empty()){auto v=q.front();q.pop();int d=dist[v];bool done=true;\n\
    \            for(int p=1;p<n;++p)if(v[p]){done=false;if(!reach[p])continue;auto\
    \ w=v;w[p]=0;\n                auto distribute=[&](auto&&self,int dest,int left)->void{if(dest==p){w[p]=left;if(w!=v&&!dist.count(w)){dist[w]=d+1;q.push(w);}return;}\n\
    \                    for(int count=0;count<=left;++count){w[dest]+=count;self(self,dest+1,left-count);w[dest]-=count;}};\n\
    \                distribute(distribute,p-reach[p],v[p]);}\n            if(done){ans=d;break;}}\n\
    \        auto result=left_reach_bowl_consolidation(reach,beans);ok((ans<0&&!result)||(result&&*result==ans));}\n\
    \    ok(!minimum_cable_end_rewires(4,{}));ok(last_periodic_train_departures(2,{{0,1,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX}},1)[0]==U(UINT32_MAX)*UINT32_MAX);\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/WholeNetworkDirectionFlips.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/LastPeriodicTrainDepartures.hpp
  - daily/algorithm/TimetableConnectionDelay.hpp
  - daily/algorithm/MinimumCableEndRewires.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/TwoHandRingInstructions.hpp
  - daily/algorithm/LeftReachBowlConsolidation.hpp
  - daily/algorithm/OrderedLeagueMatchDays.hpp
  - daily/algorithm/FewestCyclicBusBoardings.hpp
  - daily/algorithm/TimeBudgetedCityTolls.hpp
  - daily/algorithm/IndependentTreeTripDiscounts.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_09.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_09.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_09.cpp
- /library/tests/sequence_transport/batch2_09.cpp.html
title: tests/sequence_transport/batch2_09.cpp
---

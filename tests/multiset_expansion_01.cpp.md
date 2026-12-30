---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalanceSockSides.hpp
    title: "\u4E8C\u3064\u306E\u591A\u91CD\u96C6\u5408\u3092\u8981\u7D20\u79FB\u52D5\
      \u30FB\u7F6E\u63DB\u3067\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/BoundedTeamWidths.hpp
    title: "\u30B5\u30A4\u30BA\u306B\u4E0A\u4E0B\u9650\u306E\u3042\u308B\u5206\u5272\
      \u3067\u5404\u7D44\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\
      \u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ChainExtensionOutlets.hpp
    title: "\u5404\u8981\u7D20\u3092\u4E00\u5EA6\u3060\u3051 a_i\u22121 \u306E\u5897\
      \u5206\u3068\u3057\u3066\u52A0\u3048\u308B\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DescendingLedgerPairing.hpp
    title: "\u53D6\u308A\u9664\u3044\u305F\u30DA\u30A2\u306E\u5927\u304D\u3044\u5024\
      \u3092\u6B21\u306E\u76EE\u6A19\u548C\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DyadicBulkCoverCost.hpp
    title: "\u30B5\u30A4\u30BA\u304C 2 \u306E\u51AA\u306E\u7121\u5236\u9650\u30CA\u30C3\
      \u30D7\u30B5\u30C3\u30AF\uFF08\u5FC5\u8981\u91CF\u4EE5\u4E0A\u306E\u6700\u5C0F\
      \u8CBB\u7528\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenMenuPairs.hpp
    title: "\u7981\u6B62\u6DFB\u5B57\u5BFE\u3092\u9664\u304F\u4E8C\u5217\u306E\u6700\
      \u5927\u5024\u548C"
  - icon: ':warning:'
    path: daily/algorithm/HeaviestStoneCollisions.hpp
    title: "\u6700\u5927\u4E8C\u8981\u7D20\u3092\u5DEE\u3067\u7F6E\u63DB\u3059\u308B\
      \u591A\u91CD\u96C6\u5408\u306E\u7E2E\u7D04"
  - icon: ':warning:'
    path: daily/algorithm/MaxMexInsertGrowth.hpp
    title: "\u6700\u5927\u5024\u3068 MEX \u306E\u5E73\u5747\u3092\u5207\u308A\u4E0A\
      \u3052\u3066\u96C6\u5408\u306B\u52A0\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OverlappingApprovalQuotas.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u9078\u629E\u6570\u4E0B\u9650\u3092\u540C\u6642\
      \u306B\u6E80\u305F\u3059\u6700\u5C0F\u8CBB\u7528\u90E8\u5206\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/SwappableBatteryRuntime.hpp
    title: "K \u672C\u306E\u540C\u6642\u51E6\u7406\u3092\u5BB9\u91CF\u4ED8\u304D\u8CC7\
      \u6E90\u3067\u7D99\u7D9A\u3067\u304D\u308B\u6700\u5927\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/TeamEfficiencyPerformance.hpp
    title: "K \u8981\u7D20\u4EE5\u4E0B\u306E\u9078\u629E\u3067\u7DCF\u548C\u3068\u6700\
      \u5C0F\u5024\u306E\u7A4D\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/TwoTariffEviction.hpp
    title: "\u91CD\u307F\u306E\u7DCF\u548C\u3092 T \u4EE5\u4E0A\u306B\u3059\u308B\u8CBB\
      \u7528 1\u30FB2 \u306E\u90E8\u5206\u96C6\u5408\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SwappableBatteryRuntime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwappableBatteryRuntime.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t synchronized_battery_minutes(std::span<const\
    \ std::uint32_t> capacity, std::uint32_t devices) {\n    if (!devices) throw std::invalid_argument(\"\
    positive device count required\");\n    if (capacity.size() > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many batteries\");\n    std::uint64_t sum = 0;\n\
    \    for (auto x : capacity) sum += x;\n    std::uint64_t lo = 0, hi = sum / devices;\n\
    \    while (lo < hi) {\n        const auto mid = lo + (hi-lo+1)/2;\n        std::uint64_t\
    \ usable = 0;\n        for (auto x : capacity) usable += std::min<std::uint64_t>(x,\
    \ mid);\n        if (usable >= mid * devices) lo = mid; else hi = mid - 1;\n \
    \   }\n    return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoTariffEviction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTariffEviction.hpp.html\n\
    #line 5 \"daily/algorithm/TwoTariffEviction.hpp\"\n#include <functional>\n#line\
    \ 7 \"daily/algorithm/TwoTariffEviction.hpp\"\n#include <optional>\n#line 10 \"\
    daily/algorithm/TwoTariffEviction.hpp\"\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EvictionItem { std::uint32_t space; unsigned cost; };\ninline std::optional<std::uint64_t>\
    \ minimum_two_tariff_eviction(std::span<const EvictionItem> items, std::uint64_t\
    \ target) {\n    if (items.size() >= std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many items\");\n    std::vector<std::uint64_t>\
    \ p{0}, q{0};\n    for (auto [space,cost] : items) {\n        if (cost != 1 &&\
    \ cost != 2) throw std::invalid_argument(\"cost must be one or two\");\n     \
    \   (cost == 1 ? p : q).push_back(space);\n    }\n    for (auto* a : {&p,&q})\
    \ {\n        std::sort(a->begin()+1, a->end(), std::greater<>{});\n        for\
    \ (std::size_t i=1; i<a->size(); ++i) (*a)[i] += (*a)[i-1];\n    }\n    std::optional<std::uint64_t>\
    \ best;\n    for (std::size_t j=0; j<q.size(); ++j) {\n        auto it = std::lower_bound(p.begin(),p.end(),target\
    \ - std::min(target,q[j]));\n        if (it == p.end()) continue;\n        std::uint64_t\
    \ c = static_cast<std::uint64_t>(it-p.begin()) + 2ULL*j;\n        if (!best ||\
    \ c < *best) best = c;\n    }\n    return best;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DyadicBulkCoverCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBulkCoverCost.hpp.html\n\
    #line 10 \"daily/algorithm/DyadicBulkCoverCost.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> minimum_dyadic_cover_cost(std::span<const\
    \ std::uint32_t> prices, std::uint32_t need) {\n    if (prices.size()>32) throw\
    \ std::length_error(\"at most 32 denominations\");\n    if (!need) return 0;\n\
    \    if (prices.empty()) return std::nullopt;\n    using U = std::uint64_t;\n\
    \    std::vector<U> cost(prices.begin(),prices.end());\n    for (std::size_t i=1;\
    \ i<cost.size(); ++i) cost[i]=std::min(cost[i],2*cost[i-1]);\n    U rem = need,\
    \ paid=0, best=std::numeric_limits<U>::max();\n    for (std::size_t i=cost.size();\
    \ i-->0;) {\n        const U unit = U{1}<<i;\n        paid+=(rem/unit)*cost[i];\
    \ rem%=unit;\n        best=std::min(best,paid+(rem ? cost[i] : 0));\n    }\n \
    \   return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ForbiddenMenuPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenMenuPairs.hpp.html\n\
    #line 4 \"daily/algorithm/ForbiddenMenuPairs.hpp\"\n#include <cstddef>\n#line\
    \ 6 \"daily/algorithm/ForbiddenMenuPairs.hpp\"\n#include <numeric>\n#line 10 \"\
    daily/algorithm/ForbiddenMenuPairs.hpp\"\n#include <utility>\n#line 12 \"daily/algorithm/ForbiddenMenuPairs.hpp\"\
    \n\nnamespace eez::daily {\nstruct AllowedMenuPair { std::size_t left, right;\
    \ std::uint64_t total; };\ninline std::optional<AllowedMenuPair> best_allowed_menu_pair(std::span<const\
    \ std::uint32_t> left, std::span<const std::uint32_t> right, std::span<const std::pair<std::size_t,std::size_t>>\
    \ blocked) {\n    std::vector<std::pair<std::size_t,std::size_t>> bad(blocked.begin(),blocked.end());\n\
    \    for (auto [i,j] : bad) if (i>=left.size() || j>=right.size()) throw std::out_of_range(\"\
    blocked pair\");\n    std::sort(bad.begin(),bad.end());\n    std::vector<std::size_t>\
    \ order(right.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return right[i]>right[j];});\n\
    \    std::optional<AllowedMenuPair> best;\n    for (std::size_t i=0; i<left.size();\
    \ ++i) for (auto j : order) {\n        if (std::binary_search(bad.begin(),bad.end(),std::pair{i,j}))\
    \ continue;\n        const auto sum=std::uint64_t(left[i])+right[j];\n       \
    \ if (!best || sum>best->total) best=AllowedMenuPair{i,j,sum};\n        break;\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OverlappingApprovalQuotas.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingApprovalQuotas.hpp.html\n\
    #line 11 \"daily/algorithm/OverlappingApprovalQuotas.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ApprovalItem { std::uint32_t cost; bool first,second; };\ninline std::optional<std::uint64_t>\
    \ minimum_approval_quota_cost(std::span<const ApprovalItem> items, std::uint32_t\
    \ a, std::uint32_t b) {\n    if (items.size()>=std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many candidates\");\n    std::vector<std::uint64_t>\
    \ f{0},s{0},both{0};\n    for(auto [c,x,y]:items) if(x||y) (x&&y?both:x?f:s).push_back(c);\n\
    \    for(auto* v:{&f,&s,&both}){\n        std::sort(v->begin()+1,v->end());\n\
    \        for(std::size_t i=1;i<v->size();++i) (*v)[i]+=(*v)[i-1];\n    }\n   \
    \ std::optional<std::uint64_t> ans;\n    for(std::size_t x=0;x<both.size();++x){\n\
    \        const std::size_t i=x<a?a-x:0,j=x<b?b-x:0;\n        if(i>=f.size()||j>=s.size())\
    \ continue;\n        auto sum=both[x]+f[i]+s[j];\n        if(!ans||sum<*ans) ans=sum;\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TeamEfficiencyPerformance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TeamEfficiencyPerformance.hpp.html\n\
    #line 7 \"daily/algorithm/TeamEfficiencyPerformance.hpp\"\n#include <queue>\n\
    #line 11 \"daily/algorithm/TeamEfficiencyPerformance.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PerformanceWorker { std::uint32_t speed,efficiency; };\ninline std::uint64_t\
    \ maximum_team_performance(std::span<const PerformanceWorker> workers,std::uint32_t\
    \ k) {\n    if (!k) return 0;\n    if (workers.size()>std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many workers\");\n    std::vector<PerformanceWorker>\
    \ v(workers.begin(),workers.end());\n    std::sort(v.begin(),v.end(),[](auto a,auto\
    \ b){return a.efficiency>b.efficiency;});\n    using U=std::uint64_t;\n    std::priority_queue<std::uint32_t,std::vector<std::uint32_t>,std::greater<>>\
    \ best;\n    U sum=0,ans=0;\n    for(auto [s,e]:v){\n        best.push(s); sum+=s;\n\
    \        if(best.size()>k){sum-=best.top();best.pop();}\n        if(e && sum>std::numeric_limits<U>::max()/e)\
    \ throw std::overflow_error(\"team performance\");\n        ans=std::max(ans,sum*e);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MaxMexInsertGrowth.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMexInsertGrowth.hpp.html\n\
    #line 7 \"daily/algorithm/MaxMexInsertGrowth.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint64_t max_mex_cardinality(std::span<const std::uint32_t> values,std::uint32_t\
    \ steps) {\n    std::vector<std::uint32_t> a(values.begin(),values.end());\n \
    \   std::sort(a.begin(),a.end());\n    a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    const std::uint64_t count=a.size();\n    if (!steps) return count;\n    if\
    \ (a.empty() || count==std::uint64_t(a.back())+1) return count+steps;\n    std::uint64_t\
    \ mex=0;\n    for(auto x:a){if(x!=mex) break; ++mex;}\n    const auto candidate=std::uint32_t((std::uint64_t(a.back())+mex+1)/2);\n\
    \    return count+!std::binary_search(a.begin(),a.end(),candidate);\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/BoundedTeamWidths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedTeamWidths.hpp.html\n\
    #line 6 \"daily/algorithm/BoundedTeamWidths.hpp\"\n#include <deque>\n#line 13\
    \ \"daily/algorithm/BoundedTeamWidths.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ WidthTeamPlan { std::uint64_t cost; std::vector<std::vector<std::size_t>> teams;\
    \ };\ninline std::optional<WidthTeamPlan> minimum_bounded_team_widths(std::span<const\
    \ std::uint32_t> skill, std::size_t lo,std::size_t hi) {\n    if (!lo || lo>hi)\
    \ throw std::invalid_argument(\"team size bounds\");\n    const auto n=skill.size();\n\
    \    if(n>=std::numeric_limits<std::uint32_t>::max()) throw std::length_error(\"\
    too many people\");\n    std::vector<std::size_t> order(n),parent(n+1);\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return skill[i]<skill[j];});\n\
    \    const auto inf=std::numeric_limits<std::int64_t>::max();\n    std::vector<std::int64_t>\
    \ dp(n+1,inf); dp[0]=0;\n    std::deque<std::size_t> candidates;\n    auto key=[&](auto\
    \ i){return dp[i]-skill[order[i]];};\n    for(std::size_t j=1;j<=n;++j){\n   \
    \     if(j>=lo && dp[j-lo]!=inf){\n            const auto i=j-lo;\n          \
    \  while(!candidates.empty() && key(candidates.back())>=key(i)) candidates.pop_back();\n\
    \            candidates.push_back(i);\n        }\n        while(!candidates.empty()\
    \ && j-candidates.front()>hi) candidates.pop_front();\n        if(!candidates.empty()){\n\
    \            parent[j]=candidates.front();\n            dp[j]=key(parent[j])+skill[order[j-1]];\n\
    \        }\n    }\n    if(dp[n]==inf) return std::nullopt;\n    WidthTeamPlan\
    \ plan{static_cast<std::uint64_t>(dp[n]),{}};\n    for(std::size_t j=n;j;j=parent[j])\
    \ plan.teams.emplace_back(order.begin()+parent[j],order.begin()+j);\n    std::reverse(plan.teams.begin(),plan.teams.end());\n\
    \    return plan;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ChainExtensionOutlets.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ChainExtensionOutlets.hpp.html\n\
    #line 10 \"daily/algorithm/ChainExtensionOutlets.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::size_t> minimum_extension_strips(std::span<const\
    \ std::uint32_t> sockets,std::uint32_t initial,std::uint64_t need){\n    if(need<=initial)\
    \ return 0;\n    if(!initial) return std::nullopt;\n    std::vector<std::uint32_t>\
    \ a(sockets.begin(),sockets.end());\n    std::sort(a.begin(),a.end(),std::greater<>{});\n\
    \    need-=initial;\n    for(std::size_t i=0;i<a.size()&&a[i]>1;++i){\n      \
    \  const auto gain=a[i]-1;\n        if(need<=gain) return i+1;\n        need-=gain;\n\
    \    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HeaviestStoneCollisions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestStoneCollisions.hpp.html\n\
    #line 6 \"daily/algorithm/HeaviestStoneCollisions.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t heaviest_collision_remainder(std::span<const std::uint32_t>\
    \ stones){\n    std::priority_queue<std::uint32_t> q(stones.begin(),stones.end());\n\
    \    while(q.size()>1){\n        auto h=q.top(); q.pop(); auto l=q.top(); q.pop();\n\
    \        if(h!=l) q.push(h-l);\n    }\n    return q.empty()?0:q.top();\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/BalanceSockSides.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalanceSockSides.hpp.html\n\
    #line 6 \"daily/algorithm/BalanceSockSides.hpp\"\n#include <map>\n#line 10 \"\
    daily/algorithm/BalanceSockSides.hpp\"\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ minimum_sock_side_edits(std::span<const std::uint32_t> left,std::span<const\
    \ std::uint32_t> right){\n    if(left.size()>std::numeric_limits<std::uint32_t>::max()\
    \ || right.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error(\"\
    too many socks\");\n    if((left.size()^right.size())&1U) return std::nullopt;\n\
    \    std::map<std::uint32_t,std::int64_t> diff;\n    for(auto x:left) ++diff[x];\n\
    \    for(auto x:right) --diff[x];\n    const bool left_heavier=left.size()>=right.size();\n\
    \    std::uint64_t heavy=0,light=0,pairs=0;\n    for(auto [x,balance]:diff){\n\
    \        (void)x; auto d=left_heavier?balance:-balance;\n        if(d>0){heavy+=d;\
    \ pairs+=d/2;} else light-=d;\n    }\n    const auto moves=(heavy-light)/2;\n\
    \    return moves+(heavy+light)/2-std::min(moves,pairs);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DescendingLedgerPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingLedgerPairing.hpp.html\n\
    #line 5 \"daily/algorithm/DescendingLedgerPairing.hpp\"\n#include <iterator>\n\
    #line 7 \"daily/algorithm/DescendingLedgerPairing.hpp\"\n#include <set>\n#line\
    \ 12 \"daily/algorithm/DescendingLedgerPairing.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::vector<std::pair<std::uint32_t,std::uint32_t>>> descending_ledger_pairs(std::span<const\
    \ std::uint32_t> values){\n    using U=std::uint32_t;\n    using Plan=std::vector<std::pair<U,U>>;\n\
    \    if(std::find(values.begin(),values.end(),0)!=values.end()) throw std::invalid_argument(\"\
    positive stones required\");\n    if(values.size()%2) return std::nullopt;\n \
    \   if(values.empty()) return Plan{};\n    std::vector<U> a(values.begin(),values.end());\
    \ std::sort(a.begin(),a.end());\n    for(std::size_t i=0;i+1<a.size();++i){\n\
    \        if(i && a[i]==a[i-1]) continue;\n        std::multiset<U> bag(a.begin(),a.end()-1);\
    \ bag.erase(bag.find(a[i]));\n        Plan pairs{std::pair{a.back(),a[i]}}; U\
    \ target=a.back();\n        while(!bag.empty()){\n            auto end=std::prev(bag.end());\
    \ U h=*end; bag.erase(end);\n            if(h>=target) break;\n            auto\
    \ it=bag.find(target-h);\n            if(it==bag.end()) break;\n            pairs.emplace_back(h,*it);\
    \ bag.erase(it); target=h;\n        }\n        if(pairs.size()==a.size()/2) return\
    \ pairs;\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n#line\
    \ 14 \"tests/multiset_expansion_01.cpp\"\n#include <array>\n#include <bit>\n#include\
    \ <cassert>\n#line 18 \"tests/multiset_expansion_01.cpp\"\n#include <iostream>\n\
    #line 23 \"tests/multiset_expansion_01.cpp\"\n#include <random>\n#line 26 \"tests/multiset_expansion_01.cpp\"\
    \nusing namespace eez::daily;\nusing U=std::uint32_t; using Wide=std::uint64_t;\
    \ using A=std::vector<U>;\nWide tests=0;\nvoid check(bool x){if(!x) throw std::runtime_error(\"\
    oracle mismatch at \"+std::to_string(tests)); ++tests;}\nconstexpr U INF=1000000;\n\
    template<class F> void each_vec(A& v,unsigned n,U radix,F&& visit){\n    if(v.size()==n){visit(v);return;}\n\
    \    for(U x=0;x<radix;++x){v.push_back(x);each_vec(v,n,radix,visit);v.pop_back();}\n\
    }\nU battery(A a,U k,std::map<A,U>& memo){\n    std::sort(a.begin(),a.end());\
    \ if(memo.contains(a)) return memo[a];\n    U ans=0; for(U mask=0;mask<(1U<<a.size());++mask)\
    \ if(U(std::popcount(mask))==k){\n        A b=a; bool ok=true;\n        for(U\
    \ i=0;i<a.size();++i) if(mask>>i&1){if(!b[i]){ok=false;break;} --b[i];}\n    \
    \    if(ok) ans=std::max(ans,1+battery(b,k,memo));\n    }\n    return memo[a]=ans;\n\
    }\nbool ledger(A a,std::optional<Wide> target={}){\n    if(a.empty()) return true;\n\
    \    for(U i=0;i<a.size();++i) for(U j=i+1;j<a.size();++j){\n        if(target\
    \ && Wide(a[i])+a[j]!=*target) continue;\n        A b=a; b.erase(b.begin()+j);\
    \ b.erase(b.begin()+i);\n        if(ledger(b,std::max(a[i],a[j]))) return true;\n\
    \    }\n    return false;\n}\nU partition(const A& v,U lo,U hi,std::vector<A>&\
    \ groups,U at=0){\n    if(at==v.size()){\n        U ans=0;\n        for(auto&\
    \ g:groups){\n            if(g.size()<lo || g.size()>hi) return INF;\n       \
    \     auto [a,b]=std::minmax_element(g.begin(),g.end()); ans+=*b-*a;\n       \
    \ } return ans;\n    }\n    U ans=INF; for(U i=0;i<groups.size();++i) if(groups[i].size()<hi){\n\
    \        groups[i].push_back(v[at]); ans=std::min(ans,partition(v,lo,hi,groups,at+1));groups[i].pop_back();\n\
    \    }\n    groups.push_back(A{v[at]}); ans=std::min(ans,partition(v,lo,hi,groups,at+1));groups.pop_back();\n\
    \    return ans;\n}\nvoid batteries_and_sets(){\n    for(U k=1;k<=5;++k){std::map<A,U>\
    \ memo; A v;\n        for(U n=0;n<=5;++n) each_vec(v,n,4,[&](auto& a){check(synchronized_battery_minutes(a,k)==battery(a,k,memo));});\n\
    \    }\n    A v;\n    for(U n=0;n<=5;++n) each_vec(v,n,4,[&](const A& a){\n  \
    \      std::set<U> s(a.begin(),a.end());\n        for(U k=0;k<7;++k){\n      \
    \      check(max_mex_cardinality(a,k)==s.size());\n            U m=0;while(s.count(m))\
    \ ++m;\n            s.insert(s.empty()?0:(*s.rbegin()+m+1)/2);\n        }\n  \
    \      A b=a;\n        while(b.size()>1){\n            std::sort(b.begin(),b.end());\
    \ auto x=b.back(); b.pop_back();\n            auto y=b.back(); b.pop_back(); if(x>y)\
    \ b.push_back(x-y);\n        }\n        check(heaviest_collision_remainder(a)==(b.empty()?0:b[0]));\n\
    \    });\n}\nvoid dfs_socks(std::array<U,6>& a,U left,U at,std::vector<std::array<U,6>>&\
    \ all){\n    if(at==5){a[at]=left;all.push_back(a);return;}\n    for(U x=0;x<=left;++x){a[at]=x;dfs_socks(a,left-x,at+1,all);}\n\
    }\nvoid socks(){\n    for(U n=0;n<=8;++n){\n        std::array<U,6> v{}; std::vector<decltype(v)>\
    \ all;dfs_socks(v,n,0,all);\n        std::queue<decltype(v)> q;std::map<decltype(v),U>\
    \ d;\n        for(auto a:all) if(a[0]==a[3]&&a[1]==a[4]&&a[2]==a[5]){q.push(a);d[a]=0;}\n\
    \        while(!q.empty()){\n            auto p=q.front();q.pop();\n         \
    \   for(U i=0;i<6;++i) if(p[i]) for(U j=0;j<6;++j) if(i!=j && (i/3==j/3 || i%3==j%3)){\n\
    \                auto a=p;--a[i];++a[j];if(d.emplace(a,d[p]+1).second) q.push(a);\n\
    \            }\n        }\n        for(auto a:all){\n            A l,r;for(U i=0;i<6;++i)\
    \ (i<3?l:r).insert((i<3?l:r).end(),a[i],i%3);\n            auto got=minimum_sock_side_edits(l,r);\n\
    \            check(d.contains(a)?got==d[a]:!got);\n        }\n    }\n}\nint main(){\n\
    \    batteries_and_sets();socks();\n    std::mt19937 rng(123671);\n    auto pick=[&](unsigned\
    \ m){return U(rng()%m);};\n    for(unsigned t=0;t<2500;++t){\n        U n=pick(9);A\
    \ a(n),b(pick(9)); for(auto& x:a)x=pick(12);for(auto& x:b)x=pick(12);\n      \
    \  std::vector<std::pair<std::size_t,std::size_t>> forbidden;\n        std::optional<Wide>\
    \ pairmax;\n        for(U i=0;i<n;++i) for(U j=0;j<b.size();++j) {\n         \
    \   if(pick(3)==0){forbidden.emplace_back(i,j);if(!pick(5))forbidden.emplace_back(i,j);}\n\
    \            else if(!pairmax||a[i]+b[j]>*pairmax) pairmax=a[i]+b[j];\n      \
    \  }\n        auto best=best_allowed_menu_pair(a,b,forbidden);\n        check(bool(pairmax)==bool(best));\n\
    \        if(best){check(best->total==*pairmax);check(a.at(best->left)+b.at(best->right)==*pairmax);\n\
    \            check(std::find(forbidden.begin(),forbidden.end(),std::pair{best->left,best->right})==forbidden.end());}\n\
    \        U target=pick(26),k=pick(7),l=pick(5),r=pick(5);\n        std::vector<EvictionItem>\
    \ ev;std::vector<ApprovalItem> ap;std::vector<PerformanceWorker> workers;\n  \
    \      for(auto x:a){ev.push_back({x,1+pick(2)});ap.push_back({x,bool(pick(2)),bool(pick(2))});workers.push_back({x,pick(20)});}\n\
    \        std::optional<Wide> ec,ac;Wide perf=0;\n        U initial=pick(4);std::optional<std::size_t>\
    \ mc;\n        for(U mask=0;mask<(1U<<n);++mask){\n            U sp=0,cost=0,yes1=0,yes2=0,fee=0,speed=0,eff=~U(0);\n\
    \            int net=initial;\n            for(U i=0;i<n;++i) if(mask>>i&1){\n\
    \                sp+=ev[i].space;cost+=ev[i].cost;fee+=ap[i].cost;yes1+=ap[i].first;yes2+=ap[i].second;\n\
    \                speed+=workers[i].speed;eff=std::min(eff,workers[i].efficiency);\n\
    \                net+=int(a[i])-1;\n            }\n            auto use=U(std::popcount(mask));\n\
    \            if(sp>=target && (!ec||cost<*ec)) ec=cost;\n            if(yes1>=l\
    \ && yes2>=r && (!ac||fee<*ac)) ac=fee;\n            if(use<=k) perf=std::max(perf,Wide(speed)*eff);\n\
    \            if((!mask||initial) && net>=int(target) && (!mc||use<*mc)) mc=use;\n\
    \        }\n        check(minimum_two_tariff_eviction(ev,target)==ec);\n     \
    \   check(minimum_approval_quota_cost(ap,l,r)==ac);\n        check(maximum_team_performance(workers,k)==perf);\n\
    \        check(minimum_extension_strips(a,initial,target)==mc);\n        U lo=1+pick(4),hi=lo+pick(4);\
    \ std::vector<A> groups;\n        auto expected=partition(a,lo,hi,groups);auto\
    \ p=minimum_bounded_team_widths(a,lo,hi);\n        check(expected==INF?!p:p&&p->cost==expected);\n\
    \        if(p){\n            A seen(n);Wide w=0;for(auto& g:p->teams){\n     \
    \           check(g.size()>=lo&&g.size()<=hi);U mn=~U(0),mx=0;\n             \
    \   for(auto i:g){++seen.at(i);mn=std::min(mn,a.at(i));mx=std::max(mx,a.at(i));}w+=mx-mn;\n\
    \            }\n            check(w==p->cost && std::all_of(seen.begin(),seen.end(),[](auto\
    \ x){return x==1;}));\n        }\n        for(auto& x:a) ++x;\n        auto seq=descending_ledger_pairs(a);check(bool(seq)==ledger(a));\n\
    \        if(seq){\n            std::multiset<U> bag(a.begin(),a.end());std::optional<Wide>\
    \ prev;\n            for(auto [x,y]:*seq){check(!prev || Wide(x)+y==*prev);prev=std::max(x,y);\n\
    \                for(auto z:{x,y}){auto it=bag.find(z);check(it!=bag.end());bag.erase(it);}\n\
    \            }check(bag.empty());\n        }\n        U count=pick(7);A prices(count);for(auto&\
    \ x:prices)x=pick(20);\n        std::vector<U> dp(target+1,INF);dp[0]=0;\n   \
    \     for(U z=0;z<target;++z) for(U i=0;i<count;++i){\n            auto end=std::min(target,z+(1U<<i));dp[end]=std::min(dp[end],dp[z]+prices[i]);}\n\
    \        auto cover=minimum_dyadic_cover_cost(prices,target);\n        check(dp[target]==INF?!cover:cover==dp[target]);\n\
    \    }\n    A large(200000,UINT32_MAX);\n    check(synchronized_battery_minutes(large,200000)==UINT32_MAX);\n\
    \    check(max_mex_cardinality(A{0,1},UINT32_MAX)==Wide(UINT32_MAX)+2);\n    check(minimum_dyadic_cover_cost(A{UINT32_MAX},UINT32_MAX)==Wide(UINT32_MAX)*UINT32_MAX);\n\
    \    auto p=minimum_bounded_team_widths(large,3,5);check(p&&p->cost==0);\n   \
    \ bool overflow=false;\n    try {std::vector<PerformanceWorker> w(2,PerformanceWorker{UINT32_MAX,UINT32_MAX});\
    \ (void)maximum_team_performance(w,2);}\n    catch(std::overflow_error&){overflow=true;}\
    \ check(overflow);\n    std::cout << tests << \" independent and boundary checks\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/SwappableBatteryRuntime.hpp\"\n#include \"daily/algorithm/TwoTariffEviction.hpp\"\
    \n#include \"daily/algorithm/DyadicBulkCoverCost.hpp\"\n#include \"daily/algorithm/ForbiddenMenuPairs.hpp\"\
    \n#include \"daily/algorithm/OverlappingApprovalQuotas.hpp\"\n#include \"daily/algorithm/TeamEfficiencyPerformance.hpp\"\
    \n#include \"daily/algorithm/MaxMexInsertGrowth.hpp\"\n#include \"daily/algorithm/BoundedTeamWidths.hpp\"\
    \n#include \"daily/algorithm/ChainExtensionOutlets.hpp\"\n#include \"daily/algorithm/HeaviestStoneCollisions.hpp\"\
    \n#include \"daily/algorithm/BalanceSockSides.hpp\"\n#include \"daily/algorithm/DescendingLedgerPairing.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <queue>\n#include <random>\n#include <set>\n#include\
    \ <vector>\nusing namespace eez::daily;\nusing U=std::uint32_t; using Wide=std::uint64_t;\
    \ using A=std::vector<U>;\nWide tests=0;\nvoid check(bool x){if(!x) throw std::runtime_error(\"\
    oracle mismatch at \"+std::to_string(tests)); ++tests;}\nconstexpr U INF=1000000;\n\
    template<class F> void each_vec(A& v,unsigned n,U radix,F&& visit){\n    if(v.size()==n){visit(v);return;}\n\
    \    for(U x=0;x<radix;++x){v.push_back(x);each_vec(v,n,radix,visit);v.pop_back();}\n\
    }\nU battery(A a,U k,std::map<A,U>& memo){\n    std::sort(a.begin(),a.end());\
    \ if(memo.contains(a)) return memo[a];\n    U ans=0; for(U mask=0;mask<(1U<<a.size());++mask)\
    \ if(U(std::popcount(mask))==k){\n        A b=a; bool ok=true;\n        for(U\
    \ i=0;i<a.size();++i) if(mask>>i&1){if(!b[i]){ok=false;break;} --b[i];}\n    \
    \    if(ok) ans=std::max(ans,1+battery(b,k,memo));\n    }\n    return memo[a]=ans;\n\
    }\nbool ledger(A a,std::optional<Wide> target={}){\n    if(a.empty()) return true;\n\
    \    for(U i=0;i<a.size();++i) for(U j=i+1;j<a.size();++j){\n        if(target\
    \ && Wide(a[i])+a[j]!=*target) continue;\n        A b=a; b.erase(b.begin()+j);\
    \ b.erase(b.begin()+i);\n        if(ledger(b,std::max(a[i],a[j]))) return true;\n\
    \    }\n    return false;\n}\nU partition(const A& v,U lo,U hi,std::vector<A>&\
    \ groups,U at=0){\n    if(at==v.size()){\n        U ans=0;\n        for(auto&\
    \ g:groups){\n            if(g.size()<lo || g.size()>hi) return INF;\n       \
    \     auto [a,b]=std::minmax_element(g.begin(),g.end()); ans+=*b-*a;\n       \
    \ } return ans;\n    }\n    U ans=INF; for(U i=0;i<groups.size();++i) if(groups[i].size()<hi){\n\
    \        groups[i].push_back(v[at]); ans=std::min(ans,partition(v,lo,hi,groups,at+1));groups[i].pop_back();\n\
    \    }\n    groups.push_back(A{v[at]}); ans=std::min(ans,partition(v,lo,hi,groups,at+1));groups.pop_back();\n\
    \    return ans;\n}\nvoid batteries_and_sets(){\n    for(U k=1;k<=5;++k){std::map<A,U>\
    \ memo; A v;\n        for(U n=0;n<=5;++n) each_vec(v,n,4,[&](auto& a){check(synchronized_battery_minutes(a,k)==battery(a,k,memo));});\n\
    \    }\n    A v;\n    for(U n=0;n<=5;++n) each_vec(v,n,4,[&](const A& a){\n  \
    \      std::set<U> s(a.begin(),a.end());\n        for(U k=0;k<7;++k){\n      \
    \      check(max_mex_cardinality(a,k)==s.size());\n            U m=0;while(s.count(m))\
    \ ++m;\n            s.insert(s.empty()?0:(*s.rbegin()+m+1)/2);\n        }\n  \
    \      A b=a;\n        while(b.size()>1){\n            std::sort(b.begin(),b.end());\
    \ auto x=b.back(); b.pop_back();\n            auto y=b.back(); b.pop_back(); if(x>y)\
    \ b.push_back(x-y);\n        }\n        check(heaviest_collision_remainder(a)==(b.empty()?0:b[0]));\n\
    \    });\n}\nvoid dfs_socks(std::array<U,6>& a,U left,U at,std::vector<std::array<U,6>>&\
    \ all){\n    if(at==5){a[at]=left;all.push_back(a);return;}\n    for(U x=0;x<=left;++x){a[at]=x;dfs_socks(a,left-x,at+1,all);}\n\
    }\nvoid socks(){\n    for(U n=0;n<=8;++n){\n        std::array<U,6> v{}; std::vector<decltype(v)>\
    \ all;dfs_socks(v,n,0,all);\n        std::queue<decltype(v)> q;std::map<decltype(v),U>\
    \ d;\n        for(auto a:all) if(a[0]==a[3]&&a[1]==a[4]&&a[2]==a[5]){q.push(a);d[a]=0;}\n\
    \        while(!q.empty()){\n            auto p=q.front();q.pop();\n         \
    \   for(U i=0;i<6;++i) if(p[i]) for(U j=0;j<6;++j) if(i!=j && (i/3==j/3 || i%3==j%3)){\n\
    \                auto a=p;--a[i];++a[j];if(d.emplace(a,d[p]+1).second) q.push(a);\n\
    \            }\n        }\n        for(auto a:all){\n            A l,r;for(U i=0;i<6;++i)\
    \ (i<3?l:r).insert((i<3?l:r).end(),a[i],i%3);\n            auto got=minimum_sock_side_edits(l,r);\n\
    \            check(d.contains(a)?got==d[a]:!got);\n        }\n    }\n}\nint main(){\n\
    \    batteries_and_sets();socks();\n    std::mt19937 rng(123671);\n    auto pick=[&](unsigned\
    \ m){return U(rng()%m);};\n    for(unsigned t=0;t<2500;++t){\n        U n=pick(9);A\
    \ a(n),b(pick(9)); for(auto& x:a)x=pick(12);for(auto& x:b)x=pick(12);\n      \
    \  std::vector<std::pair<std::size_t,std::size_t>> forbidden;\n        std::optional<Wide>\
    \ pairmax;\n        for(U i=0;i<n;++i) for(U j=0;j<b.size();++j) {\n         \
    \   if(pick(3)==0){forbidden.emplace_back(i,j);if(!pick(5))forbidden.emplace_back(i,j);}\n\
    \            else if(!pairmax||a[i]+b[j]>*pairmax) pairmax=a[i]+b[j];\n      \
    \  }\n        auto best=best_allowed_menu_pair(a,b,forbidden);\n        check(bool(pairmax)==bool(best));\n\
    \        if(best){check(best->total==*pairmax);check(a.at(best->left)+b.at(best->right)==*pairmax);\n\
    \            check(std::find(forbidden.begin(),forbidden.end(),std::pair{best->left,best->right})==forbidden.end());}\n\
    \        U target=pick(26),k=pick(7),l=pick(5),r=pick(5);\n        std::vector<EvictionItem>\
    \ ev;std::vector<ApprovalItem> ap;std::vector<PerformanceWorker> workers;\n  \
    \      for(auto x:a){ev.push_back({x,1+pick(2)});ap.push_back({x,bool(pick(2)),bool(pick(2))});workers.push_back({x,pick(20)});}\n\
    \        std::optional<Wide> ec,ac;Wide perf=0;\n        U initial=pick(4);std::optional<std::size_t>\
    \ mc;\n        for(U mask=0;mask<(1U<<n);++mask){\n            U sp=0,cost=0,yes1=0,yes2=0,fee=0,speed=0,eff=~U(0);\n\
    \            int net=initial;\n            for(U i=0;i<n;++i) if(mask>>i&1){\n\
    \                sp+=ev[i].space;cost+=ev[i].cost;fee+=ap[i].cost;yes1+=ap[i].first;yes2+=ap[i].second;\n\
    \                speed+=workers[i].speed;eff=std::min(eff,workers[i].efficiency);\n\
    \                net+=int(a[i])-1;\n            }\n            auto use=U(std::popcount(mask));\n\
    \            if(sp>=target && (!ec||cost<*ec)) ec=cost;\n            if(yes1>=l\
    \ && yes2>=r && (!ac||fee<*ac)) ac=fee;\n            if(use<=k) perf=std::max(perf,Wide(speed)*eff);\n\
    \            if((!mask||initial) && net>=int(target) && (!mc||use<*mc)) mc=use;\n\
    \        }\n        check(minimum_two_tariff_eviction(ev,target)==ec);\n     \
    \   check(minimum_approval_quota_cost(ap,l,r)==ac);\n        check(maximum_team_performance(workers,k)==perf);\n\
    \        check(minimum_extension_strips(a,initial,target)==mc);\n        U lo=1+pick(4),hi=lo+pick(4);\
    \ std::vector<A> groups;\n        auto expected=partition(a,lo,hi,groups);auto\
    \ p=minimum_bounded_team_widths(a,lo,hi);\n        check(expected==INF?!p:p&&p->cost==expected);\n\
    \        if(p){\n            A seen(n);Wide w=0;for(auto& g:p->teams){\n     \
    \           check(g.size()>=lo&&g.size()<=hi);U mn=~U(0),mx=0;\n             \
    \   for(auto i:g){++seen.at(i);mn=std::min(mn,a.at(i));mx=std::max(mx,a.at(i));}w+=mx-mn;\n\
    \            }\n            check(w==p->cost && std::all_of(seen.begin(),seen.end(),[](auto\
    \ x){return x==1;}));\n        }\n        for(auto& x:a) ++x;\n        auto seq=descending_ledger_pairs(a);check(bool(seq)==ledger(a));\n\
    \        if(seq){\n            std::multiset<U> bag(a.begin(),a.end());std::optional<Wide>\
    \ prev;\n            for(auto [x,y]:*seq){check(!prev || Wide(x)+y==*prev);prev=std::max(x,y);\n\
    \                for(auto z:{x,y}){auto it=bag.find(z);check(it!=bag.end());bag.erase(it);}\n\
    \            }check(bag.empty());\n        }\n        U count=pick(7);A prices(count);for(auto&\
    \ x:prices)x=pick(20);\n        std::vector<U> dp(target+1,INF);dp[0]=0;\n   \
    \     for(U z=0;z<target;++z) for(U i=0;i<count;++i){\n            auto end=std::min(target,z+(1U<<i));dp[end]=std::min(dp[end],dp[z]+prices[i]);}\n\
    \        auto cover=minimum_dyadic_cover_cost(prices,target);\n        check(dp[target]==INF?!cover:cover==dp[target]);\n\
    \    }\n    A large(200000,UINT32_MAX);\n    check(synchronized_battery_minutes(large,200000)==UINT32_MAX);\n\
    \    check(max_mex_cardinality(A{0,1},UINT32_MAX)==Wide(UINT32_MAX)+2);\n    check(minimum_dyadic_cover_cost(A{UINT32_MAX},UINT32_MAX)==Wide(UINT32_MAX)*UINT32_MAX);\n\
    \    auto p=minimum_bounded_team_widths(large,3,5);check(p&&p->cost==0);\n   \
    \ bool overflow=false;\n    try {std::vector<PerformanceWorker> w(2,PerformanceWorker{UINT32_MAX,UINT32_MAX});\
    \ (void)maximum_team_performance(w,2);}\n    catch(std::overflow_error&){overflow=true;}\
    \ check(overflow);\n    std::cout << tests << \" independent and boundary checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SwappableBatteryRuntime.hpp
  - daily/algorithm/TwoTariffEviction.hpp
  - daily/algorithm/DyadicBulkCoverCost.hpp
  - daily/algorithm/ForbiddenMenuPairs.hpp
  - daily/algorithm/OverlappingApprovalQuotas.hpp
  - daily/algorithm/TeamEfficiencyPerformance.hpp
  - daily/algorithm/MaxMexInsertGrowth.hpp
  - daily/algorithm/BoundedTeamWidths.hpp
  - daily/algorithm/ChainExtensionOutlets.hpp
  - daily/algorithm/HeaviestStoneCollisions.hpp
  - daily/algorithm/BalanceSockSides.hpp
  - daily/algorithm/DescendingLedgerPairing.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_01.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_01.cpp
- /library/tests/multiset_expansion_01.cpp.html
title: tests/multiset_expansion_01.cpp
---

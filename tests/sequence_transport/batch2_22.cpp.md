---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DistanceSeparatedPrizeStations.hpp
    title: "\u9802\u70B9\u5BFE\u8DDD\u96E2\u304C K \u3088\u308A\u5927\u304D\u3044\u6728\
      \u306E\u6700\u5927\u91CD\u307F\u9802\u70B9\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/IndustryCapitalAncestorRewards.hpp
    title: "K \u9802\u70B9\u9078\u629E\u3067\u975E\u9078\u629E\u7956\u5148\u6570\u306E\
      \u9078\u629E\u9802\u70B9\u5225\u7DCF\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinimumAcyclicRoadCalendar.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u8FBA\u3092DAG\u3078\u5206\u5272\u3059\
      \u308B\u6700\u5C11\u8272\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
    title: "\u4E8C\u9802\u70B9\u9593\u306E\u5168\u7D4C\u8DEF\u306E\u5FC5\u9808\u8FBA\
      \u6570\u306E\u6700\u5927\u5024"
  - icon: ':warning:'
    path: daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
    title: "\u5358\u4E00\u9589\u8DEF\u30B0\u30E9\u30D5\u306B\u304A\u3051\u308B\u5358\
      \u7D14\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OneMarkedStationPerCutRegion.hpp
    title: "\u5404\u6728\u9023\u7D50\u6210\u5206\u304C\u6307\u5B9A\u9802\u70B9\u3092\
      \u3061\u3087\u3046\u3069\u4E00\u3064\u542B\u3080\u8FBA\u524A\u9664\u96C6\u5408\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
    title: "\u5404\u9802\u70B9\u3092\u89AA\u3078\u9AD8\u3005\u4E00\u56DE\u79FB\u3057\
      \u3059\u3079\u3066\u3092\u6839\u304B\u3089\u306E\u4E00\u30D1\u30B9\u306B\u8F09\
      \u305B\u308B\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/OneTimeParentCreditOrder.hpp
    title: "\u6839\u4ED8\u304D\u68EE\u306E\u89AA\u3078\u306E\u52A0\u7B97\u3092\u4F34\
      \u3046\u4E00\u5EA6\u9650\u308A\u306E\u9802\u70B9\u51E6\u7406\u9806\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
    title: "\u6728\u306E\u4E09\u9802\u70B9\u3092\u7D50\u3076\u6700\u5C0F\u90E8\u5206\
      \u6728\u306E\u8FBA\u9577\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ZeroFareRoadForDeliveryList.hpp
    title: "\u4E00\u8FBA\u91CD\u307F\u30920\u306B\u3059\u308B\u3053\u3068\u3067\u5168\
      \u6307\u5B9A\u9802\u70B9\u5BFE\u8DDD\u96E2\u548C\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/IndustryCapitalAncestorRewards.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/IndustryCapitalAncestorRewards.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IndustryCapitalAncestorRewards.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::int64_t,std::vector<int>>\
    \ industry_capital_ancestor_rewards(const std::vector<int>& p,int k){\n    using\
    \ namespace transport_detail;Tree t(p);check(k>=0 && k<=t.n);std::vector<int>\
    \ count(t.n,1),order(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)count[p[*it]]+=count[*it];\n\
    \    auto gain=[&](int v){return t.depth[v]-(count[v]-1);};std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return gain(a)!=gain(b)?gain(a)>gain(b):a<b;});order.resize(k);std::int64_t\
    \ score=0;for(int v:order)score+=gain(v);\n    return {score,std::move(order)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneMarkedStationPerCutRegion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneMarkedStationPerCutRegion.hpp.html\n\
    #line 4 \"daily/algorithm/OneMarkedStationPerCutRegion.hpp\"\n#include <array>\n\
    \nnamespace eez::daily {\ninline std::uint32_t one_marked_station_per_cut_region(const\
    \ std::vector<int>& p,const std::vector<int>& marked,std::uint32_t mod){\n   \
    \ using namespace transport_detail;Tree t(p);check(p.size()==marked.size() &&\
    \ mod>0);bits(marked);\n    std::vector<std::array<U,2>> f(t.n);for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;f[v][marked[v]]=1%mod;\n        for(int u:t.child[v]){auto [a,b]=f[v];auto\
    \ [c,d]=f[u];U sum=(c+d)%mod;\n            f[v]={a*sum%mod,((b*sum)%mod+(a*d)%mod)%mod};}}\n\
    \    return static_cast<std::uint32_t>(f[t.root][1]);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DistanceSeparatedPrizeStations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistanceSeparatedPrizeStations.hpp.html\n\
    #line 4 \"daily/algorithm/DistanceSeparatedPrizeStations.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t distance_separated_prize_stations(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& prize,std::uint32_t k){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==prize.size());if(k>=static_cast<std::uint32_t>(t.n-1))return\
    \ *std::max_element(prize.begin(),prize.end());\n    int d=static_cast<int>(k)+1;using\
    \ I=std::int64_t;using A=std::vector<I>;std::vector<A> f(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;A a(static_cast<std::size_t>(d)+1,-1);a[0]=prize[v];a[d]=0;\n        for(int\
    \ u:t.child[v]){A b(a.size(),-1);for(int i=0;i<=d;++i){int j=i==d?d:i+1;b[j]=std::max(b[j],f[u][i]);}\n\
    \            A sa=a,sb=b,nx(a.size(),-1);for(int i=d-1;i>=0;--i){sa[i]=std::max(sa[i],sa[i+1]);sb[i]=std::max(sb[i],sb[i+1]);}\n\
    \            for(int i=0;i<=d;++i){int l=std::max(i,d-i);if(a[i]>=0 && sb[l]>=0)nx[i]=a[i]+sb[l];if(b[i]>=0\
    \ && sa[l]>=0)nx[i]=std::max(nx[i],b[i]+sa[l]);}\n            a.swap(nx);A().swap(f[u]);}f[v]=std::move(a);}\n\
    \    return static_cast<U>(*std::max_element(f[t.root].begin(),f[t.root].end()));\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp.html\n\
    #line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #line 4 \"daily/graph/Lowlink.hpp\"\n#include <cstddef>\n#line 9 \"daily/graph/Lowlink.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Lowlink {\n    struct Bridge { int from_component,\
    \ to_component; std::size_t edge_id; };\n    std::vector<int> order, low, component;\n\
    \    std::vector<bool> articulation, is_bridge;\n    std::vector<std::vector<int>>\
    \ groups;\n    std::vector<Bridge> bridge_forest;\n\n    Lowlink(int n, std::span<const\
    \ std::pair<int, int>> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        using Size = std::size_t;\n        const Size\
    \ no_edge = edges.size();\n        std::vector<std::vector<Size>> adj(n);\n  \
    \      for (Size i = 0; i < edges.size(); ++i) {\n            auto [u, v] = edges[i];\n\
    \            if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    lowlink vertex\");\n            adj[u].push_back(i); adj[v].push_back(i);\n  \
    \      }\n        const auto other = [&](int v, Size i) {\n            auto [a,\
    \ b] = edges[i];\n            return v == a ? b : a;\n        };\n        order.assign(n,\
    \ -1); low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp\"\
    \n\nnamespace eez::daily {\nstruct UnavoidableRoadTrip{int from,to;std::vector<std::size_t>\
    \ required;};\ninline UnavoidableRoadTrip most_unavoidable_roads_between_stations(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>0);Lowlink\
    \ low(n,edges);int k=size(low.groups.size());\n    std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ g(k);for(auto[a,b,i]:low.bridge_forest){g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \    std::vector<int> p;std::vector<std::size_t> used(k);\n    auto far=[&](int\
    \ s){p.assign(k,-1);p[s]=s;std::vector<int> q{s};for(std::size_t j=0;j<q.size();++j)for(auto[u,i]:g[q[j]])if(p[u]<0){p[u]=q[j];used[u]=i;q.push_back(u);}\n\
    \        check(q.size()==low.groups.size());return q.back();};\n    int a=far(0),b=far(a);UnavoidableRoadTrip\
    \ ans{low.groups[a].front(),low.groups[b].front(),{}};\n    if(a==b && n>1)ans.to=low.groups[a][1];\n\
    \    for(int v=b;v!=a;v=p[v])ans.required.push_back(used[v]);\n    std::reverse(ans.required.begin(),ans.required.end());return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumAcyclicRoadCalendar.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumAcyclicRoadCalendar.hpp.html\n\
    #line 4 \"daily/algorithm/MinimumAcyclicRoadCalendar.hpp\"\n#include <optional>\n\
    #line 6 \"daily/algorithm/MinimumAcyclicRoadCalendar.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<int,std::vector<int>>> minimum_acyclic_road_calendar(int\
    \ n,const std::vector<std::pair<int,int>>& arcs){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);std::vector<std::size_t> deg(n);bool loop=false;\n    for(auto[a,b]:arcs){check(a>=0\
    \ && a<n && b>=0 && b<n);loop|=a==b;g[a].push_back(b);++deg[b];}\n    if(loop)return\
    \ std::nullopt;\n    std::vector<int> q;for(int v=0;v<n;++v)if(!deg[v])q.push_back(v);\n\
    \    for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(--deg[u]==0)q.push_back(u);\n\
    \    int days=arcs.empty()?0:q.size()==static_cast<std::size_t>(n)?1:2;std::vector<int>\
    \ schedule;for(auto[a,b]:arcs)schedule.push_back(days==2 && a>b);\n    return\
    \ std::make_pair(days,std::move(schedule));\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ThreeTerminalLongestRoadUnion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
    #line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily::transport_detail\
    \ {\nstruct TreeHops {std::vector<int> distance,order;};\ninline TreeHops tree_hops(const\
    \ Tree& t,const std::vector<int>& parent,int start) {\n    check(start>=0 && start<t.n);\n\
    \    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 7 \"daily/algorithm/ThreeTerminalLongestRoadUnion.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::optional<std::pair<int,std::array<int,3>>> three_terminal_longest_road_union(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);if(t.n<3)return\
    \ std::nullopt;int a=tree_hops(t,p,t.root).order.back();\n    auto da=tree_hops(t,p,a);int\
    \ b=da.order.back();auto db=tree_hops(t,p,b);int c=-1;std::int64_t longest=-1;\n\
    \    for(int v=0;v<t.n;++v)if(v!=a && v!=b){auto union_length=(std::int64_t(da.distance[v])+db.distance[v]+da.distance[b])/2;\n\
    \        if(union_length>longest){longest=union_length;c=v;}}\n    return std::pair{static_cast<int>(longest),std::array<int,3>{a,b,c}};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\
    \n#include <set>\n#line 7 \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\
    \n\nnamespace eez::daily {\nstruct OneCycleItineraries{std::uint64_t total;std::vector<int>\
    \ branch_size;};\ninline OneCycleItineraries one_cycle_network_simple_itineraries(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>=3\
    \ && edges.size()==static_cast<std::size_t>(n));UnionFind uf(n);std::vector<std::vector<int>>\
    \ g(n);std::set<std::pair<int,int>> once;\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b);check(once.emplace(std::min(a,b),std::max(a,b)).second);uf.merge(a,b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> degree(n),count(n,1),q;for(int v=0;v<n;++v){check(uf.leader(v)==uf.leader(0));degree[v]=size(g[v].size());if(degree[v]==1)q.push_back(v);}\n\
    \    for(std::size_t i=0;i<q.size();++i){int v=q[i];degree[v]=0;for(int u:g[v])if(degree[u]){count[u]+=count[v];if(--degree[u]==1)q.push_back(u);}count[v]=0;}\n\
    \    U ans=U(n)*(n-1);for(int s:count)if(s)ans-=U(s)*(s-1)/2;\n    return {ans,std::move(count)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneTimeParentCreditOrder.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeParentCreditOrder.hpp.html\n\
    #line 5 \"daily/algorithm/OneTimeParentCreditOrder.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,std::vector<int>> one_time_parent_credit_order(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& balance){\n    using namespace\
    \ transport_detail;int n=size(p.size());check(p.size()==balance.size());std::vector<int>\
    \ leaves,count(n);\n    for(int v=0;v<n;++v)if(p[v]!=-1){check(p[v]>=0 && p[v]<n\
    \ && p[v]!=v);++count[p[v]];}\n    for(int v=0;v<n;++v)if(!count[v])leaves.push_back(v);\n\
    \    using I=std::int64_t;std::vector<I> value(balance.begin(),balance.end());I\
    \ score=0;std::vector<int> first,last;\n    for(std::size_t i=0;i<leaves.size();++i){int\
    \ v=leaves[i],u=p[v];I x=value[v];\n        if((x>0 && score>std::numeric_limits<I>::max()-x)\
    \ || (x<0 && score<std::numeric_limits<I>::min()-x))throw std::overflow_error(\"\
    total parent credits\");\n        score+=x;if(x>=0){first.push_back(v);if(u>=0)value[u]+=x;}else\
    \ last.push_back(v);\n        if(u>=0 && --count[u]==0)leaves.push_back(u);}\n\
    \    check(leaves.size()==p.size());first.insert(first.end(),last.rbegin(),last.rend());return\
    \ {score,std::move(first)};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareRoadForDeliveryList.hpp.html\n\
    #line 4 \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\n#include <functional>\n\
    #line 6 \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\n#include <queue>\n\
    #line 8 \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FreeRoadCandidate{int from,to;std::uint32_t length;};\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ zero_fare_road_for_delivery_list(int n,const std::vector<FreeRoadCandidate>&\
    \ roads,const std::vector<std::pair<int,int>>& trips){\n    using namespace transport_detail;check(n>=0);int\
    \ m=size(roads.size());const U inf=std::numeric_limits<U>::max();\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(n);for(auto[a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}\n\
    \    for(auto[a,b]:trips)check(a>=0 && a<n && b>=0 && b<n);\n    std::vector<std::vector<U>>\
    \ d(n,std::vector<U>(n,inf));using Q=std::pair<U,int>;\n    for(int s=0;s<n;++s){auto&\
    \ row=d[s];row[s]=0;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;q.emplace(0,s);\n\
    \        while(!q.empty()){auto[z,v]=q.top();q.pop();if(z!=row[v])continue;for(auto[u,w]:g[v])if(z+w<row[u]){row[u]=z+w;q.emplace(z+w,u);}}}\n\
    \    for(auto[s,t]:trips)if(d[s][t]==inf)return std::nullopt;\n    std::optional<std::pair<U,int>>\
    \ best;\n    for(int i=-1;i<m;++i){U cost=0;bool over=false;for(auto[s,t]:trips){U\
    \ val=d[s][t];if(i>=0){auto[a,b,w]=roads[i];if(d[s][a]!=inf && d[b][t]!=inf)val=std::min(val,d[s][a]+d[b][t]);\n\
    \                if(d[s][b]!=inf && d[a][t]!=inf)val=std::min(val,d[s][b]+d[a][t]);}\n\
    \            if(val>inf-cost){over=true;break;}cost+=val;if(best && cost>=best->first)break;}\n\
    \        if(!over && (!best || cost<best->first))best=std::pair{cost,i};}\n  \
    \  if(!best)throw std::overflow_error(\"delivery total\");\n    return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneStepLiftsToCommonRootRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 5 \"daily/algorithm/OneStepLiftsToCommonRootRoute.hpp\"\n\nnamespace\
    \ eez::daily {\nclass OneStepLiftsToCommonRootRoute{\n    std::vector<int> parent_;transport_detail::Tree\
    \ tree_;transport_detail::Preorder preorder_;\npublic:\n    explicit OneStepLiftsToCommonRootRoute(std::vector<int>\
    \ p):parent_(std::move(p)),tree_(parent_),preorder_(tree_){}\n    std::optional<int>\
    \ endpoint(const std::vector<int>& stations) const{\n        int last=tree_.root;for(int\
    \ v:stations){transport_detail::check(v>=0 && v<tree_.n);int u=parent_[v]>=0?parent_[v]:v;if(tree_.depth[u]>tree_.depth[last])last=u;}\n\
    \        for(int v:stations)if(!preorder_.contains(parent_[v]>=0?parent_[v]:v,last))return\
    \ std::nullopt;\n        return last;\n    }\n};\n} // namespace eez::daily\n\
    #line 11 \"tests/sequence_transport/batch2_22.cpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <iostream>\n#line 15 \"tests/sequence_transport/batch2_22.cpp\"\
    \n#include <random>\n#line 17 \"tests/sequence_transport/batch2_22.cpp\"\nusing\
    \ namespace std;using namespace eez::daily;using V=vector<int>;using M=vector<V>;using\
    \ P=pair<int,int>;using U=uint64_t;using I=int64_t;\nint main(){int checks=0;auto\
    \ ck=[&](bool x){assert(x);++checks;};mt19937 gen(210645);auto R=[&](int n){return\
    \ int(gen()%n);};\n    for(int run=0;run<340;++run){int n=1+R(9),k=R(n+1),gap=R(n+2);V\
    \ p(n,-1),mark(n);vector<uint32_t> prize(n);M d(n,V(n,1000));for(int i=0;i<n;++i){d[i][i]=0;mark[i]=R(2);prize[i]=R(14);if(i){p[i]=R(i);d[p[i]][i]=d[i][p[i]]=1;}}\n\
    \        for(int j=0;j<n;++j)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][j]+d[j][b]);\n\
    \        auto reward=[&](int mask){int w=0;for(int i=0;i<n;++i)if(mask>>i&1)for(int\
    \ v=p[i];v>=0;v=p[v])w+=!(mask>>v&1);return w;};\n        int best=-1,weight=0;for(int\
    \ mask=0;mask<(1<<n);++mask){if(popcount(unsigned(mask))==k)best=max(best,reward(mask));bool\
    \ ok=true;int sum=0;\n            for(int i=0;i<n;++i)if(mask>>i&1){sum+=prize[i];for(int\
    \ j=0;j<i;++j)if((mask>>j&1) && d[i][j]<=gap)ok=false;}\n            if(ok)weight=max(weight,sum);}\n\
    \        auto [value,sel]=industry_capital_ancestor_rewards(p,k);int mask=0;for(int\
    \ u:sel)mask|=1<<u;ck(value==best && int(sel.size())==k && popcount(unsigned(mask))==k\
    \ && reward(mask)==best);\n        ck(distance_separated_prize_stations(p,prize,gap)==U(weight));int\
    \ count=0;for(int cut=0;cut<(1<<(n-1));++cut){V comp(n),cnt(n);\n            for(int\
    \ i=0;i<n;++i){comp[i]=i && !(cut>>(i-1)&1)?comp[p[i]]:i;cnt[comp[i]]+=mark[i];}\n\
    \            bool ok=true;for(int i=0;i<n;++i)if(comp[i]==i && cnt[i]!=1)ok=false;count+=ok;}\n\
    \        uint32_t mod=1+R(31);ck(one_marked_station_per_cut_region(p,mark,mod)==U(count)%mod);\n\
    \        auto three=three_terminal_longest_road_union(p);ck(bool(three)==(n>=3));if(three){int\
    \ best3=0;for(int a=0;a<n;++a)for(int b=0;b<a;++b)for(int c=0;c<b;++c)best3=max(best3,(d[a][b]+d[b][c]+d[c][a])/2);\n\
    \            auto[a,b,c]=three->second;ck(a!=b && b!=c && a!=c && three->first==best3\
    \ && d[a][b]+d[b][c]+d[c][a]==2*best3);}\n        OneStepLiftsToCommonRootRoute\
    \ idx(p);for(int r=0;r<18;++r){V s;int size=R(7);while(size--)s.push_back(R(n));auto\
    \ valid=[&](int end){for(int v:s)if(d[0][v]+d[v][end]!=d[0][end] && (p[v]<0 ||\
    \ d[0][p[v]]+d[p[v]][end]!=d[0][end]))return false;return true;};\n          \
    \  bool ok=false;for(int v=0;v<n;++v)ok|=valid(v);auto e=idx.endpoint(s);ck(ok==bool(e)\
    \ && (!e || valid(*e)));}\n    }\n    for(int run=0;run<160;++run){int n=1+R(7);V\
    \ p(n,-1),ord(n);vector<int32_t> a(n);for(int i=0;i<n;++i){if(i && R(4))p[i]=R(i);a[i]=R(19)-9;}iota(ord.begin(),ord.end(),0);\n\
    \        auto simulate=[&](const V& order){V v(a.begin(),a.end());int sum=0;for(int\
    \ x:order){sum+=v[x];if(p[x]>=0)v[p[x]]+=v[x];}return sum;};int best=-1000;do{best=max(best,simulate(ord));}while(next_permutation(ord.begin(),ord.end()));\n\
    \        auto [score,plan]=one_time_parent_credit_order(p,a);ck(score==best &&\
    \ simulate(plan)==best);sort(plan.begin(),plan.end());ck(plan==ord);\n    }\n\
    \    for(int run=0;run<300;++run){int n=1+R(7);vector<P> e;for(int i=1;i<n;++i)e.emplace_back(i,R(i));int\
    \ extra=R(8);while(extra--)e.emplace_back(R(n),R(n));\n        auto reach=[&](int\
    \ start,int skip){V vis(n),q{start};vis[start]=1;for(size_t i=0;i<q.size();++i)for(int\
    \ j=0;j<int(e.size());++j)if(j!=skip){auto[a,b]=e[j];if(a!=q[i])swap(a,b);if(a==q[i]\
    \ && !vis[b]){vis[b]=1;q.push_back(b);}}return vis;};\n        M count(n,V(n));for(int\
    \ s=0;s<n;++s)for(int i=0;i<int(e.size());++i){auto vis=reach(s,i);for(int j=0;j<n;++j)count[s][j]+=!vis[j];}\n\
    \        int best=0;for(auto& row:count)best=max(best,*max_element(row.begin(),row.end()));auto\
    \ ans=most_unavoidable_roads_between_stations(n,e);ck(int(ans.required.size())==best\
    \ && count[ans.from][ans.to]==best && (n==1 || ans.from!=ans.to));\n        for(auto\
    \ id:ans.required)ck(!reach(ans.from,int(id))[ans.to]);\n        ck(set<size_t>(ans.required.begin(),ans.required.end()).size()==ans.required.size());\n\
    \    }\n    for(int t=0;t<340;++t){int n=1+R(6),m=R(10);vector<P>arcs;while(m--)arcs.emplace_back(R(n),R(n));auto\
    \ acyclic=[&](int subset){\n            M d(n,V(n));for(int i=0;i<int(arcs.size());++i)if(subset>>i&1)d[arcs[i].first][arcs[i].second]=1;\n\
    \            for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]|=(d[i][k]&d[k][j]);\n\
    \            for(int i=0;i<n;++i)if(d[i][i])return false;\n            return\
    \ true;};\n        auto r=minimum_acyclic_road_calendar(n,arcs);int all=(1<<arcs.size())-1,days=3;\n\
    \        if(!all)days=0;else if(acyclic(all))days=1;else for(int s=0;s<=all;++s)if(acyclic(s)&&acyclic(all^s)){days=2;break;}\n\
    \        ck(bool(r)==(days<3));if(r){ck(r->first==days && r->second.size()==arcs.size());for(int\
    \ h=0;h<days;++h){int mask=0;for(int i=0;i<int(arcs.size());++i)if(r->second[i]==h)mask|=1<<i;ck(acyclic(mask));}}}\n\
    \    for(int r=0;r<180;++r){int n=3+R(6);vector<P> e;M adj(n);auto add=[&](int\
    \ a,int b){e.emplace_back(a,b);adj[a].push_back(b);adj[b].push_back(a);};for(int\
    \ i=1;i<n;++i)add(i,R(i));\n        for(;;){int a=R(n),b=R(n);if(a!=b && find(adj[a].begin(),adj[a].end(),b)==adj[a].end()){add(a,b);break;}}U\
    \ total=0;\n        for(int s=0;s<n;++s){auto count=[&](auto&& self,int v,int\
    \ seen)->void{for(int u:adj[v])if(!(seen>>u&1)){total+=u>s;self(self,u,seen|(1<<u));}};count(count,s,1<<s);}\n\
    \        auto res=one_cycle_network_simple_itineraries(n,e);ck(res.total==total\
    \ && accumulate(res.branch_size.begin(),res.branch_size.end(),0)==n);}\n    for(int\
    \ r=0;r<260;++r){int n=1+R(7),m=R(12),q=R(8);vector<FreeRoadCandidate> e(m);for(auto&[a,b,w]:e){a=R(n);b=R(n);w=R(11);}vector<P>\
    \ trips(q);for(auto&[a,b]:trips){a=R(n);b=R(n);}\n        auto cost=[&](int zero){int\
    \ tot=0;for(auto[s,t]:trips){V d(n,9999);d[s]=0;for(int h=0;h<n;++h)for(int i=0;i<m;++i){auto[a,b,weight]=e[i];int\
    \ w=i==zero?0:int(weight);d[a]=min(d[a],d[b]+w);d[b]=min(d[b],d[a]+w);}\n    \
    \            if(d[t]==9999)return 9999;\n                tot+=d[t];}return tot;};\n\
    \        int best=9999;for(int i=-1;i<m;++i)best=min(best,cost(i));auto ans=zero_fare_road_for_delivery_list(n,e,trips);ck(bool(ans)==(best!=9999));if(ans)ck(ans->first==U(best)\
    \ && ans->second>=-1 && ans->second<m && cost(ans->second)==best);}\n    cout<<checks<<\"\
    \ comparisons\\n\";\n}\n"
  code: "#include \"daily/algorithm/IndustryCapitalAncestorRewards.hpp\"\n#include\
    \ \"daily/algorithm/OneMarkedStationPerCutRegion.hpp\"\n#include \"daily/algorithm/DistanceSeparatedPrizeStations.hpp\"\
    \n#include \"daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp\"\n#include\
    \ \"daily/algorithm/MinimumAcyclicRoadCalendar.hpp\"\n#include \"daily/algorithm/ThreeTerminalLongestRoadUnion.hpp\"\
    \n#include \"daily/algorithm/OneCycleNetworkSimpleItineraries.hpp\"\n#include\
    \ \"daily/algorithm/OneTimeParentCreditOrder.hpp\"\n#include \"daily/algorithm/ZeroFareRoadForDeliveryList.hpp\"\
    \n#include \"daily/algorithm/OneStepLiftsToCommonRootRoute.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ M=vector<V>;using P=pair<int,int>;using U=uint64_t;using I=int64_t;\nint main(){int\
    \ checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 gen(210645);auto R=[&](int\
    \ n){return int(gen()%n);};\n    for(int run=0;run<340;++run){int n=1+R(9),k=R(n+1),gap=R(n+2);V\
    \ p(n,-1),mark(n);vector<uint32_t> prize(n);M d(n,V(n,1000));for(int i=0;i<n;++i){d[i][i]=0;mark[i]=R(2);prize[i]=R(14);if(i){p[i]=R(i);d[p[i]][i]=d[i][p[i]]=1;}}\n\
    \        for(int j=0;j<n;++j)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][j]+d[j][b]);\n\
    \        auto reward=[&](int mask){int w=0;for(int i=0;i<n;++i)if(mask>>i&1)for(int\
    \ v=p[i];v>=0;v=p[v])w+=!(mask>>v&1);return w;};\n        int best=-1,weight=0;for(int\
    \ mask=0;mask<(1<<n);++mask){if(popcount(unsigned(mask))==k)best=max(best,reward(mask));bool\
    \ ok=true;int sum=0;\n            for(int i=0;i<n;++i)if(mask>>i&1){sum+=prize[i];for(int\
    \ j=0;j<i;++j)if((mask>>j&1) && d[i][j]<=gap)ok=false;}\n            if(ok)weight=max(weight,sum);}\n\
    \        auto [value,sel]=industry_capital_ancestor_rewards(p,k);int mask=0;for(int\
    \ u:sel)mask|=1<<u;ck(value==best && int(sel.size())==k && popcount(unsigned(mask))==k\
    \ && reward(mask)==best);\n        ck(distance_separated_prize_stations(p,prize,gap)==U(weight));int\
    \ count=0;for(int cut=0;cut<(1<<(n-1));++cut){V comp(n),cnt(n);\n            for(int\
    \ i=0;i<n;++i){comp[i]=i && !(cut>>(i-1)&1)?comp[p[i]]:i;cnt[comp[i]]+=mark[i];}\n\
    \            bool ok=true;for(int i=0;i<n;++i)if(comp[i]==i && cnt[i]!=1)ok=false;count+=ok;}\n\
    \        uint32_t mod=1+R(31);ck(one_marked_station_per_cut_region(p,mark,mod)==U(count)%mod);\n\
    \        auto three=three_terminal_longest_road_union(p);ck(bool(three)==(n>=3));if(three){int\
    \ best3=0;for(int a=0;a<n;++a)for(int b=0;b<a;++b)for(int c=0;c<b;++c)best3=max(best3,(d[a][b]+d[b][c]+d[c][a])/2);\n\
    \            auto[a,b,c]=three->second;ck(a!=b && b!=c && a!=c && three->first==best3\
    \ && d[a][b]+d[b][c]+d[c][a]==2*best3);}\n        OneStepLiftsToCommonRootRoute\
    \ idx(p);for(int r=0;r<18;++r){V s;int size=R(7);while(size--)s.push_back(R(n));auto\
    \ valid=[&](int end){for(int v:s)if(d[0][v]+d[v][end]!=d[0][end] && (p[v]<0 ||\
    \ d[0][p[v]]+d[p[v]][end]!=d[0][end]))return false;return true;};\n          \
    \  bool ok=false;for(int v=0;v<n;++v)ok|=valid(v);auto e=idx.endpoint(s);ck(ok==bool(e)\
    \ && (!e || valid(*e)));}\n    }\n    for(int run=0;run<160;++run){int n=1+R(7);V\
    \ p(n,-1),ord(n);vector<int32_t> a(n);for(int i=0;i<n;++i){if(i && R(4))p[i]=R(i);a[i]=R(19)-9;}iota(ord.begin(),ord.end(),0);\n\
    \        auto simulate=[&](const V& order){V v(a.begin(),a.end());int sum=0;for(int\
    \ x:order){sum+=v[x];if(p[x]>=0)v[p[x]]+=v[x];}return sum;};int best=-1000;do{best=max(best,simulate(ord));}while(next_permutation(ord.begin(),ord.end()));\n\
    \        auto [score,plan]=one_time_parent_credit_order(p,a);ck(score==best &&\
    \ simulate(plan)==best);sort(plan.begin(),plan.end());ck(plan==ord);\n    }\n\
    \    for(int run=0;run<300;++run){int n=1+R(7);vector<P> e;for(int i=1;i<n;++i)e.emplace_back(i,R(i));int\
    \ extra=R(8);while(extra--)e.emplace_back(R(n),R(n));\n        auto reach=[&](int\
    \ start,int skip){V vis(n),q{start};vis[start]=1;for(size_t i=0;i<q.size();++i)for(int\
    \ j=0;j<int(e.size());++j)if(j!=skip){auto[a,b]=e[j];if(a!=q[i])swap(a,b);if(a==q[i]\
    \ && !vis[b]){vis[b]=1;q.push_back(b);}}return vis;};\n        M count(n,V(n));for(int\
    \ s=0;s<n;++s)for(int i=0;i<int(e.size());++i){auto vis=reach(s,i);for(int j=0;j<n;++j)count[s][j]+=!vis[j];}\n\
    \        int best=0;for(auto& row:count)best=max(best,*max_element(row.begin(),row.end()));auto\
    \ ans=most_unavoidable_roads_between_stations(n,e);ck(int(ans.required.size())==best\
    \ && count[ans.from][ans.to]==best && (n==1 || ans.from!=ans.to));\n        for(auto\
    \ id:ans.required)ck(!reach(ans.from,int(id))[ans.to]);\n        ck(set<size_t>(ans.required.begin(),ans.required.end()).size()==ans.required.size());\n\
    \    }\n    for(int t=0;t<340;++t){int n=1+R(6),m=R(10);vector<P>arcs;while(m--)arcs.emplace_back(R(n),R(n));auto\
    \ acyclic=[&](int subset){\n            M d(n,V(n));for(int i=0;i<int(arcs.size());++i)if(subset>>i&1)d[arcs[i].first][arcs[i].second]=1;\n\
    \            for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]|=(d[i][k]&d[k][j]);\n\
    \            for(int i=0;i<n;++i)if(d[i][i])return false;\n            return\
    \ true;};\n        auto r=minimum_acyclic_road_calendar(n,arcs);int all=(1<<arcs.size())-1,days=3;\n\
    \        if(!all)days=0;else if(acyclic(all))days=1;else for(int s=0;s<=all;++s)if(acyclic(s)&&acyclic(all^s)){days=2;break;}\n\
    \        ck(bool(r)==(days<3));if(r){ck(r->first==days && r->second.size()==arcs.size());for(int\
    \ h=0;h<days;++h){int mask=0;for(int i=0;i<int(arcs.size());++i)if(r->second[i]==h)mask|=1<<i;ck(acyclic(mask));}}}\n\
    \    for(int r=0;r<180;++r){int n=3+R(6);vector<P> e;M adj(n);auto add=[&](int\
    \ a,int b){e.emplace_back(a,b);adj[a].push_back(b);adj[b].push_back(a);};for(int\
    \ i=1;i<n;++i)add(i,R(i));\n        for(;;){int a=R(n),b=R(n);if(a!=b && find(adj[a].begin(),adj[a].end(),b)==adj[a].end()){add(a,b);break;}}U\
    \ total=0;\n        for(int s=0;s<n;++s){auto count=[&](auto&& self,int v,int\
    \ seen)->void{for(int u:adj[v])if(!(seen>>u&1)){total+=u>s;self(self,u,seen|(1<<u));}};count(count,s,1<<s);}\n\
    \        auto res=one_cycle_network_simple_itineraries(n,e);ck(res.total==total\
    \ && accumulate(res.branch_size.begin(),res.branch_size.end(),0)==n);}\n    for(int\
    \ r=0;r<260;++r){int n=1+R(7),m=R(12),q=R(8);vector<FreeRoadCandidate> e(m);for(auto&[a,b,w]:e){a=R(n);b=R(n);w=R(11);}vector<P>\
    \ trips(q);for(auto&[a,b]:trips){a=R(n);b=R(n);}\n        auto cost=[&](int zero){int\
    \ tot=0;for(auto[s,t]:trips){V d(n,9999);d[s]=0;for(int h=0;h<n;++h)for(int i=0;i<m;++i){auto[a,b,weight]=e[i];int\
    \ w=i==zero?0:int(weight);d[a]=min(d[a],d[b]+w);d[b]=min(d[b],d[a]+w);}\n    \
    \            if(d[t]==9999)return 9999;\n                tot+=d[t];}return tot;};\n\
    \        int best=9999;for(int i=-1;i<m;++i)best=min(best,cost(i));auto ans=zero_fare_road_for_delivery_list(n,e,trips);ck(bool(ans)==(best!=9999));if(ans)ck(ans->first==U(best)\
    \ && ans->second>=-1 && ans->second<m && cost(ans->second)==best);}\n    cout<<checks<<\"\
    \ comparisons\\n\";\n}"
  dependsOn:
  - daily/algorithm/IndustryCapitalAncestorRewards.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/OneMarkedStationPerCutRegion.hpp
  - daily/algorithm/DistanceSeparatedPrizeStations.hpp
  - daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
  - daily/graph/Lowlink.hpp
  - daily/algorithm/MinimumAcyclicRoadCalendar.hpp
  - daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/OneTimeParentCreditOrder.hpp
  - daily/algorithm/ZeroFareRoadForDeliveryList.hpp
  - daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_22.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_22.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_22.cpp
- /library/tests/sequence_transport/batch2_22.cpp.html
title: tests/sequence_transport/batch2_22.cpp
---

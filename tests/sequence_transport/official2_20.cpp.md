---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllPairsPreservingRoadRemovals.hpp
    title: "\u5168\u9802\u70B9\u5BFE\u6700\u77ED\u8DDD\u96E2\u3092\u4FDD\u5B58\u3059\
      \u308B\u6700\u5927\u8FBA\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/AlternatingTreePathMedianGame.hpp
    title: "\u6839\u304B\u3089\u8449\u3078\u306E\u4EA4\u4E92\u9078\u629E\u30B2\u30FC\
      \u30E0\u306E\u30D1\u30B9\u4E2D\u592E\u5024 minimax"
  - icon: ':warning:'
    path: daily/algorithm/DeadlineChickOvertakeAssists.hpp
    title: "\u4E00\u5B9A\u901F\u5EA6\u306E\u70B9\u5217\u3067\u671F\u9650\u5185\u306B\
      \ K \u70B9\u3092\u5230\u9054\u3055\u305B\u308B\u6700\u5C11\u96A3\u63A5\u8FFD\
      \u8D8A\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DivisibleLoadTreeRegions.hpp
    title: "\u6210\u5206\u91CD\u307F\u7DCF\u548C\u304C\u6307\u5B9A\u5024\u306E\u500D\
      \u6570\u3068\u306A\u308B\u6728\u306E\u6700\u5927\u5206\u5272\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
    title: "\u6697\u9ED9\u5B8C\u5168\u4E8C\u5206\u6728\u306B\u304A\u3051\u308B\u6307\
      \u5B9A\u8DDD\u96E2\u306E\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/InducedTreeRegionCountProfile.hpp
    title: "\u6728\u306E\u9802\u70B9\u90E8\u5206\u96C6\u5408\u306E\u8A98\u5C0E\u9023\
      \u7D50\u6210\u5206\u6570\u306E\u5206\u5E03"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneLevelRoadScore.hpp
    title: "\u9802\u70B9\u5024\u975E\u6E1B\u5C11\u7D4C\u8DEF\u306E\u7570\u306A\u308B\
      \u5024\u306E\u500B\u6570\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
    title: "\u4E00\u69D8\u91CD\u307F\u306E\u30AF\u30EA\u30FC\u30AF\u96C6\u5408\u306E\
      \u548C\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5168\u57DF\u6728"
  - icon: ':warning:'
    path: daily/algorithm/SignedRoadProfitTripStatus.hpp
    title: "\u9006\u65B9\u5411\u306E\u91CD\u307F\u304C\u7B26\u53F7\u53CD\u8EE2\u3059\
      \u308B\u30B0\u30E9\u30D5\u306E\u6700\u5927\u6B69\u9053\u548C\u3068\u7121\u9650\
      \u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/StationBeaconRemainingReach.hpp
    title: "\u5404\u9802\u70B9\u306E\u534A\u5F84\u4EE5\u5185\u306E\u5230\u9054\u53EF\
      \u80FD\u6027\u3068\u6700\u5927\u6B8B\u4F59\u8DDD\u96E2"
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
  bundledCode: "#line 2 \"daily/algorithm/AlternatingTreePathMedianGame.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreePathMedianGame.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingTreePathMedianGame.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::int32_t alternating_tree_path_median_game(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& value){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==value.size());auto levels=value;std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());\n\
    \    std::size_t n=levels.size();std::vector<int> bit(n+1);std::vector<std::int32_t>\
    \ pay(t.n);\n    auto add=[&](std::size_t at,int v){for(++at;at<=n;at+=at&-at)bit[at]+=v;};\n\
    \    auto kth=[&](int rank){std::size_t pos=0,k=1;while(k<=n/2)k*=2;\n       \
    \ for(;k;k/=2)if(k<=n-pos && bit[pos+k]<rank){rank-=bit[pos+k];pos+=k;}\n    \
    \    return levels[pos];};\n    std::vector<std::pair<int,bool>> stack{{t.root,false}};\n\
    \    while(!stack.empty()){auto [v,exit]=stack.back();stack.pop_back();auto id=std::size_t(std::lower_bound(levels.begin(),levels.end(),value[v])-levels.begin());\n\
    \        if(!exit){add(id,1);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}\n\
    \        else{if(t.child[v].empty()){int cnt=t.depth[v]+1;auto sum=std::int64_t(kth(cnt/2+cnt%2))+kth(cnt/2+1);\n\
    \                pay[v]=static_cast<std::int32_t>(sum>=0?sum/2:-((-sum+1)/2));}\n\
    \            else{pay[v]=pay[t.child[v][0]];for(int u:t.child[v])pay[v]=t.depth[v]%2?std::min(pay[v],pay[u]):std::max(pay[v],pay[u]);}\n\
    \            add(id,-1);}\n    }\n    return pay[t.root];\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/AllPairsPreservingRoadRemovals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AllPairsPreservingRoadRemovals.hpp.html\n\
    #line 4 \"daily/algorithm/AllPairsPreservingRoadRemovals.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DistancePreservingRoad{int u,v;std::uint32_t length;};\ninline std::vector<int>\
    \ all_pairs_preserving_road_removals(int n,const std::vector<DistancePreservingRoad>&\
    \ roads){\n    using namespace transport_detail;check(n>=0);int m=size(roads.size());const\
    \ U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>> d(n,std::vector<U>(n,inf));\n\
    \    for(int i=0;i<n;++i)d[i][i]=0;\n    for(auto [a,b,w]:roads){check(a>=0 &&\
    \ a<n && b>=0 && b<n && w);d[a][b]=d[b][a]=std::min(d[a][b],U(w));}\n    for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \    std::vector<std::vector<char>> necessary(n,std::vector<char>(n));\n    for(int\
    \ a=0;a<n;++a)for(int b=0;b<a;++b)if(d[a][b]!=inf){bool direct=true;\n       \
    \ for(int k=0;k<n && direct;++k)if(k!=a && k!=b && d[a][k]!=inf && d[k][b]!=inf\
    \ && d[a][b]==d[a][k]+d[k][b])direct=false;\n        necessary[a][b]=necessary[b][a]=direct;}\n\
    \    std::vector<int> remove;for(int e=0;e<m;++e){auto[a,b,w]=roads[e];if(w==d[a][b]\
    \ && necessary[a][b])necessary[a][b]=necessary[b][a]=0;else remove.push_back(e);}\n\
    \    return remove;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/InducedTreeRegionCountProfile.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/InducedTreeRegionCountProfile.hpp.html\n\
    #line 4 \"daily/algorithm/InducedTreeRegionCountProfile.hpp\"\n#include <array>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> induced_tree_region_count_profile(const\
    \ std::vector<int>& p,std::uint32_t mod){\n    using namespace transport_detail;Tree\
    \ t(p);check(mod>0);using Pair=std::array<U,2>;\n    std::vector<std::vector<Pair>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;dp[v]={{1%mod,0},{0,1%mod}};\n\
    \        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];std::vector<Pair> nx(a.size()+b.size()-1);\n\
    \            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)for(int\
    \ left=0;left<2;++left)for(int right=0;right<2;++right){\n                if(!a[i][left]\
    \ || !b[j][right])continue;\n                auto& z=nx[i+j-(left&&right)][left];z=(z+a[i][left]*b[j][right])%mod;}\n\
    \            a.swap(nx);std::vector<Pair>().swap(b);\n        }\n    }\n    std::vector<std::uint32_t>\
    \ ans;\n    for(const auto& a:dp[t.root])ans.push_back(static_cast<std::uint32_t>((a[0]+a[1])%mod));\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StationBeaconRemainingReach.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationBeaconRemainingReach.hpp.html\n\
    #line 4 \"daily/algorithm/StationBeaconRemainingReach.hpp\"\n#include <queue>\n\
    #line 6 \"daily/algorithm/StationBeaconRemainingReach.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> station_beacon_remaining_reach(int n,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<std::pair<int,int>>& sources){\n    using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [v,w]:edges){check(v>=0 && v<n && w>=0 && w<n);g[v].push_back(w);g[w].push_back(v);}\n\
    \    std::vector<int> best(n,-1);std::priority_queue<std::pair<int,int>> q;\n\
    \    for(auto [s,h]:sources){check(s>=0 && s<n && h>=0);if(h>best[s]){best[s]=h;q.emplace(h,s);}}\n\
    \    while(!q.empty()){auto [h,v]=q.top();q.pop();if(best[v]!=h || h==0)continue;\n\
    \        for(int u:g[v])if(best[u]<h-1){best[u]=h-1;q.emplace(h-1,u);}\n    }return\
    \ best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ImplicitHeapTreeDistanceShell.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp.html\n\
    #line 5 \"daily/algorithm/ImplicitHeapTreeDistanceShell.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t implicit_heap_tree_distance_shell(std::uint64_t n,std::uint64_t\
    \ x,std::uint64_t k){\n    using namespace transport_detail;check(x>0 && x<=n);U\
    \ ans=0,child=0;\n    auto desc=[&](U v,U d)->U{if(d>=64 || v>(n>>d))return 0;\n\
    \        return std::min<U>(U{1}<<d,n-(v<<d)+1);\n    };\n    for(U up=0,v=x;v!=0\
    \ && up<=k;++up,child=v,v>>=1){U d=k-up;\n        ans+=desc(v,d)-(child && d?desc(child,d-1):0);\n\
    \    }return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonotoneLevelRoadScore.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLevelRoadScore.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/MonotoneLevelRoadScore.hpp\"\
    \n#include <numeric>\n#line 8 \"daily/algorithm/MonotoneLevelRoadScore.hpp\"\n\
    \nnamespace eez::daily {\ninline int monotone_level_road_score(const std::vector<std::int64_t>&\
    \ level,const std::vector<std::pair<int,int>>& edges,int start,int goal){\n  \
    \  using namespace transport_detail;int n=size(level.size());check(start>=0 &&\
    \ start<n && goal>=0 && goal<n);UnionFind uf(n);\n    for(auto [a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n);if(level[a]==level[b])uf.merge(a,b);}\n    std::vector<std::vector<int>>\
    \ up(n);for(auto [a,b]:edges){if(level[a]==level[b])continue;\n        if(level[a]>level[b])std::swap(a,b);\n\
    \        up[uf.leader(a)].push_back(uf.leader(b));}\n    std::vector<int> order(n),dp(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return level[a]<level[b];});\n\
    \    dp[uf.leader(start)]=1;for(int a:order)if(dp[a])for(int b:up[a])dp[b]=std::max(dp[b],dp[a]+1);\n\
    \    return dp[uf.leader(goal)];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PricedCliqueRoadGroupPurchases.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedCliqueRoadGroupPurchases.hpp.html\n\
    #line 8 \"daily/algorithm/PricedCliqueRoadGroupPurchases.hpp\"\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct CliqueRoadOffer{std::vector<int> members;std::uint32_t\
    \ price;};\nstruct CliqueRoadPurchases{std::uint64_t cost=0;std::vector<std::array<int,3>>\
    \ edges;};\ninline std::optional<CliqueRoadPurchases> priced_clique_road_group_purchases(int\
    \ n,const std::vector<CliqueRoadOffer>& offers){\n    using namespace transport_detail;check(n>0);int\
    \ groups=size(offers.size());std::vector<int> order(groups);\n    for(const auto&\
    \ o:offers)for(int v:o.members)check(v>=0 && v<n);\n    std::iota(order.begin(),order.end(),0);std::stable_sort(order.begin(),order.end(),[&](int\
    \ a,int b){return offers[a].price<offers[b].price;});\n    UnionFind uf(n);CliqueRoadPurchases\
    \ ans;\n    for(int i:order){const auto& o=offers[i];if(o.members.empty())continue;\n\
    \        int a=o.members.front();for(int b:o.members)if(uf.leader(a)!=uf.leader(b)){\n\
    \            uf.merge(a,b);ans.edges.push_back({a,b,i});ans.cost+=o.price;}}\n\
    \    if(ans.edges.size()!=static_cast<std::size_t>(n-1))return std::nullopt;\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SignedRoadProfitTripStatus.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRoadProfitTripStatus.hpp.html\n\
    #line 5 \"daily/algorithm/SignedRoadProfitTripStatus.hpp\"\n\nnamespace eez::daily\
    \ {\nenum class SignedTripState{unreachable,finite,unbounded};\nstruct SignedTripProfit{SignedTripState\
    \ state;std::int64_t profit;};\nstruct SignedProfitRoad{int from,to;std::int32_t\
    \ amount;};\nclass SignedRoadProfitTrips{\n    std::vector<int> group_;std::vector<std::int64_t>\
    \ value_;std::vector<unsigned char> unbounded_;\npublic:\n    SignedRoadProfitTrips(int\
    \ n,const std::vector<SignedProfitRoad>& roads){\n        using namespace transport_detail;check(n>=0);group_.assign(n,-1);value_.assign(n,0);unbounded_.assign(n,0);\n\
    \        std::vector<std::vector<std::pair<int,std::int64_t>>> adj(n);\n     \
    \   for(auto [a,b,c]:roads){check(a>=0 && a<n && b>=0 && b<n);adj[a].emplace_back(b,c);adj[b].emplace_back(a,-static_cast<std::int64_t>(c));}\n\
    \        for(int s=0;s<n;++s)if(group_[s]<0){group_[s]=s;std::vector<int> stack{s};\n\
    \            while(!stack.empty()){int v=stack.back();stack.pop_back();for(auto\
    \ [u,c]:adj[v]){\n                auto next=value_[v]+c;if(group_[u]<0){group_[u]=s;value_[u]=next;stack.push_back(u);}\n\
    \                else if(value_[u]!=next)unbounded_[s]=1;}}}\n    }\n    SignedTripProfit\
    \ query(int s,int t) const{\n        int n=static_cast<int>(group_.size());transport_detail::check(s>=0\
    \ && s<n && t>=0 && t<n);\n        if(group_[s]!=group_[t])return {SignedTripState::unreachable,0};\n\
    \        if(unbounded_[group_[s]])return {SignedTripState::unbounded,0};\n   \
    \     return {SignedTripState::finite,value_[t]-value_[s]};\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DeadlineChickOvertakeAssists.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DeadlineChickOvertakeAssists.hpp.html\n\
    #line 6 \"daily/algorithm/DeadlineChickOvertakeAssists.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ChickOvertakePlan{std::uint64_t assists=0;std::vector<int> selected;};\n\
    inline std::optional<ChickOvertakePlan> deadline_chick_overtake_assists(const\
    \ std::vector<std::uint64_t>& x,const std::vector<std::uint64_t>& speed,std::uint64_t\
    \ barn,std::uint64_t time,int k){\n    using namespace transport_detail;int n=size(x.size());check(x.size()==speed.size()\
    \ && k>=0 && k<=n);\n    for(int i=0;i<n;++i)check(x[i]<=barn && (i==0 || x[i-1]<x[i]));\n\
    \    U blockers=0;ChickOvertakePlan ans;\n    for(int i=n-1;i>=0 && static_cast<int>(ans.selected.size())<k;--i){U\
    \ dist=barn-x[i];\n        bool ok=time?speed[i]>=dist/time+(dist%time!=0):dist==0;\n\
    \        if(ok){ans.assists+=blockers;ans.selected.push_back(i);}else ++blockers;\n\
    \    }\n    if(static_cast<int>(ans.selected.size())!=k)return std::nullopt;\n\
    \    std::reverse(ans.selected.begin(),ans.selected.end());return ans;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/DivisibleLoadTreeRegions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleLoadTreeRegions.hpp.html\n\
    #line 5 \"daily/algorithm/DivisibleLoadTreeRegions.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> divisible_load_tree_regions(const\
    \ std::vector<int>& p,const std::vector<std::int64_t>& load,std::uint32_t k){\n\
    \    using namespace transport_detail;Tree t(p);check(load.size()==p.size() &&\
    \ k>0);\n    std::vector<std::int64_t> residue(t.n);std::vector<int> cuts;\n \
    \   for(int v=0;v<t.n;++v){auto rem=load[v]%static_cast<std::int64_t>(k);residue[v]=rem<0?rem+k:rem;}\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(v==t.root)continue;\n\
    \        if(residue[v]==0)cuts.push_back(v);\n        residue[p[v]]=(residue[p[v]]+residue[v])%k;\n\
    \    }\n    if(residue[t.root]!=0)return std::nullopt;\n    return cuts;\n}\n\
    } // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_20.cpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace std;using namespace\
    \ eez::daily;using V=vector<int>;using P=pair<int,int>;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;string key=argv[1];int n,m,k;\n    auto edges=[&](int count){vector<P> e(count);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return\
    \ e;};\n    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V\
    \ p(n,-1),q{0};\n        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return\
    \ p;};\n    if(key==\"abc218_g\"){cin>>n;vector<int32_t> val(n);for(auto& x:val)cin>>x;cout<<alternating_tree_path_median_game(root(edges(n-1)),val);}\n\
    \    else if(key==\"abc243_e\"){cin>>n>>m;vector<DistancePreservingRoad> e(m);for(auto&\
    \ [a,b,w]:e){cin>>a>>b>>w;--a;--b;}cout<<all_pairs_preserving_road_removals(n,e).size();}\n\
    \    else if(key==\"lc2872\"){uint32_t mod;cin>>n>>mod;vector<int64_t> a(n);for(auto&\
    \ x:a)cin>>x;auto q=divisible_load_tree_regions(root(edges(n-1)),a,mod);if(q)cout<<q->size()+1;else\
    \ cout<<-1;}\n    else if(key==\"abc287_f\"){cin>>n;auto ans=induced_tree_region_count_profile(root(edges(n-1)),998244353);for(int\
    \ i=1;i<=n;++i)cout<<ans[i]<<\"\\n\";}\n    else if(key==\"abc305_e\"){cin>>n>>m>>k;auto\
    \ e=edges(m);vector<P> s(k);for(auto&[a,b]:s){cin>>a>>b;--a;}\n        auto ans=station_beacon_remaining_reach(n,e,s);cout<<count_if(ans.begin(),ans.end(),[](int\
    \ x){return x>=0;})<<\"\\n\";\n        for(int i=0;i<n;++i)if(ans[i]>=0)cout<<i+1<<\"\
    \ \";}\n    else if(key==\"abc321_e\"){int tc;cin>>tc;while(tc--){uint64_t count,x,d;cin>>count>>x>>d;cout<<implicit_heap_tree_distance_shell(count,x,d)<<\"\
    \\n\";}}\n    else if(key==\"abc335_e\"){cin>>n>>m;vector<int64_t> h(n);for(auto&x:h)cin>>x;cout<<monotone_level_road_score(h,edges(m),0,n-1);}\n\
    \    else if(key==\"abc352_e\"){cin>>n>>m;vector<CliqueRoadOffer> offers(m);for(auto&[v,c]:offers){cin>>k>>c;v.resize(k);for(auto&\
    \ a:v){cin>>a;--a;}}auto ans=priced_clique_road_group_purchases(n,offers);if(ans)cout<<ans->cost;else\
    \ cout<<-1;}\n    else if(key==\"abc280_f\"){cin>>n>>m>>k;vector<SignedProfitRoad>\
    \ e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}SignedRoadProfitTrips index(n,e);\n\
    \        for(auto [a,b]:edges(k)){auto r=index.query(a,b);if(r.state==SignedTripState::finite)cout<<r.profit;else\
    \ cout<<(r.state==SignedTripState::unbounded?\"inf\":\"nan\");cout<<\"\\n\";}}\n\
    \    else if(key==\"gcjchicks\"){int tc;cin>>tc;for(int t=1;t<=tc;++t){uint64_t\
    \ barn,time;cin>>n>>k>>barn>>time;vector<uint64_t>x(n),v(n);for(auto& a:x)cin>>a;for(auto&\
    \ a:v)cin>>a;\n        auto ans=deadline_chick_overtake_assists(x,v,barn,time,k);cout<<\"\
    Case #\"<<t<<\": \";if(ans)cout<<ans->assists;else cout<<\"IMPOSSIBLE\";cout<<\"\
    \\n\";}}\n    else return 1;\n}\n"
  code: "#include \"daily/algorithm/AlternatingTreePathMedianGame.hpp\"\n#include\
    \ \"daily/algorithm/AllPairsPreservingRoadRemovals.hpp\"\n#include \"daily/algorithm/InducedTreeRegionCountProfile.hpp\"\
    \n#include \"daily/algorithm/StationBeaconRemainingReach.hpp\"\n#include \"daily/algorithm/ImplicitHeapTreeDistanceShell.hpp\"\
    \n#include \"daily/algorithm/MonotoneLevelRoadScore.hpp\"\n#include \"daily/algorithm/PricedCliqueRoadGroupPurchases.hpp\"\
    \n#include \"daily/algorithm/SignedRoadProfitTripStatus.hpp\"\n#include \"daily/algorithm/DeadlineChickOvertakeAssists.hpp\"\
    \n#include \"daily/algorithm/DivisibleLoadTreeRegions.hpp\"\n#include <iostream>\n\
    #include <string>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;\nint main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int\
    \ n,m,k;\n    auto edges=[&](int count){vector<P> e(count);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return\
    \ e;};\n    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V\
    \ p(n,-1),q{0};\n        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return\
    \ p;};\n    if(key==\"abc218_g\"){cin>>n;vector<int32_t> val(n);for(auto& x:val)cin>>x;cout<<alternating_tree_path_median_game(root(edges(n-1)),val);}\n\
    \    else if(key==\"abc243_e\"){cin>>n>>m;vector<DistancePreservingRoad> e(m);for(auto&\
    \ [a,b,w]:e){cin>>a>>b>>w;--a;--b;}cout<<all_pairs_preserving_road_removals(n,e).size();}\n\
    \    else if(key==\"lc2872\"){uint32_t mod;cin>>n>>mod;vector<int64_t> a(n);for(auto&\
    \ x:a)cin>>x;auto q=divisible_load_tree_regions(root(edges(n-1)),a,mod);if(q)cout<<q->size()+1;else\
    \ cout<<-1;}\n    else if(key==\"abc287_f\"){cin>>n;auto ans=induced_tree_region_count_profile(root(edges(n-1)),998244353);for(int\
    \ i=1;i<=n;++i)cout<<ans[i]<<\"\\n\";}\n    else if(key==\"abc305_e\"){cin>>n>>m>>k;auto\
    \ e=edges(m);vector<P> s(k);for(auto&[a,b]:s){cin>>a>>b;--a;}\n        auto ans=station_beacon_remaining_reach(n,e,s);cout<<count_if(ans.begin(),ans.end(),[](int\
    \ x){return x>=0;})<<\"\\n\";\n        for(int i=0;i<n;++i)if(ans[i]>=0)cout<<i+1<<\"\
    \ \";}\n    else if(key==\"abc321_e\"){int tc;cin>>tc;while(tc--){uint64_t count,x,d;cin>>count>>x>>d;cout<<implicit_heap_tree_distance_shell(count,x,d)<<\"\
    \\n\";}}\n    else if(key==\"abc335_e\"){cin>>n>>m;vector<int64_t> h(n);for(auto&x:h)cin>>x;cout<<monotone_level_road_score(h,edges(m),0,n-1);}\n\
    \    else if(key==\"abc352_e\"){cin>>n>>m;vector<CliqueRoadOffer> offers(m);for(auto&[v,c]:offers){cin>>k>>c;v.resize(k);for(auto&\
    \ a:v){cin>>a;--a;}}auto ans=priced_clique_road_group_purchases(n,offers);if(ans)cout<<ans->cost;else\
    \ cout<<-1;}\n    else if(key==\"abc280_f\"){cin>>n>>m>>k;vector<SignedProfitRoad>\
    \ e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}SignedRoadProfitTrips index(n,e);\n\
    \        for(auto [a,b]:edges(k)){auto r=index.query(a,b);if(r.state==SignedTripState::finite)cout<<r.profit;else\
    \ cout<<(r.state==SignedTripState::unbounded?\"inf\":\"nan\");cout<<\"\\n\";}}\n\
    \    else if(key==\"gcjchicks\"){int tc;cin>>tc;for(int t=1;t<=tc;++t){uint64_t\
    \ barn,time;cin>>n>>k>>barn>>time;vector<uint64_t>x(n),v(n);for(auto& a:x)cin>>a;for(auto&\
    \ a:v)cin>>a;\n        auto ans=deadline_chick_overtake_assists(x,v,barn,time,k);cout<<\"\
    Case #\"<<t<<\": \";if(ans)cout<<ans->assists;else cout<<\"IMPOSSIBLE\";cout<<\"\
    \\n\";}}\n    else return 1;\n}"
  dependsOn:
  - daily/algorithm/AlternatingTreePathMedianGame.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/AllPairsPreservingRoadRemovals.hpp
  - daily/algorithm/InducedTreeRegionCountProfile.hpp
  - daily/algorithm/StationBeaconRemainingReach.hpp
  - daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
  - daily/algorithm/MonotoneLevelRoadScore.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/PricedCliqueRoadGroupPurchases.hpp
  - daily/algorithm/SignedRoadProfitTripStatus.hpp
  - daily/algorithm/DeadlineChickOvertakeAssists.hpp
  - daily/algorithm/DivisibleLoadTreeRegions.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_20.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_20.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_20.cpp
- /library/tests/sequence_transport/official2_20.cpp.html
title: tests/sequence_transport/official2_20.cpp
---

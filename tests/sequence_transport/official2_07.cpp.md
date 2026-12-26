---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingSuccessorJumps.hpp
    title: "\u5927\u5C0F\u306E\u5411\u304D\u304C\u4EA4\u4E92\u306E\u6B21\u5019\u88DC\
      \u3078\u8DF3\u3093\u3067\u7D42\u70B9\u306B\u7740\u304F\u59CB\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/CircularEntrancePlacement.hpp
    title: "\u5186\u5F62\u306B\u4E26\u3076\u53A9\u820E\u3067\u5165\u53E3\u3092\u9078\
      \u3073\u6B69\u884C\u8DDD\u96E2\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ClockTreeStarts.hpp
    title: "\u8A2A\u308C\u308B\u305F\u3073\u6642\u8A08\u304C\u4E00\u76EE\u76DB\u308A\
      \u9032\u3080\u6728\u3067\u5168\u6642\u8A08\u3092\u63C3\u3048\u308B\u59CB\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/DescendingViewJumps.hpp
    title: "\u3088\u308A\u9AD8\u3044\u969C\u5BB3\u306B\u906E\u3089\u308C\u305A\u4F4E\
      \u3044\u5730\u70B9\u3078\u8DF3\u3093\u3067\u6700\u591A\u5730\u70B9\u3092\u8A2A\
      \u308C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedRadiusPlanarSteps.hpp
    title: "\u6B69\u5E45\u304C\u4E00\u5B9A\u306E\u5E73\u9762\u79FB\u52D5\u3067\u6307\
      \u5B9A\u306E\u6574\u6570\u5EA7\u6A19\u306B\u7ACB\u3064\u6700\u5C11\u6B69\u6570"
  - icon: ':warning:'
    path: daily/algorithm/HalfPriceFlightTicket.hpp
    title: "\u7247\u9053\u4FBF\u306E\u4E00\u679A\u3060\u3051\u3092\u534A\u984D\u306B\
      \u3057\u3066\u6700\u5C11\u8CBB\u7528\u3067\u5230\u7740\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntersectingPastureTrails.hpp
    title: "\u6771\u9032\u3068\u5317\u9032\u306E\u8349\u539F\u6B69\u884C\u8005\u304C\
      \u3044\u3064\u6B62\u307E\u308A\u8AB0\u3092\u9593\u63A5\u7684\u306B\u6B62\u3081\
      \u308B\u304B"
  - icon: ':warning:'
    path: daily/algorithm/MixedSlowdownCheckpoints.hpp
    title: "\u6642\u523B\u3068\u8DDD\u96E2\u306E\u4E21\u65B9\u306B\u6E1B\u901F\u4E88\
      \u5B9A\u304C\u3042\u308B\u8D70\u884C\u306E\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ParityReturnRoomVisits.hpp
    title: "\u5947\u6570\u56DE\u76EE\u306F\u6307\u5B9A\u90E8\u5C4B\u3078\u623B\u308B\
      \u5DE1\u56DE\u3067\u5168\u5BA4\u306E\u521D\u8A2A\u554F\u65E5\u3092\u5F97\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseExpressManhattanTrip.hpp
    title: "\u5E73\u9762\u306E\u81EA\u7531\u79FB\u52D5\u3068\u7279\u6025\u9053\u8DEF\
      \u3092\u7D44\u307F\u5408\u308F\u305B\u3066\u6700\u5C11\u904B\u8CC3\u306B\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':warning:'
    path: daily/math/Rational64.hpp
    title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
      \u306A\u6709\u7406\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/AlternatingSuccessorJumps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSuccessorJumps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingSuccessorJumps.hpp\"\
    \n#include <map>\n\nnamespace eez::daily {\nstruct AlternatingJumpEnds{std::vector<int>\
    \ up,down;};\ninline AlternatingJumpEnds alternating_successor_jumps(std::span<const\
    \ int>a){\n    using namespace transport_detail;int n=size(a.size());AlternatingJumpEnds\
    \ r{std::vector<int>(n),std::vector<int>(n)};if(!n)return r;\n    std::map<int,int>next;r.up.back()=r.down.back()=1;next[a.back()]=n-1;for(int\
    \ i=n-2;i>=0;--i){\n        auto hi=next.lower_bound(a[i]);if(hi!=next.end())r.up[i]=r.down[hi->second];auto\
    \ lo=next.upper_bound(a[i]);\n        if(lo!=next.begin()){--lo;r.down[i]=r.up[lo->second];}next[a[i]]=i;}\n\
    \    return r;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DescendingViewJumps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingViewJumps.hpp.html\n\
    #line 4 \"daily/algorithm/DescendingViewJumps.hpp\"\n#include <numeric>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> descending_view_jumps(std::span<const\
    \ int>a,int limit){\n    using namespace transport_detail;int n=size(a.size());check(limit>=0);std::vector<int>left(n),right(n),stack,ids(n),dp(n);\n\
    \    for(int i=0;i<n;++i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();left[i]=stack.empty()?0:stack.back()+1;stack.push_back(i);}\n\
    \    stack.clear();for(int i=n-1;i>=0;--i){while(!stack.empty()&&a[stack.back()]<a[i])stack.pop_back();right[i]=stack.empty()?n:stack.back();stack.push_back(i);}\n\
    \    std::iota(ids.begin(),ids.end(),0);std::sort(ids.begin(),ids.end(),[&](int\
    \ x,int y){return a[x]<a[y];});\n    std::vector<int>st(std::size_t(n)*2);auto\
    \ query=[&](int l,int r){int best=0;std::size_t x=std::size_t(n)+l,y=std::size_t(n)+r;\n\
    \        while(x<y){if(x&1)best=std::max(best,st[x++]);if(y&1)best=std::max(best,st[--y]);x/=2;y/=2;}return\
    \ best;};\n    auto put=[&](int i,int val){std::size_t x=std::size_t(n)+i;st[x]=val;while(x>1){x/=2;st[x]=std::max(st[2*x],st[2*x+1]);}};\n\
    \    for(int j=0;j<n;){int end=j+1;while(end<n&&a[ids[end]]==a[ids[j]])++end;for(int\
    \ k=j;k<end;++k){int i=ids[k];\n            int lo=std::max(left[i],i-limit),hi=int(std::min<std::int64_t>(right[i],std::int64_t(i)+limit+1));dp[i]=1+query(lo,hi);}\n\
    \        for(int k=j;k<end;++k)put(ids[k],dp[ids[k]]);\n        j=end;}\n    return\
    \ dp;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SparseExpressManhattanTrip.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExpressManhattanTrip.hpp.html\n\
    #line 4 \"daily/algorithm/SparseExpressManhattanTrip.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ExpressPoint{std::int32_t x,y;};struct ExpressRoad{ExpressPoint from,to;std::uint32_t\
    \ cost;};\ninline std::uint64_t sparse_express_fare(ExpressPoint start,ExpressPoint\
    \ finish,std::span<const ExpressRoad>roads){\n    using namespace transport_detail;int\
    \ m=size(roads.size());auto gap=[](std::int32_t a,std::int32_t b)->U{return a<b?std::int64_t(b)-a:std::int64_t(a)-b;};\n\
    \    auto walk=[&](ExpressPoint x,ExpressPoint y){return gap(x.x,y.x)+gap(x.y,y.y);};\n\
    \    U ans=walk(start,finish);std::vector<U>d(m);std::vector<bool>used(m);\n \
    \   for(int i=0;i<m;++i)d[i]=walk(start,roads[i].from)+roads[i].cost;\n    for(int\
    \ rep=0;rep<m;++rep){int u=-1;for(int i=0;i<m;++i)if(!used[i]&&(u<0||d[i]<d[u]))u=i;\n\
    \        if(d[u]>=ans)break;\n        used[u]=true;auto p=roads[u].to;ans=std::min(ans,d[u]+walk(p,finish));\n\
    \        for(int i=0;i<m;++i)if(!used[i])d[i]=std::min(d[i],d[u]+walk(p,roads[i].from)+roads[i].cost);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ParityReturnRoomVisits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityReturnRoomVisits.hpp.html\n\
    #line 4 \"daily/algorithm/ParityReturnRoomVisits.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint32_t> parity_room_first_days(std::span<const\
    \ int>next,std::uint32_t mod){\n    using namespace transport_detail;int n=size(next.size());check(mod>0);std::vector<std::uint32_t>d(n);\n\
    \    for(int i=0;i<n;++i){check(next[i]>=0&&next[i]<=i);if(i+1<n)d[i+1]=(2*U(d[i])+2+mod-d[next[i]])%mod;}return\
    \ d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HalfPriceFlightTicket.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HalfPriceFlightTicket.hpp.html\n\
    #line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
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
    \ namespace eez::daily\n#line 7 \"daily/algorithm/HalfPriceFlightTicket.hpp\"\n\
    \nnamespace eez::daily {\nstruct DiscountFlight{int from,to;std::uint32_t price;};\n\
    inline std::optional<std::pair<std::uint64_t,int>> half_price_flight(int n,std::span<const\
    \ DiscountFlight>flights,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int\
    \ m=size(flights.size());WeightedDigraph g(n),r(n);\n    for(auto [u,v,w]:flights){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});r[v].push_back({u,w});}\n\
    \    auto d=dijkstra(g,s).dist,b=dijkstra(r,t).dist;std::optional<std::pair<U,int>>best;for(int\
    \ i=0;i<m;++i){\n        auto [u,v,w]=flights[i];if(d[u]&&b[v]){std::pair<U,int>candidate{U(*d[u])+w/2+U(*b[v]),i};if(!best||candidate<*best)best=candidate;}}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CircularEntrancePlacement.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularEntrancePlacement.hpp.html\n\
    #line 5 \"daily/algorithm/CircularEntrancePlacement.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t circular_entrance_distance(std::span<const std::uint32_t>a,int\
    \ k){\n    using namespace transport_detail;int n=size(a.size());if(!n){check(k==0);return\
    \ 0;}check(k>=1&&k<=n);if(k==n)return 0;\n    constexpr U hi=std::numeric_limits<U>::max();std::optional<U>best;\n\
    \    for(int first=0;first<n;++first){std::vector<std::optional<U>> dp(std::size_t(n)+1),next(dp.size());dp[0]=0;\n\
    \        for(int h=0;h<k;++h){std::fill(next.begin(),next.end(),std::nullopt);\n\
    \            for(int begin=h;begin<n;++begin)if(dp[begin]){U cost=0;for(int j=begin;j<n;++j){\n\
    \                U addend=U(j-begin)*a[(std::size_t(first)+j)%n];if(cost>hi-addend)break;cost+=addend;\n\
    \                if(*dp[begin]>hi-cost)break;\n                U x=*dp[begin]+cost;auto&\
    \ v=next[j+1];if(!v||x<*v)v=x;}}\n            dp.swap(next);}\n        if(dp.back()&&(!best||*dp.back()<*best))best=dp.back();}\n\
    \    if(!best)throw std::overflow_error(\"circular entrance total distance\");\n\
    \    return *best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IntersectingPastureTrails.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntersectingPastureTrails.hpp.html\n\
    #line 6 \"daily/algorithm/IntersectingPastureTrails.hpp\"\n#include <tuple>\n\
    #include <set>\n\nnamespace eez::daily {\nstruct PastureWalker{std::int32_t x,y;char\
    \ direction;};\nstruct TrailStops{std::vector<std::optional<std::int64_t>>time;std::vector<int>\
    \ parent,affected;};\ninline TrailStops intersecting_pasture_trails(std::span<const\
    \ PastureWalker>w){\n    using namespace transport_detail;using I=std::int64_t;int\
    \ n=size(w.size());std::set<std::int32_t>xs,ys;\n    for(auto p:w)check((p.direction=='E'||p.direction=='N')&&xs.insert(p.x).second&&ys.insert(p.y).second);\n\
    \    using Ev=std::tuple<I,int,int,I>;std::vector<Ev> events;\n    for(int i=0;i<n;++i)if(w[i].direction=='E')for(int\
    \ j=0;j<n;++j)if(w[j].direction=='N'){\n        I e=I(w[j].x)-w[i].x,b=I(w[i].y)-w[j].y;if(e<0||b<0||e==b)continue;\n\
    \        if(e<b)events.emplace_back(b,j,i,e);else events.emplace_back(e,i,j,b);}\n\
    \    std::sort(events.begin(),events.end());TrailStops ans{std::vector<std::optional<I>>(n),std::vector<int>(n,-1),std::vector<int>(n)};\n\
    \    for(auto [late,who,first,early]:events)if(!ans.time[who]&&(!ans.time[first]||*ans.time[first]>early)){ans.time[who]=late;ans.parent[who]=first;}\n\
    \    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);\n    std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return I(w[a].x)+w[a].y<I(w[b].x)+w[b].y;});\n    for(int i:order)if(ans.parent[i]>=0)ans.affected[ans.parent[i]]+=1+ans.affected[i];\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ClockTreeStarts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ClockTreeStarts.hpp.html\n\
    #line 5 \"daily/algorithm/ClockTreeStarts.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::vector<int> clock_tree_starts(std::span<const int>reading,std::span<const\
    \ std::pair<int,int>>roads){\n    using namespace transport_detail;int n=size(reading.size());check(n>0&&roads.size()==std::size_t(n-1));for(int\
    \ x:reading)check(x>=1&&x<=12);\n    std::vector<std::vector<int>>g(n);for(auto\
    \ [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);}\n\
    \    if(n==1)return reading[0]==12?std::vector<int>{0}:std::vector<int>{};\n \
    \   std::vector<int>c(n,-1),q{0};c[0]=0;int sum[2]{};\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];sum[c[u]]=(sum[c[u]]+reading[u])%12;for(int v:g[u])if(c[v]<0){c[v]=1-c[u];q.push_back(v);}}\n\
    \    check(q.size()==reading.size());std::vector<int>ans;\n    for(int v=0;v<n;++v)if((sum[c[v]]+12-sum[1-c[v]])%12<=1)ans.push_back(v);\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FixedRadiusPlanarSteps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRadiusPlanarSteps.hpp.html\n\
    #line 4 \"daily/algorithm/FixedRadiusPlanarSteps.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t fixed_radius_steps(std::uint32_t radius,std::int32_t\
    \ x,std::int32_t y){\n    using namespace transport_detail;check(radius>0);auto\
    \ sq=[](std::int32_t a){U v=U(a<0?-std::int64_t(a):a);return v*v;};\n    U d=sq(x)+sq(y),r=U(radius)*radius;if(!d)return\
    \ 0;if(d==r)return 1;if(d<r)return 2;\n    U lo=0,hi=U(1)<<32;while(hi-lo>1){U\
    \ m=(lo+hi)/2;if(m*m>=d)hi=m;else lo=m;}\n    return (hi+radius-1)/radius;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/MixedSlowdownCheckpoints.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MixedSlowdownCheckpoints.hpp.html\n\
    #line 2 \"daily/math/Rational64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n\
    #include <compare>\n#include <concepts>\n#line 10 \"daily/math/Rational64.hpp\"\
    \n\nnamespace eez::daily {\n\nclass Rational64 {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default;\
    \ };\n    static constexpr U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral\
    \ T>\n    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
    \ return x<0;\n        return false;\n    }\n    template<std::integral T>\n \
    \   static constexpr U magnitude(T x) {\n        static_assert(sizeof(T)<=sizeof(U));\n\
    \        const auto u=static_cast<U>(x);\n        return neg(x)?U{0}-u:u;\n  \
    \  }\n\n    static constexpr Wide mult(U x,U y) {\n        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);\n\
    \        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);\n        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);\n\
    \        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};\n\
    \    }\n    static constexpr Wide add(Wide x,Wide y) {\n        const U lo=x.lo+y.lo;\n\
    \        return {x.hi+y.hi+(lo<x.lo),lo};\n    }\n    static constexpr Wide sub(Wide\
    \ x,Wide y) {\n        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};\n    }\n    static\
    \ constexpr std::pair<Wide,U> divmod(Wide x,U d) {\n        if (d==1) return {x,0};\n\
    \        if (!x.hi) return {{0,x.lo/d},x.lo%d};\n        Wide q{};\n        U\
    \ rem=0;\n        for (unsigned bit=128;bit-->0;) {\n            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;\n\
    \            const bool carry=rem>=sign;\n            rem=(rem<<1)|edge;\n   \
    \         if (carry||rem>=d) {\n                rem-=d;\n                if (bit>=64)\
    \ q.hi|=U{1}<<(bit-64);\n                else q.lo|=U{1}<<bit;\n            }\n\
    \        }\n        return {q,rem};\n    }\n\n    static constexpr Rational64\
    \ pack(Wide n,Wide d,bool negative) {\n        if (!n.hi&&!n.lo) return {};\n\
    \        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))\n            throw\
    \ std::overflow_error(\"reduced rational out of range\");\n        Rational64\
    \ out;\n        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):\n\
    \                        static_cast<I>(n.lo);\n        out.d_=d.lo;\n       \
    \ return out;\n    }\n\n    static constexpr Rational64 plus_minus(Rational64\
    \ a,Rational64 b,bool subtract) {\n        const U g=std::gcd(a.d_,b.d_);\n  \
    \      const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);\n\
    \        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;\n        const\
    \ bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;\n        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);\n\
    \        if (!n.hi&&!n.lo) return {};\n        // Any remaining common factor\
    \ must divide gcd(a.denominator,b.denominator).\n        const U common=std::gcd(divmod(n,g).second,g);\n\
    \        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);\n\
    \    }\n\npublic:\n    constexpr Rational64()=default;\n\n    template<std::integral\
    \ A,std::integral B=U>\n    constexpr Rational64(A numerator,B denominator=B{1})\
    \ {\n        const U n=magnitude(numerator),d=magnitude(denominator);\n      \
    \  if (!d) throw std::invalid_argument(\"zero rational denominator\");\n     \
    \   const U g=std::gcd(n,d);\n        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));\n\
    \    }\n\n    constexpr I numerator() const noexcept { return n_; }\n    constexpr\
    \ U denominator() const noexcept { return d_; }\n    friend constexpr bool operator==(Rational64,Rational64)=default;\n\
    \    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64\
    \ b) {\n        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;\n        const auto\
    \ p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);\n        return neg(a.n_)?q<=>p:p<=>q;\n\
    \    }\n\n    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_));\
    \ }\n    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return\
    \ plus_minus(a,b,false); }\n    friend constexpr Rational64 operator-(Rational64\
    \ a,Rational64 b) { return plus_minus(a,b,true); }\n\n    friend constexpr Rational64\
    \ operator*(Rational64 a,Rational64 b) {\n        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);\n\
    \        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {\n\
    \        if (!b.n_) throw std::domain_error(\"rational division by zero\");\n\
    \        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);\n\
    \        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other;\
    \ }\n    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other;\
    \ }\n    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other;\
    \ }\n    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other;\
    \ }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/MixedSlowdownCheckpoints.hpp\"\
    \n\nnamespace eez::daily {\ntemplate<class Scalar=Rational64>\ninline Scalar mixed_slowdown_time(std::uint32_t\
    \ finish,std::span<const std::uint32_t>ts,std::span<const std::uint32_t>ds){\n\
    \    using namespace transport_detail;size(ts.size());size(ds.size());std::vector<std::uint32_t>a(ts.begin(),ts.end()),b(ds.begin(),ds.end());\n\
    \    std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::size_t i=0,j=0;U\
    \ pace=1;Scalar time(0),pos(0);\n    for(;;){std::uint32_t target=j<b.size()?std::min(finish,b[j]):finish;Scalar\
    \ land=time+(Scalar(target)-pos)*Scalar(pace);\n        if(i<a.size()&&Scalar(a[i])<land){Scalar\
    \ next(a[i]);pos=pos+(next-time)/Scalar(pace);time=next;}\n        else{time=land;pos=Scalar(target);if(target==finish)return\
    \ time;}\n        while(i<a.size()&&Scalar(a[i])==time){++i;++pace;}while(j<b.size()&&Scalar(b[j])==pos){++j;++pace;}\n\
    \    }\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_07.cpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace std;using namespace\
    \ eez::daily;\nint main(int argc,char** argv){if(argc!=2)return 1;string mode=argv[1];\n\
    \    if(mode==\"abc198_c\"){uint32_t r;int32_t x,y;cin>>r>>x>>y;cout<<fixed_radius_steps(r,x,y)<<\"\
    \\n\";return 0;}\n    int n;cin>>n;\n    if(mode==\"usaco_cbarn\"){int k;cin>>k;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<circular_entrance_distance(a,k)<<\"\
    \\n\";}\n    else if(mode==\"usaco_rut\"){vector<PastureWalker> w(n);for(auto&[x,y,c]:w)cin>>c>>x>>y;for(int\
    \ v:intersecting_pasture_trails(w).affected)cout<<v<<\"\\n\";}\n    else if(mode==\"\
    usaco_clock\"){vector<int>a(n);for(auto&x:a)cin>>x;vector<pair<int,int>>e(n-1);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cout<<clock_tree_starts(a,e).size()<<\"\
    \\n\";}\n    else if(mode==\"usaco_slow\"){vector<uint32_t>t,d;while(n--){char\
    \ c;uint32_t x;cin>>c>>x;(c=='T'?t:d).push_back(x);}auto z=mixed_slowdown_time(1000,t,d);\n\
    \        auto den=z.denominator(),num=uint64_t(z.numerator());cout<<(num/den+(num%den>=den-num%den))<<\"\
    \\n\";}\n    else if(mode==\"cses1195\"){int m;cin>>m;vector<DiscountFlight>e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}cout<<half_price_flight(n,e,0,n-1).value().first<<\"\
    \\n\";}\n    else return 1;\n}\n"
  code: "#include \"daily/algorithm/AlternatingSuccessorJumps.hpp\"\n#include \"daily/algorithm/DescendingViewJumps.hpp\"\
    \n#include \"daily/algorithm/SparseExpressManhattanTrip.hpp\"\n#include \"daily/algorithm/ParityReturnRoomVisits.hpp\"\
    \n#include \"daily/algorithm/HalfPriceFlightTicket.hpp\"\n#include \"daily/algorithm/CircularEntrancePlacement.hpp\"\
    \n#include \"daily/algorithm/IntersectingPastureTrails.hpp\"\n#include \"daily/algorithm/ClockTreeStarts.hpp\"\
    \n#include \"daily/algorithm/FixedRadiusPlanarSteps.hpp\"\n#include \"daily/algorithm/MixedSlowdownCheckpoints.hpp\"\
    \n#include <iostream>\n#include <string>\nusing namespace std;using namespace\
    \ eez::daily;\nint main(int argc,char** argv){if(argc!=2)return 1;string mode=argv[1];\n\
    \    if(mode==\"abc198_c\"){uint32_t r;int32_t x,y;cin>>r>>x>>y;cout<<fixed_radius_steps(r,x,y)<<\"\
    \\n\";return 0;}\n    int n;cin>>n;\n    if(mode==\"usaco_cbarn\"){int k;cin>>k;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<circular_entrance_distance(a,k)<<\"\
    \\n\";}\n    else if(mode==\"usaco_rut\"){vector<PastureWalker> w(n);for(auto&[x,y,c]:w)cin>>c>>x>>y;for(int\
    \ v:intersecting_pasture_trails(w).affected)cout<<v<<\"\\n\";}\n    else if(mode==\"\
    usaco_clock\"){vector<int>a(n);for(auto&x:a)cin>>x;vector<pair<int,int>>e(n-1);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cout<<clock_tree_starts(a,e).size()<<\"\
    \\n\";}\n    else if(mode==\"usaco_slow\"){vector<uint32_t>t,d;while(n--){char\
    \ c;uint32_t x;cin>>c>>x;(c=='T'?t:d).push_back(x);}auto z=mixed_slowdown_time(1000,t,d);\n\
    \        auto den=z.denominator(),num=uint64_t(z.numerator());cout<<(num/den+(num%den>=den-num%den))<<\"\
    \\n\";}\n    else if(mode==\"cses1195\"){int m;cin>>m;vector<DiscountFlight>e(m);for(auto&[a,b,w]:e){cin>>a>>b>>w;--a;--b;}cout<<half_price_flight(n,e,0,n-1).value().first<<\"\
    \\n\";}\n    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/AlternatingSuccessorJumps.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/DescendingViewJumps.hpp
  - daily/algorithm/SparseExpressManhattanTrip.hpp
  - daily/algorithm/ParityReturnRoomVisits.hpp
  - daily/algorithm/HalfPriceFlightTicket.hpp
  - daily/graph/ShortestPath.hpp
  - daily/algorithm/CircularEntrancePlacement.hpp
  - daily/algorithm/IntersectingPastureTrails.hpp
  - daily/algorithm/ClockTreeStarts.hpp
  - daily/algorithm/FixedRadiusPlanarSteps.hpp
  - daily/algorithm/MixedSlowdownCheckpoints.hpp
  - daily/math/Rational64.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_07.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_07.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_07.cpp
- /library/tests/sequence_transport/official2_07.cpp.html
title: tests/sequence_transport/official2_07.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ConvoyEntryBlackoutJourney.hpp
    title: "\u4ED6\u7D4C\u8DEF\u306E\u8FBA\u901A\u904E\u6642\u9593\u5E2F\u306B\u9032\
      \u5165\u7981\u6B62\u3068\u306A\u308B\u6700\u65E9\u5230\u9054\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/CurvedHighwayLaneDistance.hpp
    title: "\u533A\u9593\u3054\u3068\u306E\u79FB\u52D5\u8CBB\u7528\u3068\u72B6\u614B\
      \u9077\u79FB\u5236\u7D04\u306B\u3088\u308B\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/FullyBookedDailyFlights.hpp
    title: "\u6642\u523B\u5225\u9802\u70B9\u6D41\u5165\u91CF\u3068\u5BB9\u91CF\u4ED8\
      \u304D\u8FBA\u306E\u4E00\u65E5\u4E00\u9077\u79FB\u306B\u3088\u308B\u5168\u8FBA\
      \u98FD\u548C\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
    title: "\u534A\u9806\u5E8F\u5236\u7D04\u4E0B\u306E\u5404\u8981\u7D20\u306E\u53EF\
      \u80FD\u9806\u4F4D\u533A\u9593\u3068\u9806\u4F4D\u95BE\u5024\u306E\u78BA\u5B9A\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/InheritanceAndMemberRelations.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u63A8\u79FB\u7684\u95A2\u4FC2\u306E\u7D14\u7C8B\
      \u5230\u9054\u3068\u7B2C\u4E8C\u7A2E\u3092\u542B\u3080\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/OneUnforcedMoveTerminals.hpp
    title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306B\u4E00\u5EA6\u3060\u3051\u8FFD\u52A0\
      \u8FBA\u306E\u5229\u7528\u3092\u8A31\u3059\u5230\u9054\u7D42\u7AEF\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/PartnerLossDepartureWaves.hpp
    title: "\u524A\u9664\u6E08\u307F\u96A3\u63A5\u9802\u70B9\u6570\u304C\u521D\u671F\
      \u6B21\u6570\u306E\u534A\u5206\u4EE5\u4E0A\u3068\u306A\u308B\u540C\u6642\u524A\
      \u9664\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
    title: "\u518D\u8A2A\u9593\u9694\u5236\u7D04\u4ED8\u304D\u5404\u6642\u523B\u4E00\
      \u6307\u5B9A\u70B9\u8A2A\u554F\u306E\u6700\u5927\u5F80\u5FA9\u8DDD\u96E2\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SwitchableSquareBranchSupply.hpp
    title: "\u8FBA\u6BD4\u7387\u3068\u4EFB\u610F\u4E8C\u4E57\u5909\u63DB\u306B\u3088\
      \u308B\u5168\u8449\u9700\u8981\u9054\u6210\u306E\u6700\u5C0F\u6839\u5024"
  - icon: ':warning:'
    path: daily/algorithm/TerminalOnlyStationNetwork.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u3092\u8449\u306B\u5236\u9650\u3059\u308B\u6700\
      \u5C0F\u5168\u57DF\u6728"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
  bundledCode: "#line 2 \"daily/algorithm/ConvoyEntryBlackoutJourney.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConvoyEntryBlackoutJourney.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ConvoyEntryBlackoutJourney.hpp\"\
    \n#include <queue>\n#include <optional>\n#include <functional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ConvoyEntryBlackoutJourney {\n    struct Road{int\
    \ u,v;std::uint32_t minutes;};\n    static std::optional<std::uint64_t> elapsed(int\
    \ n,const std::vector<Road>& roads,const std::vector<int>& convoy,\n         \
    \                                        int s,int t,std::uint32_t start){\n \
    \       using transport_detail::check;using U=std::uint64_t;auto legal=[n](int\
    \ u){return 0<=u&&u<n;};check(legal(s)&&legal(t));\n        int m=transport_detail::size(roads.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for(int i=0;i<m;++i){auto [u,v,w]=roads[i];check(legal(u)&&legal(v)&&u!=v&&w);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \        const U inf=std::numeric_limits<U>::max();std::vector<U> began(m,inf),d(n,inf);U\
    \ clock=0;\n        int a=-1,b=-1;\n        for(int id:convoy){check(id>=0&&id<m&&began[id]==inf);auto\
    \ [u,v,w]=roads[id];\n            if(a<0){a=u;b=v;}else{int nexta=-1,nextb=-1;\n\
    \                if(a==u||b==u)nexta=v;\n                if(a==v||b==v)nextb=u;\n\
    \                check(nexta>=0||nextb>=0);a=nexta>=0?nexta:nextb;b=nextb>=0?nextb:a;}\n\
    \            began[id]=clock;clock+=w;\n        }\n        using Item=std::pair<U,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n        d[s]=start;q.emplace(start,s);\n        while(!q.empty()){auto [time,u]=q.top();q.pop();if(time!=d[u])continue;if(u==t)return\
    \ time-start;\n            for(auto [v,id]:g[u]){U w=roads[id].minutes,x=time;\n\
    \                if(began[id]<=x && x-began[id]<w)x=began[id]+w;\n           \
    \     if(w<=inf-x&&x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}\n            }}\n  \
    \      return std::nullopt;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/OneUnforcedMoveTerminals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnforcedMoveTerminals.hpp.html\n\
    #line 4 \"daily/algorithm/OneUnforcedMoveTerminals.hpp\"\n#include <array>\n#line\
    \ 6 \"daily/algorithm/OneUnforcedMoveTerminals.hpp\"\n\nnamespace eez::daily {\n\
    struct OneUnforcedMoveTerminals {\n    static std::vector<int> possible(const\
    \ std::vector<int>& next,const std::vector<std::pair<int,int>>& extra,int s){\n\
    \        int n=transport_detail::size(next.size());auto legal=[n](int v){return\
    \ 0<=v&&v<n;};\n        transport_detail::check(legal(s));for(int v:next)transport_detail::check(v==-1||legal(v));\n\
    \        std::vector<std::vector<int>> g(n);for(auto [a,b]:extra){transport_detail::check(legal(a)&&legal(b));g[a].push_back(b);}\n\
    \        std::vector<std::array<bool,2>> seen(n);std::vector<std::pair<int,int>>\
    \ q;\n        auto put=[&](int v,int u){if(!seen[v][u]){seen[v][u]=true;q.emplace_back(v,u);}};put(s,0);\n\
    \        for(std::size_t i=0;i<q.size();++i){auto [v,u]=q[i];if(next[v]>=0)put(next[v],u);if(!u)for(int\
    \ w:g[v])put(w,1);}\n        std::vector<int> out;for(int v=0;v<n;++v)if(next[v]<0&&(seen[v][0]||seen[v][1]))out.push_back(v);return\
    \ out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SwitchableSquareBranchSupply.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchableSquareBranchSupply.hpp.html\n\
    #line 4 \"daily/algorithm/SwitchableSquareBranchSupply.hpp\"\n#include <cmath>\n\
    \nnamespace eez::daily {\nstruct SwitchableSquareBranchSupply {\n    static long\
    \ double required(const std::vector<int>& p,const std::vector<int>& percent,const\
    \ std::vector<int>& square,\n                                const std::vector<long\
    \ double>& demand){\n        transport_detail::Tree t(p);using transport_detail::check;check(percent.size()==p.size()&&square.size()==p.size()&&demand.size()==p.size());\n\
    \        auto need=demand;for(auto y:need)check(std::isfinite(y)&&y>=0);\n   \
    \     for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;int sum=0;\n\
    \            for(int u:t.child[v]){check(percent[u]>=1&&percent[u]<=100&&(square[u]==0||square[u]==1));sum+=percent[u];check(sum<=100);\n\
    \                long double x=need[u];if(square[u])x=std::min(x,std::sqrt(x));need[v]=std::max(need[v],x/(percent[u]/100.L));}\n\
    \            if(!t.child[v].empty())check(sum==100);\n            if(!std::isfinite(need[v]))throw\
    \ std::overflow_error(\"supply outside floating range\");\n        }\n       \
    \ return need[t.root];\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PartnerLossDepartureWaves.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerLossDepartureWaves.hpp.html\n\
    #line 5 \"daily/algorithm/PartnerLossDepartureWaves.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PartnerLossDepartureWaves {\n    static std::vector<int> rounds(int\
    \ n,const std::vector<std::pair<int,int>>& links,const std::vector<int>& seeds){\n\
    \        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n        auto legal=[n](int u){return u>=0&&u<n;};for(auto[u,v]:links){check(legal(u)&&legal(v)&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        for(auto& e:g){std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());}\n\
    \        std::vector<int> time(n,-1),q;std::vector<std::size_t> gone(n);\n   \
    \     for(int s:seeds){check(legal(s));if(time[s]<0){time[s]=0;q.push_back(s);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(time[v]<0&&++gone[v]>=(g[v].size()+1)/2){time[v]=time[u]+1;q.push_back(v);}}\n\
    \        return time;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CurvedHighwayLaneDistance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CurvedHighwayLaneDistance.hpp.html\n\
    #line 4 \"daily/algorithm/CurvedHighwayLaneDistance.hpp\"\n#include <deque>\n\
    #line 7 \"daily/algorithm/CurvedHighwayLaneDistance.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CurvedHighwayLaneDistance {\n    struct Curve{int stretch,slope;};\n\
    \    static std::optional<std::int64_t> minimum(int m,const std::vector<int>&\
    \ length,const std::vector<Curve>& curve,\n                                  \
    \             int k,int r,int first,int last){\n        using transport_detail::check;using\
    \ I=std::int64_t;const I inf=std::numeric_limits<I>::max()/4;\n        int n=transport_detail::size(length.size());check(n>0&&n<=100000&&m>0&&m<=100000&&first>=0&&first<m&&last>=0&&last<m);\n\
    \        check(curve.size()+1==length.size()&&k>0&&k<=1000000&&r>=0&&r<=1000000);\n\
    \        std::vector<I> dp(m,inf),next(m);dp[first]=0;\n        for(int h=0;h<n;++h){int\
    \ len=length[h];check(len>=0&&len<=1000000);int reach=std::min(len/k,m-1);\n \
    \           std::fill(next.begin(),next.end(),inf);\n            for(int sign:{1,-1}){std::deque<std::pair<int,I>>\
    \ q;\n                for(int i=0;i<m;++i){int v=sign==1?i:m-1-i;while(!q.empty()&&q.front().first<i-reach)q.pop_front();\n\
    \                    if(dp[v]!=inf){I x=dp[v]-I(r)*i;while(!q.empty()&&q.back().second>=x)q.pop_back();q.emplace_back(i,x);}\n\
    \                    if(!q.empty())next[v]=std::min(next[v],q.front().second+I(r)*i+len);\n\
    \                }}\n            if(h+1<n){auto [s,c]=curve[h];check(s>=-1000000&&s<=1000000&&c>=-1000000&&c<=1000000);\n\
    \                for(int v=0;v<m;++v){I price=s+I(c)*(v+1);check(price>=0);if(next[v]!=inf)next[v]+=price;}}\n\
    \            dp.swap(next);\n        }\n        if(dp[last]==inf)return std::nullopt;\n\
    \        return dp[last];\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FullyBookedDailyFlights.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FullyBookedDailyFlights.hpp.html\n\
    #line 5 \"daily/algorithm/FullyBookedDailyFlights.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FullyBookedDailyFlights {\n    struct Flight{int day,from,to;std::uint32_t\
    \ seats;};struct Shortage{int day,airport;std::uint64_t missing;};\n    static\
    \ std::optional<Shortage> shortage(const std::vector<std::vector<std::uint32_t>>&\
    \ customers,const std::vector<Flight>& flights){\n        using transport_detail::check;using\
    \ U=std::uint64_t;int d=transport_detail::size(customers.size());int n=d?transport_detail::size(customers[0].size()):0;\n\
    \        for(auto& row:customers)check(row.size()==std::size_t(n));\n        std::vector<std::vector<Flight>>\
    \ days(d);for(auto f:flights){check(f.day>=0&&f.day<d&&f.from>=0&&f.from<n&&f.to>=0&&f.to<n&&f.from!=f.to);days[f.day].push_back(f);}\n\
    \        std::vector<U> stock(n),out(n),in(n);\n        for(int a=0;a<d;++a){std::fill(out.begin(),out.end(),0);std::fill(in.begin(),in.end(),0);\n\
    \            for(auto f:days[a]){out[f.from]=transport_detail::add(out[f.from],f.seats);in[f.to]=transport_detail::add(in[f.to],f.seats);}\n\
    \            for(int v=0;v<n;++v){stock[v]=transport_detail::add(stock[v],customers[a][v]);if(stock[v]<out[v])return\
    \ Shortage{a,v,out[v]-stock[v]};\n                stock[v]=transport_detail::add(stock[v]-out[v],in[v]);}}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/InheritanceAndMemberRelations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InheritanceAndMemberRelations.hpp.html\n\
    #line 5 \"daily/algorithm/InheritanceAndMemberRelations.hpp\"\n\nnamespace eez::daily\
    \ {\nclass InheritanceAndMemberRelations {\n    std::vector<std::vector<unsigned\
    \ char>> mask;\n    bool query(int a,int b,int bit)const {return (mask.at(a).at(b)&bit)!=0;}\n\
    public:\n    struct Edge{int from,to;bool member;};\n    InheritanceAndMemberRelations(int\
    \ n,const std::vector<Edge>& e){\n        using transport_detail::check;check(n>=0);mask.assign(n,std::vector<unsigned\
    \ char>(n));std::vector<std::vector<std::pair<int,int>>> g(n);\n        for(auto[u,v,h]:e){check(u>=0&&v>=0&&u<n&&v<n);g[u].emplace_back(v,h);}\n\
    \        for(int s=0;s<n;++s){std::vector<std::pair<int,int>> q{{s,0}};mask[s][s]=1;\n\
    \            for(std::size_t i=0;i<q.size();++i){auto[u,k]=q[i];for(auto[v,h]:g[u]){int\
    \ j=k|h,bit=1<<j;\n                if(!(mask[s][v]&bit)){mask[s][v]|=static_cast<unsigned\
    \ char>(bit);q.emplace_back(v,j);}}}}\n    }\n    bool is_a(int a,int b)const{return\
    \ query(a,b,1);}\n    bool has_a(int a,int b)const{return query(a,b,2);}\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/RegrowingCropsDailyReturnRadius.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp.html\n\
    #line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 14 \"daily/graph/ShortestPath.hpp\"\
    \n\nnamespace eez::daily {\nstruct WeightedArc { int to; std::int64_t cost; };\n\
    using WeightedDigraph = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths\
    \ {\n    std::vector<std::optional<std::int64_t>> dist;\n    std::vector<int>\
    \ parent; // -1 at sources and unreachable vertices\n    std::vector<int> path(int\
    \ to) const {\n        if (!dist.at(to)) return {};\n        std::vector<int>\
    \ vs;\n        for (int v = to; v != -1; v = parent[v]) vs.push_back(v);\n   \
    \     std::reverse(vs.begin(), vs.end()); return vs;\n    }\n};\n\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& sources)\
    \ {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n\
    \    std::queue<int> q;\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s]\
    \ = 0; q.push(s); }\n    while (!q.empty()) {\n        int v = q.front(); q.pop();\n\
    \        for (int u : g[v]) if (!r.dist.at(u)) {\n            r.dist[u] = *r.dist[v]+1;\
    \ r.parent[u] = v; q.push(u);\n        }\n    }\n    return r;\n}\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, int source) {\n    return bfs(g,\
    \ std::vector<int>{source});\n}\n\nnamespace shortest_path_detail {\nusing Item\
    \ = std::pair<std::int64_t,int>;\ntemplate<class Push, class Pop, class Empty>\n\
    ShortestPaths search(const WeightedDigraph& g, const std::vector<int>& sources,\n\
    \                     bool binary, Push push, Pop pop, Empty empty) {\n    ShortestPaths\
    \ r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n    for (int s :\
    \ sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s}, 0); }\n    while\
    \ (!empty()) {\n        auto [d,v] = pop();\n        if (d != *r.dist[v]) continue;\n\
    \        for (auto [w,c] : g[v]) {\n            auto& best = r.dist.at(w);\n \
    \           if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"edge\
    \ cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() - d)\
    \ continue;\n            if (!best || d+c < *best) {\n                best = d+c;\
    \ r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n    }\n\
    \    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/RegrowingCropsDailyReturnRadius.hpp\"\
    \n\nnamespace eez::daily {\nstruct RegrowingCropsDailyReturnRadius {\n    struct\
    \ Road{int a,b;std::uint32_t length;};\n    static std::optional<std::uint64_t>\
    \ minimum(int n,const std::vector<Road>& roads,int home,const std::vector<int>&\
    \ crops,\n                                                 std::uint32_t k,std::uint32_t\
    \ days){\n        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};check(legal(home)&&k>0);\n\
    \        WeightedDigraph g(n);for(auto[a,b,w]:roads){check(legal(a)&&legal(b));g[a].push_back({b,w});g[b].push_back({a,w});}\n\
    \        std::vector<bool> seen(n);for(int v:crops){check(legal(v)&&!seen[v]);seen[v]=true;}\n\
    \        if(!days)return 0;\n        auto d=dijkstra(g,home);std::vector<std::uint64_t>\
    \ dist;for(int v:crops)if(d.dist[v])dist.push_back(*d.dist[v]);\n        auto\
    \ want=std::min(k,days);if(dist.size()<want)return std::nullopt;\n        std::sort(dist.begin(),dist.end());return\
    \ 2*dist[want-1];\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp.html\n\
    #line 5 \"daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct GuaranteedPrecedencePromotionQuotas {\n    struct Result{std::vector<int>\
    \ earliest,latest,certain,impossible;};\n    static Result analyze(int n,const\
    \ std::vector<std::pair<int,int>>& rules){\n        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto[u,v]:rules){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].push_back(v);}\n\
    \        Result r{std::vector<int>(n,1),std::vector<int>(n,n),std::vector<int>(std::size_t(n)+1),std::vector<int>(std::size_t(n)+1)};\n\
    \        std::vector<int> seen(n,-1);\n        for(int s=0;s<n;++s){std::vector<int>\
    \ q{s};seen[s]=s;\n            for(std::size_t j=0;j<q.size();++j)for(int v:g[q[j]]){check(v!=s);if(seen[v]!=s){seen[v]=s;++r.earliest[v];--r.latest[s];q.push_back(v);}}}\n\
    \        for(int v=0;v<n;++v){++r.certain[r.latest[v]];++r.impossible[r.earliest[v]];}\n\
    \        int possible=0;for(std::size_t k=0;k<=std::size_t(n);++k){if(k)r.certain[k]+=r.certain[k-1];possible+=r.impossible[k];r.impossible[k]=n-possible;}\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TerminalOnlyStationNetwork.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TerminalOnlyStationNetwork.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/TerminalOnlyStationNetwork.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct TerminalOnlyStationNetwork\
    \ {\n    struct Link{int a,b;std::uint32_t cost;};struct Result{std::uint64_t\
    \ cost;std::vector<int> edges;};\n    static std::optional<Result> minimum(const\
    \ std::vector<int>& leaf,const std::vector<Link>& links){\n        int n=transport_detail::size(leaf.size()),m=transport_detail::size(links.size());transport_detail::bits(leaf);\n\
    \        auto legal=[n](int v){return v>=0&&v<n;};for(auto e:links)transport_detail::check(legal(e.a)&&legal(e.b)&&e.a!=e.b);\n\
    \        Result r{0,{}};if(n<=1)return r;\n        std::vector<int> order(m);std::iota(order.begin(),order.end(),0);\n\
    \        std::stable_sort(order.begin(),order.end(),[&](int a,int b){return links[a].cost<links[b].cost;});\n\
    \        UnionFind uf(n);std::vector<bool> used(n);\n        auto take=[&](int\
    \ i){r.edges.push_back(i);r.cost+=links[i].cost;};\n        if(n==2){if(order.empty())return\
    \ std::nullopt;take(order.front());return r;}\n        for(int i:order){auto[a,b,w]=links[i];(void)w;\n\
    \            if(!leaf[a]&&!leaf[b]){if(uf.merge(a,b))take(i);}\n            else\
    \ if(leaf[a]!=leaf[b]){int l=leaf[a]?a:b;if(!used[l]){used[l]=true;take(i);}}}\n\
    \        if(r.edges.size()!=std::size_t(n-1))return std::nullopt;\n        return\
    \ r;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_42.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#line 14 \"tests/sequence_transport/batch2_42.cpp\"\
    \n#include <random>\n#include <bit>\nusing namespace std;using namespace eez::daily;\n\
    int checks=0;void ck(bool x){++checks;assert(x);}mt19937 rng(72198);int R(int\
    \ n){return int(rng()%n);}\nvoid convoy(){using A=ConvoyEntryBlackoutJourney;for(int\
    \ tr=0;tr<420;tr++){\n    int n=2+R(6),s=R(n),t=R(n),start=R(10);vector<A::Road>e;vector<vector<pair<int,int>>>g(n);vector<int>convoy;vector<pair<int,int>>\
    \ blocked;\n    for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(i==j+1||R(4)==0){int\
    \ id=int(e.size()),w=1+R(5);g[i].emplace_back(j,id);g[j].emplace_back(i,id);e.push_back({i,j,unsigned(w)});blocked.emplace_back(-1,-1);}\n\
    \    int cur=R(n),time=0;for(int j=R(n+1);j--;){vector<pair<int,int>>opts;for(auto\
    \ [v,i]:g[cur])if(blocked[i].first<0)opts.emplace_back(v,i);if(opts.empty())break;auto[v,i]=opts[R(int(opts.size()))];convoy.push_back(i);blocked[i]={time,time+e[i].minutes};time=blocked[i].second;cur=v;}\n\
    \    int cap=start+time+5*n;vector<vector<bool>> at(cap+1,vector<bool>(n));at[start][s]=true;int\
    \ want=-1;\n    for(int tm=start;tm<=cap;tm++){if(at[tm][t]){want=tm-start;break;}for(int\
    \ v=0;v<n;v++)if(at[tm][v]){if(tm<cap)at[tm+1][v]=true;for(auto[u,i]:g[v]){auto[a,b]=blocked[i];int\
    \ end=tm+int(e[i].minutes);if((tm<a||tm>=b)&&end<=cap)at[end][u]=true;}}}\n  \
    \  auto z=A::elapsed(n,e,convoy,s,t,start);ck(z&&int(*z)==want);}}\nvoid robot(){for(int\
    \ tr=0;tr<650;tr++){int n=1+R(9),s=R(n);vector<int>nx(n);for(int& x:nx)x=R(n+1)-1;vector<pair<int,int>>\
    \ e;for(int j=R(20);j--;)e.emplace_back(R(n),R(n));\n    vector<bool>ans(n);auto\
    \ follow=[&](int start){vector<int>a;vector<bool>seen(n);for(int x=start;x>=0&&!seen[x];x=nx[x]){seen[x]=true;a.push_back(x);}return\
    \ a;};\n    auto main=follow(s);if(nx[main.back()]<0)ans[main.back()]=true;for(auto[u,v]:e)if(find(main.begin(),main.end(),u)!=main.end()){auto\
    \ b=follow(v);if(nx[b.back()]<0)ans[b.back()]=true;}\n    vector<int>want;for(int\
    \ i=0;i<n;i++)if(ans[i])want.push_back(i);ck(OneUnforcedMoveTerminals::possible(nx,e,s)==want);}}\n\
    void pipes(){for(int tr=0;tr<400;tr++){int n=1+R(8);vector<int>p(n,-1),pct(n),sq(n);vector<long\
    \ double>dem(n);vector<vector<int>>ch(n);for(int i=1;i<n;i++){p[i]=R(i);ch[p[i]].push_back(i);sq[i]=R(2);}\n\
    \    for(int i=0;i<n;i++){if(ch[i].empty()){dem[i]=R(16)/3.L;continue;}int left=100;for(size_t\
    \ j=0;j<ch[i].size();j++){int v=ch[i][j];int take=j+1==ch[i].size()?left:1+R(left-int(ch[i].size()-j-1));pct[v]=take;left-=take;}}\n\
    \    auto valid=[&](long double x){vector<long double>a(n);a[0]=x;for(int i=0;i<n;i++){if(a[i]<dem[i])return\
    \ false;for(int u:ch[i]){long double y=a[i]*pct[u]/100;a[u]=sq[u]?max(y,y*y):y;}}return\
    \ true;};\n    long double lo=0,hi=1;while(!valid(hi))hi*=2;for(int i=0;i<100;i++){long\
    \ double mid=(lo+hi)/2;if(valid(mid))hi=mid;else lo=mid;}auto got=SwitchableSquareBranchSupply::required(p,pct,sq,dem);ck(abs(hi-got)<1e-10L*(1+hi));}}\n\
    void waves(){for(int tr=0;tr<600;tr++){int n=1+R(12);vector<pair<int,int>>e;vector<vector<int>>g(n);for(int\
    \ i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}\n\
    \    vector<int>seeds,time(n,-1);for(int i=0;i<n;i++)if(R(5)==0){seeds.push_back(i);time[i]=0;}\n\
    \    for(int r=1;r<=n;r++){auto old=time;for(int v=0;v<n;v++)if(old[v]<0&&!g[v].empty()){int\
    \ k=0;for(int u:g[v])k+=old[u]>=0;if(2*k>=int(g[v].size()))time[v]=r;}}\n    ck(PartnerLossDepartureWaves::rounds(n,e,seeds)==time);}}\n\
    void lanes(){using A=CurvedHighwayLaneDistance;for(int tr=0;tr<650;tr++){int n=1+R(6),m=1+R(5),k=1+R(4),r=R(5),s=R(m),t=R(m);vector<int>l(n);for(int&x:l)x=R(9);vector<A::Curve>\
    \ c(n-1);for(auto&[x,y]:c){y=R(9)-4;x=1+max(0,-m*y)+R(5);}\n    int best=1000000;auto\
    \ go=[&](auto&&self,int i,int v,int cost)->void{if(i==n){if(v==t)best=min(best,cost);return;}for(int\
    \ u=0;u<m;u++)if(k*abs(v-u)<=l[i])self(self,i+1,u,cost+l[i]+r*abs(v-u)+(i+1<n?c[i].stretch+c[i].slope*(u+1):0));};\n\
    \    go(go,0,s,0);auto z=A::minimum(m,l,c,k,r,s,t);ck(z?*z==best:best==1000000);}}\n\
    void airline(){using A=FullyBookedDailyFlights;for(int tr=0;tr<450;tr++){int n=2+R(2),d=1+R(3);vector<vector<uint32_t>>c(d,vector<uint32_t>(n));vector<A::Flight>f;for(auto&\
    \ row:c)for(auto&x:row)x=R(2);\n    for(int h=0;h<d;h++)for(int u=0;u<n;u++)for(int\
    \ v=0;v<n;v++)if(u!=v&&R(5)==0)f.push_back({h,u,v,1});\n    auto plan=[&](auto&&self,int\
    \ day,vector<int>loc)->bool{if(day==d)return true;for(int v=0;v<n;v++)for(unsigned\
    \ j=0;j<c[day][v];j++)loc.push_back(v);vector<A::Flight> work;for(auto e:f)if(e.day==day)work.push_back(e);\n\
    \        auto assign=[&](auto&&rec,size_t k,unsigned used,vector<int>out)->bool{if(k==work.size())return\
    \ self(self,day+1,out);\n            for(size_t i=0;i<loc.size();i++)if(!(used>>i&1)&&loc[i]==work[k].from){auto\
    \ b=out;b[i]=work[k].to;if(rec(rec,k+1,used|(1u<<i),b))return true;}\n       \
    \     return false;};return assign(assign,0,0,loc);};\n    ck(bool(A::shortage(c,f))!=plan(plan,0,{}));}}\n\
    void relations(){using A=InheritanceAndMemberRelations;for(int tr=0;tr<400;tr++){int\
    \ n=1+R(7);vector<A::Edge>e;vector<vector<bool>> pure(n,vector<bool>(n)),has=pure;for(int\
    \ i=0;i<n;++i)pure[i][i]=true;\n        for(int k=R(15);k--;){int u=R(n),v=R(n),h=R(2);e.push_back({u,v,h!=0});(h?has:pure)[u][v]=true;}bool\
    \ changed=true;\n        while(changed){changed=false;for(int i=0;i<n;i++)for(int\
    \ j=0;j<n;j++)for(int k=0;k<n;k++){if(!pure[i][k]&&pure[i][j]&&pure[j][k]){pure[i][k]=true;changed=true;}\n\
    \            if(!has[i][k]&&((has[i][j]&&(pure[j][k]||has[j][k]))||(pure[i][j]&&has[j][k]))){has[i][k]=true;changed=true;}}}\n\
    \        A a(n,e);for(int i=0;i<n;i++)for(int j=0;j<n;j++){ck(a.is_a(i,j)==pure[i][j]);ck(a.has_a(i,j)==has[i][j]);}}}\n\
    void fruits(){using A=RegrowingCropsDailyReturnRadius;for(int tr=0;tr<360;tr++){int\
    \ n=1+R(6),s=R(n),k=1+R(4),days=R(6);vector<int> crops;vector<A::Road> e;vector<vector<int>>dist(n,vector<int>(n,10000));\n\
    \    for(int i=0;i<n;i++){dist[i][i]=0;if(R(2))crops.push_back(i);for(int j=0;j<i;j++)if(R(2)){int\
    \ w=1+R(9);e.push_back({i,j,unsigned(w)});dist[i][j]=dist[j][i]=w;}}\n    for(int\
    \ z=0;z<n;z++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)dist[i][j]=min(dist[i][j],dist[i][z]+dist[z][j]);\n\
    \    vector<int>next(n);int best=30000;auto dfs=[&](auto&&self,int h,int mx)->void{if(h==days){best=min(best,mx);return;}for(int\
    \ v:crops)if(next[v]<=h&&dist[s][v]<10000){int back=next[v];next[v]=h+k;self(self,h+1,max(mx,2*dist[s][v]));next[v]=back;}};\n\
    \    dfs(dfs,0,0);auto z=A::minimum(n,e,s,crops,k,days);ck(z?int(*z)==best:best==30000);}}\n\
    void promotion(){for(int tr=0;tr<180;tr++){int n=1+R(7);vector<pair<int,int>>e;for(int\
    \ i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0)e.emplace_back(j,i);\n    auto z=GuaranteedPrecedencePromotionQuotas::analyze(n,e);vector<int>\
    \ pos(n),lo(n,n+1),hi(n,-1);iota(pos.begin(),pos.end(),1);\n    do{bool ok=true;for(auto[a,b]:e)if(pos[a]>=pos[b])ok=false;if(ok)for(int\
    \ v=0;v<n;++v){lo[v]=min(lo[v],pos[v]);hi[v]=max(hi[v],pos[v]);}}while(next_permutation(pos.begin(),pos.end()));\n\
    \    ck(z.earliest==lo&&z.latest==hi);for(int k=0;k<=n;k++){int a=0,b=0;for(int\
    \ x:hi)a+=x<=k;for(int x:lo)b+=x>k;ck(a==z.certain[k]&&b==z.impossible[k]);}}}\n\
    void network(){using A=TerminalOnlyStationNetwork;for(int tr=0;tr<550;tr++){int\
    \ n=1+R(6);vector<int>leaf(n);for(int&v:leaf)v=R(2);vector<A::Link>e;for(int i=0;i<n;i++)for(int\
    \ j=0;j<i;j++)if(R(2))e.push_back({i,j,unsigned(R(12))});\n    auto price=[&](const\
    \ vector<int>& ids){UnionFind uf(n);int cost=0;vector<int>d(n);for(int id:ids){auto[u,v,c]=e.at(id);if(!uf.merge(u,v))return\
    \ 10000;++d[u];++d[v];cost+=c;}\n        for(int i=0;i<n;i++)if(leaf[i]&&d[i]>1)return\
    \ 10000;\n        return uf.component_count()==1?cost:10000;};\n    int best=10000;for(unsigned\
    \ mask=0;mask<(1u<<e.size());mask++)if(popcount(mask)==n-1){vector<int>list;for(size_t\
    \ i=0;i<e.size();i++)if(mask>>i&1)list.push_back(int(i));best=min(best,price(list));}\n\
    \    auto z=A::minimum(leaf,e);ck(z?int(z->cost)==best&&price(z->edges)==best:best==10000);}}\n\
    int main(){convoy();robot();pipes();waves();lanes();airline();relations();fruits();promotion();network();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/ConvoyEntryBlackoutJourney.hpp\"\n#include \"\
    daily/algorithm/OneUnforcedMoveTerminals.hpp\"\n#include \"daily/algorithm/SwitchableSquareBranchSupply.hpp\"\
    \n#include \"daily/algorithm/PartnerLossDepartureWaves.hpp\"\n#include \"daily/algorithm/CurvedHighwayLaneDistance.hpp\"\
    \n#include \"daily/algorithm/FullyBookedDailyFlights.hpp\"\n#include \"daily/algorithm/InheritanceAndMemberRelations.hpp\"\
    \n#include \"daily/algorithm/RegrowingCropsDailyReturnRadius.hpp\"\n#include \"\
    daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp\"\n#include \"daily/algorithm/TerminalOnlyStationNetwork.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <bit>\nusing namespace std;using namespace eez::daily;\nint checks=0;void\
    \ ck(bool x){++checks;assert(x);}mt19937 rng(72198);int R(int n){return int(rng()%n);}\n\
    void convoy(){using A=ConvoyEntryBlackoutJourney;for(int tr=0;tr<420;tr++){\n\
    \    int n=2+R(6),s=R(n),t=R(n),start=R(10);vector<A::Road>e;vector<vector<pair<int,int>>>g(n);vector<int>convoy;vector<pair<int,int>>\
    \ blocked;\n    for(int i=0;i<n;i++)for(int j=0;j<i;j++)if(i==j+1||R(4)==0){int\
    \ id=int(e.size()),w=1+R(5);g[i].emplace_back(j,id);g[j].emplace_back(i,id);e.push_back({i,j,unsigned(w)});blocked.emplace_back(-1,-1);}\n\
    \    int cur=R(n),time=0;for(int j=R(n+1);j--;){vector<pair<int,int>>opts;for(auto\
    \ [v,i]:g[cur])if(blocked[i].first<0)opts.emplace_back(v,i);if(opts.empty())break;auto[v,i]=opts[R(int(opts.size()))];convoy.push_back(i);blocked[i]={time,time+e[i].minutes};time=blocked[i].second;cur=v;}\n\
    \    int cap=start+time+5*n;vector<vector<bool>> at(cap+1,vector<bool>(n));at[start][s]=true;int\
    \ want=-1;\n    for(int tm=start;tm<=cap;tm++){if(at[tm][t]){want=tm-start;break;}for(int\
    \ v=0;v<n;v++)if(at[tm][v]){if(tm<cap)at[tm+1][v]=true;for(auto[u,i]:g[v]){auto[a,b]=blocked[i];int\
    \ end=tm+int(e[i].minutes);if((tm<a||tm>=b)&&end<=cap)at[end][u]=true;}}}\n  \
    \  auto z=A::elapsed(n,e,convoy,s,t,start);ck(z&&int(*z)==want);}}\nvoid robot(){for(int\
    \ tr=0;tr<650;tr++){int n=1+R(9),s=R(n);vector<int>nx(n);for(int& x:nx)x=R(n+1)-1;vector<pair<int,int>>\
    \ e;for(int j=R(20);j--;)e.emplace_back(R(n),R(n));\n    vector<bool>ans(n);auto\
    \ follow=[&](int start){vector<int>a;vector<bool>seen(n);for(int x=start;x>=0&&!seen[x];x=nx[x]){seen[x]=true;a.push_back(x);}return\
    \ a;};\n    auto main=follow(s);if(nx[main.back()]<0)ans[main.back()]=true;for(auto[u,v]:e)if(find(main.begin(),main.end(),u)!=main.end()){auto\
    \ b=follow(v);if(nx[b.back()]<0)ans[b.back()]=true;}\n    vector<int>want;for(int\
    \ i=0;i<n;i++)if(ans[i])want.push_back(i);ck(OneUnforcedMoveTerminals::possible(nx,e,s)==want);}}\n\
    void pipes(){for(int tr=0;tr<400;tr++){int n=1+R(8);vector<int>p(n,-1),pct(n),sq(n);vector<long\
    \ double>dem(n);vector<vector<int>>ch(n);for(int i=1;i<n;i++){p[i]=R(i);ch[p[i]].push_back(i);sq[i]=R(2);}\n\
    \    for(int i=0;i<n;i++){if(ch[i].empty()){dem[i]=R(16)/3.L;continue;}int left=100;for(size_t\
    \ j=0;j<ch[i].size();j++){int v=ch[i][j];int take=j+1==ch[i].size()?left:1+R(left-int(ch[i].size()-j-1));pct[v]=take;left-=take;}}\n\
    \    auto valid=[&](long double x){vector<long double>a(n);a[0]=x;for(int i=0;i<n;i++){if(a[i]<dem[i])return\
    \ false;for(int u:ch[i]){long double y=a[i]*pct[u]/100;a[u]=sq[u]?max(y,y*y):y;}}return\
    \ true;};\n    long double lo=0,hi=1;while(!valid(hi))hi*=2;for(int i=0;i<100;i++){long\
    \ double mid=(lo+hi)/2;if(valid(mid))hi=mid;else lo=mid;}auto got=SwitchableSquareBranchSupply::required(p,pct,sq,dem);ck(abs(hi-got)<1e-10L*(1+hi));}}\n\
    void waves(){for(int tr=0;tr<600;tr++){int n=1+R(12);vector<pair<int,int>>e;vector<vector<int>>g(n);for(int\
    \ i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0){e.emplace_back(i,j);g[i].push_back(j);g[j].push_back(i);}\n\
    \    vector<int>seeds,time(n,-1);for(int i=0;i<n;i++)if(R(5)==0){seeds.push_back(i);time[i]=0;}\n\
    \    for(int r=1;r<=n;r++){auto old=time;for(int v=0;v<n;v++)if(old[v]<0&&!g[v].empty()){int\
    \ k=0;for(int u:g[v])k+=old[u]>=0;if(2*k>=int(g[v].size()))time[v]=r;}}\n    ck(PartnerLossDepartureWaves::rounds(n,e,seeds)==time);}}\n\
    void lanes(){using A=CurvedHighwayLaneDistance;for(int tr=0;tr<650;tr++){int n=1+R(6),m=1+R(5),k=1+R(4),r=R(5),s=R(m),t=R(m);vector<int>l(n);for(int&x:l)x=R(9);vector<A::Curve>\
    \ c(n-1);for(auto&[x,y]:c){y=R(9)-4;x=1+max(0,-m*y)+R(5);}\n    int best=1000000;auto\
    \ go=[&](auto&&self,int i,int v,int cost)->void{if(i==n){if(v==t)best=min(best,cost);return;}for(int\
    \ u=0;u<m;u++)if(k*abs(v-u)<=l[i])self(self,i+1,u,cost+l[i]+r*abs(v-u)+(i+1<n?c[i].stretch+c[i].slope*(u+1):0));};\n\
    \    go(go,0,s,0);auto z=A::minimum(m,l,c,k,r,s,t);ck(z?*z==best:best==1000000);}}\n\
    void airline(){using A=FullyBookedDailyFlights;for(int tr=0;tr<450;tr++){int n=2+R(2),d=1+R(3);vector<vector<uint32_t>>c(d,vector<uint32_t>(n));vector<A::Flight>f;for(auto&\
    \ row:c)for(auto&x:row)x=R(2);\n    for(int h=0;h<d;h++)for(int u=0;u<n;u++)for(int\
    \ v=0;v<n;v++)if(u!=v&&R(5)==0)f.push_back({h,u,v,1});\n    auto plan=[&](auto&&self,int\
    \ day,vector<int>loc)->bool{if(day==d)return true;for(int v=0;v<n;v++)for(unsigned\
    \ j=0;j<c[day][v];j++)loc.push_back(v);vector<A::Flight> work;for(auto e:f)if(e.day==day)work.push_back(e);\n\
    \        auto assign=[&](auto&&rec,size_t k,unsigned used,vector<int>out)->bool{if(k==work.size())return\
    \ self(self,day+1,out);\n            for(size_t i=0;i<loc.size();i++)if(!(used>>i&1)&&loc[i]==work[k].from){auto\
    \ b=out;b[i]=work[k].to;if(rec(rec,k+1,used|(1u<<i),b))return true;}\n       \
    \     return false;};return assign(assign,0,0,loc);};\n    ck(bool(A::shortage(c,f))!=plan(plan,0,{}));}}\n\
    void relations(){using A=InheritanceAndMemberRelations;for(int tr=0;tr<400;tr++){int\
    \ n=1+R(7);vector<A::Edge>e;vector<vector<bool>> pure(n,vector<bool>(n)),has=pure;for(int\
    \ i=0;i<n;++i)pure[i][i]=true;\n        for(int k=R(15);k--;){int u=R(n),v=R(n),h=R(2);e.push_back({u,v,h!=0});(h?has:pure)[u][v]=true;}bool\
    \ changed=true;\n        while(changed){changed=false;for(int i=0;i<n;i++)for(int\
    \ j=0;j<n;j++)for(int k=0;k<n;k++){if(!pure[i][k]&&pure[i][j]&&pure[j][k]){pure[i][k]=true;changed=true;}\n\
    \            if(!has[i][k]&&((has[i][j]&&(pure[j][k]||has[j][k]))||(pure[i][j]&&has[j][k]))){has[i][k]=true;changed=true;}}}\n\
    \        A a(n,e);for(int i=0;i<n;i++)for(int j=0;j<n;j++){ck(a.is_a(i,j)==pure[i][j]);ck(a.has_a(i,j)==has[i][j]);}}}\n\
    void fruits(){using A=RegrowingCropsDailyReturnRadius;for(int tr=0;tr<360;tr++){int\
    \ n=1+R(6),s=R(n),k=1+R(4),days=R(6);vector<int> crops;vector<A::Road> e;vector<vector<int>>dist(n,vector<int>(n,10000));\n\
    \    for(int i=0;i<n;i++){dist[i][i]=0;if(R(2))crops.push_back(i);for(int j=0;j<i;j++)if(R(2)){int\
    \ w=1+R(9);e.push_back({i,j,unsigned(w)});dist[i][j]=dist[j][i]=w;}}\n    for(int\
    \ z=0;z<n;z++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)dist[i][j]=min(dist[i][j],dist[i][z]+dist[z][j]);\n\
    \    vector<int>next(n);int best=30000;auto dfs=[&](auto&&self,int h,int mx)->void{if(h==days){best=min(best,mx);return;}for(int\
    \ v:crops)if(next[v]<=h&&dist[s][v]<10000){int back=next[v];next[v]=h+k;self(self,h+1,max(mx,2*dist[s][v]));next[v]=back;}};\n\
    \    dfs(dfs,0,0);auto z=A::minimum(n,e,s,crops,k,days);ck(z?int(*z)==best:best==30000);}}\n\
    void promotion(){for(int tr=0;tr<180;tr++){int n=1+R(7);vector<pair<int,int>>e;for(int\
    \ i=0;i<n;i++)for(int j=0;j<i;j++)if(R(3)==0)e.emplace_back(j,i);\n    auto z=GuaranteedPrecedencePromotionQuotas::analyze(n,e);vector<int>\
    \ pos(n),lo(n,n+1),hi(n,-1);iota(pos.begin(),pos.end(),1);\n    do{bool ok=true;for(auto[a,b]:e)if(pos[a]>=pos[b])ok=false;if(ok)for(int\
    \ v=0;v<n;++v){lo[v]=min(lo[v],pos[v]);hi[v]=max(hi[v],pos[v]);}}while(next_permutation(pos.begin(),pos.end()));\n\
    \    ck(z.earliest==lo&&z.latest==hi);for(int k=0;k<=n;k++){int a=0,b=0;for(int\
    \ x:hi)a+=x<=k;for(int x:lo)b+=x>k;ck(a==z.certain[k]&&b==z.impossible[k]);}}}\n\
    void network(){using A=TerminalOnlyStationNetwork;for(int tr=0;tr<550;tr++){int\
    \ n=1+R(6);vector<int>leaf(n);for(int&v:leaf)v=R(2);vector<A::Link>e;for(int i=0;i<n;i++)for(int\
    \ j=0;j<i;j++)if(R(2))e.push_back({i,j,unsigned(R(12))});\n    auto price=[&](const\
    \ vector<int>& ids){UnionFind uf(n);int cost=0;vector<int>d(n);for(int id:ids){auto[u,v,c]=e.at(id);if(!uf.merge(u,v))return\
    \ 10000;++d[u];++d[v];cost+=c;}\n        for(int i=0;i<n;i++)if(leaf[i]&&d[i]>1)return\
    \ 10000;\n        return uf.component_count()==1?cost:10000;};\n    int best=10000;for(unsigned\
    \ mask=0;mask<(1u<<e.size());mask++)if(popcount(mask)==n-1){vector<int>list;for(size_t\
    \ i=0;i<e.size();i++)if(mask>>i&1)list.push_back(int(i));best=min(best,price(list));}\n\
    \    auto z=A::minimum(leaf,e);ck(z?int(z->cost)==best&&price(z->edges)==best:best==10000);}}\n\
    int main(){convoy();robot();pipes();waves();lanes();airline();relations();fruits();promotion();network();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/ConvoyEntryBlackoutJourney.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/OneUnforcedMoveTerminals.hpp
  - daily/algorithm/SwitchableSquareBranchSupply.hpp
  - daily/algorithm/PartnerLossDepartureWaves.hpp
  - daily/algorithm/CurvedHighwayLaneDistance.hpp
  - daily/algorithm/FullyBookedDailyFlights.hpp
  - daily/algorithm/InheritanceAndMemberRelations.hpp
  - daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
  - daily/graph/ShortestPath.hpp
  - daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
  - daily/algorithm/TerminalOnlyStationNetwork.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_42.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_42.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_42.cpp
- /library/tests/sequence_transport/batch2_42.cpp.html
title: tests/sequence_transport/batch2_42.cpp
---

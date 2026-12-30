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
    \ r;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_42.cpp\"\
    \n#include <iostream>\n#include <iomanip>\n#include <string>\n#include <map>\n\
    using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}string\
    \ S(){string x;cin>>x;return x;}\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;string slug=argv[1];int n=I();\nif(slug==\"george\"){using G=ConvoyEntryBlackoutJourney;int\
    \ m=I(),s=I()-1,t=I()-1,start=I(),k=I();vector<int>v(k),trip;for(int&x:v)x=I()-1;map<pair<int,int>,int>ids;vector<G::Road>e(m);for(int\
    \ j=0;j<m;j++){auto&[u,w,c]=e[j];u=I()-1;w=I()-1;cin>>c;ids[minmax(u,w)]=j;}for(int\
    \ j=1;j<k;j++)trip.push_back(ids.at(minmax(v[j-1],v[j])));cout<<G::elapsed(n,e,trip,s,t,start).value();}\n\
    else if(slug==\"faultyrobot\"){int m=I();vector<int>nx(n,-1);vector<pair<int,int>>e;while(m--){int\
    \ u=I(),v=I()-1;if(u<0)nx[-u-1]=v;else e.emplace_back(u-1,v);}cout<<OneUnforcedMoveTerminals::possible(nx,e,0).size();}\n\
    else if(slug==\"mravi\"){struct Edge{int to,percent,amp;};vector<vector<Edge>>g(n);for(int\
    \ i=1;i<n;i++){int u=I()-1,v=I()-1,x=I(),k=I();g[u].push_back({v,x,k});g[v].push_back({u,x,k});}vector<int>p(n,-1),pct(n),on(n),q{0};for(size_t\
    \ i=0;i<q.size();++i)for(auto[v,x,k]:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];pct[v]=x;on[v]=k;q.push_back(v);}vector<long\
    \ double>a(n);for(auto&x:a)x=max(0,I());cout<<setprecision(15)<<SwitchableSquareBranchSupply::required(p,pct,on,a);}\n\
    else if(slug==\"brexit\"){int m=I(),x=I()-1,s=I()-1;vector<pair<int,int>>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}cout<<(PartnerLossDepartureWaves::rounds(n,e,{s})[x]<0?\"\
    stay\":\"leave\");}\nelse if(slug==\"drivinglanes\"){using A=CurvedHighwayLaneDistance;int\
    \ m=I(),k=I(),r=I();vector<int>l(n);for(int&x:l)cin>>x;vector<A::Curve>c(n-1);for(auto&[s,v]:c)cin>>s>>v;cout<<A::minimum(m,l,c,k,r,0,0).value();}\n\
    else if(slug==\"traveltheskies\"){using A=FullyBookedDailyFlights;int days=I(),m=I();vector<A::Flight>e(m);for(auto&f:e){f.from=I()-1;f.to=I()-1;f.day=I()-1;cin>>f.seats;}vector<vector<uint32_t>>c(days,vector<uint32_t>(n));for(int\
    \ j=0;j<n*days;j++){int a=I()-1,d=I()-1;cin>>c[d][a];}cout<<(A::shortage(c,e)?\"\
    suboptimal\":\"optimal\");}\nelse if(slug==\"isahasa\"){using A=InheritanceAndMemberRelations;int\
    \ q=I();map<string,int>ids;auto put=[&](const string& a){return ids.emplace(a,int(ids.size())).first->second;};auto\
    \ edge=[&](){int a=put(S());bool h=S()==\"has-a\";int b=put(S());return A::Edge{a,b,h};};vector<A::Edge>e(n),ask(q);for(auto&x:e)x=edge();for(auto&x:ask)x=edge();A\
    \ z(int(ids.size()),e);for(int j=0;j<q;j++){auto[a,b,h]=ask[j];cout<<\"Query \"\
    <<j+1<<\": \"<<((h?z.has_a(a,b):z.is_a(a,b))?\"true\":\"false\")<<'\\n';}}\nelse\
    \ if(slug==\"forestfruits\"){using A=RegrowingCropsDailyReturnRadius;int m=I(),h=I(),k=I(),d=I();vector<A::Road>e(m);for(auto&[a,b,w]:e){a=I()-1;b=I()-1;cin>>w;}vector<int>c(h);for(int&v:c)v=I()-1;auto\
    \ r=A::minimum(n,e,0,c,k,d);if(r)cout<<*r;else cout<<-1;}\nelse if(slug==\"promotions\"\
    ){int b=I(),k=I(),m=I();vector<pair<int,int>>e(m);for(auto&[u,v]:e)cin>>u>>v;auto\
    \ z=GuaranteedPrecedencePromotionQuotas::analyze(k,e);cout<<z.certain[n]<<'\\\
    n'<<z.certain[b]<<'\\n'<<z.impossible[b];}\nelse if(slug==\"landline\"){using\
    \ A=TerminalOnlyStationNetwork;int m=I(),l=I();vector<int>leaf(n);while(l--)leaf[I()-1]=1;vector<A::Link>e(m);for(auto&[u,v,c]:e){u=I()-1;v=I()-1;cin>>c;}auto\
    \ z=A::minimum(leaf,e);if(z)cout<<z->cost;else cout<<\"impossible\";}\nelse return\
    \ 3;\n}\n"
  code: '#include "daily/algorithm/ConvoyEntryBlackoutJourney.hpp"

    #include "daily/algorithm/OneUnforcedMoveTerminals.hpp"

    #include "daily/algorithm/SwitchableSquareBranchSupply.hpp"

    #include "daily/algorithm/PartnerLossDepartureWaves.hpp"

    #include "daily/algorithm/CurvedHighwayLaneDistance.hpp"

    #include "daily/algorithm/FullyBookedDailyFlights.hpp"

    #include "daily/algorithm/InheritanceAndMemberRelations.hpp"

    #include "daily/algorithm/RegrowingCropsDailyReturnRadius.hpp"

    #include "daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp"

    #include "daily/algorithm/TerminalOnlyStationNetwork.hpp"

    #include <iostream>

    #include <iomanip>

    #include <string>

    #include <map>

    using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}string
    S(){string x;cin>>x;return x;}

    int main(int argc,char**argv){if(argc!=2)return 2;string slug=argv[1];int n=I();

    if(slug=="george"){using G=ConvoyEntryBlackoutJourney;int m=I(),s=I()-1,t=I()-1,start=I(),k=I();vector<int>v(k),trip;for(int&x:v)x=I()-1;map<pair<int,int>,int>ids;vector<G::Road>e(m);for(int
    j=0;j<m;j++){auto&[u,w,c]=e[j];u=I()-1;w=I()-1;cin>>c;ids[minmax(u,w)]=j;}for(int
    j=1;j<k;j++)trip.push_back(ids.at(minmax(v[j-1],v[j])));cout<<G::elapsed(n,e,trip,s,t,start).value();}

    else if(slug=="faultyrobot"){int m=I();vector<int>nx(n,-1);vector<pair<int,int>>e;while(m--){int
    u=I(),v=I()-1;if(u<0)nx[-u-1]=v;else e.emplace_back(u-1,v);}cout<<OneUnforcedMoveTerminals::possible(nx,e,0).size();}

    else if(slug=="mravi"){struct Edge{int to,percent,amp;};vector<vector<Edge>>g(n);for(int
    i=1;i<n;i++){int u=I()-1,v=I()-1,x=I(),k=I();g[u].push_back({v,x,k});g[v].push_back({u,x,k});}vector<int>p(n,-1),pct(n),on(n),q{0};for(size_t
    i=0;i<q.size();++i)for(auto[v,x,k]:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];pct[v]=x;on[v]=k;q.push_back(v);}vector<long
    double>a(n);for(auto&x:a)x=max(0,I());cout<<setprecision(15)<<SwitchableSquareBranchSupply::required(p,pct,on,a);}

    else if(slug=="brexit"){int m=I(),x=I()-1,s=I()-1;vector<pair<int,int>>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}cout<<(PartnerLossDepartureWaves::rounds(n,e,{s})[x]<0?"stay":"leave");}

    else if(slug=="drivinglanes"){using A=CurvedHighwayLaneDistance;int m=I(),k=I(),r=I();vector<int>l(n);for(int&x:l)cin>>x;vector<A::Curve>c(n-1);for(auto&[s,v]:c)cin>>s>>v;cout<<A::minimum(m,l,c,k,r,0,0).value();}

    else if(slug=="traveltheskies"){using A=FullyBookedDailyFlights;int days=I(),m=I();vector<A::Flight>e(m);for(auto&f:e){f.from=I()-1;f.to=I()-1;f.day=I()-1;cin>>f.seats;}vector<vector<uint32_t>>c(days,vector<uint32_t>(n));for(int
    j=0;j<n*days;j++){int a=I()-1,d=I()-1;cin>>c[d][a];}cout<<(A::shortage(c,e)?"suboptimal":"optimal");}

    else if(slug=="isahasa"){using A=InheritanceAndMemberRelations;int q=I();map<string,int>ids;auto
    put=[&](const string& a){return ids.emplace(a,int(ids.size())).first->second;};auto
    edge=[&](){int a=put(S());bool h=S()=="has-a";int b=put(S());return A::Edge{a,b,h};};vector<A::Edge>e(n),ask(q);for(auto&x:e)x=edge();for(auto&x:ask)x=edge();A
    z(int(ids.size()),e);for(int j=0;j<q;j++){auto[a,b,h]=ask[j];cout<<"Query "<<j+1<<":
    "<<((h?z.has_a(a,b):z.is_a(a,b))?"true":"false")<<''\n'';}}

    else if(slug=="forestfruits"){using A=RegrowingCropsDailyReturnRadius;int m=I(),h=I(),k=I(),d=I();vector<A::Road>e(m);for(auto&[a,b,w]:e){a=I()-1;b=I()-1;cin>>w;}vector<int>c(h);for(int&v:c)v=I()-1;auto
    r=A::minimum(n,e,0,c,k,d);if(r)cout<<*r;else cout<<-1;}

    else if(slug=="promotions"){int b=I(),k=I(),m=I();vector<pair<int,int>>e(m);for(auto&[u,v]:e)cin>>u>>v;auto
    z=GuaranteedPrecedencePromotionQuotas::analyze(k,e);cout<<z.certain[n]<<''\n''<<z.certain[b]<<''\n''<<z.impossible[b];}

    else if(slug=="landline"){using A=TerminalOnlyStationNetwork;int m=I(),l=I();vector<int>leaf(n);while(l--)leaf[I()-1]=1;vector<A::Link>e(m);for(auto&[u,v,c]:e){u=I()-1;v=I()-1;cin>>c;}auto
    z=A::minimum(leaf,e);if(z)cout<<z->cost;else cout<<"impossible";}

    else return 3;

    }

    '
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
  path: tests/sequence_transport/official2_42.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_42.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_42.cpp
- /library/tests/sequence_transport/official2_42.cpp.html
title: tests/sequence_transport/official2_42.cpp
---

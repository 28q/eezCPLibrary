---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ConnectedStationBagLineColors.hpp
    title: "\u5404\u30E9\u30D9\u30EB\u304C\u9023\u7D50\u90E8\u5206\u6728\u3092\u5360\
      \u3081\u308B\u3068\u304D\u306E\u30E9\u30D9\u30EB\u96C6\u5408\u306E\u6700\u5C0F\
      \u5F69\u8272\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DisjointTwoRoadExcursions.hpp
    title: "\u8FBA\u7D20\u306A\u9577\u30552\u306E\u5358\u7D14\u8DEF\u306E\u6700\u5927\
      \u672C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FlatFareLocalTaxiRelays.hpp
    title: "\u9802\u70B9\u5225\u534A\u5F84\u3068\u4E00\u5F8B\u8FBA\u8CBB\u7528\u3092\
      \u6301\u3064\u6697\u9ED9\u30B0\u30E9\u30D5\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/HeaviestRoadPathFrequencies.hpp
    title: "\u5358\u7D14\u8DEF\u306E\u6700\u5927\u8FBA\u91CD\u307F\u306B\u9078\u3070\
      \u308C\u308B\u5404\u8FBA\u306E\u983B\u5EA6"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingTimeAndFareItinerary.hpp
    title: "\u8FBA\u306E\u5165\u529B\u9806\u3068\u91CD\u307F\u304C\u3068\u3082\u306B\
      \u72ED\u7FA9\u5897\u52A0\u3059\u308B\u6700\u9577\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
    title: "\u6307\u5B9A\u4E8C\u9802\u70B9\u3092\u5FC5\u305A\u7D4C\u7531\u3059\u308B\
      \u59CB\u7D42\u70B9\u5BFE\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
    title: "\u8FBA\u30E9\u30D9\u30EB\u975E\u6E1B\u5C11\u5236\u7D04\u4ED8\u304D\u4E8C\
      \u99D2\u4EA4\u4E92\u79FB\u52D5\u30B2\u30FC\u30E0\u306E\u52DD\u6557\u8868"
  - icon: ':warning:'
    path: daily/algorithm/MostBalancedOneWayStations.hpp
    title: "\u5165\u6B21\u6570\u3068\u51FA\u6B21\u6570\u304C\u4E00\u81F4\u3059\u308B\
      \u9802\u70B9\u3092\u6700\u5927\u5316\u3059\u308B\u8FBA\u5411\u304D\u4ED8\u3051"
  - icon: ':warning:'
    path: daily/algorithm/NonshorteningRoadAdditions.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u9593\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u7E2E\
      \u3081\u306A\u3044\u8FBA\u8FFD\u52A0\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SmallestJoinedRoadNumber.hpp
    title: "\u8FBA\u30E9\u30D9\u30EB\u3092\u9023\u7D50\u3057\u305F\u6574\u6570\u306E\
      \u6700\u5C0F\u5024\u3092\u9054\u6210\u3059\u308B\u7D4C\u8DEF"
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
  bundledCode: "#line 2 \"daily/algorithm/MandatoryTwoStopEndpointPairs.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MandatoryTwoStopEndpointPairs.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct MandatoryTwoStopEndpointPairs\
    \ {\n    std::vector<int> left,right;\n    std::uint64_t count() const {return\
    \ std::uint64_t(left.size())*right.size();}\n    static MandatoryTwoStopEndpointPairs\
    \ solve(int n,std::span<const std::pair<int,int>> e,int a,int b) {\n        using\
    \ transport_detail::check;\n        check(0<=a&&a<n&&0<=b&&b<n&&a!=b); std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto visit=[&](int start,int skip){\n            std::vector<char> used(n);std::vector<int>\
    \ q{start};used[start]=1;\n            for(std::size_t i=0;i<q.size();++i) for(int\
    \ v:g[q[i]]) if(v!=skip&&!used[v]){used[v]=1;q.push_back(v);}\n            return\
    \ used;\n        };\n        auto all=visit(a,-1);check(std::find(all.begin(),all.end(),0)==all.end());\n\
    \        auto x=visit(b,a),y=visit(a,b);MandatoryTwoStopEndpointPairs out;\n \
    \       for(int v=0;v<n;++v) if(v!=a&&v!=b){if(!x[v])out.left.push_back(v);if(!y[v])out.right.push_back(v);}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestRoadPathFrequencies.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\
    \n#include <numeric>\n#line 7 \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\
    \n\nnamespace eez::daily {\nstruct HeaviestRoadPathFrequencies {\n    struct Road{int\
    \ u,v;std::int64_t weight;};\n    static std::vector<std::uint64_t> solve(int\
    \ n,std::span<const Road> e) {\n        using namespace transport_detail;check(n>0&&size(e.size())==n-1);UnionFind\
    \ d(n);\n        std::vector<int> ids(n-1);std::iota(ids.begin(),ids.end(),0);\n\
    \        for(auto r:e)check(0<=r.u&&r.u<n&&0<=r.v&&r.v<n&&d.merge(r.u,r.v));\n\
    \        d=UnionFind(n);std::sort(ids.begin(),ids.end(),[&](int a,int b){return\
    \ e[a].weight<e[b].weight;});\n        std::vector<U> ans(n-1),sub(n);std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n        std::vector<int> parent(n,-2),edge(n,-1);\n        for(int\
    \ l=0,r;l<n-1;l=r){\n            r=l;std::vector<int> touched;\n            while(r<n-1&&e[ids[r]].weight==e[ids[l]].weight){\n\
    \                int id=ids[r++],u=d.leader(e[id].u),v=d.leader(e[id].v);\n  \
    \              if(adj[u].empty())touched.push_back(u);\n                if(adj[v].empty())touched.push_back(v);\n\
    \                adj[u].emplace_back(v,id);adj[v].emplace_back(u,id);\n      \
    \      }\n            for(int root:touched) if(parent[root]==-2){\n          \
    \      parent[root]=-1;std::vector<int> q{root};U total=0;\n                for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];sub[u]=d.size(u);total+=sub[u];\n           \
    \         for(auto [v,id]:adj[u])if(v!=parent[u]){parent[v]=u;edge[v]=id;q.push_back(v);}\n\
    \                }\n                for(auto it=q.rbegin();it!=q.rend();++it){int\
    \ u=*it;if(parent[u]>=0){\n                    ans[edge[u]]=2*sub[u]*(total-sub[u]);sub[parent[u]]+=sub[u];\n\
    \                }}\n            }\n            for(int v:touched){adj[v].clear();parent[v]=-2;}\n\
    \            for(int i=l;i<r;++i){auto x=e[ids[i]];d.merge(x.u,x.v);}\n      \
    \  }\n        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NonshorteningRoadAdditions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonshorteningRoadAdditions.hpp.html\n\
    #line 5 \"daily/algorithm/NonshorteningRoadAdditions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NonshorteningRoadAdditions {\n    static std::uint64_t count(int n,std::span<const\
    \ std::pair<int,int>> edges,int s,int t) {\n        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n);\n\
    \        std::vector<std::vector<int>> g(n);for(auto [u,v]:edges){\n         \
    \   check(0<=u&&u<n&&0<=v&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto bfs=[&](int x){std::vector<int>d(n,-1),q{x};d[x]=0;\n          \
    \  for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \            check(size(q.size())==n);return d;};\n        auto a=bfs(s),b=bfs(t);std::vector<int>\
    \ tag(n,-1);U ans=0;\n        for(int u=0;u<n;++u){for(int v:g[u]){check(tag[v]!=u);tag[v]=u;}\n\
    \            for(int v=u+1;v<n;++v)if(tag[v]!=u&&1LL+a[u]+b[v]>=a[t]&&1LL+a[v]+b[u]>=a[t])++ans;\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/DisjointTwoRoadExcursions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTwoRoadExcursions.hpp.html\n\
    #line 5 \"daily/algorithm/DisjointTwoRoadExcursions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DisjointTwoRoadExcursions {\n    struct Trip{int start,via,end,first,second;};\n\
    \    static std::vector<Trip> solve(int n,std::span<const std::pair<int,int>>\
    \ e) {\n        using namespace transport_detail;check(n>=0);int m=size(e.size());\n\
    \        std::vector<std::vector<int>> g(n),pool(n);std::vector<int> parent(n,-2),tree(n,-1),order;\n\
    \        std::vector<char> used(m);auto other=[&](int id,int u){auto [a,b]=e[id];return\
    \ a==u?b:a;};\n        for(int i=0;i<m;++i){auto [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(i);g[b].push_back(i);}\n\
    \        for(int root=0;root<n;++root)if(parent[root]==-2){\n            std::size_t\
    \ begin=order.size();parent[root]=-1;order.push_back(root);\n            for(std::size_t\
    \ j=begin;j<order.size();++j){int u=order[j];for(int id:g[u])if(!used[id]){\n\
    \                used[id]=1;int v=other(id,u);\n                if(parent[v]==-2){parent[v]=u;tree[v]=id;order.push_back(v);}else\
    \ pool[u].push_back(id);\n            }}\n        }\n        std::vector<Trip>\
    \ out;\n        for(auto it=order.rbegin();it!=order.rend();++it){\n         \
    \   int u=*it;if(tree[u]>=0){if(pool[u].size()%2)pool[u].push_back(tree[u]);else\
    \ pool[parent[u]].push_back(tree[u]);}\n            for(std::size_t i=1;i<pool[u].size();i+=2){\n\
    \                int a=pool[u][i-1],b=pool[u][i];out.push_back({other(a,u),u,other(b,u),a,b});\n\
    \            }\n        }\n        return out;\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/IncreasingTimeAndFareItinerary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTimeAndFareItinerary.hpp.html\n\
    #line 4 \"daily/algorithm/IncreasingTimeAndFareItinerary.hpp\"\n#include <map>\n\
    #include <iterator>\n\nnamespace eez::daily {\nstruct IncreasingTimeAndFareItinerary\
    \ {\n    struct Road{int from,to;std::int64_t weight;};\n    static std::vector<int>\
    \ solve(int n,std::span<const Road> e) {\n        using namespace transport_detail;check(n>=0);int\
    \ m=size(e.size()),best=-1;\n        std::vector<std::map<std::int64_t,int>> frontier(n);std::vector<int>\
    \ len(m,1),prev(m,-1);\n        for(int i=0;i<m;++i){\n            auto [u,v,w]=e[i];check(0<=u&&u<n&&0<=v&&v<n);\n\
    \            auto p=frontier[u].lower_bound(w);\n            if(p!=frontier[u].begin()){prev[i]=std::prev(p)->second;len[i]=len[prev[i]]+1;}\n\
    \            if(best<0||len[best]<len[i])best=i;\n            auto &f=frontier[v];auto\
    \ j=f.lower_bound(w);\n            if(j!=f.begin()&&len[std::prev(j)->second]>=len[i])continue;\n\
    \            if(j!=f.end()&&j->first==w&&len[j->second]>=len[i])continue;\n  \
    \          while(j!=f.end()&&len[j->second]<=len[i])j=f.erase(j);\n          \
    \  f.emplace_hint(j,w,i);\n        }\n        std::vector<int> ans;while(best>=0){ans.push_back(best);best=prev[best];}\n\
    \        std::reverse(ans.begin(),ans.end());return ans;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ConnectedStationBagLineColors.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedStationBagLineColors.hpp.html\n\
    #line 4 \"daily/algorithm/ConnectedStationBagLineColors.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ConnectedStationBagLineColors {\n    struct Result{int colors;std::vector<int>\
    \ line;};\n    static Result solve(std::span<const int> p,int m,std::span<const\
    \ std::vector<int>> bags){\n        using namespace transport_detail;Tree t(p);check(m>=0&&p.size()==bags.size());\n\
    \        std::vector<std::vector<int>> b(bags.begin(),bags.end());int palette=m>0;\n\
    \        for(auto &row:b){std::sort(row.begin(),row.end());check(std::adjacent_find(row.begin(),row.end())==row.end());\n\
    \            if(!row.empty())check(row.front()>=0&&row.back()<m);\n          \
    \  palette=std::max(palette,size(row.size()));\n        }\n        std::vector<int>\
    \ line(m,-1),mark(palette,-1);std::vector<char> top(m);\n        for(int u:t.order){\n\
    \            for(int id:b[u]){\n                if(p[u]<0||!std::binary_search(b[p[u]].begin(),b[p[u]].end(),id)){check(!top[id]);top[id]=1;}\n\
    \                if(line[id]>=0){check(mark[line[id]]!=u);mark[line[id]]=u;}\n\
    \            }\n            int c=0;for(int id:b[u])if(line[id]<0){while(mark[c]==u)++c;line[id]=c;mark[c]=u;}\n\
    \        }\n        for(int &c:line)if(c<0)c=0;\n        return {palette,std::move(line)};\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FlatFareLocalTaxiRelays.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FlatFareLocalTaxiRelays.hpp.html\n\
    #line 4 \"daily/algorithm/FlatFareLocalTaxiRelays.hpp\"\n#include <queue>\n#include\
    \ <optional>\n#line 7 \"daily/algorithm/FlatFareLocalTaxiRelays.hpp\"\n#include\
    \ <functional>\n\nnamespace eez::daily {\nstruct FlatFareLocalTaxiRelays {\n \
    \   struct Taxi{std::uint32_t radius,fare;};struct Road{int u,v;std::uint32_t\
    \ length;};\n    struct Result{std::uint64_t cost;std::vector<int> stops;};\n\
    \    static std::optional<Result> solve(std::span<const Taxi> cars,std::span<const\
    \ Road> roads,int s,int t){\n        using namespace transport_detail;int n=size(cars.size());check(0<=s&&s<n&&0<=t&&t<n);\n\
    \        std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);\n       \
    \ for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n\
    \        using Item=std::pair<U,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<Item>>;\n\
    \        const U inf=std::numeric_limits<U>::max();std::vector<U> fare(n,inf);std::vector<int>\
    \ parent(n,-1);\n        Heap h;fare[s]=0;h.emplace(0,s);\n        while(!h.empty()){\n\
    \            auto [f,u]=h.top();h.pop();if(f!=fare[u])continue;\n            if(u==t){std::vector<int>\
    \ a;for(int v=t;v>=0;v=parent[v])a.push_back(v);\n                std::reverse(a.begin(),a.end());return\
    \ Result{f,std::move(a)};}\n            std::vector<U> d(n,inf);d[u]=0;Heap q;q.emplace(0,u);\n\
    \            while(!q.empty()){\n                auto [du,v]=q.top();q.pop();if(du!=d[v])continue;\n\
    \                U nf=f+cars[u].fare;\n                if(nf<fare[v]){fare[v]=nf;parent[v]=u;h.emplace(nf,v);}\n\
    \                for(auto [w,len]:g[v]){U z=du+len;if(z<=cars[u].radius&&z<d[w]){d[w]=z;q.emplace(z,w);}}\n\
    \            }\n        }\n        return std::nullopt;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MostBalancedOneWayStations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MostBalancedOneWayStations.hpp.html\n\
    #line 5 \"daily/algorithm/MostBalancedOneWayStations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MostBalancedOneWayStations {\n    struct Result{int count;std::vector<std::pair<int,int>>\
    \ oriented;};\n    static Result solve(int n,std::span<const std::pair<int,int>>\
    \ roads){\n        using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());int\
    \ m=size(roads.size());\n        using Arc=std::pair<int,std::size_t>;std::vector<std::vector<Arc>>\
    \ g(n+1);\n        std::size_t ids=0;auto link=[&](int u,int v){g[u].emplace_back(v,ids);g[v].emplace_back(u,ids++);};\n\
    \        for(auto [u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);link(u,v);}\n     \
    \   int count=n;for(int u=0;u<n;++u)if(g[u].size()%2){--count;link(u,n);}\n  \
    \      std::vector<char> used(ids);std::vector<std::pair<int,int>> ans(m);\n \
    \       for(int root=0;root<=n;++root){std::vector<int> st{root};\n          \
    \  while(!st.empty()){\n                int u=st.back();if(g[u].empty()){st.pop_back();continue;}\n\
    \                auto [v,id]=g[u].back();g[u].pop_back();if(used[id])continue;used[id]=1;\n\
    \                if(id<roads.size())ans[id]={u,v};\n                st.push_back(v);\n\
    \            }\n        }\n        return {count,std::move(ans)};\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/MonotoneLabelAlternatingMarbles.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp.html\n\
    #line 5 \"daily/algorithm/MonotoneLabelAlternatingMarbles.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MonotoneLabelAlternatingMarbles {\n    struct Road{int from,to,label;};\n\
    \    static std::vector<std::vector<int>> solve(int n,std::span<const Road> roads){\n\
    \        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        std::vector<int> indeg(n),q;for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&w>=0);g[u].emplace_back(v,w);++indeg[v];}\n\
    \        for(int u=0;u<n;++u)if(!indeg[u])q.push_back(u);\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(auto [v,w]:g[q[i]]){(void)w;if(!--indeg[v])q.push_back(v);}\n\
    \        check(size(q.size())==n);std::vector<std::vector<int>> ans(n,std::vector<int>(n,-1));\n\
    \        for(long long s=2LL*n-2;s>=0;--s)for(long long i=std::max(0LL,s-n+1);i<n&&i<=s;++i){\n\
    \            int u=q[i],v=q[s-i];for(auto [x,w]:g[u])if(w>ans[v][x])ans[u][v]=std::max(ans[u][v],w);\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/SmallestJoinedRoadNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallestJoinedRoadNumber.hpp.html\n\
    #line 4 \"daily/algorithm/SmallestJoinedRoadNumber.hpp\"\n#include <array>\n#line\
    \ 6 \"daily/algorithm/SmallestJoinedRoadNumber.hpp\"\n#include <string>\n#line\
    \ 8 \"daily/algorithm/SmallestJoinedRoadNumber.hpp\"\n\nnamespace eez::daily {\n\
    struct SmallestJoinedRoadNumber {\n    struct Value{int digits=-1;std::uint32_t\
    \ residue=0;};\n    static std::vector<Value> solve(int n,std::span<const std::pair<int,int>>\
    \ roads,int s,std::uint32_t mod){\n        using namespace transport_detail;check(0<=s&&s<n&&mod);int\
    \ m=size(roads.size());\n        std::vector<std::vector<std::pair<int,int>>>g(n);\n\
    \        for(int i=0;i<m;++i){auto [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);\n\
    \            auto digits=std::to_string(i+1);auto link=[&](int u,int v){\n   \
    \             for(std::size_t j=0;j<digits.size();++j){int x=v;if(j+1<digits.size()){\n\
    \                        check(g.size()<static_cast<std::size_t>(std::numeric_limits<int>::max()));x=size(g.size());g.emplace_back();}\n\
    \                    g[u].emplace_back(x,digits[j]-'0');u=x;}\n            };link(a,b);link(b,a);\n\
    \        }\n        std::vector<Value> val(g.size());val[s]={0,0};std::queue<std::vector<int>>\
    \ q;q.push({s});\n        while(!q.empty()){\n            auto group=std::move(q.front());q.pop();Value\
    \ old=val[group.front()];std::array<std::vector<int>,10> bucket;\n           \
    \ for(int u:group)for(auto [v,d]:g[u])if(val[v].digits<0)bucket[d].push_back(v);\n\
    \            for(int d=0;d<10;++d){std::vector<int> fresh;\n                for(int\
    \ v:bucket[d])if(val[v].digits<0){\n                    val[v]={old.digits+1,static_cast<std::uint32_t>((U(old.residue)*10+d)%mod)};fresh.push_back(v);}\n\
    \                if(!fresh.empty())q.push(std::move(fresh));\n            }\n\
    \        }\n        val.resize(n);return val;\n    }\n};\n} // namespace eez::daily\n\
    #line 11 \"tests/sequence_transport/official2_26.cpp\"\n#include <iostream>\n\
    #line 13 \"tests/sequence_transport/official2_26.cpp\"\nusing namespace std;using\
    \ namespace eez::daily;\nint I(){int x;cin>>x;return x;}\nvector<pair<int,int>>\
    \ edges(int m){vector<pair<int,int>> e;while(m--){int u=I()-1,v=I()-1;e.emplace_back(u,v);}return\
    \ e;}\nint main(int argc,char** argv){\n    if(argc!=2)return 2;\n    string id=argv[1];\n\
    \    if(id==\"cf1276b\"){int T=I();while(T--){int n=I(),m=I(),a=I()-1,b=I()-1;cout<<MandatoryTwoStopEndpointPairs::solve(n,edges(m),a,b).count()<<'\\\
    n';}}\n    else if(id==\"cf87d\"){int n=I();vector<HeaviestRoadPathFrequencies::Road>\
    \ e;for(int i=1;i<n;++i){int u=I()-1,v=I()-1,w=I();e.push_back({u,v,w});}\n  \
    \      auto a=HeaviestRoadPathFrequencies::solve(n,e);auto k=*max_element(a.begin(),a.end());cout<<k<<'\
    \ '<<count(a.begin(),a.end(),k)<<'\\n';\n        for(int i=0;i<n-1;++i)if(a[i]==k)cout<<i+1<<'\
    \ ';\n    }else if(id==\"cf954d\"){int n=I(),m=I(),s=I()-1,t=I()-1;cout<<NonshorteningRoadAdditions::count(n,edges(m),s,t);}\n\
    \    else if(id==\"cf858f\"){int n=I(),m=I();auto z=DisjointTwoRoadExcursions::solve(n,edges(m));cout<<z.size()<<'\\\
    n';for(auto t:z)cout<<t.start+1<<' '<<t.via+1<<' '<<t.end+1<<'\\n';}\n    else\
    \ if(id==\"cf960f\"){int n=I(),m=I();vector<IncreasingTimeAndFareItinerary::Road>\
    \ e;while(m--){int u=I()-1,v=I()-1,w=I();e.push_back({u,v,w});}\n        cout<<IncreasingTimeAndFareItinerary::solve(n,e).size();\n\
    \    }else if(id==\"cf804c\"){int n=I(),m=I();vector<vector<int>> bags(n),g(n);for(auto\
    \ &r:bags){int k=I();while(k--)r.push_back(I()-1);}\n        for(auto [u,v]:edges(n-1)){g[u].push_back(v);g[v].push_back(u);}vector<int>\
    \ p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}\n\
    \        auto c=ConnectedStationBagLineColors::solve(p,m,bags);cout<<c.colors<<'\\\
    n';for(int x:c.line)cout<<x+1<<' ';\n    }else if(id==\"cf95c\"){int n=I(),m=I(),s=I()-1,t=I()-1;vector<FlatFareLocalTaxiRelays::Road>\
    \ roads;while(m--){int u=I()-1,v=I()-1;unsigned w;cin>>w;roads.push_back({u,v,w});}\n\
    \        vector<FlatFareLocalTaxiRelays::Taxi> cars(n);for(auto &c:cars)cin>>c.radius>>c.fare;\n\
    \        auto z=FlatFareLocalTaxiRelays::solve(cars,roads,s,t);if(z)cout<<z->cost;else\
    \ cout<<-1;\n    }else if(id==\"cf723e\"){int T=I();while(T--){int n=I(),m=I();auto\
    \ r=MostBalancedOneWayStations::solve(n,edges(m));cout<<r.count<<'\\n';for(auto\
    \ [u,v]:r.oriented)cout<<u+1<<' '<<v+1<<'\\n';}}\n    else if(id==\"cf917b\"){int\
    \ n=I(),m=I();vector<MonotoneLabelAlternatingMarbles::Road> e;while(m--){int u=I()-1,v=I()-1;char\
    \ c;cin>>c;e.push_back({u,v,c-'a'});}auto z=MonotoneLabelAlternatingMarbles::solve(n,e);\n\
    \        for(auto &row:z){for(int x:row)cout<<(x>=0?'A':'B');cout<<'\\n';}\n \
    \   }else if(id==\"cf1209f\"){int n=I(),m=I();auto z=SmallestJoinedRoadNumber::solve(n,edges(m),0,1000000007);for(int\
    \ i=1;i<n;++i)cout<<z[i].residue<<'\\n';}\n    else return 2;\n}\n"
  code: "#include \"daily/algorithm/MandatoryTwoStopEndpointPairs.hpp\"\n#include\
    \ \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\n#include \"daily/algorithm/NonshorteningRoadAdditions.hpp\"\
    \n#include \"daily/algorithm/DisjointTwoRoadExcursions.hpp\"\n#include \"daily/algorithm/IncreasingTimeAndFareItinerary.hpp\"\
    \n#include \"daily/algorithm/ConnectedStationBagLineColors.hpp\"\n#include \"\
    daily/algorithm/FlatFareLocalTaxiRelays.hpp\"\n#include \"daily/algorithm/MostBalancedOneWayStations.hpp\"\
    \n#include \"daily/algorithm/MonotoneLabelAlternatingMarbles.hpp\"\n#include \"\
    daily/algorithm/SmallestJoinedRoadNumber.hpp\"\n#include <iostream>\n#include\
    \ <string>\nusing namespace std;using namespace eez::daily;\nint I(){int x;cin>>x;return\
    \ x;}\nvector<pair<int,int>> edges(int m){vector<pair<int,int>> e;while(m--){int\
    \ u=I()-1,v=I()-1;e.emplace_back(u,v);}return e;}\nint main(int argc,char** argv){\n\
    \    if(argc!=2)return 2;\n    string id=argv[1];\n    if(id==\"cf1276b\"){int\
    \ T=I();while(T--){int n=I(),m=I(),a=I()-1,b=I()-1;cout<<MandatoryTwoStopEndpointPairs::solve(n,edges(m),a,b).count()<<'\\\
    n';}}\n    else if(id==\"cf87d\"){int n=I();vector<HeaviestRoadPathFrequencies::Road>\
    \ e;for(int i=1;i<n;++i){int u=I()-1,v=I()-1,w=I();e.push_back({u,v,w});}\n  \
    \      auto a=HeaviestRoadPathFrequencies::solve(n,e);auto k=*max_element(a.begin(),a.end());cout<<k<<'\
    \ '<<count(a.begin(),a.end(),k)<<'\\n';\n        for(int i=0;i<n-1;++i)if(a[i]==k)cout<<i+1<<'\
    \ ';\n    }else if(id==\"cf954d\"){int n=I(),m=I(),s=I()-1,t=I()-1;cout<<NonshorteningRoadAdditions::count(n,edges(m),s,t);}\n\
    \    else if(id==\"cf858f\"){int n=I(),m=I();auto z=DisjointTwoRoadExcursions::solve(n,edges(m));cout<<z.size()<<'\\\
    n';for(auto t:z)cout<<t.start+1<<' '<<t.via+1<<' '<<t.end+1<<'\\n';}\n    else\
    \ if(id==\"cf960f\"){int n=I(),m=I();vector<IncreasingTimeAndFareItinerary::Road>\
    \ e;while(m--){int u=I()-1,v=I()-1,w=I();e.push_back({u,v,w});}\n        cout<<IncreasingTimeAndFareItinerary::solve(n,e).size();\n\
    \    }else if(id==\"cf804c\"){int n=I(),m=I();vector<vector<int>> bags(n),g(n);for(auto\
    \ &r:bags){int k=I();while(k--)r.push_back(I()-1);}\n        for(auto [u,v]:edges(n-1)){g[u].push_back(v);g[v].push_back(u);}vector<int>\
    \ p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}\n\
    \        auto c=ConnectedStationBagLineColors::solve(p,m,bags);cout<<c.colors<<'\\\
    n';for(int x:c.line)cout<<x+1<<' ';\n    }else if(id==\"cf95c\"){int n=I(),m=I(),s=I()-1,t=I()-1;vector<FlatFareLocalTaxiRelays::Road>\
    \ roads;while(m--){int u=I()-1,v=I()-1;unsigned w;cin>>w;roads.push_back({u,v,w});}\n\
    \        vector<FlatFareLocalTaxiRelays::Taxi> cars(n);for(auto &c:cars)cin>>c.radius>>c.fare;\n\
    \        auto z=FlatFareLocalTaxiRelays::solve(cars,roads,s,t);if(z)cout<<z->cost;else\
    \ cout<<-1;\n    }else if(id==\"cf723e\"){int T=I();while(T--){int n=I(),m=I();auto\
    \ r=MostBalancedOneWayStations::solve(n,edges(m));cout<<r.count<<'\\n';for(auto\
    \ [u,v]:r.oriented)cout<<u+1<<' '<<v+1<<'\\n';}}\n    else if(id==\"cf917b\"){int\
    \ n=I(),m=I();vector<MonotoneLabelAlternatingMarbles::Road> e;while(m--){int u=I()-1,v=I()-1;char\
    \ c;cin>>c;e.push_back({u,v,c-'a'});}auto z=MonotoneLabelAlternatingMarbles::solve(n,e);\n\
    \        for(auto &row:z){for(int x:row)cout<<(x>=0?'A':'B');cout<<'\\n';}\n \
    \   }else if(id==\"cf1209f\"){int n=I(),m=I();auto z=SmallestJoinedRoadNumber::solve(n,edges(m),0,1000000007);for(int\
    \ i=1;i<n;++i)cout<<z[i].residue<<'\\n';}\n    else return 2;\n}\n"
  dependsOn:
  - daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/HeaviestRoadPathFrequencies.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/NonshorteningRoadAdditions.hpp
  - daily/algorithm/DisjointTwoRoadExcursions.hpp
  - daily/algorithm/IncreasingTimeAndFareItinerary.hpp
  - daily/algorithm/ConnectedStationBagLineColors.hpp
  - daily/algorithm/FlatFareLocalTaxiRelays.hpp
  - daily/algorithm/MostBalancedOneWayStations.hpp
  - daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
  - daily/algorithm/SmallestJoinedRoadNumber.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_26.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_26.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_26.cpp
- /library/tests/sequence_transport/official2_26.cpp.html
title: tests/sequence_transport/official2_26.cpp
---

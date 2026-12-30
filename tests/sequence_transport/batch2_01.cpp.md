---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CalendarRidePasses.hpp
    title: "\u6307\u5B9A\u6574\u6570\u70B9\u96C6\u5408\u3092\u533A\u9593\u3067\u8986\
      \u3046\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/DegradingTireRace.hpp
    title: "\u9023\u7D9A\u51E6\u7406\u6642\u9593\u304C\u7B49\u6BD4\u5897\u52A0\u3057\
      \u56FA\u5B9A\u8CBB\u7528\u3067\u30EA\u30BB\u30C3\u30C8\u3067\u304D\u308B\u6700\
      \u77ED\u51E6\u7406\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/FirstDeparturePassenger.hpp
    title: "\u6700\u65E9\u51FA\u767A\u8FBA\u3092\u9010\u6B21\u9078\u629E\u3059\u308B\
      \u6642\u523B\u4ED8\u304D\u6709\u5411\u30B0\u30E9\u30D5\u4E0A\u306E\u4F4D\u7F6E\
      \u7167\u4F1A"
  - icon: ':warning:'
    path: daily/algorithm/ForwardStationClosures.hpp
    title: "DAG\u306E\u5404\u9802\u70B9\u3092\u72EC\u7ACB\u306B\u524A\u9664\u3057\u305F\
      \u59CB\u70B9\u7D42\u70B9\u9593\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/FuelCountedCityWalks.hpp
    title: "\u4E00\u6B21\u5143\u5168\u7D50\u5408\u30B0\u30E9\u30D5\u306E\u8DDD\u96E2\
      \u548C\u4E88\u7B97\u5185\u306E\u6B69\u9053\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MovableHubStops.hpp
    title: "\u672A\u5B9A\u7AEF\u70B9\u3092\u4E00\u9802\u70B9\u306B\u307E\u3068\u3081\
      \u3066\u8FFD\u52A0\u3057\u305F\u30B0\u30E9\u30D5\u306E\u5168\u5019\u88DC\u6700\
      \u77ED\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/ReciprocalDelayRoute.hpp
    title: "\u8FBA\u79FB\u52D5\u6642\u9593 c+floor(d/(t+1)) \u306E\u6700\u65E9\u5230\
      \u7740\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RepeatingRobotFootprint.hpp
    title: "\u540C\u4E00\u306E\u5E73\u9762\u79FB\u52D5\u30FB\u65CB\u56DE\u547D\u4EE4\
      \u5217\u306E\u7121\u9650\u53CD\u5FA9\u8ECC\u8DE1\u306E\u6709\u754C\u6027\u30FB\
      \u5916\u63A5\u77E9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/TemporaryTreeShortcutWalk.hpp
    title: "\u6728\u306B\u30AF\u30A8\u30EA\u3054\u3068\u306B\u4E00\u8FBA\u3092\u8FFD\
      \u52A0\u3057\u305F K \u6B69\u306E\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/WeightedFifoServerDispatch.hpp
    title: "\u512A\u5148\u5EA6\u4ED8\u304D\u30B5\u30FC\u30D0\u30FC\u306B\u5F85\u6A5F\
      \u30BF\u30B9\u30AF\u3092\u5230\u7740\u9806\u3067\u5272\u308A\u632F\u308B"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/FirstDeparturePassenger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstDeparturePassenger.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstDeparturePassenger.hpp\"\
    \n#include <bit>\n#include <utility>\n\nnamespace eez::daily {\nstruct PassengerTrip\
    \ { int from,to; std::int64_t depart,arrive; };\nstruct PassengerObservation {\
    \ int station=-1,trip=-1; };\nclass FirstDeparturePassenger {\n    std::vector<PassengerTrip>\
    \ rides;\n    std::vector<std::vector<std::pair<std::int64_t,int>>> out;\n   \
    \ std::vector<std::vector<int>> jump;\n    int first(int v,std::int64_t t) const\
    \ {\n        auto it=std::lower_bound(out[v].begin(),out[v].end(),std::pair{t,-1});\n\
    \        return it==out[v].end()?-1:it->second;\n    }\npublic:\n    FirstDeparturePassenger(int\
    \ n,std::span<const PassengerTrip> input):rides(input.begin(),input.end()) {\n\
    \        using namespace transport_detail;\n        check(n>=0); out.resize(n);\
    \ const int m=size(rides.size());\n        for(int i=0;i<m;++i) {\n          \
    \  auto [u,v,s,e]=rides[i]; check(0<=u && u<n && 0<=v && v<n && s<e);\n      \
    \      out[u].emplace_back(s,i);\n        }\n        for(auto& a:out) std::sort(a.begin(),a.end());\n\
    \        for(int k=0;k<static_cast<int>(std::bit_width(static_cast<unsigned>(m)));++k)\
    \ {\n            std::vector<int> level(m,-1);\n            for(int i=0;i<m;++i)\
    \ {\n                if(k==0) level[i]=first(rides[i].to,rides[i].arrive);\n \
    \               else if(int j=jump.back()[i];j>=0) level[i]=jump.back()[j];\n\
    \            }\n            jump.push_back(std::move(level));\n        }\n   \
    \ }\n    PassengerObservation observe(int v,std::int64_t start,std::int64_t at)\
    \ const {\n        transport_detail::check(v>=0 && static_cast<std::size_t>(v)<out.size()\
    \ && start<=at);\n        int id=first(v,start);\n        if(id<0 || rides[id].depart>=at)\
    \ return {v,-1};\n        for(auto it=jump.rbegin();it!=jump.rend();++it) {\n\
    \            int j=(*it)[id]; if(j>=0 && rides[j].depart<at) id=j;\n        }\n\
    \        return rides[id].arrive>=at?PassengerObservation{-1,id}:PassengerObservation{rides[id].to,-1};\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ReciprocalDelayRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalDelayRoute.hpp.html\n\
    #line 4 \"daily/algorithm/ReciprocalDelayRoute.hpp\"\n#include <cmath>\n#include\
    \ <functional>\n#include <queue>\n#line 8 \"daily/algorithm/ReciprocalDelayRoute.hpp\"\
    \n\nnamespace eez::daily {\nstruct ReciprocalDelayArc { int from,to; std::int32_t\
    \ base,delay; };\ninline std::vector<std::int64_t> reciprocal_delay_arrival(int\
    \ n,std::span<const ReciprocalDelayArc> arcs,int s,std::uint32_t start=0) {\n\
    \    using I=std::int64_t;\n    transport_detail::check(n>0 && 0<=s && s<n);\n\
    \    struct Edge {int to; I c,d,k;};\n    std::vector<std::vector<Edge>> adj(n);\n\
    \    for(auto [a,b,c,d]:arcs) {\n        transport_detail::check(0<=a && a<n &&\
    \ 0<=b && b<n && c>=0 && d>=0);\n        I k=static_cast<I>(std::sqrt(static_cast<double>(d)));\n\
    \        while((k+1)*(k+1)<=d) ++k;\n        while(k*k>d) --k;\n        adj[a].push_back({b,c,d,k});\n\
    \    }\n    using Item=std::pair<I,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<>>\
    \ q;\n    std::vector<I> dist(n,-1);\n    dist[s]=start; q.push({start,s});\n\
    \    while(!q.empty()) {\n        auto [t,v]=q.top(); q.pop(); if(t!=dist[v])\
    \ continue;\n        for(auto [u,c,d,k]:adj[v]) {\n            I best=t+c+d/(t+1);\n\
    \            for(I x:{k,k+1}) if(x>t) best=std::min(best,x-1+c+d/x);\n       \
    \     if(dist[u]<0 || best<dist[u]) {dist[u]=best;q.push({best,u});}\n       \
    \ }\n    }\n    return dist;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ForwardStationClosures.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardStationClosures.hpp.html\n\
    #line 7 \"daily/algorithm/ForwardStationClosures.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> forward_station_closures(int n,std::span<const std::pair<int,int>>\
    \ edges) {\n    transport_detail::check(n>0); std::vector<std::vector<int>> out(n);\n\
    \    for(auto [a,b]:edges) { transport_detail::check(0<=a && a<b && b<n); out[a].push_back(b);\
    \ }\n    std::vector<int> start(n,n),goal(n,n),res(n,-1); start[0]=0;goal.back()=0;\n\
    \    for(int a=0;a<n;++a) if(start[a]<n) for(int b:out[a]) start[b]=std::min(start[b],start[a]+1);\n\
    \    for(int a=n-1;a>=0;--a) for(int b:out[a]) if(goal[b]<n) goal[a]=std::min(goal[a],goal[b]+1);\n\
    \    using Item=std::pair<int,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<>>\
    \ candidates;\n    for(int k=1;k<n-1;++k) {\n        int a=k-1;\n        if(start[a]<n)\
    \ for(int b:out[a]) if(b>k && goal[b]<n)\n            candidates.emplace(start[a]+1+goal[b],b);\n\
    \        while(!candidates.empty() && candidates.top().second<=k) candidates.pop();\n\
    \        if(!candidates.empty()) res[k]=candidates.top().first;\n    }\n    return\
    \ res;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MovableHubStops.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableHubStops.hpp.html\n\
    #line 6 \"daily/algorithm/MovableHubStops.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::vector<int> movable_hub_stops(int n,std::span<const std::pair<int,int>>\
    \ edges,\n                                          std::span<const int> loose,int\
    \ s,int t) {\n    auto valid=[&](int v){return 0<=v && v<n;};\n    transport_detail::check(valid(s)\
    \ && valid(t)); std::vector<std::vector<int>> adj(n);\n    for(auto [a,b]:edges)\
    \ {transport_detail::check(valid(a)&&valid(b));adj[a].push_back(b);adj[b].push_back(a);}\n\
    \    for(int v:loose) transport_detail::check(valid(v));\n    auto bfs=[&](int\
    \ u){\n        std::vector<int> d(n,n);std::queue<int> q;d[u]=0;q.push(u);\n \
    \       while(!q.empty()){int v=q.front();q.pop();for(int w:adj[v])if(d[w]==n){d[w]=d[v]+1;q.push(w);}}\n\
    \        return d;\n    };\n    auto a=bfs(s),b=bfs(t);int da=n,db=n;\n    for(int\
    \ v:loose) {if(a[v]<n) da=std::min(da,a[v]+1);if(b[v]<n) db=std::min(db,b[v]+1);}\n\
    \    std::vector<int> ans(n);\n    for(int i=0;i<n;++i) {\n        auto walk=static_cast<std::int64_t>(std::min(a[i],da))+std::min(b[i],db);\n\
    \        ans[i]=static_cast<int>(std::min<std::int64_t>(a[t],walk));\n       \
    \ if(ans[i]==n) ans[i]=-1;\n    }\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TemporaryTreeShortcutWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TemporaryTreeShortcutWalk.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n\nnamespace eez::daily {\n\nclass HeavyLightDecomposition {\npublic:\n    struct\
    \ Segment { int l,r; bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/TemporaryTreeShortcutWalk.hpp\"\
    \n\nnamespace eez::daily {\ninline bool temporary_tree_shortcut_walk(const HeavyLightDecomposition&\
    \ tree,int x,int y,int a,int b,std::uint64_t k) {\n    if(x==y) throw std::invalid_argument(\"\
    distinct shortcut endpoints required\");\n    auto d=[&](int u,int v)->std::uint64_t\
    \ {\n        int p=tree.lca(u,v);\n        return static_cast<unsigned>(tree.depth(u)-tree.depth(p))+\n\
    \               static_cast<std::uint64_t>(tree.depth(v)-tree.depth(p));\n   \
    \ };\n    auto fits=[&](std::uint64_t z){return z<=k && (k-z)%2==0;};\n    auto\
    \ direct=d(a,b), f=d(a,x)+1+d(y,b), r=d(a,y)+1+d(x,b);\n    return fits(direct)\
    \ || fits(f) || fits(r);\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FuelCountedCityWalks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FuelCountedCityWalks.hpp.html\n\
    #line 6 \"daily/algorithm/FuelCountedCityWalks.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint32_t fuel_counted_city_walks(std::span<const std::int32_t> x,int\
    \ s,int t,int fuel,std::uint32_t mod) {\n    using namespace transport_detail;\
    \ const int n=size(x.size());\n    check(s>=0&&s<n&&t>=0&&t<n&&fuel>=0&&mod!=0);\n\
    \    std::vector<std::pair<std::int32_t,int>> a;\n    for(int i=0;i<n;++i)a.emplace_back(x[i],i);\n\
    \    std::sort(a.begin(),a.end());\n    std::vector<std::uint64_t> gap(n);int\
    \ answer_index=-1;\n    for(int i=0;i<n;++i){\n        if(a[i].second==s) answer_index=i;\n\
    \        if(i) {check(a[i-1].first!=a[i].first);gap[i]=static_cast<std::int64_t>(a[i].first)-a[i-1].first;}\n\
    \    }\n    const auto levels=static_cast<std::size_t>(fuel)+1;\n    using Cell=std::array<std::uint32_t,3>;\n\
    \    if(levels>std::vector<Cell>().max_size()/static_cast<std::size_t>(n))throw\
    \ std::length_error(\"fuel DP\");\n    std::vector<Cell> dp(levels*n);\n    for(std::size_t\
    \ f=0;f<levels;++f) for(int i=0;i<n;++i) {\n        auto& z=dp[f*n+i];\n     \
    \   if(i && gap[i]<=f) {\n            const auto& p=dp[(f-static_cast<std::size_t>(gap[i]))*n+i-1];\n\
    \            z[0]=(std::uint64_t(p[0])+p[2])%mod;\n        }\n        if(i+1<n\
    \ && gap[i+1]<=f) {\n            const auto& p=dp[(f-static_cast<std::size_t>(gap[i+1]))*n+i+1];\n\
    \            z[1]=(std::uint64_t(p[1])+p[2])%mod;\n        }\n        z[2]=(std::uint64_t(z[0])+z[1]+(a[i].second==t))%mod;\n\
    \    }\n    return dp[(levels-1)*n+answer_index][2];\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DegradingTireRace.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DegradingTireRace.hpp.html\n\
    #line 5 \"daily/algorithm/DegradingTireRace.hpp\"\n\nnamespace eez::daily {\n\
    inline std::int64_t degrading_tire_race(std::span<const std::pair<int,int>> tires,int\
    \ change,int laps) {\n    using I=std::int64_t;\n    transport_detail::check(change>=0&&laps>=0&&!tires.empty());\n\
    \    int fresh=std::numeric_limits<int>::max();\n    for(auto [f,r]:tires){transport_detail::check(f>0&&r>=2);fresh=std::min(fresh,f);}\n\
    \    const I limit=I(change)+fresh, inf=std::numeric_limits<I>::max();\n    std::vector<I>\
    \ stint(1,0);\n    for(auto [f,r]:tires){\n        I lap=f,total=0;\n        for(int\
    \ len=1;len<=laps&&lap<=limit;++len){\n            total+=lap;\n            if(static_cast<int>(stint.size())==len)\
    \ stint.push_back(total);\n            else stint[len]=std::min(stint[len],total);\n\
    \            if(lap>limit/r)break;\n            lap*=r;\n        }\n    }\n  \
    \  std::vector<I> dp(static_cast<std::size_t>(laps)+1,inf);dp[0]=0;\n    for(std::size_t\
    \ n=1;n<dp.size();++n)for(std::size_t j=1;j<stint.size()&&j<=n;++j) {\n      \
    \  const I y=stint[j]+(n==j?0:change);\n        if(y<=inf-dp[n-j])dp[n]=std::min(dp[n],dp[n-j]+y);\n\
    \    }\n    return dp.back();\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightedFifoServerDispatch.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFifoServerDispatch.hpp.html\n\
    #line 7 \"daily/algorithm/WeightedFifoServerDispatch.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FifoServerAssignment {int server;std::uint64_t start;};\ninline std::vector<FifoServerAssignment>\
    \ weighted_fifo_dispatch(std::span<const int> weights,\n                     \
    \   std::span<const std::pair<std::uint32_t,std::uint32_t>> jobs) {\n    using\
    \ namespace transport_detail;\n    check(!weights.empty());int n=size(weights.size());size(jobs.size());\n\
    \    using Ready=std::pair<int,int>;using Busy=std::pair<U,int>;\n    std::priority_queue<Ready,std::vector<Ready>,std::greater<>>\
    \ ready;\n    std::priority_queue<Busy,std::vector<Busy>,std::greater<>> busy;\n\
    \    for(int i=0;i<n;++i)ready.emplace(weights[i],i);\n    U now=0;std::uint32_t\
    \ prior=0;\n    std::vector<FifoServerAssignment> ans;ans.reserve(jobs.size());\n\
    \    for(auto [arrival,duration]:jobs) {\n        check(arrival>=prior);prior=arrival;\n\
    \        now=std::max<U>(now,arrival);\n        if(ready.empty())now=std::max(now,busy.top().first);\n\
    \        while(!busy.empty()&&busy.top().first<=now){int v=busy.top().second;busy.pop();ready.emplace(weights[v],v);}\n\
    \        int v=ready.top().second;ready.pop();ans.push_back({v,now});busy.emplace(now+duration,v);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CalendarRidePasses.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CalendarRidePasses.hpp.html\n\
    #line 5 \"daily/algorithm/CalendarRidePasses.hpp\"\n\nnamespace eez::daily {\n\
    struct CalendarRidePlan {std::int64_t cost;std::vector<std::pair<int,int>> buys;};\n\
    inline CalendarRidePlan calendar_ride_passes(std::span<const int> days,std::span<const\
    \ std::pair<int,int>> passes) {\n    using namespace transport_detail;\n    int\
    \ n=size(days.size()),t=size(passes.size());check(t>0);\n    for(int i=1;i<n;++i)check(days[i-1]<days[i]);\n\
    \    for(auto [d,p]:passes)check(d>0&&p>=0);\n    std::vector<int> end(t,n),chosen(n),next(n);\n\
    \    std::vector<std::int64_t> dp(static_cast<std::size_t>(n)+1);\n    for(int\
    \ i=n;i-->0;){\n        dp[i]=std::numeric_limits<std::int64_t>::max();\n    \
    \    for(int j=0;j<t;++j){\n            auto [d,p]=passes[j];auto after=std::int64_t(days[i])+d;\n\
    \            while(end[j]>i+1&&days[end[j]-1]>=after)--end[j];\n            auto\
    \ cost=p+dp[end[j]];\n            if(cost<dp[i]){dp[i]=cost;chosen[i]=j;next[i]=end[j];}\n\
    \        }\n    }\n    CalendarRidePlan ans{dp[0],{}}; for(int i=0;i<n;i=next[i])ans.buys.emplace_back(i,chosen[i]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RepeatingRobotFootprint.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingRobotFootprint.hpp.html\n\
    #line 4 \"daily/algorithm/RepeatingRobotFootprint.hpp\"\n#include <optional>\n\
    #include <string_view>\n\nnamespace eez::daily {\nstruct RobotFootprint {std::int64_t\
    \ xmin=0,xmax=0,ymin=0,ymax=0;};\ninline std::optional<RobotFootprint> repeating_robot_footprint(std::string_view\
    \ commands) {\n    transport_detail::size(commands.size());\n    RobotFootprint\
    \ rect;std::int64_t x=0,y=0;int d=0;\n    constexpr int dx[]{0,1,0,-1},dy[]{1,0,-1,0};\n\
    \    for(int k=0;k<4;++k) {\n        for(char c:commands){\n            if(c=='G'){\n\
    \                x+=dx[d];y+=dy[d];\n                rect.xmin=std::min(rect.xmin,x);rect.xmax=std::max(rect.xmax,x);\n\
    \                rect.ymin=std::min(rect.ymin,y);rect.ymax=std::max(rect.ymax,y);\n\
    \            } else if(c=='L')d=(d+3)%4;\n            else if(c=='R')d=(d+1)%4;\n\
    \            else throw std::invalid_argument(\"unknown robot command\");\n  \
    \      }\n        if(d==0){\n            if(x==0&&y==0)return rect;\n        \
    \    return std::nullopt;\n        }\n    }\n    throw std::logic_error(\"unreachable\
    \ rotation\");\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_01.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    #include <numeric>\n#include <string>\nusing namespace eez::daily;\nusing V=std::vector<int>;using\
    \ P=std::pair<int,int>;using E=std::vector<P>;\nstatic std::mt19937 rng(1202701);\n\
    static int rnd(int k){return int(rng()%static_cast<unsigned>(k));}\nstatic int\
    \ checks=0;\nstatic void eq(bool b){assert(b);++checks;}\nstatic V graph_distance(int\
    \ n,const E& e,int s,int skip=-1,bool directed=false) {\n    V d(n,-1); if(s==skip)return\
    \ d;\n    d[s]=0;\n    // Bellman-Ford, not the sweep routines being checked.\n\
    \    for(int k=1;k<n;++k)for(auto [u,v]:e)if(u!=skip&&v!=skip){\n        if(d[u]>=0&&(d[v]==-1||d[v]>d[u]+1))d[v]=d[u]+1;\n\
    \        if(!directed && d[v]>=0&&(d[u]==-1||d[u]>d[v]+1))d[u]=d[v]+1;\n    }\n\
    \    return d;\n}\nstatic void timetable() {\n    for(int trial=0;trial<150;++trial){\n\
    \        int n=1+rnd(6),m=rnd(18);std::vector<PassengerTrip>a;\n        for(int\
    \ i=0;i<m;++i){int d=rnd(16)-3;a.push_back({rnd(n),rnd(n),d,d+1+rnd(5)});}\n \
    \       FirstDeparturePassenger index(n,a);\n        for(int s=0;s<n;++s)for(int\
    \ t=-3;t<15;++t)for(int z=t;z<=19;++z){\n            int v=s,now=t,on=-1;\n  \
    \          for(;;){\n                int best=-1;\n                for(int i=0;i<m;++i)if(a[i].from==v&&a[i].depart>=now&&a[i].depart<z&&\n\
    \                    (best==-1||a[i].depart<a[best].depart))best=i;\n        \
    \        if(best==-1)break;\n                if(a[best].arrive>=z){on=best;v=-1;break;}\n\
    \                v=a[best].to;now=static_cast<int>(a[best].arrive);\n        \
    \    }\n            auto actual=index.observe(s,t,z);eq(actual.station==v&&actual.trip==on);\n\
    \        }\n    }\n}\nstatic void rush() {\n    for(int trial=0;trial<500;++trial){\n\
    \        int n=1+rnd(5),m=rnd(10),start=rnd(5);std::vector<ReciprocalDelayArc>a;\n\
    \        for(int i=0;i<m;++i)a.push_back({rnd(n),rnd(n),rnd(6),rnd(33)});\n  \
    \      // Expand integer time with one-step wait edges; close all zero-cost edges\
    \ at each time.\n        constexpr int H=180;std::vector<V> active(H+1,V(n));active[start][0]=1;V\
    \ earliest(n,-1);\n        for(int t=start;t<=H;++t){\n            for(int k=0;k<n;++k)for(auto\
    \ [u,v,c,d]:a)if(active[t][u]){\n                int end=t+c+d/(t+1);if(end<=H)active[end][v]=1;\n\
    \            }\n            for(int v=0;v<n;++v)if(active[t][v]){\n          \
    \      if(earliest[v]<0)earliest[v]=t;\n                if(t<H)active[t+1][v]=1;\n\
    \            }\n        }\n        auto actual=reciprocal_delay_arrival(n,a,0,start);\n\
    \        for(int v=0;v<n;++v)eq(actual[v]==earliest[v]);\n    }\n    for(int d=0;d<=600;++d)for(int\
    \ start=0;start<35;++start){\n        std::vector<ReciprocalDelayArc>a{{0,1,3,d}};int\
    \ b=100000;\n        for(int x=start;x<start+d+2;++x)b=std::min(b,x+3+d/(x+1));\n\
    \        eq(reciprocal_delay_arrival(2,a,0,start)[1]==b);\n    }\n}\nstatic void\
    \ closures_and_hub(){\n    for(int trial=0;trial<2500;++trial){\n        int n=1+rnd(9);E\
    \ e;\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!rnd(4))e.emplace_back(i,j);\n\
    \        auto a=forward_station_closures(n,e);\n        for(int k=0;k<n;++k)eq(a[k]==graph_distance(n,e,0,k,true).back());\n\
    \        V loose;for(int i=0;i<n;++i)if(!rnd(3))loose.push_back(i);\n        int\
    \ s=rnd(n),t=rnd(n);V b=movable_hub_stops(n,e,loose,s,t);\n        for(int k=0;k<n;++k){E\
    \ augmented=e;for(int v:loose)augmented.emplace_back(v,k);\n            eq(b[k]==graph_distance(n,augmented,s)[t]);}\n\
    \    }\n}\nstatic void shortcut(){\n    for(int trial=0;trial<100;++trial){\n\
    \        int n=2+rnd(8);E e;for(int i=1;i<n;++i)e.emplace_back(i,rnd(i));\n  \
    \      HeavyLightDecomposition tree(n,e);\n        for(int it=0;it<10;++it){\n\
    \            int a=rnd(n),b=(a+1+rnd(n-1))%n,s=rnd(n);E aug=e;aug.emplace_back(a,b);\n\
    \            V q(n);q[s]=1;\n            for(int k=0;k<=18;++k){\n           \
    \     for(int t=0;t<n;++t)eq(temporary_tree_shortcut_walk(tree,a,b,s,t,k)==bool(q[t]));\n\
    \                V next(n);for(auto [u,v]:aug){next[v]|=q[u];next[u]|=q[v];}q=next;\n\
    \            }\n        }\n    }\n}\nstatic void fuel() {\n    for(int it=0;it<5000;++it){\n\
    \        int n=1+rnd(8),F=rnd(25),s=rnd(n),t=rnd(n);std::uint32_t mod=it%3?1+rnd(301):UINT32_MAX;\n\
    \        V x(n);std::iota(x.begin(),x.end(),-4);for(int i=1;i<n;++i)x[i]=x[i-1]+1+rnd(4);\n\
    \        std::shuffle(x.begin(),x.end(),rng);std::vector<std::vector<std::uint32_t>>\
    \ d(F+1,std::vector<std::uint32_t>(n));\n        for(int k=0;k<=F;++k)for(int\
    \ v=0;v<n;++v){\n            std::uint64_t z=v==t;\n            for(int w=0;w<n;++w)if(v!=w&&std::abs(x[w]-x[v])<=k)z+=d[k-std::abs(x[w]-x[v])][w];\n\
    \            d[k][v]=z%mod;\n        }\n        eq(fuel_counted_city_walks(x,s,t,F,mod)==d[F][s]);\n\
    \    }\n}\nstatic void tires() {\n    for(int it=0;it<1500;++it){\n        int\
    \ types=1+rnd(3),laps=rnd(8),change=rnd(12);\n        E input;for(int j=0;j<types;++j)input.emplace_back(1+rnd(6),2+rnd(4));\n\
    \        auto rec=[&](auto&& self,int done,int current,int next_time)->int{\n\
    \            if(done==laps)return 0;\n            int best=99999999;\n       \
    \     if(current>=0)best=next_time+self(self,done+1,current,next_time*input[current].second);\n\
    \            for(int j=0;j<types;++j){auto [f,r]=input[j];\n                best=std::min(best,(done?change:0)+f+self(self,done+1,j,f*r));}\n\
    \            return best;\n        };\n        eq(degrading_tire_race(input,change,laps)==rec(rec,0,-1,0));\n\
    \    }\n}\nstatic void dispatch(){\n    for(int it=0;it<2000;++it){\n        int\
    \ n=1+rnd(7),m=rnd(24);V weights(n);for(int& v:weights)v=rnd(9)-4;\n        std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ jobs;int t=0;\n        for(int j=0;j<m;++j){t+=rnd(3);jobs.emplace_back(t,rnd(7));}\n\
    \        auto a=weighted_fifo_dispatch(weights,jobs);\n        V avail(n);int\
    \ clock=0;\n        for(int i=0;i<m;++i){auto [ready,z]=jobs[i];clock=std::max(clock,static_cast<int>(ready));\n\
    \            while(*std::min_element(avail.begin(),avail.end())>clock)++clock;\n\
    \            int chosen=-1;for(int j=0;j<n;++j)if(avail[j]<=clock&&(chosen<0||weights[j]<weights[chosen]))chosen=j;\n\
    \            eq(a[i].server==chosen&&a[i].start==static_cast<unsigned>(clock));avail[chosen]=clock+z;}\n\
    \    }\n}\nstatic void passes(){\n    for(int it=0;it<2500;++it){int n=rnd(8),types=1+rnd(4);V\
    \ days(n);int v=-6;\n        for(int& x:days){v+=1+rnd(3);x=v;}E p;for(int i=0;i<types;++i)p.emplace_back(1+rnd(6),rnd(9));\n\
    \        V brute(1<<n,100000);brute[0]=0;\n        for(int mask=0;mask<(1<<n);++mask)for(int\
    \ i=0;i<n;++i)for(auto [d,c]:p){\n            int z=mask;for(int j=i;j<n&&days[j]<days[i]+d;++j)z|=1<<j;\n\
    \            brute[z]=std::min(brute[z],brute[mask]+c);\n        }\n        auto\
    \ a=calendar_ride_passes(days,p);eq(a.cost==brute.back());V cover(n);int price=0;\n\
    \        for(auto [i,j]:a.buys){auto [d,c]=p.at(j);price+=c;\n            for(int\
    \ k=i;k<n&&days[k]<days[i]+d;++k)cover[k]=1;}\n        eq(price==a.cost&&std::find(cover.begin(),cover.end(),0)==cover.end());\n\
    \    }\n}\nstatic void footprint(){\n    for(int l=0,pw=1;l<=8;++l,pw*=3)for(int\
    \ c=0;c<pw;++c){\n        std::string cmd(l,'G');int z=c;for(char& ch:cmd){ch=\"\
    GLR\"[z%3];z/=3;}\n        int dx=0,dy=1,x=0,y=0;std::set<P> seen;\n        bool\
    \ returned=false; for(int k=0;k<16;++k){\n            seen.emplace(x,y);\n   \
    \         for(char ch:cmd){\n                if(ch=='G'){x+=dx;y+=dy;seen.emplace(x,y);}\n\
    \                else if(ch=='L'){int ox=dx;dx=-dy;dy=ox;}\n                else{int\
    \ ox=dx;dx=dy;dy=-ox;}\n            }\n            if(x==0&&y==0&&dx==0&&dy==1)returned=true;\n\
    \        }\n        auto a=repeating_robot_footprint(cmd);eq(bool(a)==returned);\n\
    \        if(a){int xmin=0,ymin=0,xmax=0,ymax=0;\n            for(auto [u,v]:seen){xmin=std::min(xmin,u);xmax=std::max(xmax,u);ymin=std::min(ymin,v);ymax=std::max(ymax,v);}\n\
    \            eq(a->xmin==xmin&&a->xmax==xmax&&a->ymin==ymin&&a->ymax==ymax);}\n\
    \    }\n}\nint main(){timetable();rush();closures_and_hub();shortcut();fuel();tires();dispatch();passes();footprint();\n\
    \    std::cout<<checks<<\" transport assertions passed\\n\";}\n"
  code: "#include \"daily/algorithm/FirstDeparturePassenger.hpp\"\n#include \"daily/algorithm/ReciprocalDelayRoute.hpp\"\
    \n#include \"daily/algorithm/ForwardStationClosures.hpp\"\n#include \"daily/algorithm/MovableHubStops.hpp\"\
    \n#include \"daily/algorithm/TemporaryTreeShortcutWalk.hpp\"\n#include \"daily/algorithm/FuelCountedCityWalks.hpp\"\
    \n#include \"daily/algorithm/DegradingTireRace.hpp\"\n#include \"daily/algorithm/WeightedFifoServerDispatch.hpp\"\
    \n#include \"daily/algorithm/CalendarRidePasses.hpp\"\n#include \"daily/algorithm/RepeatingRobotFootprint.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    #include <numeric>\n#include <string>\nusing namespace eez::daily;\nusing V=std::vector<int>;using\
    \ P=std::pair<int,int>;using E=std::vector<P>;\nstatic std::mt19937 rng(1202701);\n\
    static int rnd(int k){return int(rng()%static_cast<unsigned>(k));}\nstatic int\
    \ checks=0;\nstatic void eq(bool b){assert(b);++checks;}\nstatic V graph_distance(int\
    \ n,const E& e,int s,int skip=-1,bool directed=false) {\n    V d(n,-1); if(s==skip)return\
    \ d;\n    d[s]=0;\n    // Bellman-Ford, not the sweep routines being checked.\n\
    \    for(int k=1;k<n;++k)for(auto [u,v]:e)if(u!=skip&&v!=skip){\n        if(d[u]>=0&&(d[v]==-1||d[v]>d[u]+1))d[v]=d[u]+1;\n\
    \        if(!directed && d[v]>=0&&(d[u]==-1||d[u]>d[v]+1))d[u]=d[v]+1;\n    }\n\
    \    return d;\n}\nstatic void timetable() {\n    for(int trial=0;trial<150;++trial){\n\
    \        int n=1+rnd(6),m=rnd(18);std::vector<PassengerTrip>a;\n        for(int\
    \ i=0;i<m;++i){int d=rnd(16)-3;a.push_back({rnd(n),rnd(n),d,d+1+rnd(5)});}\n \
    \       FirstDeparturePassenger index(n,a);\n        for(int s=0;s<n;++s)for(int\
    \ t=-3;t<15;++t)for(int z=t;z<=19;++z){\n            int v=s,now=t,on=-1;\n  \
    \          for(;;){\n                int best=-1;\n                for(int i=0;i<m;++i)if(a[i].from==v&&a[i].depart>=now&&a[i].depart<z&&\n\
    \                    (best==-1||a[i].depart<a[best].depart))best=i;\n        \
    \        if(best==-1)break;\n                if(a[best].arrive>=z){on=best;v=-1;break;}\n\
    \                v=a[best].to;now=static_cast<int>(a[best].arrive);\n        \
    \    }\n            auto actual=index.observe(s,t,z);eq(actual.station==v&&actual.trip==on);\n\
    \        }\n    }\n}\nstatic void rush() {\n    for(int trial=0;trial<500;++trial){\n\
    \        int n=1+rnd(5),m=rnd(10),start=rnd(5);std::vector<ReciprocalDelayArc>a;\n\
    \        for(int i=0;i<m;++i)a.push_back({rnd(n),rnd(n),rnd(6),rnd(33)});\n  \
    \      // Expand integer time with one-step wait edges; close all zero-cost edges\
    \ at each time.\n        constexpr int H=180;std::vector<V> active(H+1,V(n));active[start][0]=1;V\
    \ earliest(n,-1);\n        for(int t=start;t<=H;++t){\n            for(int k=0;k<n;++k)for(auto\
    \ [u,v,c,d]:a)if(active[t][u]){\n                int end=t+c+d/(t+1);if(end<=H)active[end][v]=1;\n\
    \            }\n            for(int v=0;v<n;++v)if(active[t][v]){\n          \
    \      if(earliest[v]<0)earliest[v]=t;\n                if(t<H)active[t+1][v]=1;\n\
    \            }\n        }\n        auto actual=reciprocal_delay_arrival(n,a,0,start);\n\
    \        for(int v=0;v<n;++v)eq(actual[v]==earliest[v]);\n    }\n    for(int d=0;d<=600;++d)for(int\
    \ start=0;start<35;++start){\n        std::vector<ReciprocalDelayArc>a{{0,1,3,d}};int\
    \ b=100000;\n        for(int x=start;x<start+d+2;++x)b=std::min(b,x+3+d/(x+1));\n\
    \        eq(reciprocal_delay_arrival(2,a,0,start)[1]==b);\n    }\n}\nstatic void\
    \ closures_and_hub(){\n    for(int trial=0;trial<2500;++trial){\n        int n=1+rnd(9);E\
    \ e;\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!rnd(4))e.emplace_back(i,j);\n\
    \        auto a=forward_station_closures(n,e);\n        for(int k=0;k<n;++k)eq(a[k]==graph_distance(n,e,0,k,true).back());\n\
    \        V loose;for(int i=0;i<n;++i)if(!rnd(3))loose.push_back(i);\n        int\
    \ s=rnd(n),t=rnd(n);V b=movable_hub_stops(n,e,loose,s,t);\n        for(int k=0;k<n;++k){E\
    \ augmented=e;for(int v:loose)augmented.emplace_back(v,k);\n            eq(b[k]==graph_distance(n,augmented,s)[t]);}\n\
    \    }\n}\nstatic void shortcut(){\n    for(int trial=0;trial<100;++trial){\n\
    \        int n=2+rnd(8);E e;for(int i=1;i<n;++i)e.emplace_back(i,rnd(i));\n  \
    \      HeavyLightDecomposition tree(n,e);\n        for(int it=0;it<10;++it){\n\
    \            int a=rnd(n),b=(a+1+rnd(n-1))%n,s=rnd(n);E aug=e;aug.emplace_back(a,b);\n\
    \            V q(n);q[s]=1;\n            for(int k=0;k<=18;++k){\n           \
    \     for(int t=0;t<n;++t)eq(temporary_tree_shortcut_walk(tree,a,b,s,t,k)==bool(q[t]));\n\
    \                V next(n);for(auto [u,v]:aug){next[v]|=q[u];next[u]|=q[v];}q=next;\n\
    \            }\n        }\n    }\n}\nstatic void fuel() {\n    for(int it=0;it<5000;++it){\n\
    \        int n=1+rnd(8),F=rnd(25),s=rnd(n),t=rnd(n);std::uint32_t mod=it%3?1+rnd(301):UINT32_MAX;\n\
    \        V x(n);std::iota(x.begin(),x.end(),-4);for(int i=1;i<n;++i)x[i]=x[i-1]+1+rnd(4);\n\
    \        std::shuffle(x.begin(),x.end(),rng);std::vector<std::vector<std::uint32_t>>\
    \ d(F+1,std::vector<std::uint32_t>(n));\n        for(int k=0;k<=F;++k)for(int\
    \ v=0;v<n;++v){\n            std::uint64_t z=v==t;\n            for(int w=0;w<n;++w)if(v!=w&&std::abs(x[w]-x[v])<=k)z+=d[k-std::abs(x[w]-x[v])][w];\n\
    \            d[k][v]=z%mod;\n        }\n        eq(fuel_counted_city_walks(x,s,t,F,mod)==d[F][s]);\n\
    \    }\n}\nstatic void tires() {\n    for(int it=0;it<1500;++it){\n        int\
    \ types=1+rnd(3),laps=rnd(8),change=rnd(12);\n        E input;for(int j=0;j<types;++j)input.emplace_back(1+rnd(6),2+rnd(4));\n\
    \        auto rec=[&](auto&& self,int done,int current,int next_time)->int{\n\
    \            if(done==laps)return 0;\n            int best=99999999;\n       \
    \     if(current>=0)best=next_time+self(self,done+1,current,next_time*input[current].second);\n\
    \            for(int j=0;j<types;++j){auto [f,r]=input[j];\n                best=std::min(best,(done?change:0)+f+self(self,done+1,j,f*r));}\n\
    \            return best;\n        };\n        eq(degrading_tire_race(input,change,laps)==rec(rec,0,-1,0));\n\
    \    }\n}\nstatic void dispatch(){\n    for(int it=0;it<2000;++it){\n        int\
    \ n=1+rnd(7),m=rnd(24);V weights(n);for(int& v:weights)v=rnd(9)-4;\n        std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ jobs;int t=0;\n        for(int j=0;j<m;++j){t+=rnd(3);jobs.emplace_back(t,rnd(7));}\n\
    \        auto a=weighted_fifo_dispatch(weights,jobs);\n        V avail(n);int\
    \ clock=0;\n        for(int i=0;i<m;++i){auto [ready,z]=jobs[i];clock=std::max(clock,static_cast<int>(ready));\n\
    \            while(*std::min_element(avail.begin(),avail.end())>clock)++clock;\n\
    \            int chosen=-1;for(int j=0;j<n;++j)if(avail[j]<=clock&&(chosen<0||weights[j]<weights[chosen]))chosen=j;\n\
    \            eq(a[i].server==chosen&&a[i].start==static_cast<unsigned>(clock));avail[chosen]=clock+z;}\n\
    \    }\n}\nstatic void passes(){\n    for(int it=0;it<2500;++it){int n=rnd(8),types=1+rnd(4);V\
    \ days(n);int v=-6;\n        for(int& x:days){v+=1+rnd(3);x=v;}E p;for(int i=0;i<types;++i)p.emplace_back(1+rnd(6),rnd(9));\n\
    \        V brute(1<<n,100000);brute[0]=0;\n        for(int mask=0;mask<(1<<n);++mask)for(int\
    \ i=0;i<n;++i)for(auto [d,c]:p){\n            int z=mask;for(int j=i;j<n&&days[j]<days[i]+d;++j)z|=1<<j;\n\
    \            brute[z]=std::min(brute[z],brute[mask]+c);\n        }\n        auto\
    \ a=calendar_ride_passes(days,p);eq(a.cost==brute.back());V cover(n);int price=0;\n\
    \        for(auto [i,j]:a.buys){auto [d,c]=p.at(j);price+=c;\n            for(int\
    \ k=i;k<n&&days[k]<days[i]+d;++k)cover[k]=1;}\n        eq(price==a.cost&&std::find(cover.begin(),cover.end(),0)==cover.end());\n\
    \    }\n}\nstatic void footprint(){\n    for(int l=0,pw=1;l<=8;++l,pw*=3)for(int\
    \ c=0;c<pw;++c){\n        std::string cmd(l,'G');int z=c;for(char& ch:cmd){ch=\"\
    GLR\"[z%3];z/=3;}\n        int dx=0,dy=1,x=0,y=0;std::set<P> seen;\n        bool\
    \ returned=false; for(int k=0;k<16;++k){\n            seen.emplace(x,y);\n   \
    \         for(char ch:cmd){\n                if(ch=='G'){x+=dx;y+=dy;seen.emplace(x,y);}\n\
    \                else if(ch=='L'){int ox=dx;dx=-dy;dy=ox;}\n                else{int\
    \ ox=dx;dx=dy;dy=-ox;}\n            }\n            if(x==0&&y==0&&dx==0&&dy==1)returned=true;\n\
    \        }\n        auto a=repeating_robot_footprint(cmd);eq(bool(a)==returned);\n\
    \        if(a){int xmin=0,ymin=0,xmax=0,ymax=0;\n            for(auto [u,v]:seen){xmin=std::min(xmin,u);xmax=std::max(xmax,u);ymin=std::min(ymin,v);ymax=std::max(ymax,v);}\n\
    \            eq(a->xmin==xmin&&a->xmax==xmax&&a->ymin==ymin&&a->ymax==ymax);}\n\
    \    }\n}\nint main(){timetable();rush();closures_and_hub();shortcut();fuel();tires();dispatch();passes();footprint();\n\
    \    std::cout<<checks<<\" transport assertions passed\\n\";}\n"
  dependsOn:
  - daily/algorithm/FirstDeparturePassenger.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ReciprocalDelayRoute.hpp
  - daily/algorithm/ForwardStationClosures.hpp
  - daily/algorithm/MovableHubStops.hpp
  - daily/algorithm/TemporaryTreeShortcutWalk.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/algorithm/FuelCountedCityWalks.hpp
  - daily/algorithm/DegradingTireRace.hpp
  - daily/algorithm/WeightedFifoServerDispatch.hpp
  - daily/algorithm/CalendarRidePasses.hpp
  - daily/algorithm/RepeatingRobotFootprint.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_01.cpp
- /library/tests/sequence_transport/batch2_01.cpp.html
title: tests/sequence_transport/batch2_01.cpp
---

---
data:
  _extendedDependsOn:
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
    path: daily/algorithm/MovableHubStops.hpp
    title: "\u672A\u5B9A\u7AEF\u70B9\u3092\u4E00\u9802\u70B9\u306B\u307E\u3068\u3081\
      \u3066\u8FFD\u52A0\u3057\u305F\u30B0\u30E9\u30D5\u306E\u5168\u5019\u88DC\u6700\
      \u77ED\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/ReciprocalDelayRoute.hpp
    title: "\u8FBA\u79FB\u52D5\u6642\u9593 c+floor(d/(t+1)) \u306E\u6700\u65E9\u5230\
      \u7740\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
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
    #line 5 \"tests/sequence_transport/official2_01.cpp\"\n#include <iostream>\n#include\
    \ <string>\nint main(int argc,char** argv) {\n    if(argc!=2)return 1;\n    using\
    \ namespace eez::daily;\n    std::string mode=argv[1];int n,m;std::cin>>n>>m;\n\
    \    if(mode==\"abc212_f\"){\n        int q;std::cin>>q;std::vector<PassengerTrip>\
    \ a(m);\n        for(auto& [u,v,s,e]:a){std::cin>>u>>v>>s>>e;--u;--v;}\n     \
    \   FirstDeparturePassenger path(n,a);\n        while(q--){int x,y,z;std::cin>>x>>y>>z;auto\
    \ pos=path.observe(y-1,x,z);\n            if(pos.trip<0)std::cout<<pos.station+1<<'\\\
    n';\n            else std::cout<<a[pos.trip].from+1<<' '<<a[pos.trip].to+1<<'\\\
    n';\n        }\n    }else if(mode==\"abc204_e\"){\n        std::vector<ReciprocalDelayArc>\
    \ a;\n        while(m--){int u,v,c,d;std::cin>>u>>v>>c>>d;--u;--v;a.push_back({u,v,c,d});a.push_back({v,u,c,d});}\n\
    \        std::cout<<reciprocal_delay_arrival(n,a,0).back()<<'\\n';\n    }else\
    \ if(mode==\"abc291_f\"){\n        std::vector<std::pair<int,int>> a;\n      \
    \  for(int i=0;i<n;++i){std::string row;std::cin>>row;for(int k=0;k<m;++k)if(row[k]=='1')a.emplace_back(i,i+k+1);}\n\
    \        auto z=forward_station_closures(n,a);\n        for(int k=1;k<n-1;++k)std::cout<<z[k]<<'\
    \ ';\n    }else if(mode==\"abc257_f\"){\n        std::vector<std::pair<int,int>>\
    \ a;std::vector<int> loose;\n        while(m--){int u,v;std::cin>>u>>v;if(u==0)loose.push_back(v-1);else\
    \ a.emplace_back(u-1,v-1);}\n        for(int d:movable_hub_stops(n,a,loose,0,n-1))std::cout<<d<<'\
    \ ';\n    }else return 1;\n}\n"
  code: "#include \"daily/algorithm/FirstDeparturePassenger.hpp\"\n#include \"daily/algorithm/ReciprocalDelayRoute.hpp\"\
    \n#include \"daily/algorithm/ForwardStationClosures.hpp\"\n#include \"daily/algorithm/MovableHubStops.hpp\"\
    \n#include <iostream>\n#include <string>\nint main(int argc,char** argv) {\n \
    \   if(argc!=2)return 1;\n    using namespace eez::daily;\n    std::string mode=argv[1];int\
    \ n,m;std::cin>>n>>m;\n    if(mode==\"abc212_f\"){\n        int q;std::cin>>q;std::vector<PassengerTrip>\
    \ a(m);\n        for(auto& [u,v,s,e]:a){std::cin>>u>>v>>s>>e;--u;--v;}\n     \
    \   FirstDeparturePassenger path(n,a);\n        while(q--){int x,y,z;std::cin>>x>>y>>z;auto\
    \ pos=path.observe(y-1,x,z);\n            if(pos.trip<0)std::cout<<pos.station+1<<'\\\
    n';\n            else std::cout<<a[pos.trip].from+1<<' '<<a[pos.trip].to+1<<'\\\
    n';\n        }\n    }else if(mode==\"abc204_e\"){\n        std::vector<ReciprocalDelayArc>\
    \ a;\n        while(m--){int u,v,c,d;std::cin>>u>>v>>c>>d;--u;--v;a.push_back({u,v,c,d});a.push_back({v,u,c,d});}\n\
    \        std::cout<<reciprocal_delay_arrival(n,a,0).back()<<'\\n';\n    }else\
    \ if(mode==\"abc291_f\"){\n        std::vector<std::pair<int,int>> a;\n      \
    \  for(int i=0;i<n;++i){std::string row;std::cin>>row;for(int k=0;k<m;++k)if(row[k]=='1')a.emplace_back(i,i+k+1);}\n\
    \        auto z=forward_station_closures(n,a);\n        for(int k=1;k<n-1;++k)std::cout<<z[k]<<'\
    \ ';\n    }else if(mode==\"abc257_f\"){\n        std::vector<std::pair<int,int>>\
    \ a;std::vector<int> loose;\n        while(m--){int u,v;std::cin>>u>>v;if(u==0)loose.push_back(v-1);else\
    \ a.emplace_back(u-1,v-1);}\n        for(int d:movable_hub_stops(n,a,loose,0,n-1))std::cout<<d<<'\
    \ ';\n    }else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/FirstDeparturePassenger.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ReciprocalDelayRoute.hpp
  - daily/algorithm/ForwardStationClosures.hpp
  - daily/algorithm/MovableHubStops.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_01.cpp
- /library/tests/sequence_transport/official2_01.cpp.html
title: tests/sequence_transport/official2_01.cpp
---

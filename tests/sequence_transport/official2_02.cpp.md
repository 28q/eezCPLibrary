---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoosterCheckpointTour.hpp
    title: "\u5FC5\u9808\u70B9\u306E\u5DE1\u56DE\u3068\u521D\u56DE\u8A2A\u554F\u3067\
      \u901F\u5EA6\u304C\u500D\u5897\u3059\u308B\u8FFD\u52A0\u70B9\u306E\u7D4C\u8DEF\
      \u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/DailyRelayRadius.hpp
    title: "\u65E5\u5225\u8DDD\u96E2\u95BE\u5024\u3067\u53CD\u5FA9\u3059\u308B\u591A\
      \u59CB\u70B9\u30B0\u30E9\u30D5\u5230\u9054\u306E\u521D\u56DE\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/SignedTreeItinerary.hpp
    title: "\u6728\u306E\u6307\u5B9A\u7D4C\u8DEF\u5217\u306E\u8FBA\u901A\u904E\u983B\
      \u5EA6\u306E\u7B26\u53F7\u4ED8\u304D\u7DCF\u548C\u306E\u6570\u3048\u4E0A\u3052"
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
  bundledCode: "#line 2 \"daily/algorithm/DailyRelayRadius.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyRelayRadius.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DailyRelayRadius.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct DailyRelayRoad { int u,v;std::uint32_t length; };\ninline std::vector<int>\
    \ daily_relay_radius(int n,std::span<const DailyRelayRoad> roads,\n          \
    \   std::span<const int> seeds,std::span<const std::uint32_t> budgets) {\n   \
    \ using namespace transport_detail;check(n>=0);size(budgets.size());\n    using\
    \ Item=std::pair<std::uint64_t,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<>>;\n\
    \    std::vector<std::vector<std::pair<int,std::uint32_t>>> adj(n);\n    for(auto\
    \ [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);adj[a].emplace_back(b,w);adj[b].emplace_back(a,w);}\n\
    \    Heap future;std::vector<int> day(n,-1);\n    for(int s:seeds){check(s>=0&&s<n);if(day[s]!=-1)continue;day[s]=0;\n\
    \        for(auto [v,w]:adj[s])future.emplace(w,v);}\n    for(std::size_t d=0;d<budgets.size();++d){\n\
    \        const std::uint64_t limit=budgets[d];Heap today;\n        while(!future.empty()&&future.top().first<=limit){today.push(future.top());future.pop();}\n\
    \        while(!today.empty()){\n            auto [cost,v]=today.top();today.pop();if(day[v]!=-1)continue;day[v]=static_cast<int>(d+1);\n\
    \            for(auto [u,w]:adj[v])if(day[u]==-1){\n                if(cost+w<=limit)today.emplace(cost+w,u);\n\
    \                future.emplace(w,u);\n            }\n        }\n    }\n    return\
    \ day;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BoosterCheckpointTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoosterCheckpointTour.hpp.html\n\
    #line 4 \"daily/algorithm/BoosterCheckpointTour.hpp\"\n#include <bit>\n#include\
    \ <cmath>\n#line 7 \"daily/algorithm/BoosterCheckpointTour.hpp\"\n\nnamespace\
    \ eez::daily {\ninline double booster_checkpoint_tour(std::span<const std::pair<int,int>>\
    \ required,\n                                         std::span<const std::pair<int,int>>\
    \ boosts) {\n    if(required.size()>20||boosts.size()>20-required.size())throw\
    \ std::length_error(\"at most 20 checkpoints\");\n    if(required.empty())return\
    \ 0.;\n    std::vector<std::pair<int,int>> p(required.begin(),required.end());p.insert(p.end(),boosts.begin(),boosts.end());\n\
    \    int n=static_cast<int>(p.size());unsigned all=1u<<n,must=(1u<<required.size())-1;\n\
    \    std::vector<double> origin(n),between(n*n);\n    for(int i=0;i<n;++i){origin[i]=std::hypot(double(p[i].first),double(p[i].second));\n\
    \        for(int j=0;j<n;++j)between[i*n+j]=std::hypot(double(p[i].first)-p[j].first,double(p[i].second)-p[j].second);}\n\
    \    const double inf=std::numeric_limits<double>::infinity();\n    std::vector<double>d(std::size_t(all)*n,inf);\n\
    \    for(int i=0;i<n;++i)d[(1u<<i)*n+i]=origin[i];\n    double best=inf;\n   \
    \ for(unsigned mask=1;mask<all;++mask){\n        double pace=std::ldexp(1.,-std::popcount(mask&~must));\n\
    \        for(unsigned used=mask;used;used&=used-1){int i=std::countr_zero(used);\n\
    \            const double now=d[mask*n+i];if((mask&must)==must)best=std::min(best,now+pace*origin[i]);\n\
    \            for(unsigned todo=(all-1)^mask;todo;todo&=todo-1){int j=std::countr_zero(todo);\n\
    \                auto& dest=d[(mask|(1u<<j))*n+j];dest=std::min(dest,now+pace*between[i*n+j]);}\n\
    \        }\n    }return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SignedTreeItinerary.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedTreeItinerary.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/SignedTreeItinerary.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t signed_tree_itinerary(const HeavyLightDecomposition&\
    \ tree,std::span<const int> stops,\n                 std::int64_t target,std::uint32_t\
    \ mod,std::size_t max_target){\n    using namespace transport_detail;size(stops.size());check(mod!=0);\n\
    \    int n=tree.size();std::vector<std::int64_t> count(n);\n    for(int v:stops)check(v>=0&&v<n);\n\
    \    for(std::size_t i=1;i<stops.size();++i){int a=stops[i-1],b=stops[i],p=tree.lca(a,b);\n\
    \        ++count[a];++count[b];count[p]-=2;}\n    U total=0;\n    for(int j=n;j-->1;){int\
    \ v=tree.vertex_at(j);total+=static_cast<U>(count[v]);count[tree.parent(v)]+=count[v];}\n\
    \    U k=target>=0?U(target):U(-(target+1))+1;\n    if(k>total||(total-k)%2)return\
    \ 0;\n    U half=(total-k)/2;\n    if(half>max_target||half>=std::vector<std::uint32_t>().max_size())throw\
    \ std::length_error(\"tree route target\");\n    auto h=static_cast<std::size_t>(half);\n\
    \    std::vector<std::uint32_t> d(h+1);d[0]=1%mod;\n    for(int j=1;j<n;++j){\n\
    \        U w=static_cast<U>(count[tree.vertex_at(j)]);if(w>h)continue;\n     \
    \   for(std::size_t v=h+1;v-->static_cast<std::size_t>(w);)\n            d[v]=(U(d[v])+d[v-static_cast<std::size_t>(w)])%mod;\n\
    \    }return d[h];\n}\n} // namespace eez::daily\n#line 4 \"tests/sequence_transport/official2_02.cpp\"\
    \n#include <iostream>\n#include <iomanip>\n#include <string>\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;\n    using namespace eez::daily;std::string mode=argv[1];int n,m;std::cin>>n>>m;\n\
    \    if(mode==\"abc307_f\"){\n        std::vector<DailyRelayRoad> e(m);for(auto&\
    \ [a,b,w]:e){std::cin>>a>>b>>w;--a;--b;}\n        int k;std::cin>>k;std::vector<int>s(k);for(int&\
    \ v:s){std::cin>>v;--v;}\n        int d;std::cin>>d;std::vector<std::uint32_t>\
    \ budgets(d);for(auto& x:budgets)std::cin>>x;\n        for(int a:daily_relay_radius(n,e,s,budgets))std::cout<<a<<'\\\
    n';\n    }else if(mode==\"abc274_e\"){\n        std::vector<std::pair<int,int>>\
    \ a(n),b(m);\n        for(auto* ar:{&a,&b})for(auto& [x,y]:*ar)std::cin>>x>>y;\n\
    \        std::cout<<std::setprecision(16)<<booster_checkpoint_tour(a,b)<<'\\n';\n\
    \    }else if(mode==\"abc222_e\"){\n        int k;std::cin>>k;std::vector<int>\
    \ route(m);for(int& x:route){std::cin>>x;--x;}\n        std::vector<std::pair<int,int>>\
    \ edges(n-1);for(auto& [u,v]:edges){std::cin>>u>>v;--u;--v;}\n        HeavyLightDecomposition\
    \ h(n,edges);std::cout<<signed_tree_itinerary(h,route,k,998244353,100000)<<'\\\
    n';\n    }else return 1;\n}\n"
  code: "#include \"daily/algorithm/DailyRelayRadius.hpp\"\n#include \"daily/algorithm/BoosterCheckpointTour.hpp\"\
    \n#include \"daily/algorithm/SignedTreeItinerary.hpp\"\n#include <iostream>\n\
    #include <iomanip>\n#include <string>\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;\n    using namespace eez::daily;std::string mode=argv[1];int n,m;std::cin>>n>>m;\n\
    \    if(mode==\"abc307_f\"){\n        std::vector<DailyRelayRoad> e(m);for(auto&\
    \ [a,b,w]:e){std::cin>>a>>b>>w;--a;--b;}\n        int k;std::cin>>k;std::vector<int>s(k);for(int&\
    \ v:s){std::cin>>v;--v;}\n        int d;std::cin>>d;std::vector<std::uint32_t>\
    \ budgets(d);for(auto& x:budgets)std::cin>>x;\n        for(int a:daily_relay_radius(n,e,s,budgets))std::cout<<a<<'\\\
    n';\n    }else if(mode==\"abc274_e\"){\n        std::vector<std::pair<int,int>>\
    \ a(n),b(m);\n        for(auto* ar:{&a,&b})for(auto& [x,y]:*ar)std::cin>>x>>y;\n\
    \        std::cout<<std::setprecision(16)<<booster_checkpoint_tour(a,b)<<'\\n';\n\
    \    }else if(mode==\"abc222_e\"){\n        int k;std::cin>>k;std::vector<int>\
    \ route(m);for(int& x:route){std::cin>>x;--x;}\n        std::vector<std::pair<int,int>>\
    \ edges(n-1);for(auto& [u,v]:edges){std::cin>>u>>v;--u;--v;}\n        HeavyLightDecomposition\
    \ h(n,edges);std::cout<<signed_tree_itinerary(h,route,k,998244353,100000)<<'\\\
    n';\n    }else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/DailyRelayRadius.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/BoosterCheckpointTour.hpp
  - daily/algorithm/SignedTreeItinerary.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_02.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_02.cpp
- /library/tests/sequence_transport/official2_02.cpp.html
title: tests/sequence_transport/official2_02.cpp
---

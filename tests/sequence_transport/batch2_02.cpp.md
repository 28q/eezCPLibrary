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
    path: daily/algorithm/EscapeTreeBlockers.hpp
    title: "\u6728\u306E\u8FFD\u8DE1\u30B2\u30FC\u30E0\u3067\u59CB\u70B9\u304B\u3089\
      \u5168\u8449\u3078\u306E\u8131\u51FA\u3092\u9632\u3050\u6700\u5C11\u8FFD\u8DE1\
      \u5074\u59CB\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/GroupedArrivalQueue.hpp
    title: "\u540C\u6240\u5C5E\u306E\u6700\u5F8C\u5C3E\u306B\u7D9A\u3051\u3066\u4E26\
      \u3076\u30C1\u30FC\u30E0\u5F85\u3061\u884C\u5217"
  - icon: ':warning:'
    path: daily/algorithm/MinimumDanceStage.hpp
    title: "\u9806\u5E8F\u56FA\u5B9A\u30BF\u30B9\u30AF\u3092\u7DE0\u5207\u307E\u3067\
      \u306B\u51E6\u7406\u3059\u308B\u6700\u5C0F\u4E26\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NonpreemptiveSeniority.hpp
    title: "\u5230\u7740\u6642\u523B\u4ED8\u304D\u975E\u5272\u8FBC\u512A\u5148\u9806\
      \u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\u306E\u958B\u59CB\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RestStopLeadRewards.hpp
    title: "\u4E00\u6B21\u5143\u4F4D\u7F6E\u3054\u3068\u306E\u7D2F\u7A4D\u6642\u9593\
      \u4E88\u7B97\u4ED8\u304D\u7DDA\u5F62\u5229\u5F97\u914D\u5206\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SignedTreeItinerary.hpp
    title: "\u6728\u306E\u6307\u5B9A\u7D4C\u8DEF\u5217\u306E\u8FBA\u901A\u904E\u983B\
      \u5EA6\u306E\u7B26\u53F7\u4ED8\u304D\u7DCF\u548C\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/TwoNavigatorComplaints.hpp
    title: "\u4E8C\u3064\u306E\u8FBA\u8CBB\u7528\u4F53\u7CFB\u306E\u6700\u77ED\u8DEF\
      \u304B\u3089\u306E\u9038\u8131\u6570\u5408\u8A08\u306E\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/TwoTravelerPiggyback.hpp
    title: "\u4E8C\u59CB\u70B9\u304B\u3089\u5171\u901A\u7D42\u70B9\u3078\u306E\u5408\
      \u6D41\u524D\u5F8C\u306E\u8FBA\u5358\u4FA1\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF"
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
    \ day;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GroupedArrivalQueue.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedArrivalQueue.hpp.html\n\
    #line 4 \"daily/algorithm/GroupedArrivalQueue.hpp\"\n#include <deque>\n#include\
    \ <optional>\n\nnamespace eez::daily {\nclass GroupedArrivalQueue {\n    std::vector<std::deque<int>>\
    \ members;\n    std::deque<int> teams;\npublic:\n    explicit GroupedArrivalQueue(int\
    \ n){transport_detail::check(n>=0);members.resize(n);}\n    void enter(int team,int\
    \ person){\n        transport_detail::check(team>=0&&static_cast<std::size_t>(team)<members.size());\n\
    \        if(members[team].empty())teams.push_back(team);\n        members[team].push_back(person);\n\
    \    }\n    std::optional<int> leave(){\n        if(teams.empty())return {};\n\
    \        int t=teams.front(),p=members[t].front();members[t].pop_front();\n  \
    \      if(members[t].empty())teams.pop_front();\n        return p;\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumDanceStage.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDanceStage.hpp.html\n\
    #line 7 \"daily/algorithm/MinimumDanceStage.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<int> minimum_dance_stage(std::span<const std::uint32_t> d,std::uint64_t\
    \ deadline) {\n    int n=transport_detail::size(d.size());\n    if(!n)return 0;\n\
    \    for(auto x:d)if(x>deadline)return {};\n    auto ok=[&](int k){\n        std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>>\
    \ q;\n        for(auto x:d){\n            std::uint64_t t=0;\n            if(static_cast<int>(q.size())==k){t=q.top();q.pop();}\n\
    \            if(x>deadline-t)return false;\n            q.push(t+x);\n       \
    \ }\n        return true;\n    };\n    int l=1,r=n;\n    while(l<r){int m=l+(r-l)/2;if(ok(m))r=m;else\
    \ l=m+1;}\n    return l;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RestStopLeadRewards.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RestStopLeadRewards.hpp.html\n\
    #line 5 \"daily/algorithm/RestStopLeadRewards.hpp\"\n\nnamespace eez::daily {\n\
    struct RestLeadPlan{std::uint64_t reward=0;std::vector<std::pair<int,std::uint64_t>>\
    \ rests;};\ninline RestLeadPlan rest_stop_lead_rewards(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ stops,\n                                          std::uint32_t lead_per_unit){\n\
    \    using namespace transport_detail;int n=size(stops.size());\n    for(int i=1;i<n;++i)check(stops[i-1].first<stops[i].first);\n\
    \    std::vector<int> selected;std::uint32_t high=0;\n    for(int i=n;i-->0;)if(stops[i].second>high){high=stops[i].second;selected.push_back(i);}\n\
    \    RestLeadPlan p;std::uint32_t prev=0;\n    for(auto it=selected.rbegin();it!=selected.rend();++it){\n\
    \        auto [x,price]=stops[*it];auto time=U(x-prev)*lead_per_unit;\n      \
    \  if(time>std::numeric_limits<U>::max()/price)throw std::overflow_error(\"rest\
    \ stop reward\");\n        p.reward=add(p.reward,time*price);\n        if(time)p.rests.emplace_back(*it,time);\n\
    \        prev=x;\n    }\n    return p;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/TwoNavigatorComplaints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNavigatorComplaints.hpp.html\n\
    #line 7 \"daily/algorithm/TwoNavigatorComplaints.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NavigatorRoad{int u,v;std::uint32_t a,b;};\ninline int two_navigator_complaints(int\
    \ n,std::span<const NavigatorRoad> roads,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(roads.size());\n\
    \    std::vector<std::vector<int>> out(n),back(n);int id=0;\n    for(auto [u,v,a,b]:roads){check(u>=0&&u<n&&v>=0&&v<n&&a>0&&b>0);out[u].push_back(id);back[v].push_back(id++);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();\n    auto sp=[&](const auto&\
    \ adj,int source,bool reverse,auto weight){\n        using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>>\
    \ q;\n        std::vector<U> d(n,inf);d[source]=0;q.emplace(0,source);\n     \
    \   while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;\n      \
    \      for(int j:adj[u]){auto e=roads[j];int v=reverse?e.u:e.v;U y=x+weight(e);\n\
    \                if(y<d[v]){d[v]=y;q.emplace(y,v);}}\n        }return d;\n   \
    \ };\n    auto a=sp(back,t,true,[](auto e){return e.a;});\n    if(a[s]==inf)return\
    \ -1;\n    auto b=sp(back,t,true,[](auto e){return e.b;});\n    auto d=sp(out,s,false,[&](auto\
    \ e){\n        if(a[e.v]==inf)return 2;\n        return int(a[e.u]!=a[e.v]+e.a)+int(b[e.u]!=b[e.v]+e.b);\n\
    \    });\n    if(d[t]>static_cast<U>(std::numeric_limits<int>::max()))throw std::overflow_error(\"\
    navigation penalties\");\n    return static_cast<int>(d[t]);\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/TwoTravelerPiggyback.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTravelerPiggyback.hpp.html\n\
    #line 7 \"daily/algorithm/TwoTravelerPiggyback.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::pair<std::uint64_t,int>> two_traveler_piggyback(int\
    \ n,\n      std::span<const std::pair<int,int>> roads,int a,int b,int t,std::uint32_t\
    \ ca,std::uint32_t cb,std::uint32_t joint){\n    using namespace transport_detail;auto\
    \ valid=[&](int v){return v>=0&&v<n;};\n    check(valid(a)&&valid(b)&&valid(t));std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:roads){check(valid(u)&&valid(v));g[u].push_back(v);g[v].push_back(u);}\n\
    \    auto bfs=[&](int s){std::vector<int>d(n,-1);std::queue<int>q;d[s]=0;q.push(s);\n\
    \        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}return\
    \ d;};\n    auto x=bfs(a),y=bfs(b),z=bfs(t);if(x[t]<0||y[t]<0)return {};\n   \
    \ std::pair<U,int> best{U(x[t])*ca+U(y[t])*cb,t};\n    for(int i=0;i<n;++i)if(x[i]>=0){\n\
    \        U apart=U(x[i])*ca+U(y[i])*cb,shared=U(z[i])*joint;\n        if(shared>std::numeric_limits<U>::max()-apart)continue;\n\
    \        best=std::min(best,std::pair{apart+shared,i});\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BoosterCheckpointTour.hpp\"\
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
    \    }return d[h];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NonpreemptiveSeniority.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonpreemptiveSeniority.hpp.html\n\
    #line 5 \"daily/algorithm/NonpreemptiveSeniority.hpp\"\n#include <numeric>\n#line\
    \ 8 \"daily/algorithm/NonpreemptiveSeniority.hpp\"\n\nnamespace eez::daily {\n\
    struct SeniorityServicePlan {std::vector<std::uint64_t> start;std::uint64_t max_wait=0;};\n\
    inline SeniorityServicePlan nonpreemptive_seniority(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ jobs){\n    int n=transport_detail::size(jobs.size());std::vector<int> order(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){return jobs[i].first<jobs[j].first;});\n\
    \    std::priority_queue<int,std::vector<int>,std::greater<>> waiting;int k=0;std::uint64_t\
    \ t=0;\n    SeniorityServicePlan p{std::vector<std::uint64_t>(n),0};\n    while(k<n||!waiting.empty()){\n\
    \        if(waiting.empty())t=std::max<std::uint64_t>(t,jobs[order[k]].first);\n\
    \        while(k<n&&jobs[order[k]].first<=t)waiting.push(order[k++]);\n      \
    \  int i=waiting.top();waiting.pop();p.start[i]=t;\n        p.max_wait=std::max(p.max_wait,t-jobs[i].first);t+=jobs[i].second;\n\
    \    }return p;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EscapeTreeBlockers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeTreeBlockers.hpp.html\n\
    #line 5 \"daily/algorithm/EscapeTreeBlockers.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<int> escape_tree_blockers(std::span<const int> parent) {\n\
    \    transport_detail::Tree tree(parent);int n=tree.n;\n    std::vector<int> leaf(n,-1),d(n);std::queue<int>\
    \ q;\n    for(int i=0;i<n;++i)if(tree.child[i].size()+(parent[i]!=-1)<=1){leaf[i]=i;q.push(i);}\n\
    \    auto visit=[&](int u,int v){if(v>=0&&leaf[v]==-1){d[v]=d[u]+1;leaf[v]=leaf[u];q.push(v);}};\n\
    \    while(!q.empty()){int u=q.front();q.pop();visit(u,parent[u]);for(int v:tree.child[u])visit(u,v);}\n\
    \    std::vector<int> chosen; q.push(tree.root);\n    while(!q.empty()){\n   \
    \     int u=q.front();q.pop();\n        if(d[u]<=tree.depth[u]){chosen.push_back(leaf[u]);continue;}\n\
    \        for(int v:tree.child[u])q.push(v);\n    }\n    return chosen;\n}\n} //\
    \ namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_02.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n#line\
    \ 16 \"tests/sequence_transport/batch2_02.cpp\"\nusing namespace eez::daily;\n\
    using V=std::vector<int>;using P=std::pair<int,int>;using E=std::vector<P>;\n\
    using U=std::uint32_t;using W=std::uint64_t;\nstatic int checks=0;static void\
    \ eq(bool b){assert(b);++checks;}\nstatic std::mt19937 rng(20261227);static int\
    \ rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}\nstatic\
    \ const int INF=1<<26;\nstatic std::vector<V> distances(int n,const E& roads){\n\
    \    std::vector<V>d(n,V(n,INF));for(int i=0;i<n;++i)d[i][i]=0;\n    for(auto\
    \ [a,b]:roads)d[a][b]=d[b][a]=1;\n    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n    return d;\n}\nstatic\
    \ void relay(){\n    for(int it=0;it<4000;++it){int n=1+rnd(10),D=rnd(8);std::vector<DailyRelayRoad>e;\n\
    \        std::vector<V> d(n,V(n,INF));for(int v=0;v<n;++v)d[v][v]=0;\n       \
    \ for(int a=0;a<n;++a)for(int b=a+1;b<n;++b)if(!rnd(4)){U w=rnd(8);e.push_back({a,b,w});d[a][b]=d[b][a]=w;}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        V seed,ans(n,-1);for(int i=0;i<n;++i)if(!rnd(3)){seed.push_back(i);ans[i]=0;}\n\
    \        std::vector<U> budgets(D);for(int k=1;k<=D;++k){budgets[k-1]=rnd(15);\n\
    \            V next=ans;for(int i=0;i<n;++i)if(ans[i]>=0)for(int j=0;j<n;++j)\n\
    \                if(next[j]<0&&static_cast<U>(d[i][j])<=budgets[k-1])next[j]=k;\n\
    \            ans=std::move(next);\n        }\n        eq(daily_relay_radius(n,e,seed,budgets)==ans);\n\
    \    }\n}\nstatic void grouped(){\n    for(int it=0;it<300;++it){int n=1+rnd(10);GroupedArrivalQueue\
    \ q(n);E line;\n        for(int i=0;i<100;++i){\n            if(rnd(2)){int t=rnd(n),pos=-1;\n\
    \                for(int j=0;j<static_cast<int>(line.size());++j)if(line[j].first==t)pos=j+1;\n\
    \                if(pos<0)line.emplace_back(t,i);else line.insert(line.begin()+pos,{t,i});q.enter(t,i);\n\
    \            }else if(line.empty())eq(!q.leave());else{eq(q.leave()==line.front().second);line.erase(line.begin());}\n\
    \        }\n        for(auto [t,id]:line){(void)t;eq(q.leave()==id);}eq(!q.leave());\n\
    \    }\n}\nstatic void stage(){\n    for(int it=0;it<3500;++it){int n=rnd(16);std::vector<U>d(n);for(auto&\
    \ w:d)w=rnd(14);\n        int deadline=rnd(40);std::optional<int> best;if(n==0)best=0;\n\
    \        for(int k=1;k<=n&&!best;++k){V t(k);\n            for(int x:d){auto j=std::min_element(t.begin(),t.end());*j+=x;}\n\
    \            if(*std::max_element(t.begin(),t.end())<=deadline)best=k;\n     \
    \   }eq(minimum_dance_stage(d,deadline)==best);\n    }\n}\nstatic void rest(){\n\
    \    for(int it=0;it<800;++it){int n=rnd(6),lead=rnd(4),pos=0;\n        std::vector<std::pair<U,U>>s;for(int\
    \ i=0;i<n;++i){pos+=1+rnd(3);s.emplace_back(pos,rnd(6));}\n        auto rec=[&](auto&&\
    \ self,int i,int used)->int{\n            if(i==n)return 0;\n            int best=0;\n\
    \            for(int j=0;j<=static_cast<int>(s[i].first)*lead-used;++j)\n    \
    \            best=std::max(best,j*static_cast<int>(s[i].second)+self(self,i+1,used+j));\n\
    \            return best;\n        };\n        auto a=rest_stop_lead_rewards(s,lead);eq(a.reward==static_cast<W>(rec(rec,0,0)));\n\
    \        W total=0,reward=0;int last=-1;for(auto [i,d]:a.rests){eq(i>last);last=i;total+=d;\n\
    \            eq(total<=s[i].first*lead);reward+=d*s[i].second;}eq(reward==a.reward);\n\
    \    }\n}\nstatic void gps(){\n    for(int it=0;it<1700;++it){int n=1+rnd(6),s=rnd(n),t=rnd(n);std::vector<NavigatorRoad>\
    \ e;\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(!rnd(5))e.push_back({i,j,U(1+rnd(6)),U(1+rnd(6))});\n\
    \        auto floyd=[&](auto weight){std::vector<V>d(n,V(n,INF));for(int v=0;v<n;++v)d[v][v]=0;\n\
    \            for(auto a:e)d[a.u][a.v]=std::min(d[a.u][a.v],weight(a));\n     \
    \       for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \            return d;\n        };\n        auto a=floyd([](auto x){return int(x.a);}),b=floyd([](auto\
    \ x){return int(x.b);});\n        auto c=floyd([&](auto x){return int(a[x.u][t]!=a[x.v][t]+int(x.a))+int(b[x.u][t]!=b[x.v][t]+int(x.b));});\n\
    \        eq(two_navigator_complaints(n,e,s,t)==(c[s][t]==INF?-1:c[s][t]));\n \
    \   }\n}\nstatic void piggy(){\n    for(int it=0;it<1000;++it){int n=1+rnd(6),s=rnd(n),t=rnd(n),g=rnd(n),a=rnd(6),b=rnd(6),c=rnd(6);E\
    \ e;\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!rnd(3))e.emplace_back(i,j);\n\
    \        // Explicit product of independent traveler locations, plus a separate\
    \ merged layer.\n        int N=n*n+n;V d(N,INF);d[s*n+t]=0;\n        for(int k=0;k<N;++k){for(int\
    \ u=0;u<n;++u){d[n*n+u]=std::min(d[n*n+u],d[u*n+u]);\n            for(auto [v,w]:e){\n\
    \                d[u*n+w]=std::min(d[u*n+w],d[u*n+v]+b);d[u*n+v]=std::min(d[u*n+v],d[u*n+w]+b);\n\
    \                d[w*n+u]=std::min(d[w*n+u],d[v*n+u]+a);d[v*n+u]=std::min(d[v*n+u],d[w*n+u]+a);\n\
    \            }}\n            for(auto [v,w]:e){d[n*n+w]=std::min(d[n*n+w],d[n*n+v]+c);d[n*n+v]=std::min(d[n*n+v],d[n*n+w]+c);}\n\
    \        }\n        auto p=two_traveler_piggyback(n,e,s,t,g,a,b,c);\n        eq((p?static_cast<int>(p->first):INF)==d[n*n+g]);\n\
    \        if(p){auto M=distances(n,e);eq(M[s][p->second]*a+M[t][p->second]*b+M[p->second][g]*c==d[n*n+g]);}\n\
    \    }\n}\nstatic void booster(){\n    for(int it=0;it<350;++it){int n=rnd(4),m=rnd(4);E\
    \ r(n),b(m);\n        for(auto* list:{&r,&b})for(auto& [x,y]:*list){x=rnd(9)-4;y=rnd(9)-4;}\n\
    \        double best=1e18;\n        for(int mask=0;mask<1<<m;++mask){V route(n);std::iota(route.begin(),route.end(),0);\n\
    \            for(int j=0;j<m;++j)if(mask>>j&1)route.push_back(n+j);\n        \
    \    do{P loc{0,0};double elapsed=0.,speed=1.;\n                for(int j:route){auto\
    \ next=j<n?r[j]:b[j-n];elapsed+=std::hypot(next.first-loc.first,next.second-loc.second)/speed;\n\
    \                    if(j>=n)speed*=2.;\n                    loc=next;\n     \
    \           }\n                best=std::min(best,elapsed+std::hypot(loc.first,loc.second)/speed);\n\
    \            }while(std::next_permutation(route.begin(),route.end()));\n     \
    \   }eq(std::abs(booster_checkpoint_tour(r,b)-best)<1e-9);\n    }\n}\nstatic void\
    \ sign_and_block(){\n    for(int it=0;it<650;++it){int n=1+rnd(9);E e;V p(n,-1),deg(n);for(int\
    \ i=1;i<n;++i){\n            p[i]=rnd(i);e.emplace_back(i,p[i]);++deg[i];++deg[p[i]];}\n\
    \        auto d=distances(n,e);HeavyLightDecomposition h(n,e);\n        V stops(rnd(9));for(int&\
    \ v:stops)v=rnd(n);V cnt(n);\n        for(std::size_t q=1;q<stops.size();++q)for(int\
    \ v=1;v<n;++v)\n            if(d[stops[q-1]][v]+1+d[p[v]][stops[q]]==d[stops[q-1]][stops[q]]\
    \ ||\n                d[stops[q-1]][p[v]]+1+d[v][stops[q]]==d[stops[q-1]][stops[q]])++cnt[v];\n\
    \        int aim=rnd(31)-15;U mod=1+rnd(300),ways=0;\n        for(int mask=0;mask<1<<(n-1);++mask){int\
    \ x=0;for(int v=1;v<n;++v)x+=(mask>>(v-1)&1)?cnt[v]:-cnt[v];ways+=x==aim;}\n \
    \       eq(signed_tree_itinerary(h,stops,aim,mod,100)==ways%mod);\n        V leaves;for(int\
    \ i=0;i<n;++i)if(deg[i]<=1)leaves.push_back(i);\n        auto covers=[&](const\
    \ V& guard){\n            for(int leaf:leaves){bool ok=false;\n              \
    \  for(int u=leaf;u>=0;u=p[u])for(int v:guard)if(d[v][u]<=d[0][u])ok=true;\n \
    \               if(!ok)return false;\n            }return true;};\n        int\
    \ best=n;for(unsigned m=0;m<1u<<leaves.size();++m){V guard;\n            for(std::size_t\
    \ i=0;i<leaves.size();++i)if(m>>i&1)guard.push_back(leaves[i]);\n            if(covers(guard))best=std::min(best,static_cast<int>(guard.size()));\n\
    \        }\n        auto x=escape_tree_blockers(p);eq(covers(x)&&int(x.size())==best);\n\
    \    }\n}\nstatic void senior(){\n    for(int it=0;it<1500;++it){int n=rnd(20);std::vector<std::pair<U,U>>\
    \ jobs(n);\n        for(auto& [a,d]:jobs){a=rnd(25);d=rnd(8);}\n        V done(n);std::vector<W>\
    \ start(n);U t=0,wait=0;\n        for(int k=0;k<n;){int v=0;while(v<n&&(done[v]||jobs[v].first>t))++v;\n\
    \            if(v==n){++t;continue;}start[v]=t;wait=std::max(wait,t-jobs[v].first);\n\
    \            t+=jobs[v].second;done[v]=1;++k;}\n        auto p=nonpreemptive_seniority(jobs);eq(p.start==start&&p.max_wait==wait);\n\
    \    }\n}\nint main(){relay();grouped();stage();rest();gps();piggy();booster();sign_and_block();senior();\n\
    \    std::cout<<checks<<\" transport assertions passed\\n\";}\n"
  code: "#include \"daily/algorithm/DailyRelayRadius.hpp\"\n#include \"daily/algorithm/GroupedArrivalQueue.hpp\"\
    \n#include \"daily/algorithm/MinimumDanceStage.hpp\"\n#include \"daily/algorithm/RestStopLeadRewards.hpp\"\
    \n#include \"daily/algorithm/TwoNavigatorComplaints.hpp\"\n#include \"daily/algorithm/TwoTravelerPiggyback.hpp\"\
    \n#include \"daily/algorithm/BoosterCheckpointTour.hpp\"\n#include \"daily/algorithm/SignedTreeItinerary.hpp\"\
    \n#include \"daily/algorithm/NonpreemptiveSeniority.hpp\"\n#include \"daily/algorithm/EscapeTreeBlockers.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    #include <numeric>\nusing namespace eez::daily;\nusing V=std::vector<int>;using\
    \ P=std::pair<int,int>;using E=std::vector<P>;\nusing U=std::uint32_t;using W=std::uint64_t;\n\
    static int checks=0;static void eq(bool b){assert(b);++checks;}\nstatic std::mt19937\
    \ rng(20261227);static int rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}\n\
    static const int INF=1<<26;\nstatic std::vector<V> distances(int n,const E& roads){\n\
    \    std::vector<V>d(n,V(n,INF));for(int i=0;i<n;++i)d[i][i]=0;\n    for(auto\
    \ [a,b]:roads)d[a][b]=d[b][a]=1;\n    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n    return d;\n}\nstatic\
    \ void relay(){\n    for(int it=0;it<4000;++it){int n=1+rnd(10),D=rnd(8);std::vector<DailyRelayRoad>e;\n\
    \        std::vector<V> d(n,V(n,INF));for(int v=0;v<n;++v)d[v][v]=0;\n       \
    \ for(int a=0;a<n;++a)for(int b=a+1;b<n;++b)if(!rnd(4)){U w=rnd(8);e.push_back({a,b,w});d[a][b]=d[b][a]=w;}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        V seed,ans(n,-1);for(int i=0;i<n;++i)if(!rnd(3)){seed.push_back(i);ans[i]=0;}\n\
    \        std::vector<U> budgets(D);for(int k=1;k<=D;++k){budgets[k-1]=rnd(15);\n\
    \            V next=ans;for(int i=0;i<n;++i)if(ans[i]>=0)for(int j=0;j<n;++j)\n\
    \                if(next[j]<0&&static_cast<U>(d[i][j])<=budgets[k-1])next[j]=k;\n\
    \            ans=std::move(next);\n        }\n        eq(daily_relay_radius(n,e,seed,budgets)==ans);\n\
    \    }\n}\nstatic void grouped(){\n    for(int it=0;it<300;++it){int n=1+rnd(10);GroupedArrivalQueue\
    \ q(n);E line;\n        for(int i=0;i<100;++i){\n            if(rnd(2)){int t=rnd(n),pos=-1;\n\
    \                for(int j=0;j<static_cast<int>(line.size());++j)if(line[j].first==t)pos=j+1;\n\
    \                if(pos<0)line.emplace_back(t,i);else line.insert(line.begin()+pos,{t,i});q.enter(t,i);\n\
    \            }else if(line.empty())eq(!q.leave());else{eq(q.leave()==line.front().second);line.erase(line.begin());}\n\
    \        }\n        for(auto [t,id]:line){(void)t;eq(q.leave()==id);}eq(!q.leave());\n\
    \    }\n}\nstatic void stage(){\n    for(int it=0;it<3500;++it){int n=rnd(16);std::vector<U>d(n);for(auto&\
    \ w:d)w=rnd(14);\n        int deadline=rnd(40);std::optional<int> best;if(n==0)best=0;\n\
    \        for(int k=1;k<=n&&!best;++k){V t(k);\n            for(int x:d){auto j=std::min_element(t.begin(),t.end());*j+=x;}\n\
    \            if(*std::max_element(t.begin(),t.end())<=deadline)best=k;\n     \
    \   }eq(minimum_dance_stage(d,deadline)==best);\n    }\n}\nstatic void rest(){\n\
    \    for(int it=0;it<800;++it){int n=rnd(6),lead=rnd(4),pos=0;\n        std::vector<std::pair<U,U>>s;for(int\
    \ i=0;i<n;++i){pos+=1+rnd(3);s.emplace_back(pos,rnd(6));}\n        auto rec=[&](auto&&\
    \ self,int i,int used)->int{\n            if(i==n)return 0;\n            int best=0;\n\
    \            for(int j=0;j<=static_cast<int>(s[i].first)*lead-used;++j)\n    \
    \            best=std::max(best,j*static_cast<int>(s[i].second)+self(self,i+1,used+j));\n\
    \            return best;\n        };\n        auto a=rest_stop_lead_rewards(s,lead);eq(a.reward==static_cast<W>(rec(rec,0,0)));\n\
    \        W total=0,reward=0;int last=-1;for(auto [i,d]:a.rests){eq(i>last);last=i;total+=d;\n\
    \            eq(total<=s[i].first*lead);reward+=d*s[i].second;}eq(reward==a.reward);\n\
    \    }\n}\nstatic void gps(){\n    for(int it=0;it<1700;++it){int n=1+rnd(6),s=rnd(n),t=rnd(n);std::vector<NavigatorRoad>\
    \ e;\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(!rnd(5))e.push_back({i,j,U(1+rnd(6)),U(1+rnd(6))});\n\
    \        auto floyd=[&](auto weight){std::vector<V>d(n,V(n,INF));for(int v=0;v<n;++v)d[v][v]=0;\n\
    \            for(auto a:e)d[a.u][a.v]=std::min(d[a.u][a.v],weight(a));\n     \
    \       for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \            return d;\n        };\n        auto a=floyd([](auto x){return int(x.a);}),b=floyd([](auto\
    \ x){return int(x.b);});\n        auto c=floyd([&](auto x){return int(a[x.u][t]!=a[x.v][t]+int(x.a))+int(b[x.u][t]!=b[x.v][t]+int(x.b));});\n\
    \        eq(two_navigator_complaints(n,e,s,t)==(c[s][t]==INF?-1:c[s][t]));\n \
    \   }\n}\nstatic void piggy(){\n    for(int it=0;it<1000;++it){int n=1+rnd(6),s=rnd(n),t=rnd(n),g=rnd(n),a=rnd(6),b=rnd(6),c=rnd(6);E\
    \ e;\n        for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!rnd(3))e.emplace_back(i,j);\n\
    \        // Explicit product of independent traveler locations, plus a separate\
    \ merged layer.\n        int N=n*n+n;V d(N,INF);d[s*n+t]=0;\n        for(int k=0;k<N;++k){for(int\
    \ u=0;u<n;++u){d[n*n+u]=std::min(d[n*n+u],d[u*n+u]);\n            for(auto [v,w]:e){\n\
    \                d[u*n+w]=std::min(d[u*n+w],d[u*n+v]+b);d[u*n+v]=std::min(d[u*n+v],d[u*n+w]+b);\n\
    \                d[w*n+u]=std::min(d[w*n+u],d[v*n+u]+a);d[v*n+u]=std::min(d[v*n+u],d[w*n+u]+a);\n\
    \            }}\n            for(auto [v,w]:e){d[n*n+w]=std::min(d[n*n+w],d[n*n+v]+c);d[n*n+v]=std::min(d[n*n+v],d[n*n+w]+c);}\n\
    \        }\n        auto p=two_traveler_piggyback(n,e,s,t,g,a,b,c);\n        eq((p?static_cast<int>(p->first):INF)==d[n*n+g]);\n\
    \        if(p){auto M=distances(n,e);eq(M[s][p->second]*a+M[t][p->second]*b+M[p->second][g]*c==d[n*n+g]);}\n\
    \    }\n}\nstatic void booster(){\n    for(int it=0;it<350;++it){int n=rnd(4),m=rnd(4);E\
    \ r(n),b(m);\n        for(auto* list:{&r,&b})for(auto& [x,y]:*list){x=rnd(9)-4;y=rnd(9)-4;}\n\
    \        double best=1e18;\n        for(int mask=0;mask<1<<m;++mask){V route(n);std::iota(route.begin(),route.end(),0);\n\
    \            for(int j=0;j<m;++j)if(mask>>j&1)route.push_back(n+j);\n        \
    \    do{P loc{0,0};double elapsed=0.,speed=1.;\n                for(int j:route){auto\
    \ next=j<n?r[j]:b[j-n];elapsed+=std::hypot(next.first-loc.first,next.second-loc.second)/speed;\n\
    \                    if(j>=n)speed*=2.;\n                    loc=next;\n     \
    \           }\n                best=std::min(best,elapsed+std::hypot(loc.first,loc.second)/speed);\n\
    \            }while(std::next_permutation(route.begin(),route.end()));\n     \
    \   }eq(std::abs(booster_checkpoint_tour(r,b)-best)<1e-9);\n    }\n}\nstatic void\
    \ sign_and_block(){\n    for(int it=0;it<650;++it){int n=1+rnd(9);E e;V p(n,-1),deg(n);for(int\
    \ i=1;i<n;++i){\n            p[i]=rnd(i);e.emplace_back(i,p[i]);++deg[i];++deg[p[i]];}\n\
    \        auto d=distances(n,e);HeavyLightDecomposition h(n,e);\n        V stops(rnd(9));for(int&\
    \ v:stops)v=rnd(n);V cnt(n);\n        for(std::size_t q=1;q<stops.size();++q)for(int\
    \ v=1;v<n;++v)\n            if(d[stops[q-1]][v]+1+d[p[v]][stops[q]]==d[stops[q-1]][stops[q]]\
    \ ||\n                d[stops[q-1]][p[v]]+1+d[v][stops[q]]==d[stops[q-1]][stops[q]])++cnt[v];\n\
    \        int aim=rnd(31)-15;U mod=1+rnd(300),ways=0;\n        for(int mask=0;mask<1<<(n-1);++mask){int\
    \ x=0;for(int v=1;v<n;++v)x+=(mask>>(v-1)&1)?cnt[v]:-cnt[v];ways+=x==aim;}\n \
    \       eq(signed_tree_itinerary(h,stops,aim,mod,100)==ways%mod);\n        V leaves;for(int\
    \ i=0;i<n;++i)if(deg[i]<=1)leaves.push_back(i);\n        auto covers=[&](const\
    \ V& guard){\n            for(int leaf:leaves){bool ok=false;\n              \
    \  for(int u=leaf;u>=0;u=p[u])for(int v:guard)if(d[v][u]<=d[0][u])ok=true;\n \
    \               if(!ok)return false;\n            }return true;};\n        int\
    \ best=n;for(unsigned m=0;m<1u<<leaves.size();++m){V guard;\n            for(std::size_t\
    \ i=0;i<leaves.size();++i)if(m>>i&1)guard.push_back(leaves[i]);\n            if(covers(guard))best=std::min(best,static_cast<int>(guard.size()));\n\
    \        }\n        auto x=escape_tree_blockers(p);eq(covers(x)&&int(x.size())==best);\n\
    \    }\n}\nstatic void senior(){\n    for(int it=0;it<1500;++it){int n=rnd(20);std::vector<std::pair<U,U>>\
    \ jobs(n);\n        for(auto& [a,d]:jobs){a=rnd(25);d=rnd(8);}\n        V done(n);std::vector<W>\
    \ start(n);U t=0,wait=0;\n        for(int k=0;k<n;){int v=0;while(v<n&&(done[v]||jobs[v].first>t))++v;\n\
    \            if(v==n){++t;continue;}start[v]=t;wait=std::max(wait,t-jobs[v].first);\n\
    \            t+=jobs[v].second;done[v]=1;++k;}\n        auto p=nonpreemptive_seniority(jobs);eq(p.start==start&&p.max_wait==wait);\n\
    \    }\n}\nint main(){relay();grouped();stage();rest();gps();piggy();booster();sign_and_block();senior();\n\
    \    std::cout<<checks<<\" transport assertions passed\\n\";}\n"
  dependsOn:
  - daily/algorithm/DailyRelayRadius.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/GroupedArrivalQueue.hpp
  - daily/algorithm/MinimumDanceStage.hpp
  - daily/algorithm/RestStopLeadRewards.hpp
  - daily/algorithm/TwoNavigatorComplaints.hpp
  - daily/algorithm/TwoTravelerPiggyback.hpp
  - daily/algorithm/BoosterCheckpointTour.hpp
  - daily/algorithm/SignedTreeItinerary.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/algorithm/NonpreemptiveSeniority.hpp
  - daily/algorithm/EscapeTreeBlockers.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_02.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_02.cpp
- /library/tests/sequence_transport/batch2_02.cpp.html
title: tests/sequence_transport/batch2_02.cpp
---

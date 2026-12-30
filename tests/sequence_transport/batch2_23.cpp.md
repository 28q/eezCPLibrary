---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalancedSiblingPrizeRoutes.hpp
    title: "\u5144\u5F1F\u3078\u306E\u901A\u904E\u672C\u6570\u5DEE\u304C1\u4EE5\u4E0B\
      \u306E K \u6839\u30D1\u30B9\u306E\u6700\u5927\u91CD\u307F\u548C"
  - icon: ':warning:'
    path: daily/algorithm/LeashedPairRequiredTreeTour.hpp
    title: "\u4E8C\u70B9\u9593\u8DDD\u96E2\u3092\u5E38\u306B D \u4EE5\u4E0B\u306B\u5236\
      \u9650\u3057\u305F\u6728\u306E\u6307\u5B9A\u70B9\u8A2A\u554F\u306E\u6700\u5C11\
      \u7DCF\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
    title: "\u6307\u5B9A\u30B5\u30A4\u30BA\u3067\u9023\u7D50\u306A\u6728\u9802\u70B9\
      \u90E8\u5206\u96C6\u5408\u306E\u9006\u6DFB\u5B57\u8F9E\u66F8\u9806\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/LimitedSpecialStationTypeCount.hpp
    title: "\u30E9\u30D9\u30EB K \u306E\u500B\u6570\u4E0A\u9650\u3068\u96A3\u63A5\u30E9\
      \u30D9\u30EB\u5236\u7D04\u4ED8\u304D\u6728\u5F69\u8272\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MountedStationRendezvous.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u901A\u904E\u5F8C\u306B\u8FBA\u6642\u9593\u534A\
      \u6E1B\u3067\u304D\u308B\u4E8C\u59CB\u70B9\u306E\u6700\u65E9\u5408\u6D41"
  - icon: ':warning:'
    path: daily/algorithm/NondecreasingRootRouteGrants.hpp
    title: "\u6839\u304B\u3089\u306E\u5358\u8ABF\u30D1\u30B9\u52A0\u7B97\u3067\u5404\
      \u9802\u70B9\u5024\u3092\u6307\u5B9A\u533A\u9593\u306B\u53CE\u3081\u308B\u6700\
      \u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RootCreditByDescendantLevies.hpp
    title: "\u53B3\u5BC6\u5B50\u5B6B\u5168\u4F53\u306E\u5358\u4F4D\u6E1B\u7B97\u3068\
      \u89AA\u5074\u4E00\u70B9\u52A0\u7B97\u306B\u3088\u308B\u6839\u5024\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/SingleRoadBreakPairLoss.hpp
    title: "\u4E00\u8FBA\u524A\u9664\u5F8C\u306B\u9023\u7D50\u306A\u9802\u70B9\u5BFE\
      \u6570\u306E\u6700\u5C0F\u5024"
  - icon: ':warning:'
    path: daily/algorithm/SynchronousLeafClosureRounds.hpp
    title: "\u6B21\u65701\u4EE5\u4E0B\u306E\u9802\u70B9\u3092\u540C\u6642\u524A\u9664\
      \u3059\u308B\u53CD\u5FA9\u306E\u5404\u9802\u70B9\u524A\u9664\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ToggleCompleteStationPath.hpp
    title: "\u6728\u306E\u9802\u70B9\u96C6\u5408\u306E\u52D5\u7684\u53CD\u8EE2\u3068\
      \u5358\u7D14\u8DEF\u9802\u70B9\u96C6\u5408\u306E\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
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
  bundledCode: "#line 2 \"daily/algorithm/SynchronousLeafClosureRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousLeafClosureRounds.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SynchronousLeafClosureRounds.hpp\"\
    \n\nnamespace eez::daily {\nclass SynchronousLeafClosureRounds{\n    std::vector<int>\
    \ surviving_;\npublic:\n    std::vector<int> round;\n    explicit SynchronousLeafClosureRounds(const\
    \ std::vector<int>& p){\n        using namespace transport_detail;Tree t(p);std::vector<int>\
    \ deg(t.n),q;round.assign(t.n,0);surviving_.assign(static_cast<std::size_t>(t.n)+1,0);surviving_[0]=t.n;\n\
    \        for(int v=0;v<t.n;++v){deg[v]=size(t.child[v].size())+(p[v]>=0);if(deg[v]<=1){round[v]=1;q.push_back(v);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int v=q[i];++surviving_[round[v]];auto\
    \ cut=[&](int u){if(u>=0 && !round[u] && --deg[u]<=1){round[u]=round[v]+1;q.push_back(u);}};\n\
    \            cut(p[v]);for(int u:t.child[v])cut(u);}\n        for(std::size_t\
    \ i=1;i<surviving_.size();++i)surviving_[i]=surviving_[i-1]-surviving_[i];\n \
    \   }\n    int remaining(std::uint64_t k) const{return k>=surviving_.size()?0:surviving_[static_cast<std::size_t>(k)];}\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NondecreasingRootRouteGrants.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingRootRouteGrants.hpp.html\n\
    #line 4 \"daily/algorithm/NondecreasingRootRouteGrants.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RootRouteGrants{std::vector<int> ends;std::vector<std::uint32_t> balance;};\n\
    inline RootRouteGrants nondecreasing_root_route_grants(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& low,const std::vector<std::uint32_t>& high){\n\
    \    using namespace transport_detail;Tree t(p);check(low.size()==p.size() &&\
    \ high.size()==p.size());RootRouteGrants out{{},std::vector<std::uint32_t>(p.size())};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;check(low[v]<=high[v]);U\
    \ sum=0;for(int u:t.child[v])sum+=out.balance[u];\n        if(sum<low[v]){out.ends.push_back(v);out.balance[v]=high[v];}else\
    \ out.balance[v]=static_cast<std::uint32_t>(std::min<U>(high[v],sum));}\n    return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BalancedSiblingPrizeRoutes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedSiblingPrizeRoutes.hpp.html\n\
    #line 4 \"daily/algorithm/BalancedSiblingPrizeRoutes.hpp\"\n#include <functional>\n\
    \nnamespace eez::daily {\ninline std::uint64_t balanced_sibling_prize_routes(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& score,std::uint32_t k){\n\
    \    using namespace transport_detail;Tree t(p);check(score.size()==p.size());std::vector<U>\
    \ q(t.n),base(t.n),gain(t.n);q[t.root]=k;\n    for(int v:t.order)if(!t.child[v].empty())for(int\
    \ u:t.child[v])q[u]=q[v]/t.child[v].size();\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;U z=q[v]*score[v];std::vector<U> extra;\n        for(int u:t.child[v]){z=add(z,base[u]);extra.push_back(gain[u]);}gain[v]=score[v];if(!extra.empty()){\n\
    \            std::sort(extra.begin(),extra.end(),std::greater<U>{});auto r=static_cast<std::size_t>(q[v]%extra.size());\n\
    \            for(std::size_t i=0;i<r;++i)z=add(z,extra[i]);\n            gain[v]=add(gain[v],extra[r]);}base[v]=z;}\n\
    \    return base[t.root];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LeashedPairRequiredTreeTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeashedPairRequiredTreeTour.hpp.html\n\
    #line 4 \"daily/algorithm/LeashedPairRequiredTreeTour.hpp\"\n#include <array>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ leashed_pair_required_tree_tour(const std::vector<int>& p,const std::vector<int>&\
    \ first,const std::vector<int>& second,std::uint32_t d){\n    using namespace\
    \ transport_detail;Tree t(p);std::vector<std::array<bool,2>> original(t.n),need(t.n);\n\
    \    int who=0;for(const auto* list:{&first,&second}){for(int v:*list){check(v>=0\
    \ && v<t.n);original[v][who]=true;}++who;}\n    if(d==0){for(int v=0;v<t.n;++v)if(v!=t.root\
    \ && (original[v][0]||original[v][1]))return std::nullopt;return 0;}\n    need=original;std::vector<int>\
    \ path;std::vector<std::pair<int,bool>> stack{{t.root,false}};\n    while(!stack.empty()){auto[v,out]=stack.back();stack.pop_back();if(out){path.pop_back();continue;}path.push_back(v);\n\
    \        auto h=static_cast<std::size_t>(t.depth[v]);int u=path[h>d?h-d:0];\n\
    \        for(int i=0;i<2;++i)if(original[v][i])need[u][1-i]=true;\n        stack.emplace_back(v,true);for(int\
    \ w:t.child[v])stack.emplace_back(w,false);}\n    U moves=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]<0)continue;\n        for(int i=0;i<2;++i)if(need[v][i]){need[p[v]][i]=true;moves+=2;}}\n\
    \    return moves;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RootCreditByDescendantLevies.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootCreditByDescendantLevies.hpp.html\n\
    #line 4 \"daily/algorithm/RootCreditByDescendantLevies.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t root_credit_by_descendant_levies(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& balance){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==balance.size());std::vector<U> cap(t.n);\n    for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){cap[v]=balance[v];continue;}\n\
    \        U child=std::numeric_limits<U>::max();for(int u:t.child[v])child=std::min(child,cap[u]);\n\
    \        if(v==t.root)cap[v]=U(balance[v])+child;\n        else cap[v]=balance[v]>=child?child:(child+balance[v])/2;}\n\
    \    return cap[t.root];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleRoadBreakPairLoss.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoadBreakPairLoss.hpp.html\n\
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
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/SingleRoadBreakPairLoss.hpp\"\
    \n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,int> single_road_break_pair_loss(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>0);size(edges.size());Lowlink\
    \ low(n,edges);int c=size(low.groups.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(c);\n    for(auto[a,b,id]:low.bridge_forest){g[a].emplace_back(b,static_cast<int>(id));g[b].emplace_back(a,static_cast<int>(id));}\n\
    \    std::vector<int> order{0},p(c,-1),id(c,-1);p[0]=0;for(std::size_t i=0;i<order.size();++i)for(auto[u,e]:g[order[i]])if(p[u]<0){p[u]=order[i];id[u]=e;order.push_back(u);}\n\
    \    check(order.size()==low.groups.size());std::vector<U> sum(c);U loss=0;int\
    \ chosen=-1;\n    for(auto it=order.rbegin();it!=order.rend();++it){int v=*it;sum[v]+=low.groups[v].size();if(v==0)continue;U\
    \ l=sum[v]*(U(n)-sum[v]);\n        if(l>loss){loss=l;chosen=id[v];}sum[p[v]]+=sum[v];}\n\
    \    return {U(n)*(n-1)/2-loss,chosen};\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/ToggleCompleteStationPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleCompleteStationPath.hpp.html\n\
    #line 4 \"daily/algorithm/ToggleCompleteStationPath.hpp\"\n\nnamespace eez::daily\
    \ {\nclass ToggleCompleteStationPath{\n    std::vector<int> p_,on_,children_;int\
    \ vertices_=0,edges_=0,two_=0,many_=0,two_id_=0;\n    void classify(int v,int\
    \ delta){if(v<0 || !on_[v])return;if(children_[v]==2){two_+=delta;two_id_^=v;}else\
    \ if(children_[v]>2)many_+=delta;}\npublic:\n    ToggleCompleteStationPath(std::vector<int>\
    \ p,std::vector<int> active):p_(std::move(p)),on_(std::move(active)){\n      \
    \  using namespace transport_detail;Tree t(p_);check(on_.size()==p_.size());bits(on_);children_.assign(t.n,0);\n\
    \        for(int v=0;v<t.n;++v)if(on_[v]){++vertices_;if(p_[v]>=0)++children_[p_[v]];}\n\
    \        for(int v=0;v<t.n;++v){if(on_[v])edges_+=children_[v];classify(v,1);}\n\
    \    }\n    bool is_path() const{return vertices_>0 && edges_==vertices_-1 &&\
    \ !many_ && (two_==0 || (two_==1 && (p_[two_id_]<0 || !on_[p_[two_id_]])));}\n\
    \    bool toggle(int v){transport_detail::check(v>=0 && static_cast<std::size_t>(v)<p_.size());int\
    \ par=p_[v],delta=on_[v]?-1:1;classify(v,-1);classify(par,-1);\n        vertices_+=delta;edges_+=delta*(children_[v]+(par>=0\
    \ && on_[par]));on_[v]^=1;if(par>=0)children_[par]+=delta;\n        classify(v,1);classify(par,1);return\
    \ is_path();}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MountedStationRendezvous.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MountedStationRendezvous.hpp.html\n\
    #line 7 \"daily/algorithm/MountedStationRendezvous.hpp\"\n#include <queue>\n#include\
    \ <tuple>\n#line 10 \"daily/algorithm/MountedStationRendezvous.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct MountedRoad{int a,b;std::uint32_t time;};\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ mounted_station_rendezvous(const std::vector<int>& horse,const std::vector<MountedRoad>&\
    \ roads,int a,int b){\n    using namespace transport_detail;int n=size(horse.size());bits(horse);check(a>=0\
    \ && a<n && b>=0 && b<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>\
    \ g(n);\n    for(auto[x,y,w]:roads){check(x>=0 && x<n && y>=0 && y<n && w%2==0);g[x].emplace_back(y,w);g[y].emplace_back(x,w);}\n\
    \    const U inf=std::numeric_limits<U>::max();auto walk=[&](int s){std::vector<std::array<U,2>>\
    \ d(n,{inf,inf});std::vector<std::array<int,2>> pickup(n,{-1,-1});using Q=std::tuple<U,int,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n        d[s][horse[s]]=0;if(horse[s])pickup[s][1]=s;q.emplace(0,s,horse[s]);while(!q.empty()){auto[z,v,h]=q.top();q.pop();if(z!=d[v][h])continue;\n\
    \            for(auto[u,w]:g[v]){int next=h||horse[u];U cost=h?w/2:w;if(z<=inf-cost\
    \ && z+cost<d[u][next]){d[u][next]=z+cost;pickup[u][next]=h?pickup[v][1]:(horse[u]?u:-1);q.emplace(z+cost,u,next);}}}\n\
    \        std::vector<std::pair<U,int>> best(n);for(int v=0;v<n;++v){int h=d[v][1]<d[v][0];best[v]={d[v][h],pickup[v][h]};}return\
    \ best;};\n    auto x=walk(a),y=walk(b);std::optional<std::pair<U,int>> ans;for(int\
    \ v=0;v<n;++v){auto z=std::max(x[v].first,y[v].first);if(z!=inf && (!ans || z<ans->first)){int\
    \ shared=x[v].second;ans=std::pair{z,shared>=0 && shared==y[v].second?shared:v};}}return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LexicographicallyStrongConnectedRetention.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp.html\n\
    #line 4 \"daily/algorithm/LexicographicallyStrongConnectedRetention.hpp\"\n#include\
    \ <numeric>\n\nnamespace eez::daily {\ninline std::vector<int> lexicographically_strong_connected_retention(const\
    \ std::vector<int>& p,int close){\n    using namespace transport_detail;Tree t(p);check(close>=0\
    \ && close<t.n);int root=t.n-1;std::vector<int> par(t.n,-1),depth(t.n),q{root};par[root]=root;\n\
    \    for(std::size_t i=0;i<q.size();++i){int v=q[i];auto visit=[&](int u){if(u>=0\
    \ && par[u]<0){par[u]=v;depth[u]=depth[v]+1;q.push_back(u);}};\n        visit(p[v]);for(int\
    \ u:t.child[v])visit(u);}\n    std::vector<std::vector<int>> up{par};for(std::size_t\
    \ span=1;span<p.size();span*=2){auto row=up.back();for(int& u:row)u=up.back()[u];up.push_back(std::move(row));}\n\
    \    std::vector<char> keep(t.n);keep[root]=1;int room=t.n-close-1;\n    for(int\
    \ v=root-1;v>=0 && room;--v)if(!keep[v]){int u=v;for(auto it=up.rbegin();it!=up.rend();++it)if(!keep[(*it)[u]])u=(*it)[u];\n\
    \        int need=depth[v]-depth[u]+1;if(need<=room){room-=need;for(int w=v;!keep[w];w=par[w])keep[w]=1;}}\n\
    \    std::vector<int> removed;for(int v=0;v<t.n;++v)if(!keep[v])removed.push_back(v);\n\
    \    return removed;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LimitedSpecialStationTypeCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedSpecialStationTypeCount.hpp.html\n\
    #line 5 \"daily/algorithm/LimitedSpecialStationTypeCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t limited_special_station_type_count(const std::vector<int>&\
    \ p,std::uint32_t m,std::uint32_t k,int x,std::uint32_t mod){\n    using namespace\
    \ transport_detail;Tree t(p);check(k>=1 && k<=m && x>=0 && mod>0);using B=std::array<U,3>;x=std::min(x,t.n);std::vector<std::vector<B>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;auto&\
    \ a=dp[v];a.resize(x?2:1);a[0]={U(k-1)%mod,0,U(m-k)%mod};if(x)a[1][1]=1%mod;\n\
    \        for(int u:t.child[v]){const auto& b=dp[u];auto len=std::min<std::size_t>(static_cast<std::size_t>(x)+1,a.size()+b.size()-1);std::vector<B>\
    \ out(len);\n            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size()\
    \ && i+j<len;++j)for(int left=0;left<3;++left)for(int right=0;right<3;++right){\n\
    \                if((left==1 && right!=0)||(right==1 && left!=0))continue;\n \
    \               auto& z=out[i+j][left];z=(z+a[i][left]*b[j][right])%mod;}\n  \
    \          a.swap(out);std::vector<B>().swap(dp[u]);}}\n    U ans=0;for(const\
    \ auto& row:dp[t.root])for(U z:row)ans=(ans+z)%mod;\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_23.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#line 15 \"tests/sequence_transport/batch2_23.cpp\"\
    \n#include <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using M=vector<V>;using P=pair<int,int>;using U=uint64_t;\nint\
    \ main(){int checks=0;auto ck=[&](bool x){assert(x);++checks;};mt19937 gen(186976);auto\
    \ R=[&](int n){return int(gen()%n);};\n    for(int tt=0;tt<280;++tt){int n=1+R(9);V\
    \ p(n,-1);M g(n),d(n,V(n,999));for(int i=0;i<n;++i){d[i][i]=0;if(i){int a=p[i]=R(i);g[i].push_back(a);g[a].push_back(i);d[a][i]=d[i][a]=1;}}\n\
    \        for(int h=0;h<n;++h)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][h]+d[h][b]);\n\
    \        SynchronousLeafClosureRounds round(p);V on(n,1);for(int day=1;day<=n+1;++day){ck(round.remaining(day-1)==accumulate(on.begin(),on.end(),0));V\
    \ next=on;for(int i=0;i<n;++i)if(on[i]){\n                int deg=0;for(int u:g[i])deg+=on[u];if(deg<=1){next[i]=0;ck(round.round[i]==day);}}\n\
    \            on=next;}\n        int close=R(n);auto z=lexicographically_strong_connected_retention(p,close);int\
    \ mask=(1<<n)-1;for(int v:z)mask^=1<<v;\n        auto connected=[&](int bits){if(!bits)return\
    \ false;int s=countr_zero(unsigned(bits));V q{s};int visited=1<<s;for(size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if((bits>>u&1) && !(visited>>u&1)){visited|=1<<u;q.push_back(u);}return\
    \ visited==bits;};\n        int best=0;for(int s=1;s<(1<<n);++s)if(popcount(unsigned(s))==n-close\
    \ && connected(s))best=s;ck(mask==best && int(z.size())==close);\n        V bits(n);for(auto&\
    \ x:bits)x=R(2);ToggleCompleteStationPath index(p,bits);for(int q=0;q<21;++q){int\
    \ s=0;for(int i=0;i<n;++i)s|=bits[i]<<i;bool path=false;\n            for(int\
    \ a=0;a<n;++a)for(int b=0;b<n;++b){int nodes=0;for(int v=0;v<n;++v)if(d[a][v]+d[v][b]==d[a][b])nodes|=1<<v;if(nodes==s)path=true;}\n\
    \            ck(index.is_path()==path);int v=R(n);bits[v]^=1;index.toggle(v);}\n\
    \    }\n    for(int t=0;t<115;++t){int n=1+R(6);V p(n,-1);M ch(n);for(int i=1;i<n;++i){p[i]=R(i);ch[p[i]].push_back(i);}vector<uint32_t>a(n),lo(n),hi(n);for(int\
    \ i=0;i<n;++i){a[i]=R(3);hi[i]=R(3);lo[i]=R(hi[i]+1);}\n        vector<V> operations;for(int\
    \ u=0;u<n;++u){V path;for(int v=u;v>=0;v=p[v])path.push_back(v);reverse(path.begin(),path.end());V\
    \ val(n);\n            auto genop=[&](auto&& self,int j,int lower)->void{if(j==int(path.size())){if(any_of(val.begin(),val.end(),[](int\
    \ x){return x>0;}))operations.push_back(val);return;}\n                int v=path[j];for(int\
    \ x=lower;x<=int(hi[v]);++x){val[v]=x;self(self,j+1,x);}val[v]=0;};genop(genop,0,0);}\n\
    \        set<V> visited;V zero(n);vector<pair<V,int>> q{{zero,0}};visited.insert(zero);int\
    \ opt=-1;\n        for(size_t ix=0;ix<q.size();++ix){auto [v,len]=q[ix];bool ok=true;for(int\
    \ i=0;i<n;++i)if(v[i]<int(lo[i]))ok=false;if(ok){opt=len;break;}\n           \
    \ for(const auto& op:operations){auto w=v;bool valid=true;for(int i=0;i<n;++i){w[i]+=op[i];if(w[i]>int(hi[i]))valid=false;}if(valid\
    \ && visited.insert(w).second)q.emplace_back(w,len+1);}}\n        auto plan=nondecreasing_root_route_grants(p,lo,hi);ck(opt==int(plan.ends.size()));for(int\
    \ i=0;i<n;++i)ck(lo[i]<=plan.balance[i] && plan.balance[i]<=hi[i]);\n        M\
    \ state{V(a.begin(),a.end())};set<V> seen{state[0]};int greatest=0;\n        for(size_t\
    \ j=0;j<state.size();++j){auto v=state[j];greatest=max(greatest,v[0]);for(int\
    \ x=0;x<n;++x)if(!ch[x].empty()){auto w=v;++w[x];bool ok=true;\n             \
    \   for(int i=0;i<n;++i)if(i!=x){int u=i;while(u>=0 && u!=x)u=p[u];if(u==x &&\
    \ --w[i]<0)ok=false;}\n                if(ok && seen.insert(w).second)state.push_back(w);}}\n\
    \        ck(root_credit_by_descendant_levies(p,a)==U(greatest));int paths=R(4);vector<uint32_t>score(n);for(auto&\
    \ v:score)v=R(6);\n        auto validscore=[&](const V& end){V uses(n);for(int\
    \ v:end)for(int u=v;u>=0;u=p[u])++uses[u];int sum=0;for(int u=0;u<n;++u){sum+=score[u]*uses[u];\n\
    \                for(int i:ch[u])for(int j:ch[u])if(abs(uses[i]-uses[j])>1)return\
    \ -1;}return sum;};\n        V end(paths);int best=0;auto enumer=[&](auto&& self,int\
    \ i)->void{if(i==paths){best=max(best,validscore(end));return;}for(int v=0;v<n;++v){end[i]=v;self(self,i+1);}};enumer(enumer,0);ck(balanced_sibling_prize_routes(p,score,paths)==U(best));\n\
    \        int m=1+R(4),k=1+R(m),cap=R(n+1);V code(n);int ways=0;auto color=[&](auto&&\
    \ self,int x,int used)->void{if(x==n){++ways;return;}for(int c=1;c<=m;++c){\n\
    \                if(used+(c==k)>cap)continue;\n                if(p[x]>=0 && ((code[p[x]]==k\
    \ && c>=k)||(c==k && code[p[x]]>=k)))continue;\n                code[x]=c;self(self,x+1,used+(c==k));}};color(color,0,0);uint32_t\
    \ mod=1+R(60);ck(limited_special_station_type_count(p,m,k,cap,mod)==U(ways)%mod);\n\
    \    }\n    for(int t=0;t<140;++t){int n=1+R(5),d=R(n+1);V p(n,-1),a,b;M g(n),dist(n,V(n,99));int\
    \ am=0,bm=0;for(int i=0;i<n;++i){dist[i][i]=0;if(i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);dist[i][p[i]]=dist[p[i]][i]=1;}if(R(2)){a.push_back(i);am|=1<<i;}if(R(2)){b.push_back(i);bm|=1<<i;}}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);\n\
    \        using State=array<int,4>;State start{0,0,am&~1,bm&~1};set<State> visited{start};vector<pair<State,int>>\
    \ q{{start,0}};int ans=-1;\n        for(size_t i=0;i<q.size();++i){auto[z,len]=q[i];if(z[0]==0\
    \ && z[1]==0 && z[2]==0 && z[3]==0){ans=len;break;}\n            for(int who=0;who<2;++who)for(int\
    \ u:g[z[who]])if(dist[u][z[1-who]]<=d){auto next=z;next[who]=u;next[2+who]&=~(1<<u);if(visited.insert(next).second)q.emplace_back(next,len+1);}}\n\
    \        auto r=leashed_pair_required_tree_tour(p,a,b,d);ck((r?int(*r):-1)==ans);\n\
    \    }\n    for(int t=0;t<270;++t){int n=1+R(7);vector<P> e;for(int i=1;i<n;++i)e.emplace_back(i,R(i));for(int\
    \ j=R(8);j;--j)e.emplace_back(R(n),R(n));\n        auto remain=[&](int no){M g(n);for(int\
    \ i=0;i<int(e.size());++i)if(i!=no){auto[a,b]=e[i];g[a].push_back(b);g[b].push_back(a);}int\
    \ sum=0;V seen(n);for(int i=0;i<n;++i)if(!seen[i]){V q{i};seen[i]=1;\n       \
    \         for(size_t j=0;j<q.size();++j)for(int u:g[q[j]])if(!seen[u]){seen[u]=1;q.push_back(u);}\n\
    \                sum+=int(q.size())*(int(q.size())-1)/2;}\n            return\
    \ sum;};\n        int opt=remain(-1);for(int j=0;j<int(e.size());++j)opt=min(opt,remain(j));auto\
    \ [res,id]=single_road_break_pair_loss(n,e);ck(res==U(opt) && id>=-1 && id<int(e.size())\
    \ && remain(id)==opt);\n    }\n    for(int t=0;t<250;++t){int n=1+R(7),a=R(n),b=R(n),inf=999999;V\
    \ horse(n);for(int& h:horse)h=R(2);vector<MountedRoad> roads;M d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;\n        for(int j=R(16);j;--j){int x=R(n),y=R(n),w=2*R(8);roads.push_back({x,y,uint32_t(w)});d[x][y]=d[y][x]=min(d[x][y],w);}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \        auto travel=[&](int start,int h,int v){if(h<0)return d[start][v];if(!horse[h]||d[start][h]>=inf||d[h][v]>=inf)return\
    \ inf;return d[start][h]+d[h][v]/2;};\n        V time(n,inf);for(int v=0;v<n;++v)for(int\
    \ x=-1;x<n;++x)for(int y=-1;y<n;++y)if(x<0 || x!=y)time[v]=min(time[v],max(travel(a,x,v),travel(b,y,v)));\n\
    \        int best=*min_element(time.begin(),time.end());auto z=mounted_station_rendezvous(horse,roads,a,b);ck(bool(z)==(best<inf));if(z)ck(z->first==U(best)\
    \ && time[z->second]==best);\n    }\n    cout<<checks<<\" comparisons\\n\";\n\
    }\n"
  code: "#include \"daily/algorithm/SynchronousLeafClosureRounds.hpp\"\n#include \"\
    daily/algorithm/NondecreasingRootRouteGrants.hpp\"\n#include \"daily/algorithm/BalancedSiblingPrizeRoutes.hpp\"\
    \n#include \"daily/algorithm/LeashedPairRequiredTreeTour.hpp\"\n#include \"daily/algorithm/RootCreditByDescendantLevies.hpp\"\
    \n#include \"daily/algorithm/SingleRoadBreakPairLoss.hpp\"\n#include \"daily/algorithm/ToggleCompleteStationPath.hpp\"\
    \n#include \"daily/algorithm/MountedStationRendezvous.hpp\"\n#include \"daily/algorithm/LexicographicallyStrongConnectedRetention.hpp\"\
    \n#include \"daily/algorithm/LimitedSpecialStationTypeCount.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <set>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ M=vector<V>;using P=pair<int,int>;using U=uint64_t;\nint main(){int checks=0;auto\
    \ ck=[&](bool x){assert(x);++checks;};mt19937 gen(186976);auto R=[&](int n){return\
    \ int(gen()%n);};\n    for(int tt=0;tt<280;++tt){int n=1+R(9);V p(n,-1);M g(n),d(n,V(n,999));for(int\
    \ i=0;i<n;++i){d[i][i]=0;if(i){int a=p[i]=R(i);g[i].push_back(a);g[a].push_back(i);d[a][i]=d[i][a]=1;}}\n\
    \        for(int h=0;h<n;++h)for(int a=0;a<n;++a)for(int b=0;b<n;++b)d[a][b]=min(d[a][b],d[a][h]+d[h][b]);\n\
    \        SynchronousLeafClosureRounds round(p);V on(n,1);for(int day=1;day<=n+1;++day){ck(round.remaining(day-1)==accumulate(on.begin(),on.end(),0));V\
    \ next=on;for(int i=0;i<n;++i)if(on[i]){\n                int deg=0;for(int u:g[i])deg+=on[u];if(deg<=1){next[i]=0;ck(round.round[i]==day);}}\n\
    \            on=next;}\n        int close=R(n);auto z=lexicographically_strong_connected_retention(p,close);int\
    \ mask=(1<<n)-1;for(int v:z)mask^=1<<v;\n        auto connected=[&](int bits){if(!bits)return\
    \ false;int s=countr_zero(unsigned(bits));V q{s};int visited=1<<s;for(size_t i=0;i<q.size();++i)for(int\
    \ u:g[q[i]])if((bits>>u&1) && !(visited>>u&1)){visited|=1<<u;q.push_back(u);}return\
    \ visited==bits;};\n        int best=0;for(int s=1;s<(1<<n);++s)if(popcount(unsigned(s))==n-close\
    \ && connected(s))best=s;ck(mask==best && int(z.size())==close);\n        V bits(n);for(auto&\
    \ x:bits)x=R(2);ToggleCompleteStationPath index(p,bits);for(int q=0;q<21;++q){int\
    \ s=0;for(int i=0;i<n;++i)s|=bits[i]<<i;bool path=false;\n            for(int\
    \ a=0;a<n;++a)for(int b=0;b<n;++b){int nodes=0;for(int v=0;v<n;++v)if(d[a][v]+d[v][b]==d[a][b])nodes|=1<<v;if(nodes==s)path=true;}\n\
    \            ck(index.is_path()==path);int v=R(n);bits[v]^=1;index.toggle(v);}\n\
    \    }\n    for(int t=0;t<115;++t){int n=1+R(6);V p(n,-1);M ch(n);for(int i=1;i<n;++i){p[i]=R(i);ch[p[i]].push_back(i);}vector<uint32_t>a(n),lo(n),hi(n);for(int\
    \ i=0;i<n;++i){a[i]=R(3);hi[i]=R(3);lo[i]=R(hi[i]+1);}\n        vector<V> operations;for(int\
    \ u=0;u<n;++u){V path;for(int v=u;v>=0;v=p[v])path.push_back(v);reverse(path.begin(),path.end());V\
    \ val(n);\n            auto genop=[&](auto&& self,int j,int lower)->void{if(j==int(path.size())){if(any_of(val.begin(),val.end(),[](int\
    \ x){return x>0;}))operations.push_back(val);return;}\n                int v=path[j];for(int\
    \ x=lower;x<=int(hi[v]);++x){val[v]=x;self(self,j+1,x);}val[v]=0;};genop(genop,0,0);}\n\
    \        set<V> visited;V zero(n);vector<pair<V,int>> q{{zero,0}};visited.insert(zero);int\
    \ opt=-1;\n        for(size_t ix=0;ix<q.size();++ix){auto [v,len]=q[ix];bool ok=true;for(int\
    \ i=0;i<n;++i)if(v[i]<int(lo[i]))ok=false;if(ok){opt=len;break;}\n           \
    \ for(const auto& op:operations){auto w=v;bool valid=true;for(int i=0;i<n;++i){w[i]+=op[i];if(w[i]>int(hi[i]))valid=false;}if(valid\
    \ && visited.insert(w).second)q.emplace_back(w,len+1);}}\n        auto plan=nondecreasing_root_route_grants(p,lo,hi);ck(opt==int(plan.ends.size()));for(int\
    \ i=0;i<n;++i)ck(lo[i]<=plan.balance[i] && plan.balance[i]<=hi[i]);\n        M\
    \ state{V(a.begin(),a.end())};set<V> seen{state[0]};int greatest=0;\n        for(size_t\
    \ j=0;j<state.size();++j){auto v=state[j];greatest=max(greatest,v[0]);for(int\
    \ x=0;x<n;++x)if(!ch[x].empty()){auto w=v;++w[x];bool ok=true;\n             \
    \   for(int i=0;i<n;++i)if(i!=x){int u=i;while(u>=0 && u!=x)u=p[u];if(u==x &&\
    \ --w[i]<0)ok=false;}\n                if(ok && seen.insert(w).second)state.push_back(w);}}\n\
    \        ck(root_credit_by_descendant_levies(p,a)==U(greatest));int paths=R(4);vector<uint32_t>score(n);for(auto&\
    \ v:score)v=R(6);\n        auto validscore=[&](const V& end){V uses(n);for(int\
    \ v:end)for(int u=v;u>=0;u=p[u])++uses[u];int sum=0;for(int u=0;u<n;++u){sum+=score[u]*uses[u];\n\
    \                for(int i:ch[u])for(int j:ch[u])if(abs(uses[i]-uses[j])>1)return\
    \ -1;}return sum;};\n        V end(paths);int best=0;auto enumer=[&](auto&& self,int\
    \ i)->void{if(i==paths){best=max(best,validscore(end));return;}for(int v=0;v<n;++v){end[i]=v;self(self,i+1);}};enumer(enumer,0);ck(balanced_sibling_prize_routes(p,score,paths)==U(best));\n\
    \        int m=1+R(4),k=1+R(m),cap=R(n+1);V code(n);int ways=0;auto color=[&](auto&&\
    \ self,int x,int used)->void{if(x==n){++ways;return;}for(int c=1;c<=m;++c){\n\
    \                if(used+(c==k)>cap)continue;\n                if(p[x]>=0 && ((code[p[x]]==k\
    \ && c>=k)||(c==k && code[p[x]]>=k)))continue;\n                code[x]=c;self(self,x+1,used+(c==k));}};color(color,0,0);uint32_t\
    \ mod=1+R(60);ck(limited_special_station_type_count(p,m,k,cap,mod)==U(ways)%mod);\n\
    \    }\n    for(int t=0;t<140;++t){int n=1+R(5),d=R(n+1);V p(n,-1),a,b;M g(n),dist(n,V(n,99));int\
    \ am=0,bm=0;for(int i=0;i<n;++i){dist[i][i]=0;if(i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);dist[i][p[i]]=dist[p[i]][i]=1;}if(R(2)){a.push_back(i);am|=1<<i;}if(R(2)){b.push_back(i);bm|=1<<i;}}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)dist[i][j]=min(dist[i][j],dist[i][k]+dist[k][j]);\n\
    \        using State=array<int,4>;State start{0,0,am&~1,bm&~1};set<State> visited{start};vector<pair<State,int>>\
    \ q{{start,0}};int ans=-1;\n        for(size_t i=0;i<q.size();++i){auto[z,len]=q[i];if(z[0]==0\
    \ && z[1]==0 && z[2]==0 && z[3]==0){ans=len;break;}\n            for(int who=0;who<2;++who)for(int\
    \ u:g[z[who]])if(dist[u][z[1-who]]<=d){auto next=z;next[who]=u;next[2+who]&=~(1<<u);if(visited.insert(next).second)q.emplace_back(next,len+1);}}\n\
    \        auto r=leashed_pair_required_tree_tour(p,a,b,d);ck((r?int(*r):-1)==ans);\n\
    \    }\n    for(int t=0;t<270;++t){int n=1+R(7);vector<P> e;for(int i=1;i<n;++i)e.emplace_back(i,R(i));for(int\
    \ j=R(8);j;--j)e.emplace_back(R(n),R(n));\n        auto remain=[&](int no){M g(n);for(int\
    \ i=0;i<int(e.size());++i)if(i!=no){auto[a,b]=e[i];g[a].push_back(b);g[b].push_back(a);}int\
    \ sum=0;V seen(n);for(int i=0;i<n;++i)if(!seen[i]){V q{i};seen[i]=1;\n       \
    \         for(size_t j=0;j<q.size();++j)for(int u:g[q[j]])if(!seen[u]){seen[u]=1;q.push_back(u);}\n\
    \                sum+=int(q.size())*(int(q.size())-1)/2;}\n            return\
    \ sum;};\n        int opt=remain(-1);for(int j=0;j<int(e.size());++j)opt=min(opt,remain(j));auto\
    \ [res,id]=single_road_break_pair_loss(n,e);ck(res==U(opt) && id>=-1 && id<int(e.size())\
    \ && remain(id)==opt);\n    }\n    for(int t=0;t<250;++t){int n=1+R(7),a=R(n),b=R(n),inf=999999;V\
    \ horse(n);for(int& h:horse)h=R(2);vector<MountedRoad> roads;M d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;\n        for(int j=R(16);j;--j){int x=R(n),y=R(n),w=2*R(8);roads.push_back({x,y,uint32_t(w)});d[x][y]=d[y][x]=min(d[x][y],w);}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);\n\
    \        auto travel=[&](int start,int h,int v){if(h<0)return d[start][v];if(!horse[h]||d[start][h]>=inf||d[h][v]>=inf)return\
    \ inf;return d[start][h]+d[h][v]/2;};\n        V time(n,inf);for(int v=0;v<n;++v)for(int\
    \ x=-1;x<n;++x)for(int y=-1;y<n;++y)if(x<0 || x!=y)time[v]=min(time[v],max(travel(a,x,v),travel(b,y,v)));\n\
    \        int best=*min_element(time.begin(),time.end());auto z=mounted_station_rendezvous(horse,roads,a,b);ck(bool(z)==(best<inf));if(z)ck(z->first==U(best)\
    \ && time[z->second]==best);\n    }\n    cout<<checks<<\" comparisons\\n\";\n}"
  dependsOn:
  - daily/algorithm/SynchronousLeafClosureRounds.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/NondecreasingRootRouteGrants.hpp
  - daily/algorithm/BalancedSiblingPrizeRoutes.hpp
  - daily/algorithm/LeashedPairRequiredTreeTour.hpp
  - daily/algorithm/RootCreditByDescendantLevies.hpp
  - daily/algorithm/SingleRoadBreakPairLoss.hpp
  - daily/graph/Lowlink.hpp
  - daily/algorithm/ToggleCompleteStationPath.hpp
  - daily/algorithm/MountedStationRendezvous.hpp
  - daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
  - daily/algorithm/LimitedSpecialStationTypeCount.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_23.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_23.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_23.cpp
- /library/tests/sequence_transport/batch2_23.cpp.html
title: tests/sequence_transport/batch2_23.cpp
---

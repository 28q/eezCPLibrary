---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllMarkedTreeRadiusCenters.hpp
    title: "\u3059\u3079\u3066\u306E\u6307\u5B9A\u5730\u70B9\u306B\u5236\u9650\u8DDD\
      \u96E2\u5185\u3067\u5230\u9054\u3067\u304D\u308B\u6728\u306E\u51FA\u767A\u5730\
      \u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/AncestralDistanceLimitPruning.hpp
    title: "\u7956\u5148\u304B\u3089\u306E\u8DDD\u96E2\u4E0A\u9650\u3092\u7834\u308B\
      \u9802\u70B9\u3092\u306A\u304F\u3059\u6700\u5C11\u306E\u8449\u64A4\u53BB"
  - icon: ':warning:'
    path: daily/algorithm/AssignedRoadPricesThreeStop.hpp
    title: "\u9053\u8DEF\u306B\u6599\u91D1\u3092\u5272\u308A\u5F53\u3066\u3001\u6307\
      \u5B9A\u4E09\u90FD\u5E02\u3092\u9806\u756A\u306B\u901A\u308B\u5408\u8A08\u3092\
      \u6700\u5B89\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DegreeCappedLongestRoadTree.hpp
    title: "\u5404\u90FD\u5E02\u306E\u9053\u8DEF\u672C\u6570\u4E0A\u9650\u3092\u5B88\
      \u308B\u5168\u57DF\u6728\u306E\u6700\u5927\u76F4\u5F84\u3092\u69CB\u6210\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/HeaviestChildTreePromotions.hpp
    title: "\u6700\u5927\u306E\u5B50\u3092\u56DE\u8EE2\u3057\u3066\u89AA\u3078\u6607\
      \u683C\u3055\u305B\u308B\u6728\u306E\u90E8\u5206\u6728\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/MinimumWeightShortestPathTree.hpp
    title: "\u5168\u90FD\u5E02\u3078\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u4FDD\u5B58\
      \u3059\u308B\u6728\u306E\u5EFA\u8A2D\u8CBB\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepairOnlyOneShortestRoute.hpp
    title: "\u6700\u77ED\u7D4C\u8DEF\u3060\u3051\u3092\u958B\u901A\u3055\u305B\u308B\
      \u305F\u3081\u306E\u6700\u5C11\u306E\u958B\u9589\u5207\u66FF\u3092\u69CB\u6210\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
    title: "\u5404\u30E9\u30D9\u30EB\u306E\u4EBA\u6570\u3092\u56FA\u5B9A\u3057\u8FBA\
      \u306E\u4E21\u7AEF\u306E\u30E9\u30D9\u30EB\u5DEE\u30921\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TogglePortalLineCrossing.hpp
    title: "\u8E0F\u3080\u305F\u3073\u306B\u958B\u9589\u3059\u308B\u5F8C\u623B\u308A\
      \u30DD\u30FC\u30BF\u30EB\u5217\u3092\u901A\u904E\u3059\u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/UnicyclicEscapeToLoop.hpp
    title: "\u4E00\u672C\u9053\u3092\u7D4C\u3066\u30EB\u30FC\u30D7\u3078\u9003\u3052\
      \u8FBC\u3081\u308B\u304B\u3092\u4E00\u9589\u8DEF\u30B0\u30E9\u30D5\u3067\u5224\
      \u5B9A\u3059\u308B"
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
  bundledCode: "#line 2 \"daily/algorithm/AssignedRoadPricesThreeStop.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AssignedRoadPricesThreeStop.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AssignedRoadPricesThreeStop.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ assigned_road_prices_three_stop(int n,const std::vector<std::pair<int,int>>&road,\n\
    \    std::vector<std::uint32_t>price,int a,int b,int c){\n    using namespace\
    \ transport_detail;check(road.size()==price.size()&&a>=0&&a<n&&b>=0&&b<n&&c>=0&&c<n);size(road.size());std::vector<std::vector<int>>g(n);\n\
    \    for(auto[u,v]:road){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    auto bfs=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t i=0;i<q.size();++i)for(int\
    \ w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return d;};\n    auto da=bfs(a),db=bfs(b),dc=bfs(c);std::sort(price.begin(),price.end());std::vector<U>pref(price.size()+1);\n\
    \    for(std::size_t i=0;i<price.size();++i)pref[i+1]=pref[i]+price[i];\n    std::optional<U>ans;for(int\
    \ v=0;v<n;++v)if(da[v]>=0&&db[v]>=0&&dc[v]>=0){U len=U(da[v])+db[v]+dc[v];if(len>price.size())continue;\n\
    \        U x=pref[db[v]]+pref[static_cast<std::size_t>(len)];if(!ans||x<*ans)ans=x;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RepairOnlyOneShortestRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOnlyOneShortestRoute.hpp.html\n\
    #line 6 \"daily/algorithm/RepairOnlyOneShortestRoute.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RepairableRouteEdge{int a,b;bool open;};\nstruct RouteRepairPlan{std::vector<int>route;std::vector<std::pair<int,bool>>edits;};\n\
    inline std::optional<RouteRepairPlan> repair_only_one_shortest_route(int n,const\
    \ std::vector<RepairableRouteEdge>&road,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int\
    \ m=size(road.size());std::vector<std::vector<std::pair<int,int>>>g(n);\n    for(int\
    \ i=0;i<m;++i){auto e=road[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}\n\
    \    std::vector<int>d(n,-1),q{s},saved(n,-1),last(n,-1);d[s]=saved[s]=0;\n  \
    \  for(std::size_t i=0;i<q.size();++i){int v=q[i];for(auto[w,id]:g[v]){\n    \
    \    if(d[w]<0){d[w]=d[v]+1;q.push_back(w);}int score=saved[v]+road[id].open;if(d[w]==d[v]+1&&score>saved[w]){saved[w]=score;last[w]=id;}}}\n\
    \    if(d[t]<0)return std::nullopt;\n    RouteRepairPlan r;std::vector<bool>on(m);for(int\
    \ v=t;v!=s;){int id=last[v];on[id]=true;r.route.push_back(id);auto e=road[id];v=e.a==v?e.b:e.a;}\n\
    \    std::reverse(r.route.begin(),r.route.end());for(int i=0;i<m;++i)if(on[i]!=road[i].open)r.edits.emplace_back(i,on[i]);return\
    \ r;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWeightShortestPathTree.hpp.html\n\
    #line 4 \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\n#include <functional>\n\
    #line 6 \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\n#include <queue>\n\
    #line 8 \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RouteTreeRoad{int a,b;std::uint32_t length;};\nstruct CheapestShortestTree{std::uint64_t\
    \ weight;std::vector<int>parent_edge;};\ninline std::optional<CheapestShortestTree>\
    \ minimum_weight_shortest_path_tree(int n,const std::vector<RouteTreeRoad>&roads,int\
    \ capital){\n    using namespace transport_detail;check(capital>=0&&capital<n);int\
    \ m=size(roads.size());std::vector<std::vector<std::pair<int,int>>>g(n);\n   \
    \ for(int i=0;i<m;++i){auto e=roads[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.length);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<U>d(n,hi);CheapestShortestTree r{0,std::vector<int>(n,-1)};d[capital]=0;q.emplace(0,capital);while(!q.empty()){\n\
    \        auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,id]:g[v]){U\
    \ val=x+roads[id].length;int old=r.parent_edge[w];\n            if(val<d[w]){d[w]=val;r.parent_edge[w]=id;q.emplace(val,w);}\n\
    \            else if(val==d[w]&&(old<0||std::pair(roads[id].length,id)<std::pair(roads[old].length,old)))r.parent_edge[w]=id;}}\n\
    \    for(int i=0;i<n;++i)if(i!=capital){int id=r.parent_edge[i];if(id<0)return\
    \ std::nullopt;r.weight+=roads[id].length;}\n    return r;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/TogglePortalLineCrossing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TogglePortalLineCrossing.hpp.html\n\
    #line 4 \"daily/algorithm/TogglePortalLineCrossing.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LineTogglePortal{std::uint32_t at,back;bool active;};\ninline std::uint32_t\
    \ toggle_portal_line_crossing(const std::vector<LineTogglePortal>&portals,std::uint32_t\
    \ mod=998244353){\n    using namespace transport_detail;check(mod>0);std::vector<std::uint32_t>place;std::vector<U>pref{0};U\
    \ active=0;\n    for(auto p:portals){check(p.back<p.at&&(place.empty()||place.back()<p.at));\n\
    \        auto idx=static_cast<std::size_t>(std::lower_bound(place.begin(),place.end(),p.back)-place.begin());\n\
    \        U delta=(U(p.at)-p.back+pref.back()+mod-pref[idx])%mod;pref.push_back((pref.back()+delta)%mod);place.push_back(p.at);if(p.active)active=(active+delta)%mod;}\n\
    \    return static_cast<std::uint32_t>(((place.empty()?0:U(place.back()))+1+active)%mod);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DegreeCappedLongestRoadTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DegreeCappedLongestRoadTree.hpp.html\n\
    #line 6 \"daily/algorithm/DegreeCappedLongestRoadTree.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DegreeCappedRoadPlan{int diameter;std::vector<std::pair<int,int>>edges;};\n\
    inline std::optional<DegreeCappedRoadPlan> degree_capped_longest_road_tree(std::vector<int>cap){\n\
    \    using namespace transport_detail;int n=size(cap.size());for(int x:cap)check(x>=0);DegreeCappedRoadPlan\
    \ r{0,{}};if(n<2)return r;\n    std::vector<int>core,leaf;for(int v=0;v<n;++v){if(!cap[v])return\
    \ std::nullopt;(cap[v]>1?core:leaf).push_back(v);}\n    if(core.empty()){if(n!=2)return\
    \ std::nullopt;r.edges.emplace_back(0,1);r.diameter=1;return r;}\n    auto link=[&](int\
    \ a,int b){--cap[a];--cap[b];r.edges.emplace_back(a,b);};\n    for(std::size_t\
    \ i=1;i<core.size();++i)link(core[i-1],core[i]);\n    r.diameter=size(core.size())-1;std::size_t\
    \ idx=0;\n    if(idx<leaf.size()){link(core.front(),leaf[idx++]);++r.diameter;}\n\
    \    if(idx<leaf.size()){link(core.back(),leaf[idx++]);++r.diameter;}\n    for(int\
    \ v:core)while(cap[v]>0&&idx<leaf.size())link(v,leaf[idx++]);\n    if(idx!=leaf.size())return\
    \ std::nullopt;\n    return r;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AllMarkedTreeRadiusCenters.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AllMarkedTreeRadiusCenters.hpp.html\n\
    #line 4 \"daily/algorithm/AllMarkedTreeRadiusCenters.hpp\"\n#include <numeric>\n\
    \nnamespace eez::daily {\ninline std::vector<int> all_marked_tree_radius_centers(const\
    \ std::vector<int>&parent,const std::vector<int>&marked,int radius){\n    using\
    \ namespace transport_detail;check(radius>=0);if(parent.empty()){check(marked.empty());return\
    \ {};}Tree t(parent);for(int v:marked)check(v>=0&&v<t.n);\n    if(marked.empty()){std::vector<int>all(t.n);std::iota(all.begin(),all.end(),0);return\
    \ all;}\n    auto distances=[&](int src){std::vector<int>d(t.n,-1),todo{src};d[src]=0;for(std::size_t\
    \ i=0;i<todo.size();++i){int v=todo[i];auto go=[&](int u){\n                if(u>=0&&d[u]<0){d[u]=d[v]+1;todo.push_back(u);}};go(parent[v]);for(int\
    \ u:t.child[v])go(u);}return d;};\n    auto far=[&](const std::vector<int>&d){int\
    \ a=marked[0];for(int v:marked)if(d[v]>d[a])a=v;return a;};\n    int a=far(distances(marked[0]));auto\
    \ da=distances(a),db=distances(far(da));std::vector<int>answer;\n    for(int v=0;v<t.n;++v)if(std::max(da[v],db[v])<=radius)answer.push_back(v);\n\
    \    return answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AncestralDistanceLimitPruning.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AncestralDistanceLimitPruning.hpp.html\n\
    #line 4 \"daily/algorithm/AncestralDistanceLimitPruning.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> ancestral_distance_limit_pruning(const std::vector<int>&parent,const\
    \ std::vector<std::int32_t>&edge_to_parent,\n    const std::vector<std::uint32_t>&limit){\n\
    \    using namespace transport_detail;check(parent.size()==edge_to_parent.size()&&parent.size()==limit.size());if(parent.empty())return\
    \ {};\n    Tree t(parent);std::vector<std::int64_t>excess(t.n);std::vector<bool>drop(t.n);for(int\
    \ v:t.order)if(parent[v]>=0){\n        int p=parent[v];excess[v]=std::max<std::int64_t>(0,excess[p]+edge_to_parent[v]);drop[v]=drop[p]||excess[v]>limit[v];}\n\
    \    std::vector<int>r;for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(drop[*it])r.push_back(*it);return\
    \ r;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp.html\n\
    #line 4 \"daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\"\n#include <array>\n\
    #line 7 \"daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> three_group_adjacent_city_labels(int\
    \ n,const std::vector<std::pair<int,int>>&roads,std::array<int,3>counts){\n  \
    \  using namespace transport_detail;check(n>=0&&counts[0]>=0&&counts[1]>=0&&counts[2]>=0&&std::int64_t(counts[0])+counts[1]+counts[2]==n);\n\
    \    std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int>side(n,-1);std::vector<std::array<std::vector<int>,2>>parts;std::vector<int>small,diff;int\
    \ base=0;\n    for(int s=0;s<n;++s)if(side[s]<0){std::array<std::vector<int>,2>part;std::vector<int>q{s};side[s]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];part[side[u]].push_back(u);for(int\
    \ v:g[u]){if(side[v]<0){side[v]=1-side[u];q.push_back(v);}\n                else\
    \ if(side[v]==side[u])return std::nullopt;}}\n        int sm=part[1].size()<part[0].size();int\
    \ d=size(part[1-sm].size())-size(part[sm].size());base+=size(part[sm].size());\n\
    \        small.push_back(sm);diff.push_back(d);parts.push_back(std::move(part));}\n\
    \    int target=counts[1]-base;if(target<0)return std::nullopt;\n    std::vector<int>take(std::size_t(target)+1,-1);take[0]=-2;for(int\
    \ i=0;i<size(parts.size());++i)if(diff[i]>0){\n        for(int v=target;v>=diff[i];--v)if(take[v]==-1&&take[v-diff[i]]!=-1)take[v]=i;}\n\
    \    if(take[target]==-1)return std::nullopt;\n    while(target){int i=take[target];small[i]^=1;target-=diff[i];}\n\
    \    std::vector<int>labels(n,3);int ones=counts[0];for(std::size_t i=0;i<parts.size();++i){for(int\
    \ u:parts[i][small[i]])labels[u]=2;\n        for(int u:parts[i][1-small[i]])if(ones){labels[u]=1;--ones;}}\n\
    \    return labels;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HeaviestChildTreePromotions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestChildTreePromotions.hpp.html\n\
    #line 4 \"daily/algorithm/HeaviestChildTreePromotions.hpp\"\n#include <set>\n\
    #line 6 \"daily/algorithm/HeaviestChildTreePromotions.hpp\"\n\nnamespace eez::daily\
    \ {\nclass HeaviestChildTreePromotions{\n    int root_;std::vector<int>p,sz;std::vector<std::int64_t>sum;std::vector<std::set<std::pair<int,int>>>children;\n\
    \    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<p.size());}\n\
    public:\n    HeaviestChildTreePromotions(const std::vector<int>&parent,const std::vector<std::int32_t>&weight)\n\
    \        :root_(-1),p(parent),sz(parent.size(),1),sum(weight.begin(),weight.end()),children(parent.size()){\n\
    \        using namespace transport_detail;check(parent.size()==weight.size());if(parent.empty())return;Tree\
    \ t(parent);root_=t.root;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]>=0){sz[p[v]]+=sz[v];sum[p[v]]+=sum[v];children[p[v]].emplace(-sz[v],v);}}}\n\
    \    int root()const{return root_;}\n    int parent_of(int v)const{valid(v);return\
    \ p[v];}\n    int subtree_size(int v)const{valid(v);return sz[v];}\n    std::int64_t\
    \ subtree_weight(int v)const{valid(v);return sum[v];}\n    int promote(int v){valid(v);if(children[v].empty())return\
    \ -1;int u=children[v].begin()->second,par=p[v];\n        children[v].erase(children[v].begin());if(par>=0)children[par].erase({-sz[v],v});\n\
    \        int whole=sz[v];auto mass=sum[v];sz[v]-=sz[u];sum[v]-=sum[u];sz[u]=whole;sum[u]=mass;\n\
    \        p[u]=par;p[v]=u;children[u].emplace(-sz[v],v);if(par<0)root_=u;else children[par].emplace(-sz[u],u);return\
    \ u;}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UnicyclicEscapeToLoop.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnicyclicEscapeToLoop.hpp.html\n\
    #line 6 \"daily/algorithm/UnicyclicEscapeToLoop.hpp\"\n\nnamespace eez::daily\
    \ {\ninline bool unicyclic_escape_to_loop(int n,std::vector<std::pair<int,int>>road,int\
    \ pursuer,int runner){\n    using namespace transport_detail;check(n>=3&&size(road.size())==n&&pursuer>=0&&pursuer<n&&runner>=0&&runner<n);\n\
    \    for(auto&[a,b]:road){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);if(a>b)std::swap(a,b);}\n\
    \    std::sort(road.begin(),road.end());check(std::adjacent_find(road.begin(),road.end())==road.end());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);\n\
    \    for(auto[a,b]:road){g[a].push_back(b);g[b].push_back(a);++deg[a];++deg[b];}\n\
    \    auto distances=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return\
    \ d;};\n    auto dr=distances(runner),dp=distances(pursuer);for(int d:dr)check(d>=0);\n\
    \    std::queue<int>leaves;for(int i=0;i<n;++i)if(deg[i]==1)leaves.push(i);\n\
    \    while(!leaves.empty()){int v=leaves.front();leaves.pop();deg[v]=0;for(int\
    \ w:g[v])if(deg[w]>0&&--deg[w]==1)leaves.push(w);}\n    int gate=-1;for(int i=0;i<n;++i)if(deg[i]>0&&(gate<0||dr[i]<dr[gate]))gate=i;\n\
    \    return dr[gate]<dp[gate];\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_12.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\n#line\
    \ 16 \"tests/sequence_transport/batch2_12.cpp\"\n#include <random>\nusing namespace\
    \ std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ U=uint64_t;\nint main(){mt19937 rng(27120);auto rr=[&](int n){return int(rng()%n);};int\
    \ checks=0;auto ok=[&](bool f){assert(f);++checks;};const int inf=100000;\n  \
    \  auto floyd=[](vector<V>&d){int n=int(d.size());for(int z=0;z<n;++z)for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][z]+d[z][j]);};\n  \
    \  for(int rep=0;rep<320;++rep){int n=2+rr(5),m=rr(7);vector<P>e;vector<uint32_t>prices;for(int\
    \ i=0;i<m;++i){int x=rr(n),y=(x+1+rr(n-1))%n;e.emplace_back(x,y);prices.push_back(rr(5));}\n\
    \        int a=rr(n),b=rr(n),c=rr(n);auto three=assigned_road_prices_three_stop(n,e,prices,a,b,c);sort(prices.begin(),prices.end());int\
    \ want=inf;\n        do{vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;for(int\
    \ j=0;j<m;++j){auto[x,y]=e[j];d[x][y]=d[y][x]=min(d[x][y],int(prices[j]));}\n\
    \            floyd(d);if(d[a][b]<inf&&d[b][c]<inf)want=min(want,d[a][b]+d[b][c]);}while(next_permutation(prices.begin(),prices.end()));\n\
    \        ok((want==inf&&!three)||(three&&*three==U(want)));\n        vector<RepairableRouteEdge>roads;vector<RouteTreeRoad>weighted;for(auto[x,y]:e){roads.push_back({x,y,bool(rr(2))});weighted.push_back({x,y,1+unsigned(rr(7))});}\n\
    \        int shortest=inf,flips=inf,all=1<<m;for(int mask=0;mask<all;++mask){V\
    \ vis(n),q{a},deg(n);vector<V>g(n);int changed=0;\n            for(int i=0;i<m;++i){bool\
    \ on=mask>>i&1;changed+=on!=roads[i].open;if(on){auto[x,y]=e[i];++deg[x];++deg[y];g[x].push_back(y);g[y].push_back(x);}}\n\
    \            vis[a]=1;for(size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(!vis[w]){q.push_back(w);vis[w]=1;}\n\
    \            if(!vis[c])continue;\n            bool path=true;for(int i=0;i<n;++i)if(deg[i]&&(!vis[i]||deg[i]!=(i==a||i==c?1:2)))path=false;\n\
    \            int len=popcount(unsigned(mask));if((a==c&&len!=0)||!path)continue;\n\
    \            if(len<shortest){shortest=len;flips=changed;}else if(len==shortest)flips=min(flips,changed);}\n\
    \        auto repair=repair_only_one_shortest_route(n,roads,a,c);ok((!repair&&shortest==inf)||(repair&&int(repair->route.size())==shortest&&int(repair->edits.size())==flips));\n\
    \        if(repair){V use(m);int here=a;for(int i:repair->route){ok(i>=0&&i<m&&!use[i]&&(roads[i].a==here||roads[i].b==here));use[i]=1;here=roads[i].a==here?roads[i].b:roads[i].a;}\n\
    \            ok(here==c);for(auto[i,on]:repair->edits){ok(roads[i].open!=on);roads[i].open=on;}for(int\
    \ i=0;i<m;++i)ok(roads[i].open==bool(use[i]));}\n        auto wd=[&](int mask){vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;for(int j=0;j<m;++j)if(mask>>j&1){auto[x,y,w]=weighted[j];d[x][y]=d[y][x]=min(d[x][y],int(w));}floyd(d);return\
    \ d[a];};\n        V orig=wd(all-1);int cheap=inf;if(find(orig.begin(),orig.end(),inf)==orig.end())for(int\
    \ mask=0;mask<all;++mask)if(popcount(unsigned(mask))==n-1&&wd(mask)==orig){\n\
    \            int sum=0;for(int i=0;i<m;++i)if(mask>>i&1)sum+=weighted[i].length;cheap=min(cheap,sum);}\n\
    \        auto tree=minimum_weight_shortest_path_tree(n,weighted,a);ok((cheap==inf&&!tree)||(tree&&tree->weight==U(cheap)));if(tree){int\
    \ mask=0;for(int i=0;i<n;++i)if(i!=a){\n                int id=tree->parent_edge[i];ok(id>=0&&id<m&&!(mask>>id&1)&&(e[id].first==i||e[id].second==i));mask|=1<<id;}\n\
    \            ok(wd(mask)==orig);}\n        int portals=rr(7),x=0;vector<LineTogglePortal>ps;map<int,int>\
    \ at;V active;\n        for(int j=0;j<portals;++j){x+=1+rr(3);bool state=rr(2);at[x]=j;active.push_back(state);ps.push_back({unsigned(x),unsigned(rr(x)),state});}\n\
    \        int pos=0,time=0;while(pos<=x){auto it=at.find(pos);if(it!=at.end()){int\
    \ j=it->second;active[j]^=1;\n                if(!active[j]){pos=int(ps[j].back);continue;}}++pos;++time;ok(time<20000);}\n\
    \        for(unsigned mod:{1u,7u,1009u,UINT32_MAX})ok(toggle_portal_line_crossing(ps,mod)==unsigned(time)%mod);\n\
    \        V cap(n);for(int&i:cap)i=rr(n+1);int optimum=-1;V deg(n,1),pr;\n    \
    \    auto enumerate=[&](auto&&self,int left)->void{if(left){for(int j=0;j<n;++j){pr.push_back(j);++deg[j];self(self,left-1);--deg[j];pr.pop_back();}return;}\n\
    \            for(int i=0;i<n;++i)if(deg[i]>cap[i])return;\n            V tmp=deg;vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;\n            for(int j:pr){int v=int(find(tmp.begin(),tmp.end(),1)-tmp.begin());d[v][j]=d[j][v]=1;--tmp[v];--tmp[j];}\n\
    \            V leaf;for(int i=0;i<n;++i)if(tmp[i]==1)leaf.push_back(i);d[leaf[0]][leaf[1]]=d[leaf[1]][leaf[0]]=1;\n\
    \            floyd(d);for(auto&row:d)optimum=max(optimum,*max_element(row.begin(),row.end()));};\n\
    \        enumerate(enumerate,n-2);auto maxTree=degree_capped_longest_road_tree(cap);ok((!maxTree&&optimum<0)||(maxTree&&maxTree->diameter==optimum));\n\
    \        if(maxTree){V cnt(n);vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;\n\
    \            for(auto[u,v]:maxTree->edges){++cnt[u];++cnt[v];d[u][v]=d[v][u]=1;}floyd(d);int\
    \ mx=0;for(int i=0;i<n;++i){ok(cnt[i]<=cap[i]);mx=max(mx,*max_element(d[i].begin(),d[i].end()));}ok(mx==optimum);}\n\
    \        V p(n,-1),ew(n),mark;vector<uint32_t>lim(n);vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i){d[i][i]=0;if(rr(2))mark.push_back(i);lim[i]=rr(7);if(i){\n    \
    \            p[i]=rr(i);ew[i]=rr(12)-5;d[i][p[i]]=d[p[i]][i]=1;}}\n        floyd(d);int\
    \ radius=rr(n);V centers;for(int i=0;i<n;++i)if(all_of(mark.begin(),mark.end(),[&](int\
    \ v){return d[i][v]<=radius;}))centers.push_back(i);\n        ok(all_marked_tree_radius_centers(p,mark,radius)==centers);\n\
    \        int keep=0;for(int mask=1;mask<1<<n;mask+=2){bool possible=true;for(int\
    \ u=1;u<n;++u)if(mask>>u&1){if(!(mask>>p[u]&1))possible=false;int length=0;\n\
    \                for(int v=u;p[v]>=0;v=p[v]){length+=ew[v];if(length>int(lim[u]))possible=false;}}\n\
    \            if(possible)keep=max(keep,popcount(unsigned(mask)));}\n        auto\
    \ plan=ancestral_distance_limit_pruning(p,ew,lim);ok(int(plan.size())==n-keep);V\
    \ live(n,1);\n        for(int u:plan){for(int i=0;i<n;++i)ok(!live[i]||p[i]!=u);ok(live[u]);live[u]=0;}\n\
    \        int n1=rr(n+1),n2=rr(n-n1+1);array<int,3>counts{n1,n2,n-n1-n2};int total=1;for(int\
    \ i=0;i<n;++i)total*=3;\n        auto valid=[&](const V&l){array<int,3>freq{};for(int\
    \ v:l)++freq[v-1];return freq==counts&&all_of(e.begin(),e.end(),[&](P edge){return\
    \ abs(l[edge.first]-l[edge.second])==1;});};\n        bool exists=false;for(int\
    \ code=0;code<total&&!exists;++code){int val=code;V l(n);for(int&v:l){v=1+val%3;val/=3;}exists=valid(l);}\n\
    \        auto colors=three_group_adjacent_city_labels(n,e,counts);ok(bool(colors)==exists);if(colors)ok(valid(*colors));\n\
    \        V w(n);for(int&i:w)i=rr(21)-10;HeaviestChildTreePromotions ds(p,w);V\
    \ pa=p;\n        for(int j=0;j<12;++j){V sizes(n),mass(n);for(int i=0;i<n;++i)for(int\
    \ z=i;z>=0;z=pa[z]){++sizes[z];mass[z]+=w[i];}\n            for(int i=0;i<n;++i)ok(ds.subtree_weight(i)==mass[i]&&ds.subtree_size(i)==sizes[i]&&ds.parent_of(i)==pa[i]);\n\
    \            int u=rr(n),heavy=-1;for(int i=0;i<n;++i)if(pa[i]==u&&(heavy<0||sizes[i]>sizes[heavy]))heavy=i;\n\
    \            ok(ds.promote(u)==heavy);if(heavy>=0){pa[heavy]=pa[u];pa[u]=heavy;}ok(pa[ds.root()]<0);}\n\
    \    }\n    for(int rep=0;rep<140;++rep){int n=3+rr(5),ring=3+rr(n-2);vector<P>e;vector<V>g(n);for(int\
    \ j=0;j<n;++j){int a=j<ring?(j+1)%ring:rr(j);e.emplace_back(j,a);g[j].push_back(a);g[a].push_back(j);}for(int\
    \ i=0;i<n;++i)g[i].push_back(i);\n        vector<V>escape(n,V(n,1));for(int i=0;i<n;++i)escape[i][i]=0;bool\
    \ changed=true;while(changed){auto next=escape;changed=false;\n            for(int\
    \ a=0;a<n;++a)for(int b=0;b<n;++b)if(escape[a][b]){bool safe=true;for(int u:g[a]){\n\
    \                        bool response=false;for(int v:g[b])if(v!=u&&!(u==b&&v==a)&&escape[u][v])response=true;\n\
    \                        if(!response)safe=false;}if(!safe){next[a][b]=0;changed=true;}}\n\
    \            escape=std::move(next);}\n        for(int a=0;a<n;++a)for(int b=0;b<n;++b)ok(unicyclic_escape_to_loop(n,e,a,b)==bool(escape[a][b]));}\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/AssignedRoadPricesThreeStop.hpp\"\n#include \"\
    daily/algorithm/RepairOnlyOneShortestRoute.hpp\"\n#include \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\
    \n#include \"daily/algorithm/TogglePortalLineCrossing.hpp\"\n#include \"daily/algorithm/DegreeCappedLongestRoadTree.hpp\"\
    \n#include \"daily/algorithm/AllMarkedTreeRadiusCenters.hpp\"\n#include \"daily/algorithm/AncestralDistanceLimitPruning.hpp\"\
    \n#include \"daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\"\n#include \"daily/algorithm/HeaviestChildTreePromotions.hpp\"\
    \n#include \"daily/algorithm/UnicyclicEscapeToLoop.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using U=uint64_t;\nint main(){mt19937 rng(27120);auto rr=[&](int\
    \ n){return int(rng()%n);};int checks=0;auto ok=[&](bool f){assert(f);++checks;};const\
    \ int inf=100000;\n    auto floyd=[](vector<V>&d){int n=int(d.size());for(int\
    \ z=0;z<n;++z)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][z]+d[z][j]);};\n\
    \    for(int rep=0;rep<320;++rep){int n=2+rr(5),m=rr(7);vector<P>e;vector<uint32_t>prices;for(int\
    \ i=0;i<m;++i){int x=rr(n),y=(x+1+rr(n-1))%n;e.emplace_back(x,y);prices.push_back(rr(5));}\n\
    \        int a=rr(n),b=rr(n),c=rr(n);auto three=assigned_road_prices_three_stop(n,e,prices,a,b,c);sort(prices.begin(),prices.end());int\
    \ want=inf;\n        do{vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;for(int\
    \ j=0;j<m;++j){auto[x,y]=e[j];d[x][y]=d[y][x]=min(d[x][y],int(prices[j]));}\n\
    \            floyd(d);if(d[a][b]<inf&&d[b][c]<inf)want=min(want,d[a][b]+d[b][c]);}while(next_permutation(prices.begin(),prices.end()));\n\
    \        ok((want==inf&&!three)||(three&&*three==U(want)));\n        vector<RepairableRouteEdge>roads;vector<RouteTreeRoad>weighted;for(auto[x,y]:e){roads.push_back({x,y,bool(rr(2))});weighted.push_back({x,y,1+unsigned(rr(7))});}\n\
    \        int shortest=inf,flips=inf,all=1<<m;for(int mask=0;mask<all;++mask){V\
    \ vis(n),q{a},deg(n);vector<V>g(n);int changed=0;\n            for(int i=0;i<m;++i){bool\
    \ on=mask>>i&1;changed+=on!=roads[i].open;if(on){auto[x,y]=e[i];++deg[x];++deg[y];g[x].push_back(y);g[y].push_back(x);}}\n\
    \            vis[a]=1;for(size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(!vis[w]){q.push_back(w);vis[w]=1;}\n\
    \            if(!vis[c])continue;\n            bool path=true;for(int i=0;i<n;++i)if(deg[i]&&(!vis[i]||deg[i]!=(i==a||i==c?1:2)))path=false;\n\
    \            int len=popcount(unsigned(mask));if((a==c&&len!=0)||!path)continue;\n\
    \            if(len<shortest){shortest=len;flips=changed;}else if(len==shortest)flips=min(flips,changed);}\n\
    \        auto repair=repair_only_one_shortest_route(n,roads,a,c);ok((!repair&&shortest==inf)||(repair&&int(repair->route.size())==shortest&&int(repair->edits.size())==flips));\n\
    \        if(repair){V use(m);int here=a;for(int i:repair->route){ok(i>=0&&i<m&&!use[i]&&(roads[i].a==here||roads[i].b==here));use[i]=1;here=roads[i].a==here?roads[i].b:roads[i].a;}\n\
    \            ok(here==c);for(auto[i,on]:repair->edits){ok(roads[i].open!=on);roads[i].open=on;}for(int\
    \ i=0;i<m;++i)ok(roads[i].open==bool(use[i]));}\n        auto wd=[&](int mask){vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;for(int j=0;j<m;++j)if(mask>>j&1){auto[x,y,w]=weighted[j];d[x][y]=d[y][x]=min(d[x][y],int(w));}floyd(d);return\
    \ d[a];};\n        V orig=wd(all-1);int cheap=inf;if(find(orig.begin(),orig.end(),inf)==orig.end())for(int\
    \ mask=0;mask<all;++mask)if(popcount(unsigned(mask))==n-1&&wd(mask)==orig){\n\
    \            int sum=0;for(int i=0;i<m;++i)if(mask>>i&1)sum+=weighted[i].length;cheap=min(cheap,sum);}\n\
    \        auto tree=minimum_weight_shortest_path_tree(n,weighted,a);ok((cheap==inf&&!tree)||(tree&&tree->weight==U(cheap)));if(tree){int\
    \ mask=0;for(int i=0;i<n;++i)if(i!=a){\n                int id=tree->parent_edge[i];ok(id>=0&&id<m&&!(mask>>id&1)&&(e[id].first==i||e[id].second==i));mask|=1<<id;}\n\
    \            ok(wd(mask)==orig);}\n        int portals=rr(7),x=0;vector<LineTogglePortal>ps;map<int,int>\
    \ at;V active;\n        for(int j=0;j<portals;++j){x+=1+rr(3);bool state=rr(2);at[x]=j;active.push_back(state);ps.push_back({unsigned(x),unsigned(rr(x)),state});}\n\
    \        int pos=0,time=0;while(pos<=x){auto it=at.find(pos);if(it!=at.end()){int\
    \ j=it->second;active[j]^=1;\n                if(!active[j]){pos=int(ps[j].back);continue;}}++pos;++time;ok(time<20000);}\n\
    \        for(unsigned mod:{1u,7u,1009u,UINT32_MAX})ok(toggle_portal_line_crossing(ps,mod)==unsigned(time)%mod);\n\
    \        V cap(n);for(int&i:cap)i=rr(n+1);int optimum=-1;V deg(n,1),pr;\n    \
    \    auto enumerate=[&](auto&&self,int left)->void{if(left){for(int j=0;j<n;++j){pr.push_back(j);++deg[j];self(self,left-1);--deg[j];pr.pop_back();}return;}\n\
    \            for(int i=0;i<n;++i)if(deg[i]>cap[i])return;\n            V tmp=deg;vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i)d[i][i]=0;\n            for(int j:pr){int v=int(find(tmp.begin(),tmp.end(),1)-tmp.begin());d[v][j]=d[j][v]=1;--tmp[v];--tmp[j];}\n\
    \            V leaf;for(int i=0;i<n;++i)if(tmp[i]==1)leaf.push_back(i);d[leaf[0]][leaf[1]]=d[leaf[1]][leaf[0]]=1;\n\
    \            floyd(d);for(auto&row:d)optimum=max(optimum,*max_element(row.begin(),row.end()));};\n\
    \        enumerate(enumerate,n-2);auto maxTree=degree_capped_longest_road_tree(cap);ok((!maxTree&&optimum<0)||(maxTree&&maxTree->diameter==optimum));\n\
    \        if(maxTree){V cnt(n);vector<V>d(n,V(n,inf));for(int i=0;i<n;++i)d[i][i]=0;\n\
    \            for(auto[u,v]:maxTree->edges){++cnt[u];++cnt[v];d[u][v]=d[v][u]=1;}floyd(d);int\
    \ mx=0;for(int i=0;i<n;++i){ok(cnt[i]<=cap[i]);mx=max(mx,*max_element(d[i].begin(),d[i].end()));}ok(mx==optimum);}\n\
    \        V p(n,-1),ew(n),mark;vector<uint32_t>lim(n);vector<V>d(n,V(n,inf));for(int\
    \ i=0;i<n;++i){d[i][i]=0;if(rr(2))mark.push_back(i);lim[i]=rr(7);if(i){\n    \
    \            p[i]=rr(i);ew[i]=rr(12)-5;d[i][p[i]]=d[p[i]][i]=1;}}\n        floyd(d);int\
    \ radius=rr(n);V centers;for(int i=0;i<n;++i)if(all_of(mark.begin(),mark.end(),[&](int\
    \ v){return d[i][v]<=radius;}))centers.push_back(i);\n        ok(all_marked_tree_radius_centers(p,mark,radius)==centers);\n\
    \        int keep=0;for(int mask=1;mask<1<<n;mask+=2){bool possible=true;for(int\
    \ u=1;u<n;++u)if(mask>>u&1){if(!(mask>>p[u]&1))possible=false;int length=0;\n\
    \                for(int v=u;p[v]>=0;v=p[v]){length+=ew[v];if(length>int(lim[u]))possible=false;}}\n\
    \            if(possible)keep=max(keep,popcount(unsigned(mask)));}\n        auto\
    \ plan=ancestral_distance_limit_pruning(p,ew,lim);ok(int(plan.size())==n-keep);V\
    \ live(n,1);\n        for(int u:plan){for(int i=0;i<n;++i)ok(!live[i]||p[i]!=u);ok(live[u]);live[u]=0;}\n\
    \        int n1=rr(n+1),n2=rr(n-n1+1);array<int,3>counts{n1,n2,n-n1-n2};int total=1;for(int\
    \ i=0;i<n;++i)total*=3;\n        auto valid=[&](const V&l){array<int,3>freq{};for(int\
    \ v:l)++freq[v-1];return freq==counts&&all_of(e.begin(),e.end(),[&](P edge){return\
    \ abs(l[edge.first]-l[edge.second])==1;});};\n        bool exists=false;for(int\
    \ code=0;code<total&&!exists;++code){int val=code;V l(n);for(int&v:l){v=1+val%3;val/=3;}exists=valid(l);}\n\
    \        auto colors=three_group_adjacent_city_labels(n,e,counts);ok(bool(colors)==exists);if(colors)ok(valid(*colors));\n\
    \        V w(n);for(int&i:w)i=rr(21)-10;HeaviestChildTreePromotions ds(p,w);V\
    \ pa=p;\n        for(int j=0;j<12;++j){V sizes(n),mass(n);for(int i=0;i<n;++i)for(int\
    \ z=i;z>=0;z=pa[z]){++sizes[z];mass[z]+=w[i];}\n            for(int i=0;i<n;++i)ok(ds.subtree_weight(i)==mass[i]&&ds.subtree_size(i)==sizes[i]&&ds.parent_of(i)==pa[i]);\n\
    \            int u=rr(n),heavy=-1;for(int i=0;i<n;++i)if(pa[i]==u&&(heavy<0||sizes[i]>sizes[heavy]))heavy=i;\n\
    \            ok(ds.promote(u)==heavy);if(heavy>=0){pa[heavy]=pa[u];pa[u]=heavy;}ok(pa[ds.root()]<0);}\n\
    \    }\n    for(int rep=0;rep<140;++rep){int n=3+rr(5),ring=3+rr(n-2);vector<P>e;vector<V>g(n);for(int\
    \ j=0;j<n;++j){int a=j<ring?(j+1)%ring:rr(j);e.emplace_back(j,a);g[j].push_back(a);g[a].push_back(j);}for(int\
    \ i=0;i<n;++i)g[i].push_back(i);\n        vector<V>escape(n,V(n,1));for(int i=0;i<n;++i)escape[i][i]=0;bool\
    \ changed=true;while(changed){auto next=escape;changed=false;\n            for(int\
    \ a=0;a<n;++a)for(int b=0;b<n;++b)if(escape[a][b]){bool safe=true;for(int u:g[a]){\n\
    \                        bool response=false;for(int v:g[b])if(v!=u&&!(u==b&&v==a)&&escape[u][v])response=true;\n\
    \                        if(!response)safe=false;}if(!safe){next[a][b]=0;changed=true;}}\n\
    \            escape=std::move(next);}\n        for(int a=0;a<n;++a)for(int b=0;b<n;++b)ok(unicyclic_escape_to_loop(n,e,a,b)==bool(escape[a][b]));}\n\
    \    cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AssignedRoadPricesThreeStop.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/RepairOnlyOneShortestRoute.hpp
  - daily/algorithm/MinimumWeightShortestPathTree.hpp
  - daily/algorithm/TogglePortalLineCrossing.hpp
  - daily/algorithm/DegreeCappedLongestRoadTree.hpp
  - daily/algorithm/AllMarkedTreeRadiusCenters.hpp
  - daily/algorithm/AncestralDistanceLimitPruning.hpp
  - daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
  - daily/algorithm/HeaviestChildTreePromotions.hpp
  - daily/algorithm/UnicyclicEscapeToLoop.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_12.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_12.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_12.cpp
- /library/tests/sequence_transport/batch2_12.cpp.html
title: tests/sequence_transport/batch2_12.cpp
---

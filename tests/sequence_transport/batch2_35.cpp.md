---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoundedCollectiveInspectionWalks.hpp
    title: "\u9577\u3055\u5236\u9650\u3055\u308C\u305F K \u500B\u306E\u6B69\u9053\u306B\
      \u3088\u308B\u5168\u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/algorithm/ConditionalTreeCycleLength.hpp
    title: "\u6728\u3078\u306E\u4E00\u69D8\u8FBA\u8FFD\u52A0\u3067\u6307\u5B9A\u4E8C\
      \u9802\u70B9\u3092\u542B\u3080\u6761\u4EF6\u4ED8\u304D\u9589\u8DEF\u9577\u671F\
      \u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
    title: "\u5168\u5358\u7D14\u9589\u8DEF\u306B\u304A\u3051\u308B\u6700\u5C0F\u8FBA\
      \u91CD\u307F\u306E\u6700\u5C0F\u5316\u3068\u9589\u8DEF\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/LowestThresholdLongStationWalk.hpp
    title: "\u3061\u3087\u3046\u3069 K \u9802\u70B9\u3092\u8A18\u9332\u3059\u308B\u6B69\
      \u9053\u306E\u6700\u5927\u9802\u70B9\u91CD\u307F\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinDiameterFixedLeafNetwork.hpp
    title: "N \u9802\u70B9 K \u8449\u306E\u6728\u306E\u6700\u5C0F\u76F4\u5F84\u69CB\
      \u6210"
  - icon: ':warning:'
    path: daily/algorithm/RadiusLimitedServiceForestCuts.hpp
    title: "\u5168\u9802\u70B9\u304B\u3089\u6307\u5B9A\u96C6\u5408\u3078\u306E\u8DDD\
      \u96E2\u5236\u7D04\u3092\u4FDD\u3064\u6728\u306E\u6700\u5927\u8FBA\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/SharedChargerOperatingTime.hpp
    title: "\u5171\u6709\u52A0\u7B97\u901F\u5EA6\u3067\u5404\u6210\u5206\u3092\u9023\
      \u7D9A\u6642\u9593\u6D88\u8CBB\u304B\u3089\u7DAD\u6301\u3059\u308B\u6700\u5927\
      \u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/UniformLeafDepthPruning.hpp
    title: "\u5168\u8449\u306E\u6DF1\u3055\u304C\u4E00\u81F4\u3059\u308B\u3088\u3046\
      \u306B\u6728\u306E\u8449\u3092\u524A\u9664\u3059\u308B\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
    title: "\u4E88\u7B97\u3068\u8FBA\u5225\u6E1B\u984D\u5358\u4FA1\u306E\u3042\u308B\
      \u6700\u5C0F\u5168\u57DF\u6728\u306E\u8CBB\u7528\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/WorkFundedDirectedItinerary.hpp
    title: "\u9802\u70B9\u3067\u4E00\u5B9A\u91CF\u3092\u81EA\u7531\u52A0\u7B97\u30FB\
      \u8FBA\u3067\u6B8B\u91CF\u3092\u6D88\u8CBB\u3059\u308B\u6700\u5C11\u52A0\u7B97\
      \u56DE\u6570\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportRootIndex.hpp
    title: daily/algorithm/detail/TransportRootIndex.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
  bundledCode: "#line 2 \"daily/algorithm/ConditionalTreeCycleLength.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConditionalTreeCycleLength.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/ConditionalTreeCycleLength.hpp\"\
    \n\nnamespace eez::daily {\nclass ConditionalTreeCycleLength {\n    transport_detail::RootIndex\
    \ t_;std::vector<int> size_;std::vector<std::int64_t> down_,all_;\n    long double\
    \ side(int u,int v)const{int n=t_.tree.n;if(!t_.po.contains(u,v))return static_cast<long\
    \ double>(down_[u])/size_[u];\n        int c=t_.jump(v,t_.tree.depth[v]-t_.tree.depth[u]-1);return\
    \ static_cast<long double>(all_[u]-down_[c]-size_[c])/(n-size_[c]);}\npublic:\n\
    \    explicit ConditionalTreeCycleLength(std::span<const int> p):t_(p),size_(p.size(),1),down_(p.size()),all_(p.size()){\n\
    \        for(auto it=t_.tree.order.rbegin();it!=t_.tree.order.rend();++it){int\
    \ u=*it;if(p[u]>=0){size_[p[u]]+=size_[u];down_[p[u]]+=down_[u]+size_[u];}}\n\
    \        all_[t_.tree.root]=down_[t_.tree.root];for(int u:t_.tree.order)if(p[u]>=0)all_[u]=all_[p[u]]+t_.tree.n-2LL*size_[u];}\n\
    \    long double expected(int u,int v)const{int n=t_.tree.n;transport_detail::check(u>=0&&u<n&&v>=0&&v<n&&u!=v);\n\
    \        return 1.0L+t_.distance(u,v)+side(u,v)+side(v,u);}\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\
    \n#include <numeric>\n#include <optional>\n#line 9 \"daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\
    \n\nnamespace eez::daily {\nstruct UnitUpgradeSpanningRoadNetwork {\n    struct\
    \ Road{int u,v;std::int32_t price;std::uint32_t unit;};struct Plan{std::int64_t\
    \ total;std::vector<int> edges;int discounted;std::uint32_t amount;};\n    static\
    \ std::optional<Plan> minimum(int n,std::span<const Road> e,std::uint32_t budget){\n\
    \        using namespace transport_detail;check(n>=1);int m=size(e.size());std::vector<int>\
    \ ids(m);std::iota(ids.begin(),ids.end(),0);\n        for(auto x:e)check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n&&x.u!=x.v&&x.unit!=0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b){return e[a].price!=e[b].price?e[a].price<e[b].price:a<b;});\n\
    \        UnionFind uf(n);std::vector<bool>used(m);std::vector<std::vector<std::pair<int,int>>>g(n);std::int64_t\
    \ base=0;\n        for(int i:ids)if(uf.merge(e[i].u,e[i].v)){base+=e[i].price;used[i]=true;g[e[i].u].emplace_back(e[i].v,i);g[e[i].v].emplace_back(e[i].u,i);}\n\
    \        if(uf.component_count()!=1)return {};\n        if(n==1)return Plan{0,{},-1,0};\n\
    \        int h=int(std::bit_width(unsigned(n)));std::vector<std::vector<int>>\
    \ up(h,std::vector<int>(n)),mx(h,std::vector<int>(n,-1));\n        std::vector<int>depth(n),q{0};for(std::size_t\
    \ j=0;j<q.size();++j){int u=q[j];for(auto[v,k]:g[u])if(v!=up[0][u]){up[0][v]=u;mx[0][v]=k;depth[v]=depth[u]+1;q.push_back(v);}}\n\
    \        auto maxe=[&](int a,int b){return b<0||(a>=0&&e[a].price>=e[b].price)?a:b;};\n\
    \        for(int j=1;j<h;++j)for(int v=0;v<n;++v){int u=up[j-1][v];up[j][v]=up[j-1][u];mx[j][v]=maxe(mx[j-1][v],mx[j-1][u]);}\n\
    \        auto maxpath=[&](int a,int b){int out=-1;if(depth[a]<depth[b])std::swap(a,b);int\
    \ diff=depth[a]-depth[b];\n            for(int j=0;diff;++j,diff>>=1)if(diff&1){out=maxe(out,mx[j][a]);a=up[j][a];}\n\
    \            if(a==b)return out;\n            for(int j=h;j-->0;)if(up[j][a]!=up[j][b]){out=maxe(out,maxe(mx[j][a],mx[j][b]));a=up[j][a];b=up[j][b];}\n\
    \            return maxe(out,maxe(mx[0][a],mx[0][b]));};\n        Plan ans{std::numeric_limits<std::int64_t>::max(),{},-1,0};int\
    \ remove=-1;\n        for(int i=0;i<m;++i){int x=used[i]?i:maxpath(e[i].u,e[i].v);auto\
    \ save=budget/e[i].unit;\n            auto cost=base+e[i].price-e[x].price-save;if(cost<ans.total){ans.total=cost;ans.discounted=i;ans.amount=save;remove=x;}}\n\
    \        used[remove]=false;used[ans.discounted]=true;for(int i=0;i<m;++i)if(used[i])ans.edges.push_back(i);\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SharedChargerOperatingTime.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerOperatingTime.hpp.html\n\
    #line 7 \"daily/algorithm/SharedChargerOperatingTime.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SharedChargerOperatingTime {\n    using U=std::uint64_t;struct Device{std::uint32_t\
    \ usage,reserve;};\n    static std::optional<std::pair<U,U>> limit(std::span<const\
    \ Device> devices,std::uint32_t power){\n        using namespace transport_detail;(void)size(devices.size());std::vector<Device>a(devices.begin(),devices.end());U\
    \ demand=0;\n        for(auto [u,b]:a){check(u>0&&b>0);demand+=u;}if(demand<=power)return\
    \ {};\n        std::sort(a.begin(),a.end(),[](auto x,auto y){return U(x.reserve)*y.usage<U(y.reserve)*x.usage;});\n\
    \        auto le=[](U x,U y,U z,U w){bool reverse=false;while(true){U a=x/y,b=z/w;if(a!=b)return\
    \ reverse?a>b:a<b;\n                U r=x%y,s=z%w;if(r==0||s==0)return r==s||(reverse?s==0:r==0);\n\
    \                x=y;y=r;z=w;w=s;reverse=!reverse;}};\n        U use=0,stock=0;for(auto[u,b]:a){if(use>power&&le(stock,use-power,b,u))break;use+=u;stock+=b;}\n\
    \        U den=use-power,g=std::gcd(stock,den);return std::pair<U,U>{stock/g,den/g};\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinDiameterFixedLeafNetwork.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinDiameterFixedLeafNetwork.hpp.html\n\
    #line 5 \"daily/algorithm/MinDiameterFixedLeafNetwork.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MinDiameterFixedLeafNetwork {\n    struct Plan{int diameter;std::vector<std::pair<int,int>>\
    \ edges;};\n    static Plan build(int n,int leaves){\n        transport_detail::check(n>=3&&2<=leaves&&leaves<n);int\
    \ q=(n-1)/leaves,r=(n-1)%leaves;Plan a{2*q+(r>0)+(r>1),{}};\n        int next=1;for(int\
    \ i=0;i<leaves;++i){int u=0;for(int j=0;j<q+(i<r);++j){a.edges.emplace_back(u,next);u=next++;}}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RadiusLimitedServiceForestCuts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RadiusLimitedServiceForestCuts.hpp.html\n\
    #line 5 \"daily/algorithm/RadiusLimitedServiceForestCuts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RadiusLimitedServiceForestCuts {\n    static std::optional<std::vector<int>>\
    \ cuts(std::span<const int> p,std::span<const int> stations,int radius){\n   \
    \     using namespace transport_detail;Tree t(p);check(radius>=0);std::vector<int>owner(t.n,-1),d(t.n),q;\n\
    \        for(int s:stations){check(0<=s&&s<t.n);if(owner[s]<0){owner[s]=s;q.push_back(s);}}\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];if(d[u]>=radius)continue;auto\
    \ extend=[&](int v){if(v>=0&&owner[v]<0){owner[v]=owner[u];d[v]=d[u]+1;q.push_back(v);}};\n\
    \            extend(p[u]);for(int v:t.child[u])extend(v);}\n        if(q.size()!=p.size())return\
    \ {};\n        std::vector<int> a;for(int i=0;i<t.n;++i)if(p[i]>=0&&owner[i]!=owner[p[i]])a.push_back(i);\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BoundedCollectiveInspectionWalks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCollectiveInspectionWalks.hpp.html\n\
    #line 5 \"daily/algorithm/BoundedCollectiveInspectionWalks.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct BoundedCollectiveInspectionWalks {\n    using Road=std::pair<int,int>;\n\
    \    static std::vector<std::vector<int>> build(int n,std::span<const Road> roads,int\
    \ k){\n        using transport_detail::check;check(1<=k&&k<=n);std::vector<std::vector<int>>g(n);for(auto[u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        std::vector<bool> seen(n);std::vector<std::size_t> next(n);std::vector<int>\
    \ stack{0},walk{0};seen[0]=true;int visits=1;\n        while(!stack.empty()){int\
    \ u=stack.back();auto& i=next[u];if(i==g[u].size()){stack.pop_back();if(!stack.empty())walk.push_back(stack.back());continue;}\n\
    \            int v=g[u][i++];if(!seen[v]){seen[v]=true;++visits;walk.push_back(v);stack.push_back(v);}}\n\
    \        check(visits==n);std::size_t limit=(2*std::size_t(n)+k-1)/k;std::vector<std::vector<int>>\
    \ out;\n        for(std::size_t l=0;l<walk.size();l+=limit)out.emplace_back(walk.begin()+l,walk.begin()+std::min(walk.size(),l+limit));\n\
    \        while(int(out.size())<k)out.push_back({0});\n        return out;\n  \
    \  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LowestThresholdLongStationWalk.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LowestThresholdLongStationWalk.hpp.html\n\
    #line 6 \"daily/algorithm/LowestThresholdLongStationWalk.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LowestThresholdLongStationWalk {\n    using Arc=std::pair<int,int>;\n\
    \    static std::optional<int> minimum(std::span<const int> value,std::span<const\
    \ Arc> road,std::uint64_t k){\n        using namespace transport_detail;int n=size(value.size());check(k>0);std::vector<std::vector<int>>g(n);for(auto[u,v]:road){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}\n\
    \        std::vector<int> limits(value.begin(),value.end());std::sort(limits.begin(),limits.end());limits.erase(std::unique(limits.begin(),limits.end()),limits.end());\n\
    \        auto can=[&](int lim){std::vector<std::size_t>d(n);std::vector<int>q,dist(n,1);std::size_t\
    \ active=0;\n            for(int i=0;i<n;++i)if(value[i]<=lim){++active;for(int\
    \ j:g[i])if(value[j]<=lim)++d[j];}\n            for(int i=0;i<n;++i)if(value[i]<=lim&&d[i]==0)q.push_back(i);\n\
    \            for(std::size_t j=0;j<q.size();++j){int u=q[j];if(U(dist[u])>=k)return\
    \ true;for(int v:g[u])if(value[v]<=lim){dist[v]=std::max(dist[v],dist[u]+1);if(--d[v]==0)q.push_back(v);}}\n\
    \            return q.size()!=active;};\n        std::size_t lo=0,hi=limits.size();while(lo<hi){auto\
    \ m=lo+(hi-lo)/2;if(can(limits[m]))hi=m;else lo=m+1;}\n        if(lo==limits.size())return\
    \ {};\n        return limits[lo];\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp.html\n\
    #line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #line 9 \"daily/graph/Lowlink.hpp\"\n\nnamespace eez::daily {\n\nstruct Lowlink\
    \ {\n    struct Bridge { int from_component, to_component; std::size_t edge_id;\
    \ };\n    std::vector<int> order, low, component;\n    std::vector<bool> articulation,\
    \ is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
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
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\"\
    \n\nnamespace eez::daily {\nstruct LeastEdgeSimpleRoadCycle {\n    struct Road{int\
    \ u,v;std::int32_t weight;};struct Plan{std::int32_t weight;std::vector<int>vertices,edges;};\n\
    \    static std::optional<Plan> find(int n,std::span<const Road> roads){\n   \
    \     using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<std::pair<int,int>>e;\n\
    \        std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<m;++i){auto[u,v,w]=roads[i];(void)w;check(0<=u&&u<n&&0<=v&&v<n&&u!=v);\n\
    \            g[u].emplace_back(v,i);g[v].emplace_back(u,i);if(u>v)std::swap(u,v);e.emplace_back(u,v);}\n\
    \        auto sorted=e;std::sort(sorted.begin(),sorted.end());check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());Lowlink\
    \ low(n,e);\n        int best=-1;for(int i=0;i<m;++i)if(!low.is_bridge[i]&&(best<0||roads[i].weight<roads[best].weight))best=i;\n\
    \        if(best<0)return {};\n        auto[s,t]=e[best];std::vector<int>par(n,-1),edge(n),q{s};par[s]=s;for(std::size_t\
    \ j=0;j<q.size()&&par[t]<0;++j)for(auto[v,id]:g[q[j]])if(id!=best&&par[v]<0){par[v]=q[j];edge[v]=id;q.push_back(v);}\n\
    \        Plan a{roads[best].weight,{}, {}};for(int v=t;v!=s;v=par[v]){a.vertices.push_back(v);a.edges.push_back(edge[v]);}a.vertices.push_back(s);a.edges.push_back(best);\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WorkFundedDirectedItinerary.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WorkFundedDirectedItinerary.hpp.html\n\
    #line 5 \"daily/algorithm/WorkFundedDirectedItinerary.hpp\"\n#include <queue>\n\
    #include <tuple>\n#include <functional>\n\nnamespace eez::daily {\nstruct WorkFundedDirectedItinerary\
    \ {\n    using I=std::int64_t;struct Flight{int from,to;std::uint32_t fare;};\n\
    \    static std::optional<I> minimum(std::span<const std::uint32_t> pay,std::span<const\
    \ Flight> flights,int s,int t,std::uint32_t initial){\n        using namespace\
    \ transport_detail;int n=size(pay.size());check(0<=s&&s<n&&0<=t&&t<n);for(auto\
    \ w:pay)check(w>0);std::vector<std::vector<Flight>>g(n);\n        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}\n\
    \        using Label=std::pair<I,I>;using Item=std::tuple<I,I,int,int>;const Label\
    \ inf{std::numeric_limits<I>::max(),0};\n        std::vector<std::vector<Label>>dist(n,std::vector<Label>(n,inf));std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;\n\
    \        dist[s][s]={0,-I(initial)};q.emplace(0,-I(initial),s,s);\n        while(!q.empty()){auto[worked,neg,u,rich]=q.top();q.pop();if(dist[u][rich]!=Label{worked,neg})continue;if(u==t)return\
    \ worked;\n            I rate=pay[rich],money=-neg;for(auto f:g[u]){I need=std::max<I>(0,I(f.fare)-money),extra=need/rate+(need%rate!=0);int\
    \ h=pay[f.to]>pay[rich]?f.to:rich;\n                Label alt{worked+extra,-(money+extra*rate-f.fare)};if(alt<dist[f.to][h]){dist[f.to][h]=alt;q.emplace(alt.first,alt.second,f.to,h);}}}\n\
    \        return {};\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformLeafDepthPruning.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLeafDepthPruning.hpp.html\n\
    #line 5 \"daily/algorithm/UniformLeafDepthPruning.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UniformLeafDepthPruning {\n    struct Result {int removed,depth;};\n\
    \    static Result minimum(const std::vector<int>& parent) {\n        using namespace\
    \ transport_detail;Tree t(parent);auto hi=t.depth;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ if(parent[*it]>=0)\n            hi[parent[*it]]=std::max(hi[parent[*it]],hi[*it]);\n\
    \        std::vector<int> delta(std::size_t(t.n)+1);\n        for(int v=0;v<t.n;++v){++delta[t.depth[v]];--delta[std::size_t(hi[v])+1];}\n\
    \        int kept=0,best=0,depth=0;for(int d=0;d<t.n;++d){kept+=delta[d];if(kept>best){best=kept;depth=d;}}\n\
    \        return {t.n-best,depth};\n    }\n};\n} // namespace eez::daily\n#line\
    \ 11 \"tests/sequence_transport/batch2_35.cpp\"\n#include <deque>\n#line 13 \"\
    tests/sequence_transport/batch2_35.cpp\"\n#include <cassert>\n#include <cmath>\n\
    #include <iostream>\n#line 17 \"tests/sequence_transport/batch2_35.cpp\"\n#include\
    \ <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;\nmt19937 rng(35078);int\
    \ checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}\n\
    vector<int> dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t\
    \ j=0;j<q.size();++j)for(int u:g[q[j]])if(d[u]<0){d[u]=d[q[j]]+1;q.push_back(u);}return\
    \ d;}\nvoid trees(){for(int t=0;t<480;++t){int n=2+R(10);G g(n);vector<int>p(n,-1);for(int\
    \ i=1;i<n;++i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);}vector<vector<int>>d;for(int\
    \ i=0;i<n;++i)d.push_back(dist(g,i));int few=n,level=n;for(int m=1;m<(1<<n);m+=2){int\
    \ leaf=-1;bool ok=true;vector<int>deg(n);for(int j=1;j<n;++j)if(m>>j&1){if(!(m>>p[j]&1)){ok=false;break;}++deg[p[j]];}if(!ok)continue;for(int\
    \ j=0;j<n;++j)if((m>>j&1)&&!deg[j]){if(leaf<0)leaf=d[0][j];else if(leaf!=d[0][j])ok=false;}if(ok){int\
    \ cut=n-popcount(unsigned(m));if(pair{cut,leaf}<pair{few,level}){few=cut;level=leaf;}}}auto\
    \ prune=UniformLeafDepthPruning::minimum(p);ck(prune.removed==few&&prune.depth==level);ConditionalTreeCycleLength\
    \ length(p);\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(i>=j)continue;U\
    \ sum=0,ways=0;for(int a=1;a<n;++a)for(int b=0;b<a;++b)if(d[a][i]+d[i][b]==d[a][b]&&d[a][j]+d[j][b]==d[a][b]){sum+=unsigned(d[a][b]+1);++ways;}\n\
    \            ck(abs(length.expected(i,j)-static_cast<long double>(sum)/ways)<1e-13L);}\n\
    \        vector<int>s;for(int i=0;i<n;++i)if(R(3)==0){s.push_back(i);if(R(3)==0)s.push_back(i);}int\
    \ h=R(5),best=-1;\n        auto legal=[&](int mask){G a(n);for(int i=1;i<n;++i)if(!(mask>>(i-1)&1)){a[i].push_back(p[i]);a[p[i]].push_back(i);}vector<int>dd(n,300);for(int\
    \ v:s){auto z=dist(a,v);for(int i=0;i<n;++i)if(z[i]>=0)dd[i]=min(dd[i],z[i]);}return\
    \ *max_element(dd.begin(),dd.end())<=h;};\n        for(int m=0;m<(1<<(n-1));++m)if(legal(m))best=max(best,popcount(unsigned(m)));\n\
    \        auto cuts=RadiusLimitedServiceForestCuts::cuts(p,s,h);ck(bool(cuts)==(best>=0));if(cuts){int\
    \ mask=0;for(int u:*cuts)mask|=1<<(u-1);ck(int(cuts->size())==best&&legal(mask));}}\n\
    \    for(int n=3;n<=7;++n){vector<int>best(n,999),p(n-2);auto gen=[&](auto&&f,int\
    \ i)->void{if(i<n-2){for(int v=0;v<n;++v){p[i]=v;f(f,i+1);}return;}vector<int>deg(n,1);for(int\
    \ v:p)++deg[v];int leaves=int(count(deg.begin(),deg.end(),1));G g(n);for(int v:p){int\
    \ u=int(find(deg.begin(),deg.end(),1)-deg.begin());g[v].push_back(u);g[u].push_back(v);--deg[u];--deg[v];}int\
    \ a=int(find(deg.begin(),deg.end(),1)-deg.begin()),b=int(find(deg.begin()+a+1,deg.end(),1)-deg.begin());g[a].push_back(b);g[b].push_back(a);auto\
    \ d=dist(g,0);d=dist(g,int(max_element(d.begin(),d.end())-d.begin()));best[leaves]=min(best[leaves],*max_element(d.begin(),d.end()));};gen(gen,0);\n\
    \        for(int k=2;k<n;++k){auto plan=MinDiameterFixedLeafNetwork::build(n,k);G\
    \ g(n);for(auto[u,v]:plan.edges){g[u].push_back(v);g[v].push_back(u);}auto d=dist(g,0);d=dist(g,int(max_element(d.begin(),d.end())-d.begin()));ck(plan.diameter==best[k]&&plan.diameter==*max_element(d.begin(),d.end())&&count_if(g.begin(),g.end(),[](auto&r){return\
    \ r.size()==1;})==k);}}\n}\nvoid rates(){for(int t=0;t<1650;++t){using P=SharedChargerOperatingTime;int\
    \ n=1+R(8),speed=R(21);vector<P::Device>a(n);int total=0;for(auto&[u,b]:a){u=1+R(12);b=1+R(30);total+=u;}auto\
    \ got=P::limit(a,speed);ck(bool(got)==(total>speed));if(!got)continue;\n     \
    \   auto[x,y]=*got;U need=0;for(auto[u,b]:a)if(u*x>b*y)need+=u*x-b*y;ck(need==x*speed&&gcd(x,y)==1);long\
    \ double l=0,r=1e6;for(int i=0;i<80;++i){auto m=(l+r)/2;long double deficit=0;for(auto[u,b]:a)deficit+=max(0.0L,u*m-b);if(deficit<=speed*m)l=m;else\
    \ r=m;}ck(abs(static_cast<long double>(x)/y-l)<1e-11L);}\n    for(int t=0;t<1200;++t){using\
    \ P=UnitUpgradeSpanningRoadNetwork;int n=2+R(5),m=R(9),s=R(15);vector<P::Road>e;for(int\
    \ i=0;i<m;++i){int u=R(n),v=(u+1+R(n-1))%n;e.push_back({u,v,R(15)-6,unsigned(1+R(5))});}\n\
    \        int best=INT32_MAX;for(int mask=0;mask<(1<<m);++mask)if(popcount(unsigned(mask))==n-1){G\
    \ g(n);vector<int>dp(s+1);int start=0;for(int i=0;i<m;++i)if(mask>>i&1){auto[u,v,w,c]=e[i];g[u].push_back(v);g[v].push_back(u);start+=w;for(int\
    \ b=int(c);b<=s;++b)dp[b]=max(dp[b],1+dp[b-c]);}auto d=dist(g,0);if(find(d.begin(),d.end(),-1)==d.end())best=min(best,start-dp[s]);}\n\
    \        auto a=P::minimum(n,e,s);ck(bool(a)==(best<INT32_MAX));if(a){G g(n);int\
    \ sum=0;set<int>used;for(int i:a->edges){auto z=e[i];g[z.u].push_back(z.v);g[z.v].push_back(z.u);sum+=z.price;used.insert(i);}auto\
    \ d=dist(g,0);ck(int(used.size())==n-1&&find(d.begin(),d.end(),-1)==d.end()&&used.count(a->discounted)&&a->amount*e[a->discounted].unit<=unsigned(s)&&sum-int(a->amount)==best&&a->total==best);}}\n\
    }\nvoid walk(){for(int t=0;t<1100;++t){int n=1+R(11),k=1+R(n);vector<E>e;G g(n);for(int\
    \ i=1;i<n;++i)e.emplace_back(i,R(i));for(int j=0;j<n;++j)e.emplace_back(R(n),R(n));for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto trips=BoundedCollectiveInspectionWalks::build(n,e,k);set<int>cover;ck(int(trips.size())==k);for(auto&r:trips){ck(!r.empty()&&int(r.size())<=(2*n+k-1)/k);for(size_t\
    \ i=0;i<r.size();++i){cover.insert(r[i]);if(i)ck(find(g[r[i-1]].begin(),g[r[i-1]].end(),r[i])!=g[r[i-1]].end());}}ck(int(cover.size())==n);}\n\
    \    for(int t=0;t<1650;++t){int n=1+R(8),k=1+R(15);vector<E>e;vector<int>w(n);for(int\
    \ i=0;i<n;++i){w[i]=R(13)-6;for(int j=0;j<n;++j)if(R(4)==0)e.emplace_back(i,j);}vector<int>a=w;const\
    \ int inf=999;for(int j=1;j<k;++j){vector<int>b(n,inf);for(auto[u,v]:e)b[v]=min(b[v],max(a[u],w[v]));a.swap(b);}ck(LowestThresholdLongStationWalk::minimum(w,e,k).value_or(inf)==*min_element(a.begin(),a.end()));}\n\
    \    for(int t=0;t<850;++t){using P=LeastEdgeSimpleRoadCycle;int n=2+R(7);vector<P::Road>e;vector<vector<int>>weight(n,vector<int>(n,999));for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(R(3)==0){int w=R(21)-8;e.push_back({i,j,w});weight[i][j]=weight[j][i]=w;}\n\
    \        int best=999;for(int s=0;s<n;++s){auto dfs=[&](auto&&f,int u,int mask,int\
    \ w)->void{if(popcount(unsigned(mask))>=3&&weight[u][s]!=999)best=min(best,min(weight[u][s],w));for(int\
    \ v=s+1;v<n;++v)if(!(mask>>v&1)&&weight[u][v]!=999)f(f,v,mask|(1<<v),min(w,weight[u][v]));};dfs(dfs,s,1<<s,999);}\n\
    \        auto a=P::find(n,e);ck(bool(a)==(best!=999));if(a){int actual=999;set<int>x(a->vertices.begin(),a->vertices.end());ck(x.size()==a->vertices.size()&&x.size()>=3);for(size_t\
    \ i=0;i<x.size();++i){int u=a->vertices[i],v=a->vertices[(i+1)%x.size()];auto\
    \ z=e[a->edges[i]];ck((u==z.u&&v==z.v)||(u==z.v&&v==z.u));actual=min(actual,z.weight);}ck(best==actual&&a->weight==best);}}\n\
    }\nvoid work(){using P=WorkFundedDirectedItinerary;for(int t=0;t<1000;++t){int\
    \ n=2+R(5),start=R(8),s=R(n),target=R(n);vector<uint32_t>pay(n);for(auto&w:pay)w=1+R(8);vector<P::Flight>e;vector<vector<P::Flight>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)if(R(3)==0){P::Flight z{i,j,unsigned(R(9))};e.push_back(z);g[i].push_back(z);}\n\
    \        int cap=8*(n-1)+8,inf=999;vector<vector<int>>d(n,vector<int>(cap+1,inf));deque<pair<int,int>>q{{s,start}};d[s][start]=0;\n\
    \        while(!q.empty()){auto [u,c]=q.front();q.pop_front();int old=d[u][c],gain=min(cap,c+int(pay[u]));if(d[u][gain]>old+1){d[u][gain]=old+1;q.emplace_back(u,gain);}for(auto\
    \ f:g[u])if(f.fare<=unsigned(c)&&d[f.to][c-f.fare]>old){d[f.to][c-f.fare]=old;q.emplace_front(f.to,c-f.fare);}}\n\
    \        int got=*min_element(d[target].begin(),d[target].end());ck(P::minimum(pay,e,s,target,start).value_or(inf)==got);}}\n\
    int main(){trees();rates();walk();work();cout<<checks<<\" independent oracle comparisons\\\
    n\";}\n"
  code: "#include \"daily/algorithm/ConditionalTreeCycleLength.hpp\"\n#include \"\
    daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\n#include \"daily/algorithm/SharedChargerOperatingTime.hpp\"\
    \n#include \"daily/algorithm/MinDiameterFixedLeafNetwork.hpp\"\n#include \"daily/algorithm/RadiusLimitedServiceForestCuts.hpp\"\
    \n#include \"daily/algorithm/BoundedCollectiveInspectionWalks.hpp\"\n#include\
    \ \"daily/algorithm/LowestThresholdLongStationWalk.hpp\"\n#include \"daily/algorithm/LeastEdgeSimpleRoadCycle.hpp\"\
    \n#include \"daily/algorithm/WorkFundedDirectedItinerary.hpp\"\n#include \"daily/algorithm/UniformLeafDepthPruning.hpp\"\
    \n#include <deque>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <iostream>\n#include <numeric>\n#include <random>\n#include <set>\nusing namespace\
    \ std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;using\
    \ U=uint64_t;\nmt19937 rng(35078);int checks=0;int R(int n){return int(rng()%n);}void\
    \ ck(bool v){assert(v);++checks;}\nvector<int> dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t\
    \ j=0;j<q.size();++j)for(int u:g[q[j]])if(d[u]<0){d[u]=d[q[j]]+1;q.push_back(u);}return\
    \ d;}\nvoid trees(){for(int t=0;t<480;++t){int n=2+R(10);G g(n);vector<int>p(n,-1);for(int\
    \ i=1;i<n;++i){p[i]=R(i);g[i].push_back(p[i]);g[p[i]].push_back(i);}vector<vector<int>>d;for(int\
    \ i=0;i<n;++i)d.push_back(dist(g,i));int few=n,level=n;for(int m=1;m<(1<<n);m+=2){int\
    \ leaf=-1;bool ok=true;vector<int>deg(n);for(int j=1;j<n;++j)if(m>>j&1){if(!(m>>p[j]&1)){ok=false;break;}++deg[p[j]];}if(!ok)continue;for(int\
    \ j=0;j<n;++j)if((m>>j&1)&&!deg[j]){if(leaf<0)leaf=d[0][j];else if(leaf!=d[0][j])ok=false;}if(ok){int\
    \ cut=n-popcount(unsigned(m));if(pair{cut,leaf}<pair{few,level}){few=cut;level=leaf;}}}auto\
    \ prune=UniformLeafDepthPruning::minimum(p);ck(prune.removed==few&&prune.depth==level);ConditionalTreeCycleLength\
    \ length(p);\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(i>=j)continue;U\
    \ sum=0,ways=0;for(int a=1;a<n;++a)for(int b=0;b<a;++b)if(d[a][i]+d[i][b]==d[a][b]&&d[a][j]+d[j][b]==d[a][b]){sum+=unsigned(d[a][b]+1);++ways;}\n\
    \            ck(abs(length.expected(i,j)-static_cast<long double>(sum)/ways)<1e-13L);}\n\
    \        vector<int>s;for(int i=0;i<n;++i)if(R(3)==0){s.push_back(i);if(R(3)==0)s.push_back(i);}int\
    \ h=R(5),best=-1;\n        auto legal=[&](int mask){G a(n);for(int i=1;i<n;++i)if(!(mask>>(i-1)&1)){a[i].push_back(p[i]);a[p[i]].push_back(i);}vector<int>dd(n,300);for(int\
    \ v:s){auto z=dist(a,v);for(int i=0;i<n;++i)if(z[i]>=0)dd[i]=min(dd[i],z[i]);}return\
    \ *max_element(dd.begin(),dd.end())<=h;};\n        for(int m=0;m<(1<<(n-1));++m)if(legal(m))best=max(best,popcount(unsigned(m)));\n\
    \        auto cuts=RadiusLimitedServiceForestCuts::cuts(p,s,h);ck(bool(cuts)==(best>=0));if(cuts){int\
    \ mask=0;for(int u:*cuts)mask|=1<<(u-1);ck(int(cuts->size())==best&&legal(mask));}}\n\
    \    for(int n=3;n<=7;++n){vector<int>best(n,999),p(n-2);auto gen=[&](auto&&f,int\
    \ i)->void{if(i<n-2){for(int v=0;v<n;++v){p[i]=v;f(f,i+1);}return;}vector<int>deg(n,1);for(int\
    \ v:p)++deg[v];int leaves=int(count(deg.begin(),deg.end(),1));G g(n);for(int v:p){int\
    \ u=int(find(deg.begin(),deg.end(),1)-deg.begin());g[v].push_back(u);g[u].push_back(v);--deg[u];--deg[v];}int\
    \ a=int(find(deg.begin(),deg.end(),1)-deg.begin()),b=int(find(deg.begin()+a+1,deg.end(),1)-deg.begin());g[a].push_back(b);g[b].push_back(a);auto\
    \ d=dist(g,0);d=dist(g,int(max_element(d.begin(),d.end())-d.begin()));best[leaves]=min(best[leaves],*max_element(d.begin(),d.end()));};gen(gen,0);\n\
    \        for(int k=2;k<n;++k){auto plan=MinDiameterFixedLeafNetwork::build(n,k);G\
    \ g(n);for(auto[u,v]:plan.edges){g[u].push_back(v);g[v].push_back(u);}auto d=dist(g,0);d=dist(g,int(max_element(d.begin(),d.end())-d.begin()));ck(plan.diameter==best[k]&&plan.diameter==*max_element(d.begin(),d.end())&&count_if(g.begin(),g.end(),[](auto&r){return\
    \ r.size()==1;})==k);}}\n}\nvoid rates(){for(int t=0;t<1650;++t){using P=SharedChargerOperatingTime;int\
    \ n=1+R(8),speed=R(21);vector<P::Device>a(n);int total=0;for(auto&[u,b]:a){u=1+R(12);b=1+R(30);total+=u;}auto\
    \ got=P::limit(a,speed);ck(bool(got)==(total>speed));if(!got)continue;\n     \
    \   auto[x,y]=*got;U need=0;for(auto[u,b]:a)if(u*x>b*y)need+=u*x-b*y;ck(need==x*speed&&gcd(x,y)==1);long\
    \ double l=0,r=1e6;for(int i=0;i<80;++i){auto m=(l+r)/2;long double deficit=0;for(auto[u,b]:a)deficit+=max(0.0L,u*m-b);if(deficit<=speed*m)l=m;else\
    \ r=m;}ck(abs(static_cast<long double>(x)/y-l)<1e-11L);}\n    for(int t=0;t<1200;++t){using\
    \ P=UnitUpgradeSpanningRoadNetwork;int n=2+R(5),m=R(9),s=R(15);vector<P::Road>e;for(int\
    \ i=0;i<m;++i){int u=R(n),v=(u+1+R(n-1))%n;e.push_back({u,v,R(15)-6,unsigned(1+R(5))});}\n\
    \        int best=INT32_MAX;for(int mask=0;mask<(1<<m);++mask)if(popcount(unsigned(mask))==n-1){G\
    \ g(n);vector<int>dp(s+1);int start=0;for(int i=0;i<m;++i)if(mask>>i&1){auto[u,v,w,c]=e[i];g[u].push_back(v);g[v].push_back(u);start+=w;for(int\
    \ b=int(c);b<=s;++b)dp[b]=max(dp[b],1+dp[b-c]);}auto d=dist(g,0);if(find(d.begin(),d.end(),-1)==d.end())best=min(best,start-dp[s]);}\n\
    \        auto a=P::minimum(n,e,s);ck(bool(a)==(best<INT32_MAX));if(a){G g(n);int\
    \ sum=0;set<int>used;for(int i:a->edges){auto z=e[i];g[z.u].push_back(z.v);g[z.v].push_back(z.u);sum+=z.price;used.insert(i);}auto\
    \ d=dist(g,0);ck(int(used.size())==n-1&&find(d.begin(),d.end(),-1)==d.end()&&used.count(a->discounted)&&a->amount*e[a->discounted].unit<=unsigned(s)&&sum-int(a->amount)==best&&a->total==best);}}\n\
    }\nvoid walk(){for(int t=0;t<1100;++t){int n=1+R(11),k=1+R(n);vector<E>e;G g(n);for(int\
    \ i=1;i<n;++i)e.emplace_back(i,R(i));for(int j=0;j<n;++j)e.emplace_back(R(n),R(n));for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto trips=BoundedCollectiveInspectionWalks::build(n,e,k);set<int>cover;ck(int(trips.size())==k);for(auto&r:trips){ck(!r.empty()&&int(r.size())<=(2*n+k-1)/k);for(size_t\
    \ i=0;i<r.size();++i){cover.insert(r[i]);if(i)ck(find(g[r[i-1]].begin(),g[r[i-1]].end(),r[i])!=g[r[i-1]].end());}}ck(int(cover.size())==n);}\n\
    \    for(int t=0;t<1650;++t){int n=1+R(8),k=1+R(15);vector<E>e;vector<int>w(n);for(int\
    \ i=0;i<n;++i){w[i]=R(13)-6;for(int j=0;j<n;++j)if(R(4)==0)e.emplace_back(i,j);}vector<int>a=w;const\
    \ int inf=999;for(int j=1;j<k;++j){vector<int>b(n,inf);for(auto[u,v]:e)b[v]=min(b[v],max(a[u],w[v]));a.swap(b);}ck(LowestThresholdLongStationWalk::minimum(w,e,k).value_or(inf)==*min_element(a.begin(),a.end()));}\n\
    \    for(int t=0;t<850;++t){using P=LeastEdgeSimpleRoadCycle;int n=2+R(7);vector<P::Road>e;vector<vector<int>>weight(n,vector<int>(n,999));for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(R(3)==0){int w=R(21)-8;e.push_back({i,j,w});weight[i][j]=weight[j][i]=w;}\n\
    \        int best=999;for(int s=0;s<n;++s){auto dfs=[&](auto&&f,int u,int mask,int\
    \ w)->void{if(popcount(unsigned(mask))>=3&&weight[u][s]!=999)best=min(best,min(weight[u][s],w));for(int\
    \ v=s+1;v<n;++v)if(!(mask>>v&1)&&weight[u][v]!=999)f(f,v,mask|(1<<v),min(w,weight[u][v]));};dfs(dfs,s,1<<s,999);}\n\
    \        auto a=P::find(n,e);ck(bool(a)==(best!=999));if(a){int actual=999;set<int>x(a->vertices.begin(),a->vertices.end());ck(x.size()==a->vertices.size()&&x.size()>=3);for(size_t\
    \ i=0;i<x.size();++i){int u=a->vertices[i],v=a->vertices[(i+1)%x.size()];auto\
    \ z=e[a->edges[i]];ck((u==z.u&&v==z.v)||(u==z.v&&v==z.u));actual=min(actual,z.weight);}ck(best==actual&&a->weight==best);}}\n\
    }\nvoid work(){using P=WorkFundedDirectedItinerary;for(int t=0;t<1000;++t){int\
    \ n=2+R(5),start=R(8),s=R(n),target=R(n);vector<uint32_t>pay(n);for(auto&w:pay)w=1+R(8);vector<P::Flight>e;vector<vector<P::Flight>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)if(R(3)==0){P::Flight z{i,j,unsigned(R(9))};e.push_back(z);g[i].push_back(z);}\n\
    \        int cap=8*(n-1)+8,inf=999;vector<vector<int>>d(n,vector<int>(cap+1,inf));deque<pair<int,int>>q{{s,start}};d[s][start]=0;\n\
    \        while(!q.empty()){auto [u,c]=q.front();q.pop_front();int old=d[u][c],gain=min(cap,c+int(pay[u]));if(d[u][gain]>old+1){d[u][gain]=old+1;q.emplace_back(u,gain);}for(auto\
    \ f:g[u])if(f.fare<=unsigned(c)&&d[f.to][c-f.fare]>old){d[f.to][c-f.fare]=old;q.emplace_front(f.to,c-f.fare);}}\n\
    \        int got=*min_element(d[target].begin(),d[target].end());ck(P::minimum(pay,e,s,target,start).value_or(inf)==got);}}\n\
    int main(){trees();rates();walk();work();cout<<checks<<\" independent oracle comparisons\\\
    n\";}"
  dependsOn:
  - daily/algorithm/ConditionalTreeCycleLength.hpp
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/SharedChargerOperatingTime.hpp
  - daily/algorithm/MinDiameterFixedLeafNetwork.hpp
  - daily/algorithm/RadiusLimitedServiceForestCuts.hpp
  - daily/algorithm/BoundedCollectiveInspectionWalks.hpp
  - daily/algorithm/LowestThresholdLongStationWalk.hpp
  - daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
  - daily/graph/Lowlink.hpp
  - daily/algorithm/WorkFundedDirectedItinerary.hpp
  - daily/algorithm/UniformLeafDepthPruning.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_35.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_35.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_35.cpp
- /library/tests/sequence_transport/batch2_35.cpp.html
title: tests/sequence_transport/batch2_35.cpp
---

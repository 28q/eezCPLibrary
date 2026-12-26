---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/EqualEdgePathDelegation.hpp
    title: "\u6728\u306E\u5168\u9053\u8DEF\u3092\u540C\u3058\u8FBA\u6570\u306E\u5358\
      \u7D14\u8DEF\u3078\u5206\u62C5\u3067\u304D\u308B\u9577\u3055\u3092\u5217\u6319\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExponentialSkippedCheckpoints.hpp
    title: "\u901A\u904E\u3092\u7701\u7565\u3059\u308B\u307B\u3069\u7F70\u91D1\u304C\
      \u500D\u5897\u3059\u308B\u30C1\u30A7\u30C3\u30AF\u30DD\u30A4\u30F3\u30C8\u7AF6\
      \u8D70"
  - icon: ':warning:'
    path: daily/algorithm/MinimumQuadraticRoadDegrees.hpp
    title: "\u6B21\u6570\u4E8C\u4E57\u306B\u90FD\u5E02\u5225\u91CD\u307F\u3092\u639B\
      \u3051\u305F\u7DAD\u6301\u8CBB\u304C\u6700\u5C0F\u306E\u9053\u8DEF\u6728\u3092\
      \u8A2D\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedHammersWallRoute.hpp
    title: "\u5BFE\u5FDC\u3059\u308B\u30CF\u30F3\u30DE\u30FC\u3092\u62FE\u3044\u306A\
      \u304C\u3089\u6570\u76F4\u7DDA\u306E\u58C1\u3092\u8D8A\u3048\u3066\u30B4\u30FC\
      \u30EB\u3078\u5411\u304B\u3046"
  - icon: ':warning:'
    path: daily/algorithm/PairedPortalNetworkUpgrades.hpp
    title: "\u901A\u8DEF\u306E\u30DA\u30A2\u30EA\u30F3\u30B0\u5909\u66F4\u3067\u5168\
      \u30DD\u30FC\u30BF\u30EB\u3092\u5F80\u6765\u53EF\u80FD\u306B\u3059\u308B\u6700\
      \u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ScheduledRoadSubsequence.hpp
    title: "\u6307\u793A\u30EA\u30B9\u30C8\u306E\u90E8\u5206\u5217\u3060\u3051\u3092\
      \u4F7F\u3044\u76EE\u7684\u5730\u3078\u5230\u9054\u3059\u308B\u6700\u5B89\u306E\
      \u8FBA\u5217"
  - icon: ':warning:'
    path: daily/algorithm/SingleUseRoundtripFuel.hpp
    title: "\u5F80\u5FA9\u3092\u901A\u3057\u3066\u4E00\u5EA6\u3060\u3051\u4F7F\u3048\
      \u308B\u7D66\u6CB9\u5238\u3067\u6700\u5C0F\u8CBB\u7528\u306E\u5F80\u5FA9\u3092\
      \u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SuccessiveBarnClosures.hpp
    title: "\u9806\u756A\u306B\u8FB2\u5834\u3092\u9589\u9396\u3057\u305F\u3068\u304D\
      \u958B\u3044\u3066\u3044\u308B\u9053\u8DEF\u7DB2\u306E\u9023\u7D50\u3092\u8FFD\
      \u8DE1\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TreeStockRedistribution.hpp
    title: "\u96A3\u63A5\u3057\u305F\u5009\u5EAB\u9593\u3067\u307E\u3068\u3081\u3066\
      \u5728\u5EAB\u3092\u79FB\u3057\u3001\u6307\u5B9A\u306E\u76EE\u6A19\u91CF\u306B\
      \u305D\u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedNeighborDemolition.hpp
    title: "\u6B8B\u3063\u3066\u3044\u308B\u96A3\u63A5\u9802\u70B9\u306E\u91CD\u307F\
      \u548C\u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u306B\u3057\u3066\u5168\u9802\
      \u70B9\u3092\u64A4\u53BB\u3059\u308B"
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
  bundledCode: "#line 2 \"daily/algorithm/OrderedHammersWallRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedHammersWallRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedHammersWallRoute.hpp\"\
    \n#include <array>\n#include <optional>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ ordered_hammers_wall_route(std::int32_t goal,const std::vector<std::int32_t>&wall,const\
    \ std::vector<std::int32_t>&hammer){\n    using namespace transport_detail;check(wall.size()==hammer.size()&&goal!=0);int\
    \ k=size(wall.size());\n    if(k>(std::numeric_limits<int>::max()-2)/2)throw std::length_error(\"\
    wall count\");\n    std::vector<std::int32_t>x{0,goal};x.insert(x.end(),wall.begin(),wall.end());x.insert(x.end(),hammer.begin(),hammer.end());std::sort(x.begin(),x.end());\n\
    \    check(std::adjacent_find(x.begin(),x.end())==x.end());int n=size(x.size());\n\
    \    auto index=[&](std::int32_t p){return static_cast<int>(std::lower_bound(x.begin(),x.end(),p)-x.begin());};\n\
    \    std::vector<int>key(n,-1);for(int i=0;i<k;++i)key[index(wall[i])]=index(hammer[i]);int\
    \ start=index(0),dest=index(goal);\n    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>now(n,{hi,hi}),later(n,{hi,hi});now[start]={0,0};U\
    \ ans=hi;\n    auto gap=[&](int a,int b){return U(std::int64_t(x[b])-x[a]);};\n\
    \    for(int length=1;length<=n;++length){std::fill(later.begin(),later.end(),std::array<U,2>{hi,hi});\n\
    \        for(int l=std::max(0,start-length+1);l<=std::min(start,n-length);++l){int\
    \ r=l+length-1;auto cur=now[l];\n            if(l==dest)ans=std::min(ans,cur[0]);\n\
    \            if(r==dest)ans=std::min(ans,cur[1]);\n            auto open=[&](int\
    \ v){return key[v]<0||(key[v]>=l&&key[v]<=r);};\n            for(int side:{0,1})if(cur[side]!=hi){int\
    \ p=side?r:l;\n                if(l&&open(l-1))later[l-1][0]=std::min(later[l-1][0],cur[side]+gap(l-1,p));\n\
    \                if(r+1<n&&open(r+1))later[l][1]=std::min(later[l][1],cur[side]+gap(p,r+1));}}\n\
    \        now.swap(later);}\n    if(ans==hi)return std::nullopt;\n    return ans;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumQuadraticRoadDegrees.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumQuadraticRoadDegrees.hpp.html\n\
    #line 4 \"daily/algorithm/MinimumQuadraticRoadDegrees.hpp\"\n#include <functional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct QuadraticRoadDegreeResult{std::uint64_t\
    \ cost;std::vector<int>degree;};\ninline QuadraticRoadDegreeResult minimum_quadratic_road_degrees(const\
    \ std::vector<std::uint32_t>&weight){\n    using namespace transport_detail;int\
    \ n=size(weight.size());QuadraticRoadDegreeResult a{0,std::vector<int>(n,n>1?1:0)};if(n<=1)return\
    \ a;\n    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int\
    \ i=0;i<n;++i){a.cost=add(a.cost,weight[i]);q.emplace(3*U(weight[i]),i);}\n  \
    \  for(int step=0;step<n-2;++step){auto [delta,v]=q.top();q.pop();a.cost=add(a.cost,delta);++a.degree[v];\n\
    \        q.emplace((2*U(a.degree[v])+1)*weight[v],v);}\n    return a;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/ScheduledRoadSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledRoadSubsequence.hpp.html\n\
    #line 6 \"daily/algorithm/ScheduledRoadSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ScheduledRoad{int from,to;std::int32_t cost;};\nstruct ScheduledSubpath{std::int64_t\
    \ cost;std::vector<int>positions;};\ninline std::optional<ScheduledSubpath> scheduled_road_subsequence(int\
    \ n,const std::vector<ScheduledRoad>&edges,const std::vector<int>& permits,int\
    \ source,int target){\n    using namespace transport_detail;check(source>=0&&source<n&&target>=0&&target<n);int\
    \ m=size(edges.size()),k=size(permits.size());\n    for(auto e:edges)check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);\n\
    \    constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>d(n,hi);d[source]=0;\n\
    \    std::vector<int>end(n,-1);std::vector<std::pair<int,int>>witness;for(int\
    \ i=0;i<k;++i){int id=permits[i];check(id>=0&&id<m);auto e=edges[id];\n      \
    \  if(d[e.from]!=hi&&d[e.from]+e.cost<d[e.to]){auto cost=d[e.from]+e.cost;int\
    \ prev=end[e.from];end[e.to]=size(witness.size());witness.emplace_back(i,prev);d[e.to]=cost;}}\n\
    \    if(d[target]==hi)return std::nullopt;\n    ScheduledSubpath out{d[target],{}};for(int\
    \ j=end[target];j>=0;j=witness[j].second)out.positions.push_back(witness[j].first);\n\
    \    std::reverse(out.positions.begin(),out.positions.end());return out;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/ExponentialSkippedCheckpoints.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExponentialSkippedCheckpoints.hpp.html\n\
    #line 4 \"daily/algorithm/ExponentialSkippedCheckpoints.hpp\"\n#include <bit>\n\
    #include <cmath>\n#line 7 \"daily/algorithm/ExponentialSkippedCheckpoints.hpp\"\
    \n\nnamespace eez::daily {\ninline long double exponential_skipped_checkpoints(const\
    \ std::vector<std::pair<std::int32_t,std::int32_t>>&p){\n    using namespace transport_detail;int\
    \ n=size(p.size());if(n<2)return 0;U bound=0;\n    for(int i=1;i<n;++i){auto dx=std::int64_t(p[i].first)-p[i-1].first,dy=std::int64_t(p[i].second)-p[i-1].second;bound+=U(dx<0?-dx:dx)+U(dy<0?-dy:dy);}\n\
    \    int k=std::min(n-2,int(std::bit_width(bound)));auto width=std::size_t(k+1);\n\
    \    if(std::size_t(n)>std::vector<long double>().max_size()/width)throw std::length_error(\"\
    checkpoint states\");\n    constexpr auto hi=std::numeric_limits<long double>::infinity();std::vector<long\
    \ double>dp(std::size_t(n)*width,hi);dp[0]=0;\n    auto cell=[&](int i,int miss)->long\
    \ double&{return dp[std::size_t(i)*width+miss];};\n    for(int i=1;i<n;++i)for(int\
    \ jump=0;jump<=k&&jump<i;++jump){int j=i-jump-1;\n        long double dist=std::hypot(static_cast<long\
    \ double>(p[i].first)-p[j].first,static_cast<long double>(p[i].second)-p[j].second);\n\
    \        for(int miss=jump;miss<=k;++miss)cell(i,miss)=std::min(cell(i,miss),cell(j,miss-jump)+dist);}\n\
    \    auto ans=cell(n-1,0);for(int miss=1;miss<=k;++miss)ans=std::min(ans,cell(n-1,miss)+std::ldexp(1.0L,miss-1));return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleUseRoundtripFuel.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleUseRoundtripFuel.hpp.html\n\
    #line 5 \"daily/algorithm/SingleUseRoundtripFuel.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FuelPackStop{std::uint32_t position,price,liters;};\ninline std::optional<std::uint64_t>\
    \ single_use_roundtrip_fuel(int h,std::uint32_t target,const std::vector<FuelPackStop>&stations,\n\
    \    std::size_t max_cells=1000000){\n    using namespace transport_detail;check(h>=0);int\
    \ n=size(stations.size());std::uint32_t previous=0;for(auto p:stations){check(previous<p.position&&p.position<target);previous=p.position;}\n\
    \    std::size_t side=std::size_t(h)+1;if(side>max_cells/side)throw std::length_error(\"\
    roundtrip fuel cells\");\n    constexpr U hi=std::numeric_limits<U>::max();auto\
    \ id=[side](std::size_t a,std::size_t b){return a*side+b;};\n    std::vector<U>dp(side*side,hi),next(dp);for(std::size_t\
    \ a=0;a<side;++a)dp[id(a,a)]=0;\n    for(int j=n;j>=0;--j){FuelPackStop p=j==n?FuelPackStop{target,0,0}:stations[j];auto\
    \ outer=j?stations[j-1].position:0u;\n        auto gap=p.position-outer;if(gap>static_cast<unsigned>(h))return\
    \ std::nullopt;\n        std::fill(next.begin(),next.end(),hi);\n        for(std::size_t\
    \ a=gap;a<side;++a){auto left=a-gap;auto charged=std::size_t(std::min<U>(h,U(left)+p.liters));\n\
    \            for(std::size_t z=0;z<side;++z){auto plain=dp[id(left,z)];\n    \
    \            if(z>=gap){auto&v=next[id(a,z-gap)];v=std::min(v,plain);auto paid=dp[id(charged,z)];if(paid!=hi)v=std::min(v,paid+p.price);}\n\
    \                auto ret=std::size_t(std::min<U>(h,U(z)+p.liters));if(plain!=hi&&ret>=gap){auto&v=next[id(a,ret-gap)];v=std::min(v,plain+p.price);}}}\n\
    \        dp.swap(next);}\n    auto best=*std::min_element(dp.begin()+id(h,0),dp.end());if(best==hi)return\
    \ std::nullopt;\n    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightedNeighborDemolition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNeighborDemolition.hpp.html\n\
    #line 7 \"daily/algorithm/WeightedNeighborDemolition.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NeighborDemolitionResult{std::uint64_t peak;std::vector<int>order;};\n\
    inline NeighborDemolitionResult weighted_neighbor_demolition(const std::vector<std::uint32_t>&weight,const\
    \ std::vector<std::pair<int,int>>&edges){\n    using namespace transport_detail;int\
    \ n=size(weight.size());size(edges.size());std::vector<std::vector<int>>g(n);std::vector<U>d(n);\n\
    \    for(auto[a,b]:edges){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);d[a]+=weight[b];d[b]+=weight[a];}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int\
    \ v=0;v<n;++v)q.emplace(d[v],v);\n    std::vector<bool>removed(n);NeighborDemolitionResult\
    \ r{0,{}};while(!q.empty()){auto[x,v]=q.top();q.pop();if(removed[v]||d[v]!=x)continue;\n\
    \        removed[v]=true;r.peak=std::max(r.peak,x);r.order.push_back(v);for(int\
    \ w:g[v])if(!removed[w]){d[w]-=weight[v];q.emplace(d[w],w);}}\n    return r;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SuccessiveBarnClosures.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SuccessiveBarnClosures.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/SuccessiveBarnClosures.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<bool> successive_barn_closures(int\
    \ n,const std::vector<std::pair<int,int>>&roads,const std::vector<int>&order){\n\
    \    using namespace transport_detail;check(n>=0&&size(order.size())==n);std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    UnionFind uf(n);std::vector<bool>open(n),connected(n);int parts=0;\n    for(int\
    \ i=n-1;i>=0;--i){int v=order[i];check(v>=0&&v<n&&!open[v]);open[v]=true;++parts;\n\
    \        for(int w:g[v])if(open[w]&&uf.merge(v,w))--parts;\n        connected[i]=parts==1;}\n\
    \    return connected;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TreeStockRedistribution.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeStockRedistribution.hpp.html\n\
    #line 5 \"daily/algorithm/TreeStockRedistribution.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StockTreeMove{int from,to;std::uint64_t quantity;};\ninline std::optional<std::vector<StockTreeMove>>\
    \ tree_stock_redistribution(const std::vector<int>&parent,\n    const std::vector<std::uint32_t>&initial,const\
    \ std::vector<std::uint32_t>&goal){\n    using namespace transport_detail;check(initial.size()==parent.size()&&goal.size()==parent.size());\n\
    \    if(parent.empty())return std::vector<StockTreeMove>{};\n    Tree tr(parent);std::vector<std::int64_t>excess(tr.n);std::vector<StockTreeMove>up,down;\n\
    \    for(int v=0;v<tr.n;++v)excess[v]=std::int64_t(initial[v])-goal[v];\n    for(auto\
    \ it=tr.order.rbegin();it!=tr.order.rend();++it){int v=*it,p=parent[v];if(p<0)continue;\n\
    \        excess[p]+=excess[v];if(excess[v]>0)up.push_back({v,p,U(excess[v])});if(excess[v]<0)down.push_back({p,v,U(-excess[v])});}\n\
    \    if(excess[tr.root])return std::nullopt;\n    up.insert(up.end(),down.rbegin(),down.rend());return\
    \ up;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PairedPortalNetworkUpgrades.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedPortalNetworkUpgrades.hpp.html\n\
    #line 6 \"daily/algorithm/PairedPortalNetworkUpgrades.hpp\"\n#include <numeric>\n\
    #line 8 \"daily/algorithm/PairedPortalNetworkUpgrades.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FourPortalStation{std::array<int,4>portal;std::uint32_t price;};\n\
    struct PortalUpgradePlan{std::uint64_t cost;std::vector<int>stations;};\ninline\
    \ std::optional<PortalUpgradePlan> paired_portal_network_upgrades(const std::vector<FourPortalStation>&stations){\n\
    \    using namespace transport_detail;int n=size(stations.size());if(n>std::numeric_limits<int>::max()/2)throw\
    \ std::length_error(\"portal count\");int m=2*n;\n    std::vector<int>count(m);UnionFind\
    \ uf(m);for(auto st:stations){auto p=st.portal;for(int i=0;i<4;++i){\n       \
    \     check(p[i]>=0&&p[i]<m&&count[p[i]]<2);for(int j=0;j<i;++j)check(p[i]!=p[j]);++count[p[i]];}\n\
    \        uf.merge(p[0],p[1]);uf.merge(p[2],p[3]);}\n    for(int x:count)check(x==2);\n\
    \    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){\n        return stations[i].price!=stations[j].price?stations[i].price<stations[j].price:i<j;});\n\
    \    PortalUpgradePlan r{0,{}};for(int i:order){auto st=stations[i];if(uf.merge(st.portal[0],st.portal[2])){r.cost+=st.price;r.stations.push_back(i);}}\n\
    \    if(n&&uf.component_count()!=1)return std::nullopt;\n    return r;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/EqualEdgePathDelegation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEdgePathDelegation.hpp.html\n\
    #line 4 \"daily/algorithm/EqualEdgePathDelegation.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<bool> equal_edge_path_delegation(const std::vector<int>&parent){\n\
    \    using namespace transport_detail;if(parent.empty())return {};Tree t(parent);std::vector<bool>ok(t.n);\n\
    \    std::vector<int>extra(t.n),freq(t.n);for(int k=1;k<t.n;++k){if((t.n-1)%k)continue;\n\
    \        bool good=true;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it,unpaired=0,value=0;\n            for(int w:t.child[v]){int x=extra[w]+1;if(x==k)continue;\n\
    \                if(freq[k-x]){--freq[k-x];--unpaired;value^=k-x;}else{++freq[x];++unpaired;value^=x;}}\n\
    \            for(int w:t.child[v]){int x=extra[w]+1;if(x<k)freq[x]=0;}\n     \
    \       if(unpaired>1||(v==t.root&&unpaired)){good=false;break;}extra[v]=unpaired?value:0;}\n\
    \        ok[k]=good;}\n    return ok;\n}\n} // namespace eez::daily\n#line 11\
    \ \"tests/sequence_transport/official2_10.cpp\"\n#include <cassert>\n#include\
    \ <iomanip>\n#include <iostream>\n#line 15 \"tests/sequence_transport/official2_10.cpp\"\
    \n#include <string>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using U=uint64_t;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;string key=argv[1];int n,m,k;\n    auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return\
    \ e;};\n    auto root=[&](int nn){auto e=edges(nn-1);vector<V>g(nn);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}\n\
    \        V p(nn,-1),todo{0};for(size_t i=0;i<todo.size();++i)for(int w:g[todo[i]])if(p[todo[i]]!=w){p[w]=todo[i];todo.push_back(w);}return\
    \ p;};\n    if(key==\"abc273_f\"){cin>>n>>k;vector<int32_t>w(n),h(n);for(auto&v:w)cin>>v;for(auto&v:h)cin>>v;auto\
    \ a=ordered_hammers_wall_route(k,w,h);if(a)cout<<*a;else cout<<-1;}\n    else\
    \ if(key==\"abc359_f\"){cin>>n;vector<uint32_t>w(n);for(auto&v:w)cin>>v;cout<<minimum_quadratic_road_degrees(w).cost;}\n\
    \    else if(key==\"abc271_e\"){cin>>n>>m>>k;vector<ScheduledRoad>e(m);for(auto&v:e){cin>>v.from>>v.to>>v.cost;--v.from;--v.to;}V\
    \ perm(k);for(int&i:perm){cin>>i;--i;}\n        auto a=scheduled_road_subsequence(n,e,perm,0,n-1);cout<<(a?a->cost:-1);}\n\
    \    else if(key==\"abc315_f\"){cin>>n;vector<pair<int32_t,int32_t>>p(n);for(auto&[x,y]:p)cin>>x>>y;cout<<setprecision(18)<<exponential_skipped_checkpoints(p);}\n\
    \    else if(key==\"abc320_f\"){cin>>n>>k;vector<uint32_t>x(n);for(auto&v:x)cin>>v;vector<FuelPackStop>st(n-1);for(int\
    \ i=0;i<n-1;++i){st[i].position=x[i];cin>>st[i].price>>st[i].liters;}\n      \
    \  auto a=single_use_roundtrip_fuel(k,x.back(),st);if(a)cout<<*a;else cout<<-1;}\n\
    \    else if(key==\"abc267_e\"){cin>>n>>m;vector<uint32_t>w(n);for(auto&v:w)cin>>v;cout<<weighted_neighbor_demolition(w,edges(m)).peak;}\n\
    \    else if(key==\"usaco_closing\"){cin>>n>>m;auto g=edges(m);V ord(n);for(int&i:ord){cin>>i;--i;}for(bool\
    \ v:successive_barn_closures(n,g,ord))cout<<(v?\"YES\":\"NO\")<<\"\\n\";}\n  \
    \  else if(key==\"usaco_barntree\"){cin>>n;vector<uint32_t>w(n);for(auto&i:w)cin>>i;auto\
    \ p=root(n);U average=accumulate(w.begin(),w.end(),U(0))/n;auto a=tree_stock_redistribution(p,w,vector<uint32_t>(n,unsigned(average)));assert(a);\n\
    \        vector<U>stock(w.begin(),w.end());for(auto[u,v,mv]:*a){assert(u>=0&&u<n&&v>=0&&v<n&&(p[u]==v||p[v]==u)&&mv>0&&stock[u]>=mv);stock[u]-=mv;stock[v]+=mv;}\n\
    \        for(U z:stock)assert(z==average);\n        cout<<a->size();}\n    else\
    \ if(key==\"usaco_portals\"){cin>>n;vector<FourPortalStation>st(n);for(auto&v:st){cin>>v.price;for(int&i:v.portal){cin>>i;--i;}}auto\
    \ a=paired_portal_network_upgrades(st);assert(a);cout<<a->cost;}\n    else if(key==\"\
    usaco_deleg\"){cin>>n;auto a=equal_edge_path_delegation(root(n));for(int j=1;j<n;++j)cout<<int(a[j]);}\n\
    \    else return 1;\n}\n"
  code: "#include \"daily/algorithm/OrderedHammersWallRoute.hpp\"\n#include \"daily/algorithm/MinimumQuadraticRoadDegrees.hpp\"\
    \n#include \"daily/algorithm/ScheduledRoadSubsequence.hpp\"\n#include \"daily/algorithm/ExponentialSkippedCheckpoints.hpp\"\
    \n#include \"daily/algorithm/SingleUseRoundtripFuel.hpp\"\n#include \"daily/algorithm/WeightedNeighborDemolition.hpp\"\
    \n#include \"daily/algorithm/SuccessiveBarnClosures.hpp\"\n#include \"daily/algorithm/TreeStockRedistribution.hpp\"\
    \n#include \"daily/algorithm/PairedPortalNetworkUpgrades.hpp\"\n#include \"daily/algorithm/EqualEdgePathDelegation.hpp\"\
    \n#include <cassert>\n#include <iomanip>\n#include <iostream>\n#include <numeric>\n\
    #include <string>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;using U=uint64_t;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;string key=argv[1];int n,m,k;\n    auto edges=[&](int z){vector<P>e(z);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return\
    \ e;};\n    auto root=[&](int nn){auto e=edges(nn-1);vector<V>g(nn);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}\n\
    \        V p(nn,-1),todo{0};for(size_t i=0;i<todo.size();++i)for(int w:g[todo[i]])if(p[todo[i]]!=w){p[w]=todo[i];todo.push_back(w);}return\
    \ p;};\n    if(key==\"abc273_f\"){cin>>n>>k;vector<int32_t>w(n),h(n);for(auto&v:w)cin>>v;for(auto&v:h)cin>>v;auto\
    \ a=ordered_hammers_wall_route(k,w,h);if(a)cout<<*a;else cout<<-1;}\n    else\
    \ if(key==\"abc359_f\"){cin>>n;vector<uint32_t>w(n);for(auto&v:w)cin>>v;cout<<minimum_quadratic_road_degrees(w).cost;}\n\
    \    else if(key==\"abc271_e\"){cin>>n>>m>>k;vector<ScheduledRoad>e(m);for(auto&v:e){cin>>v.from>>v.to>>v.cost;--v.from;--v.to;}V\
    \ perm(k);for(int&i:perm){cin>>i;--i;}\n        auto a=scheduled_road_subsequence(n,e,perm,0,n-1);cout<<(a?a->cost:-1);}\n\
    \    else if(key==\"abc315_f\"){cin>>n;vector<pair<int32_t,int32_t>>p(n);for(auto&[x,y]:p)cin>>x>>y;cout<<setprecision(18)<<exponential_skipped_checkpoints(p);}\n\
    \    else if(key==\"abc320_f\"){cin>>n>>k;vector<uint32_t>x(n);for(auto&v:x)cin>>v;vector<FuelPackStop>st(n-1);for(int\
    \ i=0;i<n-1;++i){st[i].position=x[i];cin>>st[i].price>>st[i].liters;}\n      \
    \  auto a=single_use_roundtrip_fuel(k,x.back(),st);if(a)cout<<*a;else cout<<-1;}\n\
    \    else if(key==\"abc267_e\"){cin>>n>>m;vector<uint32_t>w(n);for(auto&v:w)cin>>v;cout<<weighted_neighbor_demolition(w,edges(m)).peak;}\n\
    \    else if(key==\"usaco_closing\"){cin>>n>>m;auto g=edges(m);V ord(n);for(int&i:ord){cin>>i;--i;}for(bool\
    \ v:successive_barn_closures(n,g,ord))cout<<(v?\"YES\":\"NO\")<<\"\\n\";}\n  \
    \  else if(key==\"usaco_barntree\"){cin>>n;vector<uint32_t>w(n);for(auto&i:w)cin>>i;auto\
    \ p=root(n);U average=accumulate(w.begin(),w.end(),U(0))/n;auto a=tree_stock_redistribution(p,w,vector<uint32_t>(n,unsigned(average)));assert(a);\n\
    \        vector<U>stock(w.begin(),w.end());for(auto[u,v,mv]:*a){assert(u>=0&&u<n&&v>=0&&v<n&&(p[u]==v||p[v]==u)&&mv>0&&stock[u]>=mv);stock[u]-=mv;stock[v]+=mv;}\n\
    \        for(U z:stock)assert(z==average);\n        cout<<a->size();}\n    else\
    \ if(key==\"usaco_portals\"){cin>>n;vector<FourPortalStation>st(n);for(auto&v:st){cin>>v.price;for(int&i:v.portal){cin>>i;--i;}}auto\
    \ a=paired_portal_network_upgrades(st);assert(a);cout<<a->cost;}\n    else if(key==\"\
    usaco_deleg\"){cin>>n;auto a=equal_edge_path_delegation(root(n));for(int j=1;j<n;++j)cout<<int(a[j]);}\n\
    \    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/OrderedHammersWallRoute.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/MinimumQuadraticRoadDegrees.hpp
  - daily/algorithm/ScheduledRoadSubsequence.hpp
  - daily/algorithm/ExponentialSkippedCheckpoints.hpp
  - daily/algorithm/SingleUseRoundtripFuel.hpp
  - daily/algorithm/WeightedNeighborDemolition.hpp
  - daily/algorithm/SuccessiveBarnClosures.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/TreeStockRedistribution.hpp
  - daily/algorithm/PairedPortalNetworkUpgrades.hpp
  - daily/algorithm/EqualEdgePathDelegation.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_10.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_10.cpp
- /library/tests/sequence_transport/official2_10.cpp.html
title: tests/sequence_transport/official2_10.cpp
---

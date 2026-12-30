---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
    title: "\u6709\u5411\u9589\u8DEF\u3092\u4F5C\u3089\u306A\u3044\u672A\u5B9A\u8FBA\
      \u306E\u5411\u304D\u4ED8\u3051"
  - icon: ':warning:'
    path: daily/algorithm/BudgetedDagShowplaceItinerary.hpp
    title: "\u8FBA\u91CD\u307F\u548C\u4E0A\u9650\u4ED8\u304DDAG\u306E\u59CB\u70B9\u7D42\
      \u70B9\u9593\u6700\u5927\u9802\u70B9\u6570\u30D1\u30B9"
  - icon: ':warning:'
    path: daily/algorithm/FarNeighborConnectivityProfile.hpp
    title: "\u6728\u8DDD\u96E2\u304C k \u4EE5\u4E0A\u306E\u9802\u70B9\u5BFE\u3092\u8FBA\
      \u3068\u3059\u308B\u30B0\u30E9\u30D5\u306E\u5168 k \u306E\u9023\u7D50\u6210\u5206\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/LastDepartureTransitBlackout.hpp
    title: "\u5171\u901A\u6642\u9593\u5E2F\u306E\u4F7F\u7528\u7981\u6B62\u4ED8\u304D\
      \u8FBA\u3068\u901A\u5E38\u8FBA\u306B\u3088\u308B\u6700\u9045\u51FA\u767A\u6642\
      \u523B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
    title: "\u4E00\u9589\u8DEF\u30B0\u30E9\u30D5\u3092\u6728\u306B\u3059\u308B\u4E00\
      \u8FBA\u524A\u9664\u5F8C\u306E\u6700\u5C0F\u76F4\u5F84"
  - icon: ':warning:'
    path: daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
    title: "\u5168\u30B0\u30E9\u30D5\u8FBA\u3092\u9577\u30552\u306E\u6B69\u9053\u306B\
      \u5206\u5272\u3059\u308B\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/RootRouteCreditPrefixFares.hpp
    title: "\u6839\u304B\u3089\u306E\u4E8C\u7A2E\u985E\u306E\u8FBA\u91CD\u307F\u7D2F\
      \u7A4D\u548C\u306B\u3088\u308B\u6700\u9577\u30D1\u30B9\u63A5\u982D\u8F9E"
  - icon: ':warning:'
    path: daily/algorithm/TerminatingItineraryOffsetEdits.hpp
    title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u4E00\u30AA\u30D5\u30BB\u30C3\u30C8\
      \u5909\u66F4\u3067\u7BC4\u56F2\u5916\u3078\u5230\u9054\u3059\u308B\u9078\u629E\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/TreeRoadColoringWithExceptions.hpp
    title: "\u96A3\u63A5\u540C\u8272\u8FBA\u3092\u6301\u3064\u9802\u70B9\u6570\u4E0A\
      \u9650\u4ED8\u304D\u6728\u306E\u6700\u5C11\u8FBA\u5F69\u8272\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UniformLayerBranchingDepotCenter.hpp
    title: "\u5168\u8449\u306E\u6DF1\u3055\u4E00\u5B9A\u30FB\u5185\u90E8\u9802\u70B9\
      \u306E\u5B50\u6570\u4E0B\u9650\u3092\u6E80\u305F\u3059\u6728\u306E\u6839"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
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
  bundledCode: "#line 2 \"daily/algorithm/LastDepartureTransitBlackout.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastDepartureTransitBlackout.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LastDepartureTransitBlackout.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct LastDepartureTransitBlackout\
    \ {\n    struct Road {int u,v;std::uint32_t bus,walk;};\n    static std::vector<std::int64_t>\
    \ times(int n,const std::vector<Road>& roads,int goal,std::int64_t deadline,std::int64_t\
    \ begin,std::int64_t end) {\n        using namespace transport_detail;check(n>0&&goal>=0&&goal<n&&deadline>=0&&begin>=0&&begin<end);\n\
    \        struct Link{int u;std::uint32_t b,w;};std::vector<std::vector<Link>>g(n);\n\
    \        for(auto [u,v,b,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&b>0&&w>0);g[u].push_back({v,b,w});g[v].push_back({u,b,w});}\n\
    \        std::vector<std::int64_t>d(n,-1);d[goal]=deadline;std::priority_queue<std::pair<std::int64_t,int>>q;q.emplace(deadline,goal);\n\
    \        while(!q.empty()){auto [t,v]=q.top();q.pop();if(d[v]!=t)continue;for(auto\
    \ [u,b,w]:g[v]){\n            auto start=t-b;if(start<end)start=std::min(t,begin)-b;start=std::max(start,t-w);if(start>d[u]){d[u]=start;q.emplace(start,u);}}}\n\
    \        return d;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TerminatingItineraryOffsetEdits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TerminatingItineraryOffsetEdits.hpp.html\n\
    #line 4 \"daily/algorithm/TerminatingItineraryOffsetEdits.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TerminatingItineraryOffsetEdits {\n    static std::uint64_t count(const\
    \ std::vector<std::int32_t>& offset) {\n        using namespace transport_detail;int\
    \ n=size(offset.size());if(!n)return 0;std::vector<int>to(n,n);\n        std::vector<std::vector<int>>rev(std::size_t(n)+1);\n\
    \        for(int v=0;v<n;++v){auto u=std::int64_t(v)+offset[v];if(u>=0&&u<n)to[v]=static_cast<int>(u);rev[to[v]].push_back(v);}\n\
    \        std::vector<int>q{n};std::vector<U>sub(std::size_t(n)+1);\n        for(std::size_t\
    \ k=0;k<q.size();++k)for(int v:rev[q[k]])q.push_back(v);\n        for(std::size_t\
    \ k=q.size();k-- >1;){int v=q[k];++sub[v];sub[to[v]]+=sub[v];}\n        std::vector<char>visited(n);int\
    \ v=0;U total=0,steps=0;\n        while(v<n&&!visited[v]){visited[v]=1;++steps;total+=U(n)+1+sub[n]-sub[v];v=to[v];}\n\
    \        if(v==n)total+=(U(n)-steps)*(2*U(n)+1);\n        return total;\n    }\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FarNeighborConnectivityProfile.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FarNeighborConnectivityProfile.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
    #line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily::transport_detail\
    \ {\nstruct TreeHops {std::vector<int> distance,order;};\ninline TreeHops tree_hops(const\
    \ Tree& t,const std::vector<int>& parent,int start) {\n    check(start>=0 && start<t.n);\n\
    \    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/FarNeighborConnectivityProfile.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct FarNeighborConnectivityProfile {\n    static std::vector<int>\
    \ counts(const std::vector<int>& parent) {\n        using namespace transport_detail;Tree\
    \ t(parent);auto far=[](const auto&d){return static_cast<int>(std::max_element(d.begin(),d.end())-d.begin());};\n\
    \        auto a=tree_hops(t,parent,far(t.depth)).distance,b=tree_hops(t,parent,far(a)).distance;\n\
    \        std::vector<int>freq(t.n),answer(t.n);for(int v=0;v<t.n;++v)++freq[std::max(a[v],b[v])];\n\
    \        int single=0;for(int k=0;k<t.n;++k){single+=freq[k];answer[k]=single+(single<t.n);}return\
    \ answer;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformLayerBranchingDepotCenter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLayerBranchingDepotCenter.hpp.html\n\
    #line 4 \"daily/algorithm/UniformLayerBranchingDepotCenter.hpp\"\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct UniformLayerBranchingDepotCenter {\n    static\
    \ std::optional<int> find(const std::vector<int>& parent,int layers,int minimum_children=3)\
    \ {\n        using namespace transport_detail;Tree t(parent);check(layers>=1&&minimum_children>=2);\n\
    \        auto far=[](const auto&d){return int(std::max_element(d.begin(),d.end())-d.begin());};int\
    \ a=far(t.depth);auto x=tree_hops(t,parent,a).distance;\n        int b=far(x);if(x[b]!=2LL*layers)return\
    \ std::nullopt;auto y=tree_hops(t,parent,b).distance;int c=-1;\n        for(int\
    \ v=0;v<t.n;++v)if(x[v]==layers&&y[v]==layers){c=v;break;}\n        auto z=tree_hops(t,parent,c).distance;for(int\
    \ v=0;v<t.n;++v){int children=size(t.child[v].size())+(parent[v]>=0)-(c!=v);\n\
    \            if(children?(z[v]>=layers||children<minimum_children):z[v]!=layers)return\
    \ std::nullopt;}\n        return c;\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/TreeRoadColoringWithExceptions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRoadColoringWithExceptions.hpp.html\n\
    #line 5 \"daily/algorithm/TreeRoadColoringWithExceptions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TreeRoadColoringWithExceptions {\n    struct Plan{int palette;std::vector<int>\
    \ color;};\n    static Plan minimum(const std::vector<int>& p,int k) {\n     \
    \   using namespace transport_detail;Tree t(p);check(k>=0&&k<=t.n);std::vector<int>degree(t.n),freq(t.n),color(t.n,-1);\n\
    \        if(t.n==1)return {0,std::move(color)};\n        for(int v=0;v<t.n;++v){degree[v]=size(t.child[v].size())+(p[v]>=0);++freq[degree[v]];}\n\
    \        int above=t.n-freq[0],c=1;for(;c<t.n;++c){above-=freq[c];if(above<=k)break;}\n\
    \        for(int v:t.order){int j=0;for(int u:t.child[v]){if(degree[v]<=c&&j==color[v])j=(j+1)%c;color[u]=j;j=(j+1)%c;}}\n\
    \        return {c,std::move(color)};\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/RootRouteCreditPrefixFares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootRouteCreditPrefixFares.hpp.html\n\
    #line 5 \"daily/algorithm/RootRouteCreditPrefixFares.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RootRouteCreditPrefixFares {\n    static std::vector<int> counts(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& credit,const std::vector<std::uint32_t>&\
    \ fare) {\n        using namespace transport_detail;Tree t(p);check(credit.size()==p.size()&&fare.size()==p.size()&&!credit[t.root]&&!fare[t.root]);\n\
    \        std::vector<U>a(t.n),b(t.n),path;for(int v:t.order)if(p[v]>=0){a[v]=a[p[v]]+credit[v];b[v]=b[p[v]]+fare[v];}\n\
    \        std::vector<int>ans(t.n);std::vector<std::pair<int,bool>>s{{t.root,false}};while(!s.empty()){auto\
    \ [v,end]=s.back();s.pop_back();\n            if(end){path.pop_back();continue;}path.push_back(b[v]);ans[v]=static_cast<int>(std::upper_bound(path.begin(),path.end(),a[v])-path.begin()-1);\n\
    \            s.emplace_back(v,true);for(int u:t.child[v])s.emplace_back(u,false);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp.html\n\
    #line 6 \"daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PartitionRoadsIntoTwoHopTrips {\n    struct Trip{int start,middle,finish,left,right;};\n\
    \    static std::optional<std::vector<Trip>> split(int n,const std::vector<std::pair<int,int>>&\
    \ e) {\n        using namespace transport_detail;check(n>=0);int m=size(e.size());std::vector<std::vector<int>>adj(n),pending(n);auto\
    \ pairs=e;\n        for(int i=0;i<m;++i){auto [u,v]=e[i];check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].push_back(i);adj[v].push_back(i);if(u>v)std::swap(pairs[i].first,pairs[i].second);}\n\
    \        std::sort(pairs.begin(),pairs.end());check(std::adjacent_find(pairs.begin(),pairs.end())==pairs.end());\n\
    \        auto other=[&](int id,int v){return e[id].first==v?e[id].second:e[id].first;};\n\
    \        std::vector<int>pe(n,-2),order;std::vector<bool>tree(m);\n        for(int\
    \ r=0;r<n;++r)if(pe[r]==-2){auto i=order.size();order.push_back(r);pe[r]=-1;for(;i<order.size();++i){int\
    \ v=order[i];for(int id:adj[v]){int u=other(id,v);if(pe[u]==-2){pe[u]=id;tree[id]=true;order.push_back(u);}}}}\n\
    \        for(int i=0;i<m;++i)if(!tree[i])pending[e[i].first].push_back(i);\n \
    \       std::vector<Trip>ans;for(auto it=order.rbegin();it!=order.rend();++it){int\
    \ v=*it;auto& a=pending[v];\n            if(a.size()%2){if(pe[v]<0)return std::nullopt;a.push_back(pe[v]);}else\
    \ if(pe[v]>=0)pending[other(pe[v],v)].push_back(pe[v]);\n            for(std::size_t\
    \ j=0;j<a.size();j+=2)ans.push_back({other(a[j],v),v,other(a[j+1],v),a[j],a[j+1]});}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BudgetedDagShowplaceItinerary.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedDagShowplaceItinerary.hpp.html\n\
    #line 6 \"daily/algorithm/BudgetedDagShowplaceItinerary.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BudgetedDagShowplaceItinerary {\n    struct Arc{int u,v;std::uint32_t\
    \ time;};struct Plan{std::uint64_t time;std::vector<int> stations;};\n    static\
    \ std::optional<Plan> best(int n,const std::vector<Arc>& arc,int s,int t,std::uint64_t\
    \ budget,std::size_t max_cells=32000000) {\n        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);size(arc.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);for(auto\
    \ [u,v,w]:arc){(void)w;check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);++deg[v];}\n\
    \        std::vector<int>q;for(int v=0;v<n;++v)if(!deg[v])q.push_back(v);for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(!--deg[u])q.push_back(u);check(size(q.size())==n);\n\
    \        if(std::size_t(n)>max_cells/std::size_t(n))throw std::length_error(\"\
    itinerary predecessor budget\");\n        std::vector<int>parent(std::size_t(n)*n,-1);constexpr\
    \ U inf=std::numeric_limits<U>::max();std::vector<U>d(n,inf);d[s]=0;int best_k=s==t?0:-1;U\
    \ time=0;\n        for(int k=1;k<n;++k){std::vector<U>next(n,inf);bool reached=false;for(auto\
    \ [u,v,w]:arc)if(d[u]!=inf&&d[u]+w<=budget&&d[u]+w<next[v]){\n               \
    \ next[v]=d[u]+w;parent[std::size_t(k)*n+v]=u;reached=true;}\n            if(!reached)break;\n\
    \            if(next[t]!=inf){best_k=k;time=next[t];}d.swap(next);}\n        if(best_k<0)return\
    \ std::nullopt;\n        std::vector<int>path{t};for(int k=best_k;k>0;--k)path.push_back(parent[std::size_t(k)*n+path.back()]);std::reverse(path.begin(),path.end());return\
    \ Plan{time,std::move(path)};\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/AcyclicCompletionOfRoadDirections.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp.html\n\
    #line 6 \"daily/algorithm/AcyclicCompletionOfRoadDirections.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct AcyclicCompletionOfRoadDirections {\n    struct Road{int\
    \ from,to;bool fixed;};\n    static std::optional<std::vector<std::pair<int,int>>>\
    \ orient(int n,const std::vector<Road>& roads) {\n        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);\n\
    \        bool loop=false;for(auto [u,v,fixed]:roads){check(u>=0&&u<n&&v>=0&&v<n);loop|=u==v;if(fixed){g[u].push_back(v);++deg[v];}}\n\
    \        if(loop)return std::nullopt;\n        std::vector<int>q,pos(n);for(int\
    \ u=0;u<n;++u)if(!deg[u])q.push_back(u);\n        for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];pos[u]=static_cast<int>(i);for(int v:g[u])if(!--deg[v])q.push_back(v);}\n\
    \        if(size(q.size())!=n)return std::nullopt;\n        std::vector<std::pair<int,int>>out;for(auto\
    \ [u,v,fixed]:roads){if(!fixed&&pos[u]>pos[v])std::swap(u,v);out.emplace_back(u,v);}return\
    \ out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumDiameterRingRoadRetirement.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/MinimumDiameterRingRoadRetirement.hpp\"\
    \n\nnamespace eez::daily {\nstruct MinimumDiameterRingRoadRetirement {\n    struct\
    \ Road{int u,v;std::uint32_t length;};struct Plan{int road;std::uint64_t diameter;};\n\
    \    static Plan best(int n,const std::vector<Road>& e) {\n        using namespace\
    \ transport_detail;check(n>=1&&size(e.size())==n);UnionFind f(n);std::vector<std::vector<int>>adj(n);\n\
    \        for(int i=0;i<n;++i){auto [u,v,w]=e[i];(void)w;check(u>=0&&u<n&&v>=0&&v<n);f.merge(u,v);adj[u].push_back(i);adj[v].push_back(i);}check(f.component_count()==1);\n\
    \        auto other=[&](int i,int v){return e[i].u==v?e[i].v:e[i].u;};std::vector<std::size_t>deg(n);std::vector<int>q;\n\
    \        for(int i=0;i<n;++i){deg[i]=adj[i].size();if(deg[i]==1)q.push_back(i);}\n\
    \        std::vector<bool>gone(n);std::vector<U>h(n);U internal=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i){int v=q[i];for(int id:adj[v])if(!gone[id]){\n          \
    \  gone[id]=true;int u=other(id,v);U x=h[v]+e[id].length;internal=std::max(internal,x+h[u]);h[u]=std::max(h[u],x);--deg[v];if(--deg[u]==1)q.push_back(u);}}\n\
    \        int start=0;while(!deg[start])++start;int v=start,last=-1;std::vector<int>ring,edge;\n\
    \        do {ring.push_back(v);int next=-1;for(int id:adj[v])if(!gone[id]&&id!=last){next=id;break;}check(next>=0);\n\
    \            edge.push_back(next);last=next;v=other(next,v);}while(v!=start);\n\
    \        struct S{U len,left,right,wide;};auto join=[](S a,U w,S b){return S{a.len+w+b.len,std::max(a.left,a.len+w+b.left),std::max(b.right,b.len+w+a.right),std::max({a.wide,b.wide,a.right+w+b.left})};};\n\
    \        int k=size(ring.size());std::vector<S>pre(k),suf(k);for(int i=0;i<k;++i)pre[i]=suf[i]=S{0,h[ring[i]],h[ring[i]],0};\n\
    \        for(int i=1;i<k;++i)pre[i]=join(pre[i-1],e[edge[i-1]].length,pre[i]);\n\
    \        for(int i=k-1;i>0;--i)suf[i-1]=join(suf[i-1],e[edge[i-1]].length,suf[i]);\n\
    \        Plan best{edge.back(),std::max(internal,pre.back().wide)};\n        for(int\
    \ i=0;i+1<k;++i){U diameter=std::max(internal,join(suf[i+1],e[edge.back()].length,pre[i]).wide);\n\
    \            if(diameter<best.diameter)best={edge[i],diameter};}\n        return\
    \ best;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_37.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;\nmt19937 rng(3730);int\
    \ checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}\n\
    vector<int>dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=1+d[q[i]];q.push_back(u);}return\
    \ d;}\nvoid time_and_edit(){for(int t=0;t<800;++t){int n=1+R(8),deadline=2+R(20),a=R(deadline),b=a+1+R(deadline-a);using\
    \ API=LastDepartureTransitBlackout;vector<API::Road>e;for(int i=1;i<n;++i)for(int\
    \ j=0;j<i;++j)if(R(3)==0)e.push_back({i,j,unsigned(1+R(8)),unsigned(1+R(8))});int\
    \ dest=R(n);\n    auto got=API::times(n,e,dest,deadline,a,b);vector<vector<int>>ok(deadline+1,vector<int>(n));for(int\
    \ tm=deadline;tm>=0;--tm){ok[tm][dest]=1;if(tm<deadline)ok[tm]=ok[tm+1];for(auto\
    \ [u,v,x,y]:e)for(int way=0;way<2;++way){int cost=int(way?x:y),end=tm+cost;if(end<=deadline&&(!way||end<=a||tm>=b)){if(ok[end][v])ok[tm][u]=1;if(ok[end][u])ok[tm][v]=1;}}}\n\
    \    for(int v=0;v<n;++v){int latest=-1;for(int d=0;d<=deadline;++d)if(ok[d][v])latest=d;ck(got[v]==latest);}\n\
    \    vector<int32_t>off(n);for(auto&x:off)x=R(2*n+1)-n;U expect=0;for(int i=0;i<n;++i)for(int\
    \ y=-n;y<=n;++y){int v=0;vector<int>marked(n);while(v>=0&&v<n&&!marked[v]){marked[v]=1;v+=v==i?y:off[v];}expect+=v<0||v>=n;}ck(TerminatingItineraryOffsetEdits::count(off)==expect);\n\
    }}\nvoid trees(){for(int t=0;t<750;++t){int n=1+R(10);vector<int>p(n,-1);G g(n);vector<uint32_t>credit(n),fare(n);for(int\
    \ v=1;v<n;++v){int u=R(v);p[v]=u;g[u].push_back(v);g[v].push_back(u);credit[v]=R(7);fare[v]=R(7);}\n\
    \    vector<vector<int>>d;for(int i=0;i<n;++i)d.push_back(dist(g,i));auto profile=FarNeighborConnectivityProfile::counts(p);for(int\
    \ k=1;k<=n;++k){G h(n);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=k)h[i].push_back(j);int\
    \ parts=0;vector<int>seen(n);for(int i=0;i<n;++i)if(!seen[i]){++parts;auto z=dist(h,i);for(int\
    \ j=0;j<n;++j)seen[j]|=z[j]>=0;}ck(parts==profile[k-1]);}\n    auto z=RootRouteCreditPrefixFares::counts(p,credit,fare);for(int\
    \ v=0;v<n;++v){vector<int>path;unsigned w=0;for(int j=v;p[j]>=0;j=p[j]){path.push_back(j);w+=credit[j];}int\
    \ c=0;for(auto it=path.rbegin();it!=path.rend()&&fare[*it]<=w;++it){w-=fare[*it];++c;}ck(c==z[v]);}\n\
    \    for(int k=1;k<=3;++k){int b=2+R(3);set<int>good;for(int root=0;root<n;++root){bool\
    \ ok=true;for(int v=0;v<n;++v){int child=0;for(int u:g[v])child+=d[root][u]==d[root][v]+1;ok&=child?(child>=b&&d[root][v]<k):d[root][v]==k;}if(ok)good.insert(root);}auto\
    \ s=UniformLayerBranchingDepotCenter::find(p,k,b);ck(s?bool(good.count(*s)):good.empty());}\n\
    \    int k=R(n+1);auto paint=TreeRoadColoringWithExceptions::minimum(p,k);auto\
    \ legal=[&](const vector<int>&color){int bad=0;for(int v=0;v<n;++v){set<int>used;bool\
    \ dup=false;for(int u:g[v]){auto id=p[v]==u?v:u;dup|=!used.insert(color[id]).second;}bad+=dup;}return\
    \ bad<=k;};ck(legal(paint.color));for(int v=1;v<n;++v)ck(paint.color[v]>=0&&paint.color[v]<paint.palette);\n\
    \    if(n<=7&&paint.palette>=2){vector<int>color(n);auto test=[&](auto&&self,int\
    \ v)->bool{if(v==n)return legal(color);for(int c=0;c<paint.palette-1;++c){color[v]=c;if(self(self,v+1))return\
    \ true;}return false;};ck(!test(test,1));}\n}}\nvoid paired(){for(int t=0;t<600;++t){int\
    \ n=1+R(7);vector<E>e;for(int i=1;i<n;++i)for(int j=0;j<i;++j)if(R(4)==0&&e.size()<14)e.emplace_back(i,j);int\
    \ m=int(e.size());vector<int>mem(1<<m,-1);auto valid=[&](auto&&self,int mask)->bool{if(!mask)return\
    \ true;if(mem[mask]>=0)return mem[mask];int i=countr_zero(unsigned(mask));auto\
    \ [a,b]=e[i];for(int j=i+1;j<m;++j)if(mask>>j&1){auto [u,v]=e[j];if((a==u||a==v||b==u||b==v)&&self(self,mask^(1<<i)^(1<<j))){mem[mask]=1;return\
    \ true;}}mem[mask]=0;return false;};\n    auto z=PartitionRoadsIntoTwoHopTrips::split(n,e);ck(bool(z)==valid(valid,(1<<m)-1));if(z){vector<int>used(m);for(auto[a,b,c,l,r]:*z){ck(a!=c&&minmax(a,b)==minmax(e[l].first,e[l].second)&&minmax(b,c)==minmax(e[r].first,e[r].second));++used[l];++used[r];}ck(all_of(used.begin(),used.end(),[](int\
    \ x){return x==1;}));}\n    using D=BudgetedDagShowplaceItinerary;vector<D::Arc>arc;vector<vector<E>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(3)==0){unsigned cost=R(7);arc.push_back({i,j,cost});g[i].emplace_back(j,cost);}int\
    \ s=R(n),v=R(n),budget=R(18),length=-1,tbest=-1;auto walk=[&](auto&&self,int u,int\
    \ tm,int len)->void{if(tm>budget)return;if(u==v){if(length<len||(length==len&&tm<tbest)){length=len;tbest=tm;}return;}for(auto\
    \ [next,w]:g[u])self(self,next,tm+w,len+1);};walk(walk,s,0,1);auto a=D::best(n,arc,s,v,budget);ck(bool(a)==(length>=1));if(a){int\
    \ tm=0;for(size_t j=1;j<a->stations.size();++j){bool has=false;for(auto [to,w]:g[a->stations[j-1]])if(to==a->stations[j]){tm+=w;has=true;break;}ck(has);}ck(int(a->stations.size())==length&&a->stations.front()==s&&a->stations.back()==v&&tm==tbest&&a->time==unsigned(tm));}\n\
    }}\nvoid orientation(){for(int t=0;t<480;++t){int n=1+R(8),m=R(9);using A=AcyclicCompletionOfRoadDirections;vector<A::Road>roads(m);for(auto&[a,b,k]:roads){a=R(n);b=R(n);k=R(2);}\n\
    \    auto dag=[&](const vector<E>&e){vector<vector<int>>g(n,vector<int>(n));for(auto[u,v]:e)g[u][v]=1;for(int\
    \ k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)g[a][b]|=g[a][k]&g[k][b];for(int\
    \ i=0;i<n;++i)if(g[i][i])return false;return true;};\n    bool possible=false;for(int\
    \ mask=0;mask<(1<<m)&&!possible;++mask){vector<E>e;for(int i=0;i<m;++i){auto [a,b,k]=roads[i];if(!k&&(mask>>i&1))swap(a,b);e.emplace_back(a,b);}possible=dag(e);}auto\
    \ z=A::orient(n,roads);ck(bool(z)==possible);if(z){ck(dag(*z));for(int i=0;i<m;++i){auto[a,b,k]=roads[i];ck((*z)[i]==E{a,b}||(!k&&(*z)[i]==E{b,a}));}}\n\
    }}\nvoid retire(){for(int trial=0;trial<1100;++trial){using T=MinimumDiameterRingRoadRetirement;int\
    \ n=1+R(12);vector<T::Road>e;for(int v=1;v<n;++v)e.push_back({v,R(v),unsigned(R(20))});e.push_back({R(n),R(n),unsigned(R(20))});shuffle(e.begin(),e.end(),rng);vector<int>val(n,-1);int\
    \ best=10000;\n    for(int ban=0;ban<n;++ban){vector<vector<int>>d(n,vector<int>(n,10000));for(int\
    \ i=0;i<n;++i)d[i][i]=0;for(int i=0;i<n;++i)if(i!=ban){auto [a,b,w]=e[i];d[a][b]=d[b][a]=min(d[a][b],int(w));}for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);int\
    \ mx=0;for(auto&r:d)mx=max(mx,*max_element(r.begin(),r.end()));if(mx<10000){val[ban]=mx;best=min(best,mx);}}\n\
    \    auto z=T::best(n,e);ck(z.road>=0&&z.road<n&&val[z.road]==best&&z.diameter==unsigned(best));\n\
    }}\nint main(){time_and_edit();trees();paired();orientation();retire();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/LastDepartureTransitBlackout.hpp\"\n#include \"\
    daily/algorithm/TerminatingItineraryOffsetEdits.hpp\"\n#include \"daily/algorithm/FarNeighborConnectivityProfile.hpp\"\
    \n#include \"daily/algorithm/UniformLayerBranchingDepotCenter.hpp\"\n#include\
    \ \"daily/algorithm/TreeRoadColoringWithExceptions.hpp\"\n#include \"daily/algorithm/RootRouteCreditPrefixFares.hpp\"\
    \n#include \"daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp\"\n#include \"\
    daily/algorithm/BudgetedDagShowplaceItinerary.hpp\"\n#include \"daily/algorithm/AcyclicCompletionOfRoadDirections.hpp\"\
    \n#include \"daily/algorithm/MinimumDiameterRingRoadRetirement.hpp\"\n#include\
    \ <bit>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ E=pair<int,int>;using G=vector<vector<int>>;using U=uint64_t;\nmt19937 rng(3730);int\
    \ checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}\n\
    vector<int>dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=1+d[q[i]];q.push_back(u);}return\
    \ d;}\nvoid time_and_edit(){for(int t=0;t<800;++t){int n=1+R(8),deadline=2+R(20),a=R(deadline),b=a+1+R(deadline-a);using\
    \ API=LastDepartureTransitBlackout;vector<API::Road>e;for(int i=1;i<n;++i)for(int\
    \ j=0;j<i;++j)if(R(3)==0)e.push_back({i,j,unsigned(1+R(8)),unsigned(1+R(8))});int\
    \ dest=R(n);\n    auto got=API::times(n,e,dest,deadline,a,b);vector<vector<int>>ok(deadline+1,vector<int>(n));for(int\
    \ tm=deadline;tm>=0;--tm){ok[tm][dest]=1;if(tm<deadline)ok[tm]=ok[tm+1];for(auto\
    \ [u,v,x,y]:e)for(int way=0;way<2;++way){int cost=int(way?x:y),end=tm+cost;if(end<=deadline&&(!way||end<=a||tm>=b)){if(ok[end][v])ok[tm][u]=1;if(ok[end][u])ok[tm][v]=1;}}}\n\
    \    for(int v=0;v<n;++v){int latest=-1;for(int d=0;d<=deadline;++d)if(ok[d][v])latest=d;ck(got[v]==latest);}\n\
    \    vector<int32_t>off(n);for(auto&x:off)x=R(2*n+1)-n;U expect=0;for(int i=0;i<n;++i)for(int\
    \ y=-n;y<=n;++y){int v=0;vector<int>marked(n);while(v>=0&&v<n&&!marked[v]){marked[v]=1;v+=v==i?y:off[v];}expect+=v<0||v>=n;}ck(TerminatingItineraryOffsetEdits::count(off)==expect);\n\
    }}\nvoid trees(){for(int t=0;t<750;++t){int n=1+R(10);vector<int>p(n,-1);G g(n);vector<uint32_t>credit(n),fare(n);for(int\
    \ v=1;v<n;++v){int u=R(v);p[v]=u;g[u].push_back(v);g[v].push_back(u);credit[v]=R(7);fare[v]=R(7);}\n\
    \    vector<vector<int>>d;for(int i=0;i<n;++i)d.push_back(dist(g,i));auto profile=FarNeighborConnectivityProfile::counts(p);for(int\
    \ k=1;k<=n;++k){G h(n);for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=k)h[i].push_back(j);int\
    \ parts=0;vector<int>seen(n);for(int i=0;i<n;++i)if(!seen[i]){++parts;auto z=dist(h,i);for(int\
    \ j=0;j<n;++j)seen[j]|=z[j]>=0;}ck(parts==profile[k-1]);}\n    auto z=RootRouteCreditPrefixFares::counts(p,credit,fare);for(int\
    \ v=0;v<n;++v){vector<int>path;unsigned w=0;for(int j=v;p[j]>=0;j=p[j]){path.push_back(j);w+=credit[j];}int\
    \ c=0;for(auto it=path.rbegin();it!=path.rend()&&fare[*it]<=w;++it){w-=fare[*it];++c;}ck(c==z[v]);}\n\
    \    for(int k=1;k<=3;++k){int b=2+R(3);set<int>good;for(int root=0;root<n;++root){bool\
    \ ok=true;for(int v=0;v<n;++v){int child=0;for(int u:g[v])child+=d[root][u]==d[root][v]+1;ok&=child?(child>=b&&d[root][v]<k):d[root][v]==k;}if(ok)good.insert(root);}auto\
    \ s=UniformLayerBranchingDepotCenter::find(p,k,b);ck(s?bool(good.count(*s)):good.empty());}\n\
    \    int k=R(n+1);auto paint=TreeRoadColoringWithExceptions::minimum(p,k);auto\
    \ legal=[&](const vector<int>&color){int bad=0;for(int v=0;v<n;++v){set<int>used;bool\
    \ dup=false;for(int u:g[v]){auto id=p[v]==u?v:u;dup|=!used.insert(color[id]).second;}bad+=dup;}return\
    \ bad<=k;};ck(legal(paint.color));for(int v=1;v<n;++v)ck(paint.color[v]>=0&&paint.color[v]<paint.palette);\n\
    \    if(n<=7&&paint.palette>=2){vector<int>color(n);auto test=[&](auto&&self,int\
    \ v)->bool{if(v==n)return legal(color);for(int c=0;c<paint.palette-1;++c){color[v]=c;if(self(self,v+1))return\
    \ true;}return false;};ck(!test(test,1));}\n}}\nvoid paired(){for(int t=0;t<600;++t){int\
    \ n=1+R(7);vector<E>e;for(int i=1;i<n;++i)for(int j=0;j<i;++j)if(R(4)==0&&e.size()<14)e.emplace_back(i,j);int\
    \ m=int(e.size());vector<int>mem(1<<m,-1);auto valid=[&](auto&&self,int mask)->bool{if(!mask)return\
    \ true;if(mem[mask]>=0)return mem[mask];int i=countr_zero(unsigned(mask));auto\
    \ [a,b]=e[i];for(int j=i+1;j<m;++j)if(mask>>j&1){auto [u,v]=e[j];if((a==u||a==v||b==u||b==v)&&self(self,mask^(1<<i)^(1<<j))){mem[mask]=1;return\
    \ true;}}mem[mask]=0;return false;};\n    auto z=PartitionRoadsIntoTwoHopTrips::split(n,e);ck(bool(z)==valid(valid,(1<<m)-1));if(z){vector<int>used(m);for(auto[a,b,c,l,r]:*z){ck(a!=c&&minmax(a,b)==minmax(e[l].first,e[l].second)&&minmax(b,c)==minmax(e[r].first,e[r].second));++used[l];++used[r];}ck(all_of(used.begin(),used.end(),[](int\
    \ x){return x==1;}));}\n    using D=BudgetedDagShowplaceItinerary;vector<D::Arc>arc;vector<vector<E>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(3)==0){unsigned cost=R(7);arc.push_back({i,j,cost});g[i].emplace_back(j,cost);}int\
    \ s=R(n),v=R(n),budget=R(18),length=-1,tbest=-1;auto walk=[&](auto&&self,int u,int\
    \ tm,int len)->void{if(tm>budget)return;if(u==v){if(length<len||(length==len&&tm<tbest)){length=len;tbest=tm;}return;}for(auto\
    \ [next,w]:g[u])self(self,next,tm+w,len+1);};walk(walk,s,0,1);auto a=D::best(n,arc,s,v,budget);ck(bool(a)==(length>=1));if(a){int\
    \ tm=0;for(size_t j=1;j<a->stations.size();++j){bool has=false;for(auto [to,w]:g[a->stations[j-1]])if(to==a->stations[j]){tm+=w;has=true;break;}ck(has);}ck(int(a->stations.size())==length&&a->stations.front()==s&&a->stations.back()==v&&tm==tbest&&a->time==unsigned(tm));}\n\
    }}\nvoid orientation(){for(int t=0;t<480;++t){int n=1+R(8),m=R(9);using A=AcyclicCompletionOfRoadDirections;vector<A::Road>roads(m);for(auto&[a,b,k]:roads){a=R(n);b=R(n);k=R(2);}\n\
    \    auto dag=[&](const vector<E>&e){vector<vector<int>>g(n,vector<int>(n));for(auto[u,v]:e)g[u][v]=1;for(int\
    \ k=0;k<n;++k)for(int a=0;a<n;++a)for(int b=0;b<n;++b)g[a][b]|=g[a][k]&g[k][b];for(int\
    \ i=0;i<n;++i)if(g[i][i])return false;return true;};\n    bool possible=false;for(int\
    \ mask=0;mask<(1<<m)&&!possible;++mask){vector<E>e;for(int i=0;i<m;++i){auto [a,b,k]=roads[i];if(!k&&(mask>>i&1))swap(a,b);e.emplace_back(a,b);}possible=dag(e);}auto\
    \ z=A::orient(n,roads);ck(bool(z)==possible);if(z){ck(dag(*z));for(int i=0;i<m;++i){auto[a,b,k]=roads[i];ck((*z)[i]==E{a,b}||(!k&&(*z)[i]==E{b,a}));}}\n\
    }}\nvoid retire(){for(int trial=0;trial<1100;++trial){using T=MinimumDiameterRingRoadRetirement;int\
    \ n=1+R(12);vector<T::Road>e;for(int v=1;v<n;++v)e.push_back({v,R(v),unsigned(R(20))});e.push_back({R(n),R(n),unsigned(R(20))});shuffle(e.begin(),e.end(),rng);vector<int>val(n,-1);int\
    \ best=10000;\n    for(int ban=0;ban<n;++ban){vector<vector<int>>d(n,vector<int>(n,10000));for(int\
    \ i=0;i<n;++i)d[i][i]=0;for(int i=0;i<n;++i)if(i!=ban){auto [a,b,w]=e[i];d[a][b]=d[b][a]=min(d[a][b],int(w));}for(int\
    \ k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);int\
    \ mx=0;for(auto&r:d)mx=max(mx,*max_element(r.begin(),r.end()));if(mx<10000){val[ban]=mx;best=min(best,mx);}}\n\
    \    auto z=T::best(n,e);ck(z.road>=0&&z.road<n&&val[z.road]==best&&z.diameter==unsigned(best));\n\
    }}\nint main(){time_and_edit();trees();paired();orientation();retire();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  dependsOn:
  - daily/algorithm/LastDepartureTransitBlackout.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/TerminatingItineraryOffsetEdits.hpp
  - daily/algorithm/FarNeighborConnectivityProfile.hpp
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/UniformLayerBranchingDepotCenter.hpp
  - daily/algorithm/TreeRoadColoringWithExceptions.hpp
  - daily/algorithm/RootRouteCreditPrefixFares.hpp
  - daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp
  - daily/algorithm/BudgetedDagShowplaceItinerary.hpp
  - daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
  - daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_37.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_37.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_37.cpp
- /library/tests/sequence_transport/batch2_37.cpp.html
title: tests/sequence_transport/batch2_37.cpp
---

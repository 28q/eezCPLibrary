---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AsymmetricTreeActivationTimes.hpp
    title: "\u9802\u70B9\u5225\u5230\u9054\u9045\u5EF6\u306E\u3042\u308B\u6728\u306E\
      \u5168\u9802\u70B9\u306E\u96E2\u5FC3\u5EA6"
  - icon: ':warning:'
    path: daily/algorithm/BannedPositionReversalToken.hpp
    title: "\u9577\u3055\u56FA\u5B9A\u306E\u533A\u9593\u53CD\u8EE2\u306B\u3088\u308B\
      \u4E00\u70B9\u306E\u7981\u6B62\u4F4D\u7F6E\u56DE\u907F\u6700\u77ED\u9077\u79FB"
  - icon: ':warning:'
    path: daily/algorithm/DiameterSafeStationClosures.hpp
    title: "\u8A98\u5C0E\u90E8\u5206\u30B0\u30E9\u30D5\u306E\u5168\u9802\u70B9\u5BFE\
      \u8DDD\u96E2\u304C\u95BE\u5024\u4EE5\u4E0B\u3068\u306A\u308B\u9802\u70B9\u90E8\
      \u5206\u96C6\u5408\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NoncrossingRoadShortcutStream.hpp
    title: "\u4EA4\u5DEE\u3057\u306A\u3044\u9806\u65B9\u5411\u8FBA\u306E\u9010\u6B21\
      \u8FFD\u52A0\u306B\u3088\u308B\u59CB\u70B9\u7D42\u70B9\u6700\u77ED\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/OneTimeCoinsDirectedTour.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u4E0A\u306E\u7570\u306A\u308B\u8A2A\u554F\
      \u9802\u70B9\u306E\u91CD\u307F\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RepeatableRoadBitAndFares.hpp
    title: "\u4EFB\u610F\u56DE\u306E\u8FBA\u901A\u904E\u3092\u8A31\u3059\u6B69\u9053\
      \u8FBA\u91CD\u307F\u306E\u30D3\u30C3\u30C8AND\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RestrictedCrewUnionRequests.hpp
    title: "\u7981\u6B62\u9802\u70B9\u5BFE\u306E\u540C\u6210\u5206\u6240\u5C5E\u3092\
      \u907F\u3051\u308B\u6210\u5206\u4F75\u5408\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/SubtreeCoinDecayHarvest.hpp
    title: "\u90E8\u5206\u6728\u3078\u306E\u534A\u6E1B\u3068\u56FA\u5B9A\u8CBB\u7528\
      \u306E\u9078\u629E\u3092\u4F34\u3046\u6728DP"
  - icon: ':warning:'
    path: daily/algorithm/SummitLevelGoodTreePaths.hpp
    title: "\u4E21\u7AEF\u5024\u304C\u7B49\u3057\u304F\u7D4C\u8DEF\u4E0A\u306E\u6700\
      \u5927\u5024\u304C\u7AEF\u70B9\u5024\u3068\u306A\u308B\u6728\u30D1\u30B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UniformRoadClassPathEdits.hpp
    title: "\u6728\u306E\u7D4C\u8DEF\u4E0A\u306E\u8FBA\u30E9\u30D9\u30EB\u3092\u540C\
      \u5024\u5316\u3059\u308B\u6700\u5C11\u70B9\u5909\u66F4"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/DiameterSafeStationClosures.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiameterSafeStationClosures.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DiameterSafeStationClosures.hpp\"\
    \n\nnamespace eez::daily {\nstruct ClosureRoad {int u,v;std::uint32_t length;};\n\
    inline std::uint32_t diameter_safe_station_closures(int n,const std::vector<ClosureRoad>&\
    \ roads,std::uint64_t cap){\n    using namespace transport_detail;check(n>=0);if(n>15)throw\
    \ std::length_error(\"station closure subset limit\");\n    const U inf=std::numeric_limits<U>::max()/4;std::vector<std::vector<U>>\
    \ base(n,std::vector<U>(n,inf));\n    for(int i=0;i<n;++i)base[i][i]=0;\n    for(auto[u,v,w]:roads){check(u>=0\
    \ && u<n && v>=0 && v<n);base[u][v]=base[v][u]=std::min(base[u][v],U(w));}\n \
    \   std::uint32_t count=0;\n    for(int mask=0;mask<(1<<n);++mask){std::vector<int>\
    \ open;for(int i=0;i<n;++i)if(mask>>i&1)open.push_back(i);\n        auto d=base;for(int\
    \ k:open)for(int i:open)for(int j:open)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        bool valid=true;for(int i:open)for(int j:open)if(d[i][j]==inf || d[i][j]>cap)valid=false;\n\
    \        count+=valid;\n    }\n    return count;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/BannedPositionReversalToken.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BannedPositionReversalToken.hpp.html\n\
    #line 4 \"daily/algorithm/BannedPositionReversalToken.hpp\"\n#include <array>\n\
    #include <set>\n\nnamespace eez::daily {\ninline std::vector<int> banned_position_reversal_token(int\
    \ n,int start,int k,const std::vector<int>& banned){\n    using namespace transport_detail;check(start>=0\
    \ && start<n && k>=1 && k<=n);std::vector<char> blocked(n);for(int x:banned){check(x>=0\
    \ && x<n && x!=start);blocked[x]=1;}\n    std::array<std::set<int>,2> unseen;\n\
    \    for(int i=0;i<n;++i)if(i!=start && !blocked[i])unseen[i%2].insert(unseen[i%2].end(),i);\n\
    \    std::vector<int> d(n,-1),q{start};d[start]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ x=q[i];auto pos=[&](int l){return l+(k-1-(x-l));};\n        int low=pos(std::max(0,x-(k-1))),high=pos(std::min(x,n-k));auto&\
    \ pool=unseen[low%2];\n        for(auto it=pool.lower_bound(low);it!=pool.end()\
    \ && *it<=high;){int y=*it;it=pool.erase(it);d[y]=d[x]+1;q.push_back(y);}\n  \
    \  }\n    return d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RepeatableRoadBitAndFares.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatableRoadBitAndFares.hpp.html\n\
    #line 4 \"daily/algorithm/RepeatableRoadBitAndFares.hpp\"\n#include <numeric>\n\
    #include <optional>\n\nnamespace eez::daily {\nstruct BitAndFareRoad{int u,v;std::uint32_t\
    \ fare;};\nclass RepeatableRoadBitAndFares{\n    std::vector<int> root_;std::vector<std::uint32_t>\
    \ fare_;\npublic:\n    RepeatableRoadBitAndFares(int n,const std::vector<BitAndFareRoad>&\
    \ roads){\n        using namespace transport_detail;check(n>=0);root_.resize(n);std::iota(root_.begin(),root_.end(),0);std::vector<int>\
    \ sz(n,1);\n        auto find=[&](int u){while(root_[u]!=u){root_[u]=root_[root_[u]];u=root_[u];}return\
    \ u;};\n        for(auto [x,y,w]:roads){(void)w;check(x>=0 && x<n && y>=0 && y<n);int\
    \ a=find(x),b=find(y);\n            if(a!=b){if(sz[a]<sz[b])std::swap(a,b);root_[b]=a;sz[a]+=sz[b];}}\n\
    \        for(int i=0;i<n;++i)root_[i]=find(i);\n        fare_.assign(n,std::numeric_limits<std::uint32_t>::max());for(auto\
    \ e:roads)fare_[root_[e.u]]&=e.fare;\n    }\n    std::optional<std::uint32_t>\
    \ query(int a,int b)const{\n        int n=transport_detail::size(root_.size());transport_detail::check(a>=0\
    \ && a<n && b>=0 && b<n);\n        if(a==b)return 0;\n        if(root_[a]!=root_[b])return\
    \ std::nullopt;\n        return fare_[root_[a]];\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/RestrictedCrewUnionRequests.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedCrewUnionRequests.hpp.html\n\
    #line 6 \"daily/algorithm/RestrictedCrewUnionRequests.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::vector<bool> restricted_crew_union_requests(int\
    \ n,const std::vector<std::pair<int,int>>& forbidden,const std::vector<std::pair<int,int>>&\
    \ requests){\n    using namespace transport_detail;check(n>=0);std::vector<int>\
    \ p(n),sz(n,1);std::iota(p.begin(),p.end(),0);std::vector<std::set<int>> block(n);\n\
    \    auto index=[&](int a,int b){check(a>=0 && a<n && b>=0 && b<n);};\n    for(auto[a,b]:forbidden){index(a,b);check(a!=b);block[a].insert(b);block[b].insert(a);}\n\
    \    auto find=[&](int u){while(u!=p[u]){p[u]=p[p[u]];u=p[u];}return u;};std::vector<bool>\
    \ accepted;\n    for(auto[a,b]:requests){index(a,b);a=find(a);b=find(b);bool can=a==b\
    \ || !block[a].contains(b);accepted.push_back(can);if(!can || a==b)continue;\n\
    \        if(sz[a]<sz[b])std::swap(a,b);\n        for(int v:block[b]){block[v].erase(b);block[v].insert(a);block[a].insert(v);}block[b].clear();p[b]=a;sz[a]+=sz[b];\n\
    \    }\n    return accepted;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformRoadClassPathEdits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRoadClassPathEdits.hpp.html\n\
    #line 5 \"daily/algorithm/UniformRoadClassPathEdits.hpp\"\n#include <bit>\n#line\
    \ 7 \"daily/algorithm/UniformRoadClassPathEdits.hpp\"\n\nnamespace eez::daily\
    \ {\nclass UniformRoadClassPathEdits{\n    transport_detail::Tree tree_;std::vector<std::array<int,26>>\
    \ prefix_;std::vector<std::vector<int>> up_;\npublic:\n    UniformRoadClassPathEdits(const\
    \ std::vector<int>& p,const std::vector<int>& label):tree_(p),prefix_(p.size()){\n\
    \        using namespace transport_detail;check(label.size()==p.size() && label[tree_.root]==0);int\
    \ n=tree_.n,L=int(std::bit_width(unsigned(n)));\n        up_.assign(L,std::vector<int>(n));\n\
    \        for(int v:tree_.order){up_[0][v]=v==tree_.root?v:p[v];if(v!=tree_.root){check(label[v]>=1\
    \ && label[v]<=26);prefix_[v]=prefix_[p[v]];++prefix_[v][label[v]-1];}}\n    \
    \    for(int j=1;j<L;++j)for(int i=0;i<n;++i)up_[j][i]=up_[j-1][up_[j-1][i]];\n\
    \    }\n    std::pair<int,int> query(int a,int b)const{\n        int n=tree_.n;transport_detail::check(a>=0\
    \ && a<n && b>=0 && b<n);if(a==b)return {0,0};\n        int x=a,y=b;if(tree_.depth[x]<tree_.depth[y])std::swap(x,y);int\
    \ z=tree_.depth[x]-tree_.depth[y];\n        for(int i=0;z;++i,z/=2)if(z%2)x=up_[i][x];\n\
    \        if(x!=y){for(int j=int(up_.size())-1;j>=0;--j)if(up_[j][x]!=up_[j][y]){x=up_[j][x];y=up_[j][y];}x=up_[0][x];}\n\
    \        int total=0,most=0,color=0;\n        for(int i=0;i<26;++i){int c=(prefix_[a][i]-prefix_[x][i])+(prefix_[b][i]-prefix_[x][i]);total+=c;if(c>most){most=c;color=i+1;}}\n\
    \        return {total-most,color};\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/SummitLevelGoodTreePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SummitLevelGoodTreePaths.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/SummitLevelGoodTreePaths.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t summit_level_good_tree_paths(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& height){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==height.size());auto adj=t.child;for(int\
    \ v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n    std::vector<int> ord(t.n),cnt(t.n);std::iota(ord.begin(),ord.end(),0);std::sort(ord.begin(),ord.end(),[&](int\
    \ a,int b){return height[a]<height[b];});\n    UnionFind uf(t.n);U answer=t.n;\n\
    \    for(int l=0;l<t.n;){int r=l;while(r<t.n && height[ord[r]]==height[ord[l]])++r;\n\
    \        for(int i=l;i<r;++i){int v=ord[i];for(int u:adj[v])if(height[u]<=height[v])uf.merge(u,v);}\n\
    \        for(int i=l;i<r;++i){int a=uf.leader(ord[i]);answer+=cnt[a]++;}\n   \
    \     for(int i=l;i<r;++i)cnt[uf.leader(ord[i])]=0;\n        l=r;\n    }\n   \
    \ return answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SubtreeCoinDecayHarvest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeCoinDecayHarvest.hpp.html\n\
    #line 6 \"daily/algorithm/SubtreeCoinDecayHarvest.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DecayHarvestPlan{std::int64_t points;std::vector<int> halve;};\ninline\
    \ DecayHarvestPlan subtree_coin_decay_harvest(const std::vector<int>& p,const\
    \ std::vector<std::uint32_t>& coins,std::uint32_t fee){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==coins.size());\n    std::vector<std::array<std::int64_t,33>>\
    \ dp(t.n);\n    auto options=[&](int v,int s){auto value=coins[v]>>s;std::int64_t\
    \ paid=std::int64_t(value)-fee,half=value/2;\n        for(int u:t.child[v]){paid+=dp[u][s];half+=dp[u][s+1];}return\
    \ std::pair{paid,half};};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)for(int\
    \ s=0;s<32;++s){auto [paid,half]=options(*it,s);dp[*it][s]=std::max(paid,half);}\n\
    \    DecayHarvestPlan plan{dp[t.root][0],{}};std::vector<int> shift(t.n);\n  \
    \  for(int v:t.order){int s=shift[v];bool halve=true;if(s<32){auto [a,b]=options(v,s);halve=b>a;}\n\
    \        if(halve)plan.halve.push_back(v);\n        for(int u:t.child[v])shift[u]=std::min(32,s+int(halve));}\n\
    \    return plan;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NoncrossingRoadShortcutStream.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingRoadShortcutStream.hpp.html\n\
    #line 6 \"daily/algorithm/NoncrossingRoadShortcutStream.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> noncrossing_road_shortcut_stream(int n,const std::vector<std::pair<int,int>>&\
    \ requests){\n    using namespace transport_detail;check(n>0);auto sorted=requests;for(auto\
    \ [l,r]:sorted)check(l>=0 && l<r && r<n);\n    std::sort(sorted.begin(),sorted.end(),[](auto\
    \ a,auto b){return a.first!=b.first?a.first<b.first:a.second>b.second;});std::vector<int>\
    \ ends;\n    for(auto[l,r]:sorted){while(!ends.empty() && ends.back()<=l)ends.pop_back();check(ends.empty()\
    \ || r<=ends.back());ends.push_back(r);}\n    std::vector<int> next(n),d;for(int\
    \ i=0;i<n;++i)next[i]=(i==n-1?-1:i+1);int dist=n-1;\n    for(auto [l,r]:requests){if(next[l]>=0\
    \ && next[l]<r){int u=next[l];while(u<r){int v=next[u];next[u]=-1;--dist;u=v;}next[l]=r;}d.push_back(dist);}\n\
    \    return d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AsymmetricTreeActivationTimes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricTreeActivationTimes.hpp.html\n\
    #line 4 \"daily/algorithm/AsymmetricTreeActivationTimes.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> asymmetric_tree_activation_times(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& delay){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==delay.size());std::vector<U> down(t.n),second(t.n),up(t.n),finish(t.n);std::vector<int>\
    \ best(t.n,-1);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;for(int u:t.child[v]){\n        U time=delay[u]+down[u];if(time>down[v]){second[v]=down[v];down[v]=time;best[v]=u;}else\
    \ second[v]=std::max(second[v],time);}}\n    for(int v:t.order){finish[v]=std::max(up[v],down[v]);for(int\
    \ u:t.child[v])up[u]=U(delay[v])+std::max(up[v],u==best[v]?second[v]:down[v]);}\n\
    \    return finish;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneTimeCoinsDirectedTour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeCoinsDirectedTour.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/OneTimeCoinsDirectedTour.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t one_time_coins_directed_tour(const\
    \ std::vector<std::uint32_t>& coins,const std::vector<std::pair<int,int>>& arcs){\n\
    \    using namespace transport_detail;int n=size(coins.size());std::vector<std::vector<int>>\
    \ g(n);\n    for(auto[a,b]:arcs){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);}\n\
    \    auto s=strongly_connected_components(g);std::vector<U> value(s.groups.size()),prior(s.groups.size());\n\
    \    for(int v=0;v<n;++v)value[s.id[v]]+=coins[v];\n    U best=0;for(std::size_t\
    \ i=0;i<value.size();++i){U sum=prior[i]+value[i];best=std::max(best,sum);for(int\
    \ j:s.dag[i])prior[j]=std::max(prior[j],sum);}\n    return best;\n}\n} // namespace\
    \ eez::daily\n#line 12 \"tests/sequence_transport/batch2_18.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace std;using namespace eez::daily;using\
    \ V=vector<int>;using P=pair<int,int>;using U=uint64_t;\nint main(){\n    mt19937\
    \ rng(591351);auto rd=[&](int k){return int(rng()%k);};int checks=0;auto ok=[&](bool\
    \ z){++checks;assert(z);};\n    for(int test=0;test<440;++test){\n        int\
    \ n=1+rd(7),all=(1<<n)-1;V p(n,-1),color(n);vector<V> tree(n);vector<int32_t>\
    \ h(n);vector<uint32_t> coins(n),delay(n);\n        for(int v=1;v<n;++v){p[v]=rd(v);tree[v].push_back(p[v]);tree[p[v]].push_back(v);color[v]=1+rd(5);}\n\
    \        for(int i=0;i<n;++i){h[i]=rd(5)-2;coins[i]=rd(37);delay[i]=rd(6);}\n\
    \        UniformRoadClassPathEdits edits(p,color);U good=0;vector<U> spread(n);\n\
    \        for(int s=0;s<n;++s){V prev(n,-2),q{s};prev[s]=-1;for(size_t i=0;i<q.size();++i)for(int\
    \ v:tree[q[i]])if(prev[v]==-2){prev[v]=q[i];q.push_back(v);}\n            for(int\
    \ t=0;t<n;++t){V freq(27);int len=0,mx=h[s];U elapsed=0;for(int v=t;v!=s;v=prev[v]){\n\
    \                    int a=p[v]==prev[v]?v:prev[v];++freq[color[a]];++len;mx=max(mx,int(h[v]));elapsed+=delay[v];}\n\
    \                spread[s]=max(spread[s],elapsed);if(t>=s && h[s]==h[t] && mx==h[t])++good;\n\
    \                auto x=edits.query(s,t);auto it=max_element(freq.begin(),freq.end());ok(x==P{len-*it,int(it-freq.begin())});}}\n\
    \        ok(summit_level_good_tree_paths(p,h)==good);ok(asymmetric_tree_activation_times(p,delay)==spread);\n\
    \        uint32_t fee=rd(16);auto revenue=[&](int mask){int64_t sum=0;for(int\
    \ i=0;i<n;++i){int s=0;for(int a=p[i];a>=0;a=p[a])s+=mask>>a&1;\n            \
    \    sum+=(mask>>i&1)?int64_t((coins[i]>>s)/2):int64_t(coins[i]>>s)-fee;}return\
    \ sum;};\n        int64_t best=0;for(int mask=0;mask<=all;++mask)best=max(best,revenue(mask));auto\
    \ harvest=subtree_coin_decay_harvest(p,coins,fee);int taken=0;\n        for(int\
    \ v:harvest.halve){assert(!(taken>>v&1));taken|=1<<v;}ok(harvest.points==best\
    \ && revenue(taken)==best);\n        vector<ClosureRoad> roads;vector<BitAndFareRoad>fares;vector<P>arcs;vector<V>\
    \ graph(n);V out(n);\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(rd(4)==0){arcs.emplace_back(i,j);out[i]|=1<<j;}\n\
    \            if(i!=j && rd(6)==0){uint32_t w=rd(9);int e=int(roads.size());roads.push_back({i,j,w});fares.push_back({i,j,w});graph[i].push_back(e);graph[j].push_back(e);}}\n\
    \        int cap=rd(14);int closures=0;\n        for(int mask=0;mask<=all;++mask){bool\
    \ valid=true;\n            for(int s=0;s<n && valid;++s)if(mask>>s&1){V d(n,1000);d[s]=0;\n\
    \                for(int iter=0;iter<n;++iter)for(auto[a,b,w]:roads)if((mask>>a&1)\
    \ && (mask>>b&1)){d[a]=min(d[a],d[b]+int(w));d[b]=min(d[b],d[a]+int(w));}\n  \
    \              for(int t=0;t<n;++t)if((mask>>t&1) && d[t]>cap)valid=false;}\n\
    \            closures+=valid;}\n        ok(diameter_safe_station_closures(n,roads,cap)==unsigned(closures));\n\
    \        RepeatableRoadBitAndFares idx(n,fares);for(int s=0;s<n;++s){vector<V>vis(n,V(16));vector<P>\
    \ q{{s,15}};vis[s][15]=1;\n            for(size_t j=0;j<q.size();++j){auto[u,z]=q[j];for(int\
    \ i:graph[u]){auto [a,b,w]=roads[i];int v=a==u?b:a,nz=z&int(w);if(!vis[v][nz]){vis[v][nz]=1;q.emplace_back(v,nz);}}}\n\
    \            for(int b=0;b<n;++b){optional<uint32_t> ans;if(b==s)ans=0;else for(int\
    \ j=0;j<16;++j)if(vis[b][j]){ans=j;break;}ok(idx.query(s,b)==ans);}\n        }\n\
    \        U best_coins=0;vector<V> vis(n,V(1<<n));vector<P> walk;for(int i=0;i<n;++i){vis[i][1<<i]=1;walk.emplace_back(i,1<<i);}\n\
    \        for(size_t j=0;j<walk.size();++j){auto[a,mask]=walk[j];U total=0;for(int\
    \ i=0;i<n;++i)if(mask>>i&1)total+=coins[i];best_coins=max(best_coins,total);\n\
    \            for(int b=0;b<n;++b)if(out[a]>>b&1){int next=mask|(1<<b);if(!vis[b][next]){vis[b][next]=1;walk.emplace_back(b,next);}}}\n\
    \        ok(one_time_coins_directed_tour(coins,arcs)==best_coins);\n        int\
    \ k=1+rd(n),s=rd(n);V ban,blocked(n),d(n,-1),queue{s};\n        for(int i=0;i<n;++i)if(i!=s\
    \ && rd(3)==0){ban.push_back(i);blocked[i]=1;}\n        d[s]=0;for(size_t it=0;it<queue.size();++it){int\
    \ at=queue[it];for(int l=0;l+k<=n;++l){V a(n);a[at]=1;reverse(a.begin()+l,a.begin()+l+k);int\
    \ next=int(find(a.begin(),a.end(),1)-a.begin());\n                if(!blocked[next]\
    \ && d[next]<0){d[next]=d[at]+1;queue.push_back(next);}}}\n        ok(banned_position_reversal_token(n,s,k,ban)==d);\n\
    \        vector<P> forbidden,req;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(rd(5)==0)forbidden.emplace_back(i,j);\n\
    \        V group(n);iota(group.begin(),group.end(),0);vector<bool> accept;\n \
    \       for(int i=0;i<12;++i){int u=rd(n),v=rd(n);req.emplace_back(u,v);V proposed=group;for(int&g:proposed)if(g==group[v])g=group[u];\n\
    \            bool valid=true;for(auto[a,b]:forbidden)if(proposed[a]==proposed[b])valid=false;accept.push_back(valid);if(valid)group=proposed;}\n\
    \        ok(restricted_crew_union_requests(n,forbidden,req)==accept);\n      \
    \  V shortest;vector<P>shortcuts;bool crosses=false;int m=rd(12);\n        if(n>=2)for(int\
    \ t=0;t<m;++t){int a=rd(n-1),b=a+1+rd(n-1-a);for(auto[x,y]:shortcuts)if((x<a &&\
    \ a<y && y<b)||(a<x && x<b && b<y))crosses=true;\n            shortcuts.emplace_back(a,b);V\
    \ dis(n,n);dis[0]=0;for(int u=0;u<n;++u){if(u+1<n)dis[u+1]=min(dis[u+1],dis[u]+1);for(auto[x,y]:shortcuts)if(x==u)dis[y]=min(dis[y],dis[u]+1);}shortest.push_back(dis[n-1]);}\n\
    \        try{auto ans=noncrossing_road_shortcut_stream(n,shortcuts);ok(!crosses\
    \ && ans==shortest);}catch(const invalid_argument&){ok(crosses);}\n    }\n   \
    \ cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/DiameterSafeStationClosures.hpp\"\n#include \"\
    daily/algorithm/BannedPositionReversalToken.hpp\"\n#include \"daily/algorithm/RepeatableRoadBitAndFares.hpp\"\
    \n#include \"daily/algorithm/RestrictedCrewUnionRequests.hpp\"\n#include \"daily/algorithm/UniformRoadClassPathEdits.hpp\"\
    \n#include \"daily/algorithm/SummitLevelGoodTreePaths.hpp\"\n#include \"daily/algorithm/SubtreeCoinDecayHarvest.hpp\"\
    \n#include \"daily/algorithm/NoncrossingRoadShortcutStream.hpp\"\n#include \"\
    daily/algorithm/AsymmetricTreeActivationTimes.hpp\"\n#include \"daily/algorithm/OneTimeCoinsDirectedTour.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;using\
    \ U=uint64_t;\nint main(){\n    mt19937 rng(591351);auto rd=[&](int k){return\
    \ int(rng()%k);};int checks=0;auto ok=[&](bool z){++checks;assert(z);};\n    for(int\
    \ test=0;test<440;++test){\n        int n=1+rd(7),all=(1<<n)-1;V p(n,-1),color(n);vector<V>\
    \ tree(n);vector<int32_t> h(n);vector<uint32_t> coins(n),delay(n);\n        for(int\
    \ v=1;v<n;++v){p[v]=rd(v);tree[v].push_back(p[v]);tree[p[v]].push_back(v);color[v]=1+rd(5);}\n\
    \        for(int i=0;i<n;++i){h[i]=rd(5)-2;coins[i]=rd(37);delay[i]=rd(6);}\n\
    \        UniformRoadClassPathEdits edits(p,color);U good=0;vector<U> spread(n);\n\
    \        for(int s=0;s<n;++s){V prev(n,-2),q{s};prev[s]=-1;for(size_t i=0;i<q.size();++i)for(int\
    \ v:tree[q[i]])if(prev[v]==-2){prev[v]=q[i];q.push_back(v);}\n            for(int\
    \ t=0;t<n;++t){V freq(27);int len=0,mx=h[s];U elapsed=0;for(int v=t;v!=s;v=prev[v]){\n\
    \                    int a=p[v]==prev[v]?v:prev[v];++freq[color[a]];++len;mx=max(mx,int(h[v]));elapsed+=delay[v];}\n\
    \                spread[s]=max(spread[s],elapsed);if(t>=s && h[s]==h[t] && mx==h[t])++good;\n\
    \                auto x=edits.query(s,t);auto it=max_element(freq.begin(),freq.end());ok(x==P{len-*it,int(it-freq.begin())});}}\n\
    \        ok(summit_level_good_tree_paths(p,h)==good);ok(asymmetric_tree_activation_times(p,delay)==spread);\n\
    \        uint32_t fee=rd(16);auto revenue=[&](int mask){int64_t sum=0;for(int\
    \ i=0;i<n;++i){int s=0;for(int a=p[i];a>=0;a=p[a])s+=mask>>a&1;\n            \
    \    sum+=(mask>>i&1)?int64_t((coins[i]>>s)/2):int64_t(coins[i]>>s)-fee;}return\
    \ sum;};\n        int64_t best=0;for(int mask=0;mask<=all;++mask)best=max(best,revenue(mask));auto\
    \ harvest=subtree_coin_decay_harvest(p,coins,fee);int taken=0;\n        for(int\
    \ v:harvest.halve){assert(!(taken>>v&1));taken|=1<<v;}ok(harvest.points==best\
    \ && revenue(taken)==best);\n        vector<ClosureRoad> roads;vector<BitAndFareRoad>fares;vector<P>arcs;vector<V>\
    \ graph(n);V out(n);\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j){if(rd(4)==0){arcs.emplace_back(i,j);out[i]|=1<<j;}\n\
    \            if(i!=j && rd(6)==0){uint32_t w=rd(9);int e=int(roads.size());roads.push_back({i,j,w});fares.push_back({i,j,w});graph[i].push_back(e);graph[j].push_back(e);}}\n\
    \        int cap=rd(14);int closures=0;\n        for(int mask=0;mask<=all;++mask){bool\
    \ valid=true;\n            for(int s=0;s<n && valid;++s)if(mask>>s&1){V d(n,1000);d[s]=0;\n\
    \                for(int iter=0;iter<n;++iter)for(auto[a,b,w]:roads)if((mask>>a&1)\
    \ && (mask>>b&1)){d[a]=min(d[a],d[b]+int(w));d[b]=min(d[b],d[a]+int(w));}\n  \
    \              for(int t=0;t<n;++t)if((mask>>t&1) && d[t]>cap)valid=false;}\n\
    \            closures+=valid;}\n        ok(diameter_safe_station_closures(n,roads,cap)==unsigned(closures));\n\
    \        RepeatableRoadBitAndFares idx(n,fares);for(int s=0;s<n;++s){vector<V>vis(n,V(16));vector<P>\
    \ q{{s,15}};vis[s][15]=1;\n            for(size_t j=0;j<q.size();++j){auto[u,z]=q[j];for(int\
    \ i:graph[u]){auto [a,b,w]=roads[i];int v=a==u?b:a,nz=z&int(w);if(!vis[v][nz]){vis[v][nz]=1;q.emplace_back(v,nz);}}}\n\
    \            for(int b=0;b<n;++b){optional<uint32_t> ans;if(b==s)ans=0;else for(int\
    \ j=0;j<16;++j)if(vis[b][j]){ans=j;break;}ok(idx.query(s,b)==ans);}\n        }\n\
    \        U best_coins=0;vector<V> vis(n,V(1<<n));vector<P> walk;for(int i=0;i<n;++i){vis[i][1<<i]=1;walk.emplace_back(i,1<<i);}\n\
    \        for(size_t j=0;j<walk.size();++j){auto[a,mask]=walk[j];U total=0;for(int\
    \ i=0;i<n;++i)if(mask>>i&1)total+=coins[i];best_coins=max(best_coins,total);\n\
    \            for(int b=0;b<n;++b)if(out[a]>>b&1){int next=mask|(1<<b);if(!vis[b][next]){vis[b][next]=1;walk.emplace_back(b,next);}}}\n\
    \        ok(one_time_coins_directed_tour(coins,arcs)==best_coins);\n        int\
    \ k=1+rd(n),s=rd(n);V ban,blocked(n),d(n,-1),queue{s};\n        for(int i=0;i<n;++i)if(i!=s\
    \ && rd(3)==0){ban.push_back(i);blocked[i]=1;}\n        d[s]=0;for(size_t it=0;it<queue.size();++it){int\
    \ at=queue[it];for(int l=0;l+k<=n;++l){V a(n);a[at]=1;reverse(a.begin()+l,a.begin()+l+k);int\
    \ next=int(find(a.begin(),a.end(),1)-a.begin());\n                if(!blocked[next]\
    \ && d[next]<0){d[next]=d[at]+1;queue.push_back(next);}}}\n        ok(banned_position_reversal_token(n,s,k,ban)==d);\n\
    \        vector<P> forbidden,req;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(rd(5)==0)forbidden.emplace_back(i,j);\n\
    \        V group(n);iota(group.begin(),group.end(),0);vector<bool> accept;\n \
    \       for(int i=0;i<12;++i){int u=rd(n),v=rd(n);req.emplace_back(u,v);V proposed=group;for(int&g:proposed)if(g==group[v])g=group[u];\n\
    \            bool valid=true;for(auto[a,b]:forbidden)if(proposed[a]==proposed[b])valid=false;accept.push_back(valid);if(valid)group=proposed;}\n\
    \        ok(restricted_crew_union_requests(n,forbidden,req)==accept);\n      \
    \  V shortest;vector<P>shortcuts;bool crosses=false;int m=rd(12);\n        if(n>=2)for(int\
    \ t=0;t<m;++t){int a=rd(n-1),b=a+1+rd(n-1-a);for(auto[x,y]:shortcuts)if((x<a &&\
    \ a<y && y<b)||(a<x && x<b && b<y))crosses=true;\n            shortcuts.emplace_back(a,b);V\
    \ dis(n,n);dis[0]=0;for(int u=0;u<n;++u){if(u+1<n)dis[u+1]=min(dis[u+1],dis[u]+1);for(auto[x,y]:shortcuts)if(x==u)dis[y]=min(dis[y],dis[u]+1);}shortest.push_back(dis[n-1]);}\n\
    \        try{auto ans=noncrossing_road_shortcut_stream(n,shortcuts);ok(!crosses\
    \ && ans==shortest);}catch(const invalid_argument&){ok(crosses);}\n    }\n   \
    \ cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DiameterSafeStationClosures.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/BannedPositionReversalToken.hpp
  - daily/algorithm/RepeatableRoadBitAndFares.hpp
  - daily/algorithm/RestrictedCrewUnionRequests.hpp
  - daily/algorithm/UniformRoadClassPathEdits.hpp
  - daily/algorithm/SummitLevelGoodTreePaths.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/SubtreeCoinDecayHarvest.hpp
  - daily/algorithm/NoncrossingRoadShortcutStream.hpp
  - daily/algorithm/AsymmetricTreeActivationTimes.hpp
  - daily/algorithm/OneTimeCoinsDirectedTour.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_18.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_18.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_18.cpp
- /library/tests/sequence_transport/batch2_18.cpp.html
title: tests/sequence_transport/batch2_18.cpp
---

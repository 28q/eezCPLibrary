---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularOneTimePrizeWalk.hpp
    title: "\u5186\u5468\u4E0A\u306E\u4E00\u5EA6\u9650\u308A\u306E\u9802\u70B9\u5831\
      \u916C\u2212\u79FB\u52D5\u8DDD\u96E2\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/CyclicSuccessorWalkPrize.hpp
    title: "\u9806\u5217\u306E\u5F8C\u7D9A\u9077\u79FB\u306E\u6307\u5B9A\u6B69\u6570\
      \u4EE5\u5185\u3067\u306E\u6700\u5927\u7D2F\u7A4D\u91CD\u307F"
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenRoadJourneyCounts.hpp
    title: "\u81EA\u5DF1\u30EB\u30FC\u30D7\u30FB\u6307\u5B9A\u8FBA\u3092\u9664\u3044\
      \u305F\u5B8C\u5168\u30B0\u30E9\u30D5\u306E K \u6B69\u306E\u6B69\u9053\u6570"
  - icon: ':warning:'
    path: daily/algorithm/InheritedSwingReach.hpp
    title: "\u524D\u56DE\u306E\u4F4D\u7F6E\u5DEE\u3067\u6B21\u9077\u79FB\u5E45\u304C\
      \u5236\u7D04\u3055\u308C\u308B\u4E00\u6B21\u5143\u5230\u9054\u6027"
  - icon: ':warning:'
    path: daily/algorithm/LastCircularStationVisitors.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u7B49\u901F\u79FB\u52D5\u3067\u5404\u70B9\u306E\
      \u6700\u7D42\u8A2A\u554F\u8005\u3068\u306A\u308B\u4F4D\u7F6E\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/LeafJoinedStarDepots.hpp
    title: "\u6728\u306E\u9802\u70B9\u7D20\u306A\u661F\u30B0\u30E9\u30D5\u5206\u5272\
      \u3068\u7570\u306A\u308B\u661F\u306E\u8449\u9593\u63A5\u7D9A\u5236\u7D04"
  - icon: ':warning:'
    path: daily/algorithm/LineShortcutDistanceHistogram.hpp
    title: "\u30D1\u30B9\u30B0\u30E9\u30D5\u306B\u4E00\u8FBA\u8FFD\u52A0\u5F8C\u306E\
      \u5168\u9802\u70B9\u5BFE\u8DDD\u96E2\u5206\u5E03"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeLeafTreeRegions.hpp
    title: "\u5168\u8449\u306E\u30E9\u30D9\u30EB\u304C\u4E00\u81F4\u3059\u308B\u6728\
      \u306E\u9023\u7D50\u8A98\u5C0E\u90E8\u5206\u6728\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TwoDepotTimetableStocks.hpp
    title: "\u4E8C\u9802\u70B9\u9593\u306E\u6642\u523B\u4ED8\u304D\u79FB\u52D5\u3068\
      \u518D\u4F7F\u7528\u53EF\u80FD\u6642\u523B\u4ED8\u304D\u6700\u5C11\u521D\u671F\
      \u8CC7\u6E90\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UniqueFarthestRoadNetworks.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u304C\u552F\u4E00\u306E\u6700\u9060\u70B9\u3068\
      \u306A\u308B\u9023\u7D50\u7121\u5411\u30B0\u30E9\u30D5\u6570"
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
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':warning:'
    path: daily/tree/VirtualForest.hpp
    title: "\u4EEE\u60F3\u68EE\u3068\u5411\u304D\u4ED8\u304D\u7D4C\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CircularOneTimePrizeWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularOneTimePrizeWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CircularOneTimePrizeWalk.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct CircularOneTimePrizeWalk\
    \ {\n    using I=std::int64_t; using Stop=std::pair<I,std::uint32_t>;\n    static\
    \ I solve(I circumference,std::span<const Stop> stops){\n        using namespace\
    \ transport_detail;const int n=size(stops.size());check(circumference>0&&circumference<=std::numeric_limits<I>::max()/2);\n\
    \        I prev=0;for(auto[x,v]:stops){(void)v;check(prev<x&&x<circumference);prev=x;}\n\
    \        I best=0;for(bool rev:{false,true}){auto at=[&](int i){auto[x,v]=stops[rev?n-1-i:i];return\
    \ Stop{rev?circumference-x:x,v};};\n            std::vector<I> other(stops.size()+1);I\
    \ total=0;\n            for(int i=n;i-->0;){auto[x,v]=at(i);total+=v;other[i]=std::max(other[i+1],total-(circumference-x));}\n\
    \            best=std::max(best,other[0]);total=0;\n            for(int i=0;i<n;++i){auto[x,v]=at(i);total+=v;best=std::max(best,total-2*x+other[i+1]);}\n\
    \        }\n        return best;\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/LineShortcutDistanceHistogram.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineShortcutDistanceHistogram.hpp.html\n\
    #line 4 \"daily/algorithm/LineShortcutDistanceHistogram.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LineShortcutDistanceHistogram {\n    using I=std::int64_t;\n    static\
    \ std::vector<I> solve(int n,int x,int y){\n        using transport_detail::check;check(n>0&&x>=0&&y>=0&&x<n&&y<n);if(x>y)std::swap(x,y);\n\
    \        std::vector<I> out(n),delta(std::size_t(n)+1);if(y-x<=1){for(int d=1;d<n;++d)out[d]=n-d;return\
    \ out;}\n        const int a=x,b=n-1-y,c=y-x+1;\n        for(int d=1;d<n;++d){out[d]=I(std::max(0,a-d))+std::max(0,b-d);\n\
    \            if(d<=(c-1)/2)out[d]+=c;else if(c%2==0&&d==c/2)out[d]+=c/2;}\n  \
    \      auto add=[&](int l,int r,I k){if(l<=r){delta[l]+=k;delta[std::size_t(r)+1]-=k;}};\n\
    \        for(int len:{a,b})for(int i=1;i<=len;++i){add(i,i,1);add(i+1,i+(c-1)/2,2);if(c%2==0)add(i+c/2,i+c/2,1);}\n\
    \        if(b)for(int i=1;i<=a;++i)add(i+2,i+b+1,1);\n        I s=0;for(int i=1;i<n;++i){s+=delta[i];out[i]+=s;}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicSuccessorWalkPrize.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicSuccessorWalkPrize.hpp.html\n\
    #line 4 \"daily/algorithm/CyclicSuccessorWalkPrize.hpp\"\n#include <deque>\n\n\
    namespace eez::daily {\nstruct CyclicSuccessorWalkPrize {\n    using I=std::int64_t;\n\
    \    static I solve(std::span<const int> p,std::span<const std::int32_t> value,std::uint32_t\
    \ k){\n        using namespace transport_detail;int n=size(p.size());check(n>0&&p.size()==value.size()&&k>0);\n\
    \        std::vector<int> cnt(n);for(int v:p){check(v>=0&&v<n&&cnt[v]==0);cnt[v]=1;}\n\
    \        std::vector<bool> seen(n);I ans=std::numeric_limits<I>::min();\n    \
    \    for(int s=0;s<n;++s)if(!seen[s]){std::vector<I> a;I sum=0;for(int v=s;!seen[v];v=p[v]){seen[v]=true;a.push_back(value[v]);sum+=value[v];}\n\
    \            const auto l=a.size();std::vector<I> pre(l*2+1);for(std::size_t i=0;i<l*2;++i)pre[i+1]=pre[i]+a[i%l];\n\
    \            auto best=[&](std::size_t cap){I res=std::numeric_limits<I>::min();std::deque<std::size_t>\
    \ q;\n                for(std::size_t j=1;j<l+cap;++j){auto i=j-1;if(i<l){while(!q.empty()&&pre[q.back()]>=pre[i])q.pop_back();q.push_back(i);}\n\
    \                    while(!q.empty()&&q.front()+cap<j)q.pop_front();\n      \
    \              if(!q.empty())res=std::max(res,pre[j]-pre[q.front()]);}\n     \
    \   return res;};\n            auto q=I(k/l);auto r=k%l;if(q==0||sum<=0){ans=std::max(ans,best(std::min<std::size_t>(k,l)));continue;}\n\
    \            auto tail=r?std::max<I>(0,best(r)):0;ans=std::max({ans,q*sum+tail,(q-1)*sum+best(l)});\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/ForbiddenRoadJourneyCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenRoadJourneyCounts.hpp.html\n\
    #line 5 \"daily/algorithm/ForbiddenRoadJourneyCounts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ForbiddenRoadJourneyCounts {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> solve(int n,std::span<const Edge> forbidden,int source,int\
    \ k,int mod=998244353){\n        using transport_detail::check;check(n>0&&0<=source&&source<n&&k>=0&&mod>0);std::vector<Edge>\
    \ e;\n        for(auto[a,b]:forbidden){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);if(a>b)std::swap(a,b);e.emplace_back(a,b);}\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());\n\
    \        std::vector<int> dp(n),t(n);dp[source]=1%mod;\n        auto sub=[&](int\
    \ a,int b){return a>=b?a-b:mod-(b-a);};\n        for(int j=0;j<k;++j){std::int64_t\
    \ sum=0;for(int v:dp)sum+=v;int x=int(sum%mod);\n            for(int i=0;i<n;++i)t[i]=sub(x,dp[i]);\n\
    \            for(auto[a,b]:e){t[a]=sub(t[a],dp[b]);t[b]=sub(t[b],dp[a]);}dp.swap(t);\n\
    \        }\n        return dp;\n    }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/LeafJoinedStarDepots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafJoinedStarDepots.hpp.html\n\
    #line 4 \"daily/algorithm/LeafJoinedStarDepots.hpp\"\n#include <optional>\n\n\
    namespace eez::daily {\nstruct LeafJoinedStarDepots {\n    struct Plan{std::vector<int>\
    \ centers,owner;};\n    static std::optional<Plan> solve(std::span<const int>\
    \ p){\n        transport_detail::Tree t(p);int n=t.n;if(n<3)return {};\n     \
    \   std::vector<std::vector<int>> g=t.child;for(int i=0;i<n;++i)if(p[i]>=0)g[i].push_back(p[i]);\n\
    \        int leaf=0;while(g[leaf].size()!=1)++leaf;std::vector<int>d(n,-1),q{leaf};d[leaf]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \        Plan a{{},std::vector<int>(n,-1)};for(int i=0;i<n;++i)if(d[i]%3==1){if(g[i].size()<2)return\
    \ {};a.centers.push_back(i);a.owner[i]=i;}\n        for(int i=0;i<n;++i)if(d[i]%3!=1){if(g[i].size()>2)return\
    \ {};\n            for(int v:g[i])if(d[v]%3==1){if(a.owner[i]>=0)return {};a.owner[i]=v;}\n\
    \            if(a.owner[i]<0)return {};\n        }\n        return a;\n    }\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniqueFarthestRoadNetworks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFarthestRoadNetworks.hpp.html\n\
    #line 4 \"daily/algorithm/UniqueFarthestRoadNetworks.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UniqueFarthestRoadNetworks {\n    static int count(int n,int mod){\n\
    \        using I=std::int64_t;transport_detail::check(n>=2&&mod>0);const std::size_t\
    \ len=std::size_t(n)+1;\n        std::vector<std::vector<int>> choose(len,std::vector<int>(len)),joins=choose,dp=choose;\n\
    \        std::vector<int> p2(len),inside(len);choose[0][0]=inside[0]=p2[0]=1%mod;\n\
    \        for(int i=1;i<n;++i){p2[i]=int(2LL*p2[i-1]%mod);inside[i]=int(I(inside[i-1])*p2[i-1]%mod);\n\
    \            choose[i][0]=choose[i][i]=1%mod;for(int j=1;j<i;++j)choose[i][j]=int((I(choose[i-1][j])+choose[i-1][j-1])%mod);\n\
    \            int b=p2[i]?p2[i]-1:mod-1;joins[i][0]=1%mod;for(int j=1;j<n;++j)joins[i][j]=int(I(joins[i][j-1])*b%mod);}\n\
    \        dp[1][1]=1%mod;for(int used=1;used<n-1;++used)for(int prev=1;prev<=used;++prev)if(dp[used][prev]){\n\
    \            int remain=n-1-used;for(int j=1;j<=remain;++j){I ways=I(dp[used][prev])*choose[remain][j]%mod;\n\
    \                ways=ways*inside[j]%mod*joins[prev][j]%mod;dp[used+j][j]=int((dp[used+j][j]+ways)%mod);}}\n\
    \        I ans=0;for(int p=1;p<n;++p)ans=(ans+I(dp[n-1][p])*joins[p][1])%mod;return\
    \ int(ans);\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonochromeLeafTreeRegions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeLeafTreeRegions.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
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
    \ eez::daily::transport_detail\n#line 2 \"daily/tree/VirtualForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/VirtualForest.hpp.html\n\
    #line 4 \"daily/tree/VirtualForest.hpp\"\n#include <cstddef>\n#line 7 \"daily/tree/VirtualForest.hpp\"\
    \n#include <tuple>\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass HeavyLightDecomposition {\npublic:\n    struct Segment\
    \ { int l,r; bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 11 \"daily/tree/VirtualForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VirtualForest {\n    std::vector<int> vertices,parent,terminal_index,order;\n\
    \n    template<class Emit>\n    void for_each_edge(Emit emit) const {\n      \
    \  for(int child:order)\n            if(const int p=parent[child];p>=0)\n    \
    \            emit(p,child,vertices[p],vertices[child]);\n    }\n};\n\n// The oracle\
    \ uses one preorder and subtree end convention per component.\ntemplate<class\
    \ Component,class Preorder,class SubtreeEnd,class LCA>\nVirtualForest make_virtual_forest(int\
    \ n,std::span<const int> terminals,\n                                  std::span<const\
    \ int> anchors,\n                                  Component component,Preorder\
    \ preorder,SubtreeEnd subtree_end,LCA lca) {\n    if(n<0)throw std::invalid_argument(\"\
    negative virtual forest size\");\n    using Key=std::tuple<int,int,int>; // component,\
    \ preorder, original vertex\n    const auto key=[&](int v) ->Key{\n        if(v<0\
    \ || v>=n)throw std::out_of_range(\"virtual forest vertex\");\n        return\
    \ {component(v),preorder(v),v};\n    };\n    std::vector<Key> nodes,roots;\n \
    \   roots.reserve(anchors.size());\n    for(int v:anchors)roots.push_back(key(v));\n\
    \    const auto unique_sort=[](auto& a){\n        std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    };\n    unique_sort(roots);\n    for(std::size_t i=1;i<roots.size();++i)\n\
    \        if(std::get<0>(roots[i-1])==std::get<0>(roots[i]))\n            throw\
    \ std::invalid_argument(\"multiple reroot anchors in one component\");\n    if(terminals.size()>nodes.max_size()-roots.size())\n\
    \        throw std::length_error(\"too many virtual terminals\");\n    nodes.reserve(terminals.size()+roots.size());\n\
    \    for(int v:terminals)nodes.push_back(key(v));\n    nodes.insert(nodes.end(),roots.begin(),roots.end());\n\
    \    unique_sort(nodes);\n    const auto count=nodes.size();\n    for(std::size_t\
    \ i=1;i<count;++i){\n        const auto [p,pi,u]=nodes[i-1];\n        const auto\
    \ [q,qi,v]=nodes[i];\n        if(p==q) {\n            const auto a=key(lca(u,v));\n\
    \            if(std::get<0>(a)!=p) throw std::invalid_argument(\"invalid virtual\
    \ forest LCA\");\n            nodes.push_back(a);\n        }\n    }\n    unique_sort(nodes);\n\
    \    VirtualForest out;\n    out.vertices.reserve(nodes.size());out.parent.reserve(nodes.size());out.order.reserve(nodes.size());\n\
    \    std::vector<int> stack;\n    std::size_t anchor=0;\n    for(std::size_t l=0;l<nodes.size();){\n\
    \        const auto group=std::get<0>(nodes[l]);\n        const bool reroot=anchor<roots.size()\
    \ && std::get<0>(roots[anchor])==group;\n        std::size_t r=l;\n        stack.clear();\n\
    \        while(r<nodes.size() && std::get<0>(nodes[r])==group){\n            const\
    \ auto [c,pos,v]=nodes[r];\n            while(!stack.empty() && subtree_end(out.vertices[stack.back()])<=pos)stack.pop_back();\n\
    \            out.vertices.push_back(v);\n            out.parent.push_back(stack.empty()?-1:stack.back());\n\
    \            stack.push_back(int(r++));\n        }\n        if(!reroot) {\n  \
    \          for(auto i=l;i<r;++i)out.order.push_back(int(i));\n        }else{\n\
    \            const int root=int(std::lower_bound(nodes.begin()+l,nodes.begin()+r,roots[anchor++])-nodes.begin());\n\
    \            // Reverse just the original root-to-anchor path, then traverse.\n\
    \            int previous=-1;\n            for(int v=root;v>=0;){\n          \
    \      const int next=out.parent[v];out.parent[v]=previous;previous=v;v=next;\n\
    \            }\n            std::vector<std::vector<int>> children(r-l);\n   \
    \         for(auto i=l;i<r;++i)if(out.parent[i]>=0)children[out.parent[i]-l].push_back(int(i));\n\
    \            stack.clear();stack.push_back(root);\n            while(!stack.empty()){\n\
    \                const int x=stack.back();stack.pop_back();out.order.push_back(x);\n\
    \                for(auto i=children[x-l].rbegin();i!=children[x-l].rend();++i)stack.push_back(*i);\n\
    \            }\n        }\n        l=r;\n    }\n    out.terminal_index.reserve(terminals.size());\n\
    \    for(int v:terminals)\n        out.terminal_index.push_back(int(std::lower_bound(nodes.begin(),nodes.end(),key(v))-nodes.begin()));\n\
    \    return out;\n}\n\ninline VirtualForest make_virtual_forest(const HeavyLightDecomposition&\
    \ hld,\n                                         std::span<const int> terminals,\n\
    \                                         std::span<const int> anchors={}) {\n\
    \    return make_virtual_forest(hld.size(),terminals,anchors,[](int){return 0;},\n\
    \        [&](int v){return hld.position(v);},[&](int v){return hld.subtree(v).second;},\n\
    \        [&](int u,int v){return hld.lca(u,v);});\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/algorithm/MonochromeLeafTreeRegions.hpp\"\n#include <map>\n\n\
    namespace eez::daily {\nstruct MonochromeLeafTreeRegions {\n    static int count(std::span<const\
    \ int> p,std::span<const int> color,int mod=998244353){\n        using namespace\
    \ transport_detail;RootIndex t(p);check(color.size()==p.size()&&mod>0);\n    \
    \    std::map<int,std::vector<int>> groups;for(int i=0;i<t.tree.n;++i)groups[color[i]].push_back(i);\n\
    \        std::int64_t ans=0;for(const auto &[c,marked]:groups){auto v=make_virtual_forest(t.tree.n,marked,{},[](int){return\
    \ 0;},\n                [&](int u){return t.po.first[u];},[&](int u){return t.po.past[u];},[&](int\
    \ a,int b){return t.lca(a,b);});\n            std::vector<std::int64_t> prod(v.vertices.size(),1%mod),single(v.vertices.size());\n\
    \            for(auto it=v.order.rbegin();it!=v.order.rend();++it){int x=*it,par=v.parent[x];bool\
    \ hit=color[v.vertices[x]]==c;\n                auto open=(prod[x]+mod-(hit?0:1))%mod;\n\
    \                auto complete=hit?prod[x]:(open+mod-single[x])%mod;ans=(ans+complete)%mod;\n\
    \                if(par>=0){prod[par]=prod[par]*(1+open)%mod;single[par]=(single[par]+open)%mod;}}}\n\
    \        return int(ans);\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/InheritedSwingReach.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/InheritedSwingReach.hpp.html\n\
    #line 6 \"daily/algorithm/InheritedSwingReach.hpp\"\n\nnamespace eez::daily {\n\
    struct InheritedSwingReach {\n    using U=std::uint64_t;using Support=std::pair<U,U>;\n\
    \    static bool reaches(std::span<const Support> a,U goal){\n        using transport_detail::check;check(!a.empty()&&a[0].second>=a[0].first);\n\
    \        U prev=0;for(auto[x,l]:a){check(x>prev&&l>0&&x<goal);prev=x;}\n     \
    \   std::deque<Support> q;for(std::size_t i=0;i<a.size();++i){auto[x,l]=a[i];U\
    \ reach=x;\n            if(i){while(!q.empty()&&x-q.front().first>q.front().second)q.pop_front();if(q.empty())return\
    \ false;\n                reach=std::min(l,x-q.front().first);}\n            if(goal-x<=reach)return\
    \ true;\n            q.emplace_back(x,reach);\n        }\n        return false;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoDepotTimetableStocks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDepotTimetableStocks.hpp.html\n\
    #line 6 \"daily/algorithm/TwoDepotTimetableStocks.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoDepotTimetableStocks {\n    struct Trip{int from;std::uint32_t\
    \ depart,arrive;};\n    static std::array<int,2> minimum(std::span<const Trip>\
    \ trips,std::uint32_t turnaround){\n        using namespace transport_detail;(void)size(trips.size());std::array<std::vector<std::pair<U,int>>,2>\
    \ events;\n        for(auto[from,d,a]:trips){check((from==0||from==1)&&a>d);events[from].emplace_back(d,1);events[1-from].emplace_back(U(a)+turnaround,-1);}\n\
    \        std::array<int,2> ans{};for(int s=0;s<2;++s){auto&e=events[s];std::sort(e.begin(),e.end());int\
    \ need=0;\n            for(auto [tm,k]:e){(void)tm;need+=k;ans[s]=std::max(ans[s],need);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LastCircularStationVisitors.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastCircularStationVisitors.hpp.html\n\
    #line 5 \"daily/algorithm/LastCircularStationVisitors.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LastCircularStationVisitors {\n    struct Guest{int start;bool clockwise;};\n\
    \    static std::vector<int> count(int n,std::span<const Guest> guests,std::uint64_t\
    \ steps){\n        using namespace transport_detail;check(n>0);using I=std::int64_t;I\
    \ offset=I(steps%std::uint64_t(n));\n        std::array<std::vector<int>,2> points{std::vector<int>(n,-1),std::vector<int>(n,-1)},credit{std::vector<int>(n),std::vector<int>(n)};\n\
    \        std::vector<int> end;end.reserve(guests.size());for(auto [s,c]:guests){check(s>=0&&s<n);int\
    \ e=int((s+(c?offset:-offset)+n)%n);\n            points[c][e]=e;end.push_back(e);}\n\
    \        for(int dir=0;dir<2;++dir){int seen=-1;auto&p=points[dir];for(int pass=0;pass<2;++pass)\n\
    \            for(int j=0;j<n;++j){int i=dir?n-1-j:j;if(p[i]==i)seen=i;if(pass)p[i]=seen;}}\n\
    \        for(int x=0;x<n;++x){std::array<I,2> dist{n,n};for(int dir=0;dir<2;++dir){int\
    \ e=points[dir][x];\n                if(e>=0)dist[dir]=(I(n)+(dir?I(e)-x:I(x)-e))%n;}\n\
    \            for(int d=0;d<2;++d)if(dist[d]<n&&U(dist[d])<=steps&&dist[d]<=dist[1-d])++credit[d][points[d][x]];}\n\
    \        std::vector<int> ans;ans.reserve(end.size());for(std::size_t i=0;i<end.size();++i)ans.push_back(credit[guests[i].clockwise][end[i]]);return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n#line 12 \"tests/sequence_transport/batch2_30.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <queue>\n\
    #include <random>\n#include <set>\n#line 19 \"tests/sequence_transport/batch2_30.cpp\"\
    \nusing namespace std;using namespace eez::daily;using G=vector<vector<int>>;using\
    \ E=pair<int,int>;mt19937 rng(19030);int checked=0;\nint R(int n){return int(rng()%n);}void\
    \ ck(bool b){assert(b);++checked;}\nvector<int> dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}return\
    \ d;}\nvoid rewards(){using P=CircularOneTimePrizeWalk;for(int t=0;t<1200;++t){int\
    \ n=R(7);vector<P::Stop>a;vector<int>x{0},val{0};\n        for(int i=0;i<n;++i){x.push_back(x.back()+1+R(5));val.push_back(R(14));a.emplace_back(x.back(),val.back());}int\
    \ c=x.back()+1+R(5),total=n+1,ans=0;\n        vector<vector<int>>d(1<<total,vector<int>(total,1<<27));using\
    \ State=tuple<int,int,int>;priority_queue<State,vector<State>,greater<State>>q;q.emplace(0,1,0);d[1][0]=0;\n\
    \        while(!q.empty()){auto [time,mask,u]=q.top();q.pop();if(d[mask][u]!=time)continue;int\
    \ s=0;for(int i=1;i<total;++i)if(mask>>i&1)s+=val[i];ans=max(ans,s-time);\n  \
    \          for(int step:{1,-1}){int v=(u+step+total)%total;int w=step==1?(x[v]-x[u]+c)%c:(x[u]-x[v]+c)%c,mm=mask|(1<<v);\n\
    \                if(d[mm][v]>time+w){d[mm][v]=time+w;q.emplace(time+w,mm,v);}}}\n\
    \        ck(P::solve(c,a)==ans);}\n    for(int n=1;n<=22;++n)for(int x=0;x<n;++x)for(int\
    \ y=0;y<n;++y){G g(n);for(int j=1;j<n;++j){g[j-1].push_back(j);g[j].push_back(j-1);}g[x].push_back(y);g[y].push_back(x);vector<int64_t>a(n);\n\
    \        for(int i=0;i<n;++i){auto d=dist(g,i);for(int j=i+1;j<n;++j)++a[d[j]];}ck(a==LineShortcutDistanceHistogram::solve(n,x,y));}\n\
    \    for(int t=0;t<3500;++t){int n=1+R(13),k=1+R(130);vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);vector<int32_t>v(n);for(auto&x:v)x=R(25)-12;\n\
    \        int64_t best=INT64_MIN;for(int s=0;s<n;++s){int64_t score=0;int u=s;for(int\
    \ i=0;i<k;++i){u=p[u];score+=v[u];best=max(best,score);}}ck(best==CyclicSuccessorWalkPrize::solve(p,v,k));}\n\
    \    vector<int>p{0};vector<int32_t>v{INT32_MAX};ck(CyclicSuccessorWalkPrize::solve(p,v,UINT32_MAX)==int64_t(INT32_MAX)*UINT32_MAX);\n\
    }\nvoid graphs(){for(int t=0;t<2400;++t){int n=1+R(9),s=R(n),k=R(9),mod=t%23==0?INT32_MAX:1+R(61);vector<E>e;G\
    \ ok(n);for(int u=0;u<n;++u)for(int v=0;v<u;++v){if(R(2))e.emplace_back(u,v);else{ok[u].push_back(v);ok[v].push_back(u);}}\n\
    \        vector<int>a(n);a[s]=1%mod;for(int i=0;i<k;++i){vector<int>b(n);for(int\
    \ v=0;v<n;++v)for(int x:ok[v])b[x]=int((int64_t(b[x])+a[v])%mod);a.swap(b);}ck(a==ForbiddenRoadJourneyCounts::solve(n,e,s,k,mod));}\n\
    \    for(int n=2;n<=6;++n){vector<E>es;for(int i=1;i<n;++i)for(int j=0;j<i;++j)es.emplace_back(i,j);int\
    \ cnt=0;\n        for(int mask=0;mask<(1<<es.size());++mask){G g(n);for(size_t\
    \ j=0;j<es.size();++j)if(mask>>j&1){auto[a,b]=es[j];g[a].push_back(b);g[b].push_back(a);}auto\
    \ d=dist(g,0);\n            bool ok=true;for(int i=0;i<n-1;++i)if(d[i]<0||d[i]>=d.back())ok=false;cnt+=ok;}\n\
    \        for(int mod:{1,2,6,35,97,1000,INT32_MAX})ck(cnt%mod==UniqueFarthestRoadNetworks::count(n,mod));}\n\
    }\nvoid regions(){for(int t=0;t<2200;++t){int n=1+R(10);vector<int>p(n,-1),c(n);G\
    \ g(n);for(int i=1;i<n;++i){int v=R(i);p[i]=v;g[i].push_back(v);g[v].push_back(i);}for(int&i:c)i=R(4)-1;\n\
    \        vector<int> centers;int ans=0;for(int mask=1;mask<(1<<n);++mask){bool\
    \ star=true;int edges=0,leafC=-5;bool mono=true;for(int i=0;i<n;++i){int deg=0;for(int\
    \ j:g[i])deg+=(mask>>j&1);bool in=mask>>i&1;\n                if(in){if(deg||g[i].size()<2)star=false;edges+=deg;if(deg==1){if(leafC!=-5&&leafC!=c[i])mono=false;leafC=c[i];}}\n\
    \                else if(deg!=1||g[i].size()>2)star=false;}\n            if(star)centers.push_back(mask);\n\
    \            if(mono&&edges/2==int(popcount(unsigned(mask)))-1)++ans;}\n     \
    \   auto a=LeafJoinedStarDepots::solve(p);ck(centers.size()<=1&&bool(a)==!centers.empty());if(a){int\
    \ m=0;for(int i:a->centers)m|=1<<i;ck(m==centers[0]);\n            for(int i=0;i<n;++i)ck((m>>i&1)?a->owner[i]==i:(find(g[i].begin(),g[i].end(),a->owner[i])!=g[i].end()&&(m>>a->owner[i]&1)));}\n\
    \        int mod=1+R(60);ck(ans%mod==MonochromeLeafTreeRegions::count(p,c,mod));}\n\
    }\nvoid routes(){for(int t=0;t<2500;++t){int n=1+R(10),x=0;vector<InheritedSwingReach::Support>s;for(int\
    \ i=0;i<n;++i){x+=1+R(5);s.emplace_back(x,i?1+R(17):x+R(5));}uint64_t goal=x+1+R(10);\n\
    \        set<pair<int,uint64_t>>seen;vector<pair<int,uint64_t>>q{{0,s[0].first}};bool\
    \ ans=false;for(size_t i=0;i<q.size();++i){auto[u,r]=q[i];if(s[u].first+r>=goal)ans=true;\n\
    \            for(int v=0;v<n;++v){auto delta=max(s[u].first,s[v].first)-min(s[u].first,s[v].first);auto\
    \ nn=make_pair(v,min(delta,s[v].second));if(delta>0&&delta<=r&&seen.insert(nn).second)q.push_back(nn);}}\n\
    \        ck(ans==InheritedSwingReach::reaches(s,goal));}\n    for(int t=0;t<800;++t){using\
    \ P=TwoDepotTimetableStocks;vector<P::Trip>a;int n=R(8);uint32_t turn=R(4);for(int\
    \ i=0;i<n;++i){uint32_t d=R(10);a.push_back({R(2),d,d+1+R(4)});}\n        sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.depart<y.depart;});vector<pair<int,uint32_t>>cars;int m0=n,m1=n;\n\
    \        auto dfs=[&](auto&& rec,int i,int c0,int c1)->void{if(i==n){m0=min(m0,c0);m1=min(m1,c1);return;}auto\
    \ [s,d,f]=a[i];for(size_t j=0;j<cars.size();++j){auto old=cars[j];if(old.first==s&&old.second<=d){cars[j]={1-s,f+turn};rec(rec,i+1,c0,c1);cars[j]=old;}}\n\
    \            cars.emplace_back(1-s,f+turn);rec(rec,i+1,c0+(s==0),c1+(s==1));cars.pop_back();};dfs(dfs,0,0,0);\n\
    \        auto v=P::minimum(a,turn);ck(v[0]==m0&&v[1]==m1);}\n    for(int t=0;t<3600;++t){using\
    \ P=LastCircularStationVisitors;int n=1+R(10),m=R(11),k=R(41);vector<P::Guest>a;for(int\
    \ i=0;i<m;++i)a.push_back({R(n),bool(R(2))});vector<vector<int>>last(n,vector<int>(m,-1));vector<int>ans(m);\n\
    \        for(int j=0;j<=k;++j)for(int i=0;i<m;++i){auto [v,dir]=a[i];int x=((v+(dir?j:-j))%n+n)%n;last[x][i]=j;}\n\
    \        for(auto& row:last)if(m){int z=*max_element(row.begin(),row.end());for(int\
    \ i=0;i<m;++i)if(z>=0&&row[i]==z)++ans[i];}\n        ck(ans==P::count(n,a,k));}\n\
    }\nint main(){rewards();graphs();regions();routes();cout<<checked<<\" independent\
    \ oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/CircularOneTimePrizeWalk.hpp\"\n#include \"daily/algorithm/LineShortcutDistanceHistogram.hpp\"\
    \n#include \"daily/algorithm/CyclicSuccessorWalkPrize.hpp\"\n#include \"daily/algorithm/ForbiddenRoadJourneyCounts.hpp\"\
    \n#include \"daily/algorithm/LeafJoinedStarDepots.hpp\"\n#include \"daily/algorithm/UniqueFarthestRoadNetworks.hpp\"\
    \n#include \"daily/algorithm/MonochromeLeafTreeRegions.hpp\"\n#include \"daily/algorithm/InheritedSwingReach.hpp\"\
    \n#include \"daily/algorithm/TwoDepotTimetableStocks.hpp\"\n#include \"daily/algorithm/LastCircularStationVisitors.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n\
    #include <queue>\n#include <random>\n#include <set>\n#include <tuple>\nusing namespace\
    \ std;using namespace eez::daily;using G=vector<vector<int>>;using E=pair<int,int>;mt19937\
    \ rng(19030);int checked=0;\nint R(int n){return int(rng()%n);}void ck(bool b){assert(b);++checked;}\n\
    vector<int> dist(const G&g,int s){vector<int>d(g.size(),-1),q{s};d[s]=0;for(size_t\
    \ i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}return\
    \ d;}\nvoid rewards(){using P=CircularOneTimePrizeWalk;for(int t=0;t<1200;++t){int\
    \ n=R(7);vector<P::Stop>a;vector<int>x{0},val{0};\n        for(int i=0;i<n;++i){x.push_back(x.back()+1+R(5));val.push_back(R(14));a.emplace_back(x.back(),val.back());}int\
    \ c=x.back()+1+R(5),total=n+1,ans=0;\n        vector<vector<int>>d(1<<total,vector<int>(total,1<<27));using\
    \ State=tuple<int,int,int>;priority_queue<State,vector<State>,greater<State>>q;q.emplace(0,1,0);d[1][0]=0;\n\
    \        while(!q.empty()){auto [time,mask,u]=q.top();q.pop();if(d[mask][u]!=time)continue;int\
    \ s=0;for(int i=1;i<total;++i)if(mask>>i&1)s+=val[i];ans=max(ans,s-time);\n  \
    \          for(int step:{1,-1}){int v=(u+step+total)%total;int w=step==1?(x[v]-x[u]+c)%c:(x[u]-x[v]+c)%c,mm=mask|(1<<v);\n\
    \                if(d[mm][v]>time+w){d[mm][v]=time+w;q.emplace(time+w,mm,v);}}}\n\
    \        ck(P::solve(c,a)==ans);}\n    for(int n=1;n<=22;++n)for(int x=0;x<n;++x)for(int\
    \ y=0;y<n;++y){G g(n);for(int j=1;j<n;++j){g[j-1].push_back(j);g[j].push_back(j-1);}g[x].push_back(y);g[y].push_back(x);vector<int64_t>a(n);\n\
    \        for(int i=0;i<n;++i){auto d=dist(g,i);for(int j=i+1;j<n;++j)++a[d[j]];}ck(a==LineShortcutDistanceHistogram::solve(n,x,y));}\n\
    \    for(int t=0;t<3500;++t){int n=1+R(13),k=1+R(130);vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);vector<int32_t>v(n);for(auto&x:v)x=R(25)-12;\n\
    \        int64_t best=INT64_MIN;for(int s=0;s<n;++s){int64_t score=0;int u=s;for(int\
    \ i=0;i<k;++i){u=p[u];score+=v[u];best=max(best,score);}}ck(best==CyclicSuccessorWalkPrize::solve(p,v,k));}\n\
    \    vector<int>p{0};vector<int32_t>v{INT32_MAX};ck(CyclicSuccessorWalkPrize::solve(p,v,UINT32_MAX)==int64_t(INT32_MAX)*UINT32_MAX);\n\
    }\nvoid graphs(){for(int t=0;t<2400;++t){int n=1+R(9),s=R(n),k=R(9),mod=t%23==0?INT32_MAX:1+R(61);vector<E>e;G\
    \ ok(n);for(int u=0;u<n;++u)for(int v=0;v<u;++v){if(R(2))e.emplace_back(u,v);else{ok[u].push_back(v);ok[v].push_back(u);}}\n\
    \        vector<int>a(n);a[s]=1%mod;for(int i=0;i<k;++i){vector<int>b(n);for(int\
    \ v=0;v<n;++v)for(int x:ok[v])b[x]=int((int64_t(b[x])+a[v])%mod);a.swap(b);}ck(a==ForbiddenRoadJourneyCounts::solve(n,e,s,k,mod));}\n\
    \    for(int n=2;n<=6;++n){vector<E>es;for(int i=1;i<n;++i)for(int j=0;j<i;++j)es.emplace_back(i,j);int\
    \ cnt=0;\n        for(int mask=0;mask<(1<<es.size());++mask){G g(n);for(size_t\
    \ j=0;j<es.size();++j)if(mask>>j&1){auto[a,b]=es[j];g[a].push_back(b);g[b].push_back(a);}auto\
    \ d=dist(g,0);\n            bool ok=true;for(int i=0;i<n-1;++i)if(d[i]<0||d[i]>=d.back())ok=false;cnt+=ok;}\n\
    \        for(int mod:{1,2,6,35,97,1000,INT32_MAX})ck(cnt%mod==UniqueFarthestRoadNetworks::count(n,mod));}\n\
    }\nvoid regions(){for(int t=0;t<2200;++t){int n=1+R(10);vector<int>p(n,-1),c(n);G\
    \ g(n);for(int i=1;i<n;++i){int v=R(i);p[i]=v;g[i].push_back(v);g[v].push_back(i);}for(int&i:c)i=R(4)-1;\n\
    \        vector<int> centers;int ans=0;for(int mask=1;mask<(1<<n);++mask){bool\
    \ star=true;int edges=0,leafC=-5;bool mono=true;for(int i=0;i<n;++i){int deg=0;for(int\
    \ j:g[i])deg+=(mask>>j&1);bool in=mask>>i&1;\n                if(in){if(deg||g[i].size()<2)star=false;edges+=deg;if(deg==1){if(leafC!=-5&&leafC!=c[i])mono=false;leafC=c[i];}}\n\
    \                else if(deg!=1||g[i].size()>2)star=false;}\n            if(star)centers.push_back(mask);\n\
    \            if(mono&&edges/2==int(popcount(unsigned(mask)))-1)++ans;}\n     \
    \   auto a=LeafJoinedStarDepots::solve(p);ck(centers.size()<=1&&bool(a)==!centers.empty());if(a){int\
    \ m=0;for(int i:a->centers)m|=1<<i;ck(m==centers[0]);\n            for(int i=0;i<n;++i)ck((m>>i&1)?a->owner[i]==i:(find(g[i].begin(),g[i].end(),a->owner[i])!=g[i].end()&&(m>>a->owner[i]&1)));}\n\
    \        int mod=1+R(60);ck(ans%mod==MonochromeLeafTreeRegions::count(p,c,mod));}\n\
    }\nvoid routes(){for(int t=0;t<2500;++t){int n=1+R(10),x=0;vector<InheritedSwingReach::Support>s;for(int\
    \ i=0;i<n;++i){x+=1+R(5);s.emplace_back(x,i?1+R(17):x+R(5));}uint64_t goal=x+1+R(10);\n\
    \        set<pair<int,uint64_t>>seen;vector<pair<int,uint64_t>>q{{0,s[0].first}};bool\
    \ ans=false;for(size_t i=0;i<q.size();++i){auto[u,r]=q[i];if(s[u].first+r>=goal)ans=true;\n\
    \            for(int v=0;v<n;++v){auto delta=max(s[u].first,s[v].first)-min(s[u].first,s[v].first);auto\
    \ nn=make_pair(v,min(delta,s[v].second));if(delta>0&&delta<=r&&seen.insert(nn).second)q.push_back(nn);}}\n\
    \        ck(ans==InheritedSwingReach::reaches(s,goal));}\n    for(int t=0;t<800;++t){using\
    \ P=TwoDepotTimetableStocks;vector<P::Trip>a;int n=R(8);uint32_t turn=R(4);for(int\
    \ i=0;i<n;++i){uint32_t d=R(10);a.push_back({R(2),d,d+1+R(4)});}\n        sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.depart<y.depart;});vector<pair<int,uint32_t>>cars;int m0=n,m1=n;\n\
    \        auto dfs=[&](auto&& rec,int i,int c0,int c1)->void{if(i==n){m0=min(m0,c0);m1=min(m1,c1);return;}auto\
    \ [s,d,f]=a[i];for(size_t j=0;j<cars.size();++j){auto old=cars[j];if(old.first==s&&old.second<=d){cars[j]={1-s,f+turn};rec(rec,i+1,c0,c1);cars[j]=old;}}\n\
    \            cars.emplace_back(1-s,f+turn);rec(rec,i+1,c0+(s==0),c1+(s==1));cars.pop_back();};dfs(dfs,0,0,0);\n\
    \        auto v=P::minimum(a,turn);ck(v[0]==m0&&v[1]==m1);}\n    for(int t=0;t<3600;++t){using\
    \ P=LastCircularStationVisitors;int n=1+R(10),m=R(11),k=R(41);vector<P::Guest>a;for(int\
    \ i=0;i<m;++i)a.push_back({R(n),bool(R(2))});vector<vector<int>>last(n,vector<int>(m,-1));vector<int>ans(m);\n\
    \        for(int j=0;j<=k;++j)for(int i=0;i<m;++i){auto [v,dir]=a[i];int x=((v+(dir?j:-j))%n+n)%n;last[x][i]=j;}\n\
    \        for(auto& row:last)if(m){int z=*max_element(row.begin(),row.end());for(int\
    \ i=0;i<m;++i)if(z>=0&&row[i]==z)++ans[i];}\n        ck(ans==P::count(n,a,k));}\n\
    }\nint main(){rewards();graphs();regions();routes();cout<<checked<<\" independent\
    \ oracle comparisons\\n\";}"
  dependsOn:
  - daily/algorithm/CircularOneTimePrizeWalk.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/LineShortcutDistanceHistogram.hpp
  - daily/algorithm/CyclicSuccessorWalkPrize.hpp
  - daily/algorithm/ForbiddenRoadJourneyCounts.hpp
  - daily/algorithm/LeafJoinedStarDepots.hpp
  - daily/algorithm/UniqueFarthestRoadNetworks.hpp
  - daily/algorithm/MonochromeLeafTreeRegions.hpp
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/tree/VirtualForest.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/algorithm/InheritedSwingReach.hpp
  - daily/algorithm/TwoDepotTimetableStocks.hpp
  - daily/algorithm/LastCircularStationVisitors.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_30.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_30.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_30.cpp
- /library/tests/sequence_transport/batch2_30.cpp.html
title: tests/sequence_transport/batch2_30.cpp
---

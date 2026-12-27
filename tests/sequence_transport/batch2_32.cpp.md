---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BipartiteSingleRoadAdditions.hpp
    title: "\u4E8C\u90E8\u6027\u3092\u4FDD\u3063\u3066\u4E00\u672C\u3060\u3051\u65B0\
      \u8A2D\u3067\u304D\u308B\u9053\u8DEF\u306E\u672C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/BottleneckFreightPairing.hpp
    title: "\u9053\u8DEF\u6700\u5927\u8CA0\u62C5\u306E\u6700\u5C0F\u5024\u3092\u8CBB\
      \u7528\u3068\u3059\u308B\u5168\u914D\u9001\u5BFE\u306E\u5272\u308A\u5F53\u3066"
  - icon: ':warning:'
    path: daily/algorithm/DagTotalBenefitPriceRoute.hpp
    title: "\u524D\u5411\u304D\u8DEF\u7DDA\u306B\u304A\u3051\u308B\u7DCF\u4FBF\u76CA\
      \u5BFE\u7DCF\u8CBB\u7528\u6BD4\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/EqualVertexPathPartition.hpp
    title: "\u5168\u99C5\u3092\u540C\u3058\u99C5\u6570\u306E\u9802\u70B9\u7D20\u306A\
      \u8DEF\u7DDA\u306B\u5206\u5272"
  - icon: ':warning:'
    path: daily/algorithm/ExpectedUnmarkedSeedHubs.hpp
    title: "\u30E9\u30F3\u30C0\u30E0\u306A\u9078\u629E\u99C5\u3092\u7D50\u3076\u6728\
      \u3067\u4E2D\u7D99\u3060\u3051\u306B\u4F7F\u3046\u99C5\u6570\u306E\u671F\u5F85\
      \u5024"
  - icon: ':warning:'
    path: daily/algorithm/IntervalHubSpanningCost.hpp
    title: "\u5404\u99C5\u533A\u9593\u306B\u4E00\u69D8\u8CBB\u7528\u3067\u63A5\u7D9A\
      \u3059\u308B\u4E2D\u7D99\u99C5\u3092\u542B\u3080\u6700\u5C0F\u7DB2"
  - icon: ':warning:'
    path: daily/algorithm/ReachableContactCandidates.hpp
    title: "\u65E2\u63A5\u7D9A\u3068\u7981\u6B62\u76F8\u624B\u3092\u9664\u3044\u305F\
      \u5230\u9054\u570F\u5185\u306E\u65B0\u898F\u63A5\u7D9A\u5019\u88DC"
  - icon: ':warning:'
    path: daily/algorithm/SparseExitCircularJourneys.hpp
    title: "\u5C11\u6570\u306E\u8FFD\u52A0\u51FA\u53E3\u3092\u6301\u3064\u9806\u65B9\
      \u5411\u74B0\u72B6\u7DDA\u306E\u6307\u5B9A\u624B\u6570\u306E\u65C5\u7A0B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/StationClosuresForPrefixReach.hpp
    title: "\u5230\u9054\u99C5\u3092\u756A\u53F7\u306E\u5148\u982D\u533A\u9593\u3068\
      \u4E00\u81F4\u3055\u305B\u308B\u6700\u5C11\u9589\u9396\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UniformTwoLevelDepotTree.hpp
    title: "\u540C\u3058\u679D\u6570\u3068\u540C\u3058\u8449\u6570\u306E\u4E8C\u6BB5\
      \u8DEF\u7DDA\u7DB2\u3092\u6728\u304B\u3089\u6B8B\u3059"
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
  bundledCode: "#line 2 \"daily/algorithm/ExpectedUnmarkedSeedHubs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedUnmarkedSeedHubs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExpectedUnmarkedSeedHubs.hpp\"\
    \n\nnamespace eez::daily {\nstruct ExpectedUnmarkedSeedHubs {\n    static int\
    \ expectation(std::span<const int> p){\n        transport_detail::Tree t(p);constexpr\
    \ std::int64_t mod=1000000007;std::vector<std::int64_t> powers(std::size_t(t.n)+1,1);\n\
    \        std::int64_t inv=1;for(int i=0;i<t.n;++i){powers[std::size_t(i)+1]=2*powers[i]%mod;inv=inv*((mod+1)/2)%mod;}\n\
    \        std::vector<int> sub(t.n,1);for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)sub[p[*it]]+=sub[*it];\n\
    \        std::int64_t sum=0;for(int i=0;i<t.n;++i){std::int64_t ways=powers[t.n-1]-1-(powers[t.n-sub[i]]-1);\n\
    \            for(int j:t.child[i])ways-=powers[sub[j]]-1;\n            sum=(sum+ways)%mod;}\n\
    \        return int((sum+mod)%mod*inv%mod);\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ReachableContactCandidates.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReachableContactCandidates.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/ReachableContactCandidates.hpp\"\
    \n\nnamespace eez::daily {\nstruct ReachableContactCandidates {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> counts(int n,std::span<const Edge> direct,std::span<const\
    \ Edge> blocked){\n        using transport_detail::check;check(n>=0);UnionFind\
    \ uf(n);std::vector<Edge> exclude;\n        for(bool active:{true,false})for(auto\
    \ [u,v]:(active?direct:blocked)){check(0<=u&&u<n&&0<=v&&v<n);if(u==v)continue;\n\
    \            if(active)uf.merge(u,v);\n            if(u>v)std::swap(u,v);\n  \
    \          exclude.emplace_back(u,v);}\n        std::sort(exclude.begin(),exclude.end());exclude.erase(std::unique(exclude.begin(),exclude.end()),exclude.end());\n\
    \        std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=uf.size(i)-1;\n      \
    \  for(auto[u,v]:exclude)if(uf.same(u,v)){--a[u];--a[v];}\n        return a;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BipartiteSingleRoadAdditions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteSingleRoadAdditions.hpp.html\n\
    #line 5 \"daily/algorithm/BipartiteSingleRoadAdditions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BipartiteSingleRoadAdditions {\n    using Edge=std::pair<int,int>;using\
    \ I=std::int64_t;\n    static I count(int n,std::span<const Edge> edges){\n  \
    \      using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);std::vector<Edge> e;\n        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);if(a>b)std::swap(a,b);e.emplace_back(a,b);}\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>\
    \ color(n,-1);\n        auto pairs=[](I x){return x*(x-1)/2;};I ans=pairs(n)-I(e.size());for(int\
    \ s=0;s<n;++s)if(color[s]<0){int ct[2]={0,0};color[s]=0;std::vector<int>q{s};\n\
    \            for(std::size_t j=0;j<q.size();++j){int v=q[j];++ct[color[v]];for(int\
    \ u:g[v]){if(color[u]==color[v])return 0;if(color[u]<0){color[u]=color[v]^1;q.push_back(u);}}}\n\
    \            ans-=pairs(ct[0])+pairs(ct[1]);}\n        return ans;\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/DagTotalBenefitPriceRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DagTotalBenefitPriceRoute.hpp.html\n\
    #line 4 \"daily/algorithm/DagTotalBenefitPriceRoute.hpp\"\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct DagTotalBenefitPriceRoute {\n    struct Edge{int\
    \ from,to;std::uint32_t benefit,price;};\n    static std::optional<long double>\
    \ maximum(int n,std::span<const Edge> edges,int s,int t,int rounds=80){\n    \
    \    using transport_detail::check;check(0<=s&&s<t&&t<n&&rounds>0);std::vector<std::vector<Edge>>g(n);long\
    \ double lo=0,hi=0;\n        for(auto e:edges){check(0<=e.from&&e.from<e.to&&e.to<n&&e.price>0);g[e.from].push_back(e);hi=std::max(hi,static_cast<long\
    \ double>(e.benefit)/e.price);}\n        auto test=[&](long double x){std::vector<long\
    \ double>dp(n,-std::numeric_limits<long double>::infinity());dp[s]=0;\n      \
    \      for(int i=s;i<t;++i)for(auto e:g[i])dp[e.to]=std::max(dp[e.to],dp[i]+e.benefit-x*e.price);\n\
    \            return dp[t]>=0;};\n        if(!test(0))return {};\n        for(int\
    \ i=0;i<rounds;++i){auto m=(lo+hi)/2;if(m==lo||m==hi)break;if(test(m))lo=m;else\
    \ hi=m;}\n        return lo;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/IntervalHubSpanningCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalHubSpanningCost.hpp.html\n\
    #line 4 \"daily/algorithm/IntervalHubSpanningCost.hpp\"\n#include <set>\n#line\
    \ 6 \"daily/algorithm/IntervalHubSpanningCost.hpp\"\n\nnamespace eez::daily {\n\
    struct IntervalHubSpanningCost {\n    using U=std::uint64_t;struct Hub{int left,right;std::uint32_t\
    \ price;};\n    static std::optional<U> minimum(int n,std::span<const Hub> hubs){\n\
    \        using namespace transport_detail;check(n>0);(void)size(hubs.size());std::vector<Hub>a(hubs.begin(),hubs.end());\n\
    \        for(auto h:a)check(0<=h.left&&h.left<=h.right&&h.right<n);\n        std::sort(a.begin(),a.end(),[](auto\
    \ x,auto y){return x.price<y.price;});\n        std::set<int> boundaries;for(int\
    \ i=1;i<n;++i)boundaries.emplace_hint(boundaries.end(),i);\n        U sum=0;for(auto\
    \ h:a){sum=add(sum,h.price);for(auto it=boundaries.upper_bound(h.left);it!=boundaries.end()&&*it<=h.right;){sum=add(sum,h.price);it=boundaries.erase(it);}}\n\
    \        if(!boundaries.empty())return {};\n        return sum;\n    }\n};\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/SparseExitCircularJourneys.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExitCircularJourneys.hpp.html\n\
    #line 5 \"daily/algorithm/SparseExitCircularJourneys.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SparseExitCircularJourneys {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> counts(int n,std::span<const Edge> exits,int s,int\
    \ k,int mod=998244353){\n        using transport_detail::check;check(n>0&&0<=s&&s<n&&k>=0&&mod>0);std::vector<Edge>e(exits.begin(),exits.end());\n\
    \        for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n&&u!=v&&(u+1==n?0:u+1)!=v);\n\
    \        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>a(n),value(e.size());a[s]=1%mod;\n\
    \        int head=0;auto slot=[&](int x){return x>=n-head?x-(n-head):head+x;};\n\
    \        for(int step=0;step<k;++step){for(std::size_t i=0;i<e.size();++i)value[i]=a[slot(e[i].first)];\n\
    \            head=head?head-1:n-1;for(std::size_t i=0;i<e.size();++i){int&v=a[slot(e[i].second)];v=int((std::int64_t(v)+value[i])%mod);}}\n\
    \        std::rotate(a.begin(),a.begin()+head,a.end());return a;\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/BottleneckFreightPairing.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckFreightPairing.hpp.html\n\
    #line 6 \"daily/algorithm/BottleneckFreightPairing.hpp\"\n#include <cstdlib>\n\
    \nnamespace eez::daily {\nstruct BottleneckFreightPairing {\n    struct Road{int\
    \ a,b;std::uint32_t weight;};\n    static std::optional<std::uint64_t> minimum(int\
    \ n,std::span<const Road> edges,std::span<const int> from,std::span<const int>\
    \ to){\n        using namespace transport_detail;check(n>=0&&from.size()==to.size());(void)size(from.size());std::vector<int>\
    \ bal(n);\n        for(int x:from){check(0<=x&&x<n);++bal[x];}for(int x:to){check(0<=x&&x<n);--bal[x];}\n\
    \        std::vector<Road>e(edges.begin(),edges.end());for(auto r:e)check(0<=r.a&&r.a<n&&0<=r.b&&r.b<n);\n\
    \        std::sort(e.begin(),e.end(),[](auto a,auto b){return a.weight<b.weight;});UnionFind\
    \ uf(n);U total=0;\n        for(auto[a,b,w]:e){int x=uf.leader(a),y=uf.leader(b);if(x==y)continue;int\
    \ bx=bal[x],by=bal[y];\n            if((bx>0&&by<0)||(bx<0&&by>0))total+=U(std::min(std::abs(bx),std::abs(by)))*w;\n\
    \            uf.merge(x,y);bal[uf.leader(x)]=bx+by;}\n        for(int i=0;i<n;++i)if(uf.leader(i)==i&&bal[i]!=0)return\
    \ {};\n        return total;\n    }\n};\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/UniformTwoLevelDepotTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformTwoLevelDepotTree.hpp.html\n\
    #line 5 \"daily/algorithm/UniformTwoLevelDepotTree.hpp\"\n#include <functional>\n\
    \nnamespace eez::daily {\nstruct UniformTwoLevelDepotTree {\n    struct Plan{int\
    \ size,center,arms,leaves_per_arm;};\n    static std::optional<Plan> maximum(std::span<const\
    \ int> p){\n        transport_detail::Tree t(p);Plan best{0,-1,0,0};std::vector<int>d(t.n);\n\
    \        for(int v=0;v<t.n;++v)d[v]=int(t.child[v].size())+(p[v]>=0);\n      \
    \  for(int u=0;u<t.n;++u){std::vector<int>a;for(int j:t.child[u])a.push_back(d[j]-1);if(p[u]>=0)a.push_back(d[p[u]]-1);\n\
    \            std::sort(a.begin(),a.end(),std::greater<int>{});for(std::size_t\
    \ i=0;i<a.size()&&a[i]>0;++i){int x=int(i+1),y=a[i],n=1+x*(1+y);if(n>best.size)best={n,u,x,y};}}\n\
    \        if(!best.size)return {};\n        return best;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/EqualVertexPathPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualVertexPathPartition.hpp.html\n\
    #line 5 \"daily/algorithm/EqualVertexPathPartition.hpp\"\n#include <array>\n\n\
    namespace eez::daily {\nstruct EqualVertexPathPartition {\n    using Paths=std::vector<std::vector<int>>;\n\
    \    static std::optional<Paths> partition(std::span<const int> p,int k){\n  \
    \      transport_detail::Tree t(p);transport_detail::check(k>0);if(t.n%k)return\
    \ {};\n        std::vector<int>s(t.n,1),degree(t.n);std::vector<std::array<int,2>>\
    \ g(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it,v=p[u];if(v<0)continue;s[v]+=s[u];\n\
    \            if(s[u]%k){if(degree[u]>=2||degree[v]>=2)return {};g[u][degree[u]++]=v;g[v][degree[v]++]=u;}}\n\
    \        Paths ans;std::vector<bool> seen(t.n);for(int i=0;i<t.n;++i)if(!seen[i]&&degree[i]<2){std::vector<int>\
    \ path;int last=-1,u=i;\n            while(u>=0){seen[u]=true;path.push_back(u);int\
    \ next=-1;for(int j=0;j<degree[u];++j)if(g[u][j]!=last)next=g[u][j];last=u;u=next;}\n\
    \            if(int(path.size())!=k)return {};\n            ans.push_back(std::move(path));}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StationClosuresForPrefixReach.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationClosuresForPrefixReach.hpp.html\n\
    #line 6 \"daily/algorithm/StationClosuresForPrefixReach.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StationClosuresForPrefixReach {\n    using Edge=std::pair<int,int>;\n\
    \    static std::vector<int> minimum(int n,std::span<const Edge> roads){\n   \
    \     using transport_detail::check;check(n>=0);std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int> result(n,-1);std::vector<bool> boundary(n);int outside=0;UnionFind\
    \ uf(n);\n        for(int u=0;u<n;++u){if(boundary[u])--outside;\n           \
    \ for(int v:g[u]){if(v<=u)uf.merge(u,v);else if(!boundary[v]){boundary[v]=true;++outside;}}\n\
    \            if(uf.size(0)==u+1)result[u]=outside;}\n        return result;\n\
    \    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_32.cpp\"\
    \n#include <cassert>\n#include <bit>\n#include <cmath>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#line 18 \"tests/sequence_transport/batch2_32.cpp\"\
    \nusing namespace std;using namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;mt19937\
    \ rng(703212);int checks=0;int R(int n){return int(rng()%n);}void ck(bool yes){assert(yes);++checks;}\n\
    int reach(const G&g,int s,int mask){if(!(mask>>s&1))return 0;int seen=1<<s;vector<int>q{s};for(size_t\
    \ j=0;j<q.size();++j)for(int v:g[q[j]])if((mask>>v&1)&&!(seen>>v&1)){seen|=1<<v;q.push_back(v);}return\
    \ seen;}\nvoid trees(){for(int t=0;t<800;++t){int n=1+R(9),all=(1<<n)-1;vector<int>p(n,-1);G\
    \ g(n);for(int i=1;i<n;++i){int u=R(i);p[i]=u;g[i].push_back(u);g[u].push_back(i);}\n\
    \        int sum=0,fl=0;vector<int>shapes(1<<n);for(int mask=1;mask<=all;++mask){int\
    \ used=all;\n            bool go=true;while(go){go=false;for(int v=0;v<n;++v)if((used>>v&1)&&!(mask>>v&1)){int\
    \ deg=0;for(int j:g[v])deg+=(used>>j&1);if(deg<=1){used^=1<<v;go=true;}}}\n  \
    \          sum+=popcount(unsigned(used^mask));int first=countr_zero(unsigned(mask));if(reach(g,first,mask)!=mask)continue;\n\
    \            bool path=true;for(int i=0;i<n;++i)if(mask>>i&1){int a=0;for(int\
    \ v:g[i])a+=(mask>>v&1);if(a>2)path=false;\n                int arms=0,y=-1,covered=1;bool\
    \ ok=true;for(int v:g[i])if(mask>>v&1){++arms;++covered;int leaves=0;for(int w:g[v])if(w!=i&&(mask>>w&1)){++leaves;++covered;}if(y<0)y=leaves;if(!leaves||y!=leaves)ok=false;}\n\
    \                if(ok&&arms&&covered==popcount(unsigned(mask)))fl=max(fl,covered);}\n\
    \            shapes[mask]=path;}\n        ck((int64_t(ExpectedUnmarkedSeedHubs::expectation(p))*(1<<n))%1000000007==sum);\n\
    \        auto snow=UniformTwoLevelDepotTree::maximum(p);ck((snow?snow->size:0)==fl);if(snow){ck(snow->size==1+snow->arms*(1+snow->leaves_per_arm));\n\
    \            int eligible=0;for(int v:g[snow->center])eligible+=int(g[v].size())>snow->leaves_per_arm;ck(eligible>=snow->arms);}\n\
    \        for(int k=1;k<=n;++k){vector<bool>dp(all+1);dp[0]=true;for(int s=1;s<=all;++s)if(popcount(unsigned(s))%k==0)for(int\
    \ sub=s;sub;sub=(sub-1)&s)if(shapes[sub]&&popcount(unsigned(sub))==k&&dp[s^sub]){dp[s]=true;break;}\n\
    \            auto ans=EqualVertexPathPartition::partition(p,k);ck(bool(ans)==dp[all]);if(ans){int\
    \ vis=0;for(auto&r:*ans){ck(int(r.size())==k);for(size_t j=0;j<r.size();++j){ck(!(vis>>r[j]&1));vis|=1<<r[j];if(j)ck(p[r[j]]==r[j-1]||p[r[j-1]]==r[j]);}}ck(vis==all);}}\n\
    \    }}\nvoid undirected(){for(int t=0;t<1100;++t){int n=1+R(8),all=(1<<n)-1;vector<E>e,b;G\
    \ g(n);vector<int>no(n);for(int v=0;v<n;++v)for(int u=0;u<v;++u){if(R(2)){e.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);no[v]|=1<<u;no[u]|=1<<v;}if(R(3)==0){b.emplace_back(u,v);b.emplace_back(v,u);no[u]|=1<<v;no[v]|=1<<u;}}\n\
    \        auto c=ReachableContactCandidates::counts(n,e,b);for(int i=0;i<n;++i)ck(c[i]==popcount(unsigned(reach(g,i,all)&~no[i]&~(1<<i))));\n\
    \        vector<int>best(n,-1);for(int keep=1;keep<=all;keep+=2){int mask=reach(g,0,keep),k=popcount(unsigned(mask));if(mask!=(1<<k)-1)continue;\n\
    \            int missing=n-popcount(unsigned(keep));if(best[k-1]<0||missing<best[k-1])best[k-1]=missing;}ck(best==StationClosuresForPrefixReach::minimum(n,e));\n\
    \        vector<int>cols;for(int s=0;s<=all;++s){bool ok=true;for(auto[u,v]:e)if(((s>>u)^(s>>v))%2==0)ok=false;if(ok)cols.push_back(s);}\n\
    \        int total=0;for(int v=0;v<n;++v)for(int u=0;u<v;++u)if(find(g[u].begin(),g[u].end(),v)==g[u].end()){bool\
    \ ok=false;for(int col:cols)if(((col>>u)^(col>>v))%2)ok=true;total+=ok;}ck(total==BipartiteSingleRoadAdditions::count(n,e));}\n\
    }\nvoid dag(){for(int t=0;t<1600;++t){int n=2+R(8);using P=DagTotalBenefitPriceRoute;vector<P::Edge>e;vector<vector<P::Edge>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(2)){P::Edge edge{i,j,uint32_t(R(23)),uint32_t(1+R(15))};g[i].push_back(edge);e.push_back(edge);}\n\
    \        long double best=-1;auto dfs=[&](auto&&rec,int v,int b,int c)->void{if(v+1==n){best=max(best,static_cast<long\
    \ double>(b)/c);return;}for(auto r:g[v])rec(rec,r.to,b+r.benefit,c+r.price);};dfs(dfs,0,0,0);\n\
    \        auto ans=P::maximum(n,e,0,n-1);ck(bool(ans)==(best>=0));if(ans)ck(abs(*ans-best)<1e-10L);\n\
    \        int k=R(16),s=R(n),mod=1+R(50);vector<E>x;G h(n);for(int i=0;i<n;++i){h[i].push_back((i+1)%n);for(int\
    \ j=0;j<n;++j)if(j!=i&&j!=(i+1)%n&&R(4)==0){h[i].push_back(j);x.emplace_back(i,j);}}\n\
    \        vector<int>a(n);a[s]=1%mod;for(int it=0;it<k;++it){vector<int>b(n);for(int\
    \ i=0;i<n;++i)for(int j:h[i])b[j]=(b[j]+a[i])%mod;a.swap(b);}ck(a==SparseExitCircularJourneys::counts(n,x,s,k,mod));}\n\
    }\nvoid weighted(){for(int t=0;t<1250;++t){int n=1+R(7),m=R(7),l=n+m;vector<IntervalHubSpanningCost::Hub>h;vector<vector<int>>w(l,vector<int>(l,5000));for(int\
    \ i=0;i<m;++i){int a=R(n),b=R(n),c=R(30);if(a>b)swap(a,b);h.push_back({a,b,unsigned(c)});for(int\
    \ j=a;j<=b;++j)w[j][n+i]=w[n+i][j]=c;}\n        int total=0;vector<int>d(l,5000);d[0]=0;vector<bool>seen(l);bool\
    \ ok=true;for(int j=0;j<l;++j){int v=-1;for(int i=0;i<l;++i)if(!seen[i]&&(v<0||d[i]<d[v]))v=i;if(d[v]==5000){ok=false;break;}seen[v]=true;total+=d[v];for(int\
    \ i=0;i<l;++i)d[i]=min(d[i],w[v][i]);}\n        auto a=IntervalHubSpanningCost::minimum(n,h);ck(bool(a)==ok);if(a)ck(*a==unsigned(total));}\n\
    \    for(int t=0;t<1100;++t){int n=1+R(8),k=R(7);vector<BottleneckFreightPairing::Road>e;vector<vector<int>>d(n,vector<int>(n,999));for(int\
    \ i=0;i<n;++i){d[i][i]=0;\n            for(int j=0;j<i;++j)if(R(3)){int w=R(13);e.push_back({i,j,unsigned(w)});d[i][j]=d[j][i]=w;}}\n\
    \        for(int v=0;v<n;++v)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],max(d[i][v],d[v][j]));\n\
    \        vector<int>a(k),b(k);for(int&i:a)i=R(n);for(int&i:b)i=R(n);\n       \
    \ auto got=BottleneckFreightPairing::minimum(n,e,a,b);sort(b.begin(),b.end());int\
    \ best=999999;do{int cost=0;bool can=true;for(int j=0;j<k;++j){if(d[a[j]][b[j]]==999)can=false;cost+=d[a[j]][b[j]];}if(can)best=min(best,cost);}while(next_permutation(b.begin(),b.end()));\n\
    \        ck(bool(got)==(best!=999999));if(got)ck(*got==unsigned(best));}\n}\n\
    int main(){trees();undirected();dag();weighted();cout<<checks<<\" independent\
    \ oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/ExpectedUnmarkedSeedHubs.hpp\"\n#include \"daily/algorithm/ReachableContactCandidates.hpp\"\
    \n#include \"daily/algorithm/BipartiteSingleRoadAdditions.hpp\"\n#include \"daily/algorithm/DagTotalBenefitPriceRoute.hpp\"\
    \n#include \"daily/algorithm/IntervalHubSpanningCost.hpp\"\n#include \"daily/algorithm/SparseExitCircularJourneys.hpp\"\
    \n#include \"daily/algorithm/BottleneckFreightPairing.hpp\"\n#include \"daily/algorithm/UniformTwoLevelDepotTree.hpp\"\
    \n#include \"daily/algorithm/EqualVertexPathPartition.hpp\"\n#include \"daily/algorithm/StationClosuresForPrefixReach.hpp\"\
    \n#include <cassert>\n#include <bit>\n#include <cmath>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace std;using\
    \ namespace eez::daily;using E=pair<int,int>;using G=vector<vector<int>>;mt19937\
    \ rng(703212);int checks=0;int R(int n){return int(rng()%n);}void ck(bool yes){assert(yes);++checks;}\n\
    int reach(const G&g,int s,int mask){if(!(mask>>s&1))return 0;int seen=1<<s;vector<int>q{s};for(size_t\
    \ j=0;j<q.size();++j)for(int v:g[q[j]])if((mask>>v&1)&&!(seen>>v&1)){seen|=1<<v;q.push_back(v);}return\
    \ seen;}\nvoid trees(){for(int t=0;t<800;++t){int n=1+R(9),all=(1<<n)-1;vector<int>p(n,-1);G\
    \ g(n);for(int i=1;i<n;++i){int u=R(i);p[i]=u;g[i].push_back(u);g[u].push_back(i);}\n\
    \        int sum=0,fl=0;vector<int>shapes(1<<n);for(int mask=1;mask<=all;++mask){int\
    \ used=all;\n            bool go=true;while(go){go=false;for(int v=0;v<n;++v)if((used>>v&1)&&!(mask>>v&1)){int\
    \ deg=0;for(int j:g[v])deg+=(used>>j&1);if(deg<=1){used^=1<<v;go=true;}}}\n  \
    \          sum+=popcount(unsigned(used^mask));int first=countr_zero(unsigned(mask));if(reach(g,first,mask)!=mask)continue;\n\
    \            bool path=true;for(int i=0;i<n;++i)if(mask>>i&1){int a=0;for(int\
    \ v:g[i])a+=(mask>>v&1);if(a>2)path=false;\n                int arms=0,y=-1,covered=1;bool\
    \ ok=true;for(int v:g[i])if(mask>>v&1){++arms;++covered;int leaves=0;for(int w:g[v])if(w!=i&&(mask>>w&1)){++leaves;++covered;}if(y<0)y=leaves;if(!leaves||y!=leaves)ok=false;}\n\
    \                if(ok&&arms&&covered==popcount(unsigned(mask)))fl=max(fl,covered);}\n\
    \            shapes[mask]=path;}\n        ck((int64_t(ExpectedUnmarkedSeedHubs::expectation(p))*(1<<n))%1000000007==sum);\n\
    \        auto snow=UniformTwoLevelDepotTree::maximum(p);ck((snow?snow->size:0)==fl);if(snow){ck(snow->size==1+snow->arms*(1+snow->leaves_per_arm));\n\
    \            int eligible=0;for(int v:g[snow->center])eligible+=int(g[v].size())>snow->leaves_per_arm;ck(eligible>=snow->arms);}\n\
    \        for(int k=1;k<=n;++k){vector<bool>dp(all+1);dp[0]=true;for(int s=1;s<=all;++s)if(popcount(unsigned(s))%k==0)for(int\
    \ sub=s;sub;sub=(sub-1)&s)if(shapes[sub]&&popcount(unsigned(sub))==k&&dp[s^sub]){dp[s]=true;break;}\n\
    \            auto ans=EqualVertexPathPartition::partition(p,k);ck(bool(ans)==dp[all]);if(ans){int\
    \ vis=0;for(auto&r:*ans){ck(int(r.size())==k);for(size_t j=0;j<r.size();++j){ck(!(vis>>r[j]&1));vis|=1<<r[j];if(j)ck(p[r[j]]==r[j-1]||p[r[j-1]]==r[j]);}}ck(vis==all);}}\n\
    \    }}\nvoid undirected(){for(int t=0;t<1100;++t){int n=1+R(8),all=(1<<n)-1;vector<E>e,b;G\
    \ g(n);vector<int>no(n);for(int v=0;v<n;++v)for(int u=0;u<v;++u){if(R(2)){e.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u);no[v]|=1<<u;no[u]|=1<<v;}if(R(3)==0){b.emplace_back(u,v);b.emplace_back(v,u);no[u]|=1<<v;no[v]|=1<<u;}}\n\
    \        auto c=ReachableContactCandidates::counts(n,e,b);for(int i=0;i<n;++i)ck(c[i]==popcount(unsigned(reach(g,i,all)&~no[i]&~(1<<i))));\n\
    \        vector<int>best(n,-1);for(int keep=1;keep<=all;keep+=2){int mask=reach(g,0,keep),k=popcount(unsigned(mask));if(mask!=(1<<k)-1)continue;\n\
    \            int missing=n-popcount(unsigned(keep));if(best[k-1]<0||missing<best[k-1])best[k-1]=missing;}ck(best==StationClosuresForPrefixReach::minimum(n,e));\n\
    \        vector<int>cols;for(int s=0;s<=all;++s){bool ok=true;for(auto[u,v]:e)if(((s>>u)^(s>>v))%2==0)ok=false;if(ok)cols.push_back(s);}\n\
    \        int total=0;for(int v=0;v<n;++v)for(int u=0;u<v;++u)if(find(g[u].begin(),g[u].end(),v)==g[u].end()){bool\
    \ ok=false;for(int col:cols)if(((col>>u)^(col>>v))%2)ok=true;total+=ok;}ck(total==BipartiteSingleRoadAdditions::count(n,e));}\n\
    }\nvoid dag(){for(int t=0;t<1600;++t){int n=2+R(8);using P=DagTotalBenefitPriceRoute;vector<P::Edge>e;vector<vector<P::Edge>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(2)){P::Edge edge{i,j,uint32_t(R(23)),uint32_t(1+R(15))};g[i].push_back(edge);e.push_back(edge);}\n\
    \        long double best=-1;auto dfs=[&](auto&&rec,int v,int b,int c)->void{if(v+1==n){best=max(best,static_cast<long\
    \ double>(b)/c);return;}for(auto r:g[v])rec(rec,r.to,b+r.benefit,c+r.price);};dfs(dfs,0,0,0);\n\
    \        auto ans=P::maximum(n,e,0,n-1);ck(bool(ans)==(best>=0));if(ans)ck(abs(*ans-best)<1e-10L);\n\
    \        int k=R(16),s=R(n),mod=1+R(50);vector<E>x;G h(n);for(int i=0;i<n;++i){h[i].push_back((i+1)%n);for(int\
    \ j=0;j<n;++j)if(j!=i&&j!=(i+1)%n&&R(4)==0){h[i].push_back(j);x.emplace_back(i,j);}}\n\
    \        vector<int>a(n);a[s]=1%mod;for(int it=0;it<k;++it){vector<int>b(n);for(int\
    \ i=0;i<n;++i)for(int j:h[i])b[j]=(b[j]+a[i])%mod;a.swap(b);}ck(a==SparseExitCircularJourneys::counts(n,x,s,k,mod));}\n\
    }\nvoid weighted(){for(int t=0;t<1250;++t){int n=1+R(7),m=R(7),l=n+m;vector<IntervalHubSpanningCost::Hub>h;vector<vector<int>>w(l,vector<int>(l,5000));for(int\
    \ i=0;i<m;++i){int a=R(n),b=R(n),c=R(30);if(a>b)swap(a,b);h.push_back({a,b,unsigned(c)});for(int\
    \ j=a;j<=b;++j)w[j][n+i]=w[n+i][j]=c;}\n        int total=0;vector<int>d(l,5000);d[0]=0;vector<bool>seen(l);bool\
    \ ok=true;for(int j=0;j<l;++j){int v=-1;for(int i=0;i<l;++i)if(!seen[i]&&(v<0||d[i]<d[v]))v=i;if(d[v]==5000){ok=false;break;}seen[v]=true;total+=d[v];for(int\
    \ i=0;i<l;++i)d[i]=min(d[i],w[v][i]);}\n        auto a=IntervalHubSpanningCost::minimum(n,h);ck(bool(a)==ok);if(a)ck(*a==unsigned(total));}\n\
    \    for(int t=0;t<1100;++t){int n=1+R(8),k=R(7);vector<BottleneckFreightPairing::Road>e;vector<vector<int>>d(n,vector<int>(n,999));for(int\
    \ i=0;i<n;++i){d[i][i]=0;\n            for(int j=0;j<i;++j)if(R(3)){int w=R(13);e.push_back({i,j,unsigned(w)});d[i][j]=d[j][i]=w;}}\n\
    \        for(int v=0;v<n;++v)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=min(d[i][j],max(d[i][v],d[v][j]));\n\
    \        vector<int>a(k),b(k);for(int&i:a)i=R(n);for(int&i:b)i=R(n);\n       \
    \ auto got=BottleneckFreightPairing::minimum(n,e,a,b);sort(b.begin(),b.end());int\
    \ best=999999;do{int cost=0;bool can=true;for(int j=0;j<k;++j){if(d[a[j]][b[j]]==999)can=false;cost+=d[a[j]][b[j]];}if(can)best=min(best,cost);}while(next_permutation(b.begin(),b.end()));\n\
    \        ck(bool(got)==(best!=999999));if(got)ck(*got==unsigned(best));}\n}\n\
    int main(){trees();undirected();dag();weighted();cout<<checks<<\" independent\
    \ oracle comparisons\\n\";}"
  dependsOn:
  - daily/algorithm/ExpectedUnmarkedSeedHubs.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ReachableContactCandidates.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/BipartiteSingleRoadAdditions.hpp
  - daily/algorithm/DagTotalBenefitPriceRoute.hpp
  - daily/algorithm/IntervalHubSpanningCost.hpp
  - daily/algorithm/SparseExitCircularJourneys.hpp
  - daily/algorithm/BottleneckFreightPairing.hpp
  - daily/algorithm/UniformTwoLevelDepotTree.hpp
  - daily/algorithm/EqualVertexPathPartition.hpp
  - daily/algorithm/StationClosuresForPrefixReach.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_32.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_32.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_32.cpp
- /library/tests/sequence_transport/batch2_32.cpp.html
title: tests/sequence_transport/batch2_32.cpp
---

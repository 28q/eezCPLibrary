---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BranchDivisibleServerPairs.hpp
    title: "\u6728\u306E\u5404\u9802\u70B9\u306B\u5BFE\u3059\u308B\u8DDD\u96E2\u304C\
      \u5468\u671F\u306E\u500D\u6570\u3068\u306A\u308B\u7570\u679D\u306E\u7D42\u70B9\
      \u5BFE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FavoriteNeighborCircleInvites.hpp
    title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u5F8C\u7D99\u9802\u70B9\u304C\u5186\
      \u5468\u96A3\u63A5\u3059\u308B\u6700\u5927\u9802\u70B9\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/FewestFlightsRichestSouvenirs.hpp
    title: "\u6700\u77ED\u8FBA\u6570\u306E\u4E2D\u3067\u9802\u70B9\u91CD\u307F\u548C\
      \u304C\u6700\u5927\u306E\u5168\u9802\u70B9\u5BFE\u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MaximumAdjacentTierGrouping.hpp
    title: "\u96A3\u63A5\u9802\u70B9\u306E\u6574\u6570\u30E9\u30D9\u30EB\u5DEE\u304C\
      1\u3068\u306A\u308B\u6700\u5927\u5C64\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NoRevisitTreeJumpProbability.hpp
    title: "\u672A\u8A2A\u554F\u96A3\u63A5\u9802\u70B9\u3078\u306E\u4E00\u69D8\u79FB\
      \u52D5\u306E\u6307\u5B9A\u6642\u523B\u78BA\u7387\uFF08\u6728\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/OpposingShortestRoutesNoCollision.hpp
    title: "\u9006\u5411\u304D\u306B\u9032\u3080\u4E8C\u3064\u306E\u6700\u77ED\u8DEF\
      \u304C\u540C\u6642\u523B\u306B\u4EA4\u5DEE\u3057\u306A\u3044\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OutdegreeOneRoadOrientations.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u3092\u5168\u9802\u70B9\u51FA\u6B21\u6570\
      1\u306B\u5411\u304D\u4ED8\u3051\u308B\u65B9\u6CD5\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ResendingNetworkIdleTime.hpp
    title: "\u56FA\u5B9A\u5468\u671F\u306E\u518D\u9001\u3068\u6700\u77ED\u8DEF\u5F80\
      \u5FA9\u6642\u9593\u306B\u3088\u308B\u5168\u901A\u4FE1\u7D42\u4E86\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/SemesterCappedPrerequisitePlan.hpp
    title: "\u5148\u884C\u95A2\u4FC2DAG\u3068\u6642\u523B\u3054\u3068\u306E\u51E6\u7406\
      \u6570\u4E0A\u9650\u306B\u3088\u308B\u6700\u5C11\u6642\u523B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UniformJumpPowerToReachAll.hpp
    title: "\u5EA7\u6A19\u3068\u9802\u70B9\u5225\u79FB\u52D5\u529B\u306B\u5171\u901A\
      \u500D\u7387\u3092\u639B\u3051\u308B\u5168\u70B9\u5230\u9054\u306E\u6700\u5C0F\
      \u500D\u7387"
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
  bundledCode: "#line 2 \"daily/algorithm/SemesterCappedPrerequisitePlan.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SemesterCappedPrerequisitePlan.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SemesterCappedPrerequisitePlan.hpp\"\
    \n#include <bit>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::vector<int>>> semester_capped_prerequisite_plan(int\
    \ n,const std::vector<std::pair<int,int>>& before,int k){\n    using namespace\
    \ transport_detail;check(n>=0 && k>0);if(n>18)throw std::length_error(\"semester\
    \ state limit\");\n    std::vector<unsigned> prereq(n);for(auto[a,b]:before){check(a>=0\
    \ && a<n && b>=0 && b<n);prereq[b]|=1u<<a;}\n    unsigned all=(1u<<n)-1;std::vector<int>\
    \ dp(all+1,n+1);std::vector<unsigned> prev(all+1);dp[0]=0;\n    for(unsigned mask=0;mask<all;++mask)if(dp[mask]<=n){\n\
    \        unsigned options=0;for(int v=0;v<n;++v)if(!(mask>>v&1u) && !(prereq[v]&~mask))options|=1u<<v;\n\
    \        if(!options)continue;\n        auto take=[&](unsigned term){unsigned\
    \ nx=mask|term;if(dp[nx]>dp[mask]+1){dp[nx]=dp[mask]+1;prev[nx]=mask;}};\n   \
    \     if(std::popcount(options)<=k)take(options);\n        else for(unsigned sub=options;sub;sub=(sub-1)&options)if(std::popcount(sub)==k)take(sub);\n\
    \    }\n    if(dp[all]>n)return std::nullopt;\n    std::vector<std::vector<int>>\
    \ plan;\n    for(unsigned mask=all;mask;mask=prev[mask]){plan.emplace_back();unsigned\
    \ term=mask^prev[mask];while(term){plan.back().push_back(std::countr_zero(term));term&=term-1;}}\n\
    \    std::reverse(plan.begin(),plan.end());return plan;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/MaximumAdjacentTierGrouping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumAdjacentTierGrouping.hpp.html\n\
    #line 6 \"daily/algorithm/MaximumAdjacentTierGrouping.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AdjacentTierPlan{int groups;std::vector<int> tier;};\ninline std::optional<AdjacentTierPlan>\
    \ maximum_adjacent_tier_grouping(int n,const std::vector<std::pair<int,int>>&\
    \ edges){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> col(n,-1),d(n,-1);AdjacentTierPlan result{0,std::vector<int>(n)};\n\
    \    for(int s=0;s<n;++s)if(col[s]<0){std::vector<int> component{s};col[s]=0;\n\
    \        for(std::size_t j=0;j<component.size();++j){int v=component[j];for(int\
    \ u:g[v]){if(col[u]<0){col[u]=col[v]^1;component.push_back(u);}else if(col[u]==col[v])return\
    \ std::nullopt;}}\n        int diameter=-1;\n        for(int r:component){std::vector<int>\
    \ q{r};d[r]=0;\n            for(std::size_t j=0;j<q.size();++j){int v=q[j];for(int\
    \ u:g[v])if(d[u]<0){d[u]=d[v]+1;q.push_back(u);}}\n            if(d[q.back()]>diameter){diameter=d[q.back()];for(int\
    \ v:component)result.tier[v]=result.groups+d[v];}\n            for(int v:component)d[v]=-1;\n\
    \        }\n        result.groups+=diameter+1;\n    }\n    return result;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/FavoriteNeighborCircleInvites.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteNeighborCircleInvites.hpp.html\n\
    #line 4 \"daily/algorithm/FavoriteNeighborCircleInvites.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> favorite_neighbor_circle_invites(const std::vector<int>&\
    \ f){\n    using namespace transport_detail;int n=size(f.size());std::vector<int>\
    \ deg(n),prev(n,-1),depth(n,1),q;\n    for(int i=0;i<n;++i){check(f[i]>=0 && f[i]<n\
    \ && f[i]!=i);++deg[f[i]];}\n    for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);\n\
    \    for(std::size_t j=0;j<q.size();++j){int u=q[j],v=f[u];if(depth[v]<depth[u]+1){depth[v]=depth[u]+1;prev[v]=u;}if(--deg[v]==0)q.push_back(v);}\n\
    \    std::vector<int> pairs,large;\n    for(int r=0;r<n;++r)if(deg[r]){std::vector<int>\
    \ cycle;int v=r;\n        do{cycle.push_back(v);deg[v]=0;v=f[v];}while(v!=r);\n\
    \        if(cycle.size()==2){std::vector<int> left;for(int u=cycle[0];u>=0;u=prev[u])left.push_back(u);\n\
    \            pairs.insert(pairs.end(),left.rbegin(),left.rend());for(int u=cycle[1];u>=0;u=prev[u])pairs.push_back(u);\n\
    \        }else if(cycle.size()>large.size())large=std::move(cycle);\n    }\n \
    \   return pairs.size()>large.size()?pairs:large;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ResendingNetworkIdleTime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResendingNetworkIdleTime.hpp.html\n\
    #line 5 \"daily/algorithm/ResendingNetworkIdleTime.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t resending_network_idle_time(int n,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<std::uint32_t>& patience){\n    using namespace transport_detail;check(n>0\
    \ && size(patience.size())==n && !patience[0]);\n    std::vector<std::vector<int>>\
    \ g(n);for(auto [u,v]:edges){check(u>=0 && u<n && v>=0 && v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<int> q{0},d(n,-1);d[0]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}\n    check(size(q.size())==n);U\
    \ end=0;\n    for(int i=1;i<n;++i){check(patience[i]>0);U r=U(2)*d[i],a=patience[i];end=std::max(end,(r-1)/a*a+r+1);}\n\
    \    return end;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BranchDivisibleServerPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BranchDivisibleServerPairs.hpp.html\n\
    #line 4 \"daily/algorithm/BranchDivisibleServerPairs.hpp\"\n#include <tuple>\n\
    #line 6 \"daily/algorithm/BranchDivisibleServerPairs.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> branch_divisible_server_pairs(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& length,std::uint32_t period){\n    using\
    \ namespace transport_detail;Tree t(p);check(p.size()==length.size() && !length[t.root]\
    \ && period);\n    std::vector<std::vector<std::pair<int,std::uint32_t>>> g(t.n);\n\
    \    for(int v:t.order)if(v!=t.root){check(length[v]>0);g[v].emplace_back(p[v],length[v]);g[p[v]].emplace_back(v,length[v]);}\n\
    \    std::vector<U> answer(t.n);\n    for(int r=0;r<t.n;++r){U prior=0;\n    \
    \    for(auto [u,w]:g[r]){std::vector<std::tuple<int,int,U>> st{{u,r,w%period}};U\
    \ count=0;\n            while(!st.empty()){auto [v,prev,z]=st.back();st.pop_back();count+=z==0;for(auto\
    \ [j,len]:g[v])if(j!=prev)st.emplace_back(j,v,(z+len)%period);}\n            answer[r]+=prior*count;prior+=count;\n\
    \        }\n    }\n    return answer;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/NoRevisitTreeJumpProbability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoRevisitTreeJumpProbability.hpp.html\n\
    #line 4 \"daily/algorithm/NoRevisitTreeJumpProbability.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TreeJumpProbability{\n    bool positive;std::vector<int> denominator_factors;\n\
    \    long double approximate()const{if(!positive)return 0;long double p=1;for(int\
    \ f:denominator_factors)p/=f;return p;}\n};\ninline TreeJumpProbability no_revisit_tree_jump_probability(const\
    \ std::vector<int>& p,int target,std::uint64_t time){\n    using namespace transport_detail;Tree\
    \ t(p);check(target>=0 && target<t.n);U depth=U(t.depth[target]);\n    if(time<depth\
    \ || (time>depth && !t.child[target].empty()))return {false,{}};\n    TreeJumpProbability\
    \ ans{true,{}};\n    for(int v=target;v!=t.root;v=p[v]){int k=size(t.child[p[v]].size());if(k>1)ans.denominator_factors.push_back(k);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OutdegreeOneRoadOrientations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OutdegreeOneRoadOrientations.hpp.html\n\
    #line 5 \"daily/algorithm/OutdegreeOneRoadOrientations.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t outdegree_one_road_orientations(int n,const std::vector<std::pair<int,int>>&\
    \ edges,std::uint32_t mod){\n    using namespace transport_detail;check(n>=0 &&\
    \ mod>0);std::vector<std::vector<int>> g(n);\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b);g[a].push_back(b);g[b].push_back(a);}\n    std::vector<char>\
    \ seen(n);U ways=1%mod;\n    for(int r=0;r<n;++r)if(!seen[r]){std::vector<int>\
    \ q{r};seen[r]=1;U degrees=0;\n        for(std::size_t i=0;i<q.size();++i){int\
    \ v=q[i];degrees+=g[v].size();for(int u:g[v])if(!seen[u]){seen[u]=1;q.push_back(u);}}\n\
    \        if(degrees!=2*U(q.size()))return 0;\n        ways=2*ways%mod;\n    }\n\
    \    return static_cast<std::uint32_t>(ways);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/UniformJumpPowerToReachAll.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformJumpPowerToReachAll.hpp.html\n\
    #line 5 \"daily/algorithm/UniformJumpPowerToReachAll.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct JumpPlatform{std::int32_t x,y;std::uint32_t power;};\ninline std::pair<std::uint64_t,int>\
    \ uniform_jump_power_to_reach_all(const std::vector<JumpPlatform>& a){\n    using\
    \ namespace transport_detail;int n=size(a.size());check(n>0);std::vector<std::vector<U>>\
    \ need(n,std::vector<U>(n));U high=0;\n    auto diff=[](std::int32_t a0,std::int32_t\
    \ b0)->U{std::int64_t x=std::int64_t(a0)-b0;return U(x<0?-x:x);};\n    for(int\
    \ i=0;i<n;++i){check(a[i].power>0);for(int j=0;j<n;++j){U d=diff(a[i].x,a[j].x)+diff(a[i].y,a[j].y);\n\
    \        need[i][j]=d/a[i].power+U(d%a[i].power!=0);high=std::max(high,need[i][j]);}}\n\
    \    auto start=[&](U cap){std::vector<char> seen(n);\n        auto visit=[&](int\
    \ r){std::vector<int> q{r};seen[r]=1;for(std::size_t j=0;j<q.size();++j)for(int\
    \ v=0;v<n;++v)\n                    if(!seen[v] && need[q[j]][v]<=cap){seen[v]=1;q.push_back(v);}\n\
    \            return size(q.size());};\n        int root=0;for(int r=0;r<n;++r)if(!seen[r]){visit(r);root=r;}\n\
    \        std::fill(seen.begin(),seen.end(),0);return visit(root)==n?root:-1;\n\
    \    };\n    U lo=0;while(lo<high){U mid=lo+(high-lo)/2;if(start(mid)>=0)high=mid;else\
    \ lo=mid+1;}\n    return {lo,start(lo)};\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/FewestFlightsRichestSouvenirs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFlightsRichestSouvenirs.hpp.html\n\
    #line 6 \"daily/algorithm/FewestFlightsRichestSouvenirs.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ShortestSouvenirTrip{int flights;std::uint64_t value;};\nclass FewestFlightsRichestSouvenirs{\n\
    \    int n_;std::vector<std::vector<ShortestSouvenirTrip>> table_;\npublic:\n\
    \    FewestFlightsRichestSouvenirs(const std::vector<std::uint64_t>& value,const\
    \ std::vector<std::pair<int,int>>& flights):n_(transport_detail::size(value.size())),table_(n_,std::vector<ShortestSouvenirTrip>(n_,{-1,0})){\n\
    \        std::vector<std::vector<int>> g(n_);for(auto[u,v]:flights){transport_detail::check(u>=0\
    \ && u<n_ && v>=0 && v<n_);g[u].push_back(v);}\n        for(int s=0;s<n_;++s){auto&\
    \ row=table_[s];std::vector<int> q{s};row[s]={0,value[s]};\n            for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];for(int v:g[u]){\n                int d=row[u].flights+1;if(row[v].flights>=0\
    \ && row[v].flights!=d)continue;\n                auto score=transport_detail::add(row[u].value,value[v]);\n\
    \                if(row[v].flights<0){row[v]={d,score};q.push_back(v);}else if(row[v].flights==d)row[v].value=std::max(row[v].value,score);\n\
    \            }}\n        }\n    }\n    std::optional<ShortestSouvenirTrip> query(int\
    \ from,int to)const{\n        transport_detail::check(from>=0 && from<n_ && to>=0\
    \ && to<n_);auto s=table_[from][to];if(s.flights<0)return std::nullopt;return\
    \ s;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OpposingShortestRoutesNoCollision.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OpposingShortestRoutesNoCollision.hpp.html\n\
    #line 4 \"daily/algorithm/OpposingShortestRoutesNoCollision.hpp\"\n#include <functional>\n\
    #include <queue>\n#line 7 \"daily/algorithm/OpposingShortestRoutesNoCollision.hpp\"\
    \n\nnamespace eez::daily {\nstruct OpposingTripRoad{int u,v;std::uint32_t length;};\n\
    inline std::uint32_t opposing_shortest_routes_no_collision(int n,const std::vector<OpposingTripRoad>&\
    \ roads,int a,int b,std::uint32_t mod){\n    using namespace transport_detail;check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b && mod>0);\n    using E=std::pair<int,std::uint32_t>;using\
    \ Q=std::pair<U,int>;\n    std::vector<std::vector<E>> g(n);for(auto[u,v,w]:roads){check(u>=0\
    \ && u<n && v>=0 && v<n && w>0);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n\
    \    const U inf=std::numeric_limits<U>::max();\n    auto run=[&](int start){std::vector<U>d(n,inf),ways(n);std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;d[start]=0;ways[start]=1%mod;q.emplace(0,start);\n        while(!q.empty()){auto\
    \ [dist,u]=q.top();q.pop();if(d[u]!=dist)continue;\n            for(auto[v,w]:g[u]){U\
    \ next=dist+w;if(next<d[v]){d[v]=next;ways[v]=ways[u];q.emplace(next,v);}else\
    \ if(next==d[v])ways[v]=(ways[v]+ways[u])%mod;}}\n        return std::pair{std::move(d),std::move(ways)};};\n\
    \    auto [da,wa]=run(a);if(da[b]==inf)return 0;auto [db,wb]=run(b);\n    U D=da[b],ans=wa[b]*wa[b]%mod;\n\
    \    auto exclude=[&](U count){count%=mod;U x=count*count%mod;ans=(ans+mod-x)%mod;};\n\
    \    for(int v=0;v<n;++v)if(da[v]!=inf && da[v]==db[v] && da[v]*2==D)exclude(wa[v]*wb[v]);\n\
    \    auto edge=[&](int u,int v,U w){if(da[u]>=D || db[v]>=D || w>D-da[u])return;\n\
    \        if(db[v]==D-da[u]-w && da[u]*2<D && db[v]*2<D)exclude(wa[u]*wb[v]);};\n\
    \    for(auto[u,v,w]:roads){edge(u,v,w);edge(v,u,w);}\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_17.cpp\"\
    \n#include <cassert>\n#include <iomanip>\n#include <iostream>\n#include <string>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;\n\
    int main(int argc,char**argv){\n    if(argc!=2)return 1;\n    string key=argv[1];int\
    \ n,m,k;\n    auto edges=[&](int count,int base){vector<P>e(count);for(auto&[u,v]:e){cin>>u>>v;u-=base;v-=base;}return\
    \ e;};\n    auto rooted=[&](const vector<P>& e){vector<vector<P>>g(n);for(int\
    \ i=0;i<int(e.size());++i){auto[u,v]=e[i];g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \        V p(n,-1),q{0},id(n,-1);for(size_t i=0;i<q.size();++i){int v=q[i];for(auto[u,j]:g[v])if(u!=p[v]){p[u]=v;id[u]=j;q.push_back(u);}}return\
    \ pair{p,id};};\n    if(key==\"lc1494\"){cin>>n>>m>>k;auto e=edges(m,1);auto r=semester_capped_prerequisite_plan(n,e,k);assert(r);V\
    \ term(n,-1);\n        for(int i=0;i<int(r->size());++i){assert(int((*r)[i].size())<=k);for(int\
    \ v:(*r)[i]){assert(term[v]<0);term[v]=i;}}\n        for(auto[a,b]:e)assert(term[a]<term[b]);\n\
    \        cout<<r->size();}\n    else if(key==\"lc2493\"){cin>>n>>m;auto e=edges(m,1);auto\
    \ r=maximum_adjacent_tier_grouping(n,e);if(r){for(auto[a,b]:e)assert(abs(r->tier[a]-r->tier[b])==1);cout<<r->groups;}else\
    \ cout<<-1;}\n    else if(key==\"lc2127\"){cin>>n;V f(n);for(int&v:f)cin>>v;auto\
    \ circle=favorite_neighbor_circle_invites(f);int k2=int(circle.size());V seen(n);\n\
    \        for(int i=0;i<k2;++i){int a=circle[i];assert(!seen[a]++);assert(f[a]==circle[(i+1)%k2]||f[a]==circle[(i+k2-1)%k2]);}cout<<k2;}\n\
    \    else if(key==\"lc2039\"){cin>>n>>m;vector<uint32_t> pat(n);for(auto&v:pat)cin>>v;auto\
    \ e=edges(m,0);cout<<resending_network_idle_time(n,e,pat);}\n    else if(key==\"\
    lc3067\"){uint32_t speed;cin>>n>>speed;vector<P>e(n-1);vector<uint32_t> w(n-1),cost(n);\n\
    \        for(int i=0;i<n-1;++i)cin>>e[i].first>>e[i].second>>w[i];\n        auto\
    \ [p,id]=rooted(e);for(int i=1;i<n;++i)cost[i]=w[id[i]];for(auto x:branch_divisible_server_pairs(p,cost,speed))cout<<x<<\"\
    \ \";}\n    else if(key==\"lc1377\"){int t,target;cin>>n>>t>>target;auto [p,id]=rooted(edges(n-1,1));cout<<setprecision(17)<<no_revisit_tree_jump_probability(p,target-1,t).approximate();}\n\
    \    else if(key==\"abc226_e\"){cin>>n>>m;auto e=edges(m,1);cout<<outdegree_one_road_orientations(n,e,998244353);}\n\
    \    else if(key==\"abc257_d\"){cin>>n;vector<JumpPlatform>a(n);for(auto&x:a)cin>>x.x>>x.y>>x.power;cout<<uniform_jump_power_to_reach_all(a).first;}\n\
    \    else if(key==\"abc286_e\"){cin>>n;vector<uint64_t> v(n);for(auto&x:v)cin>>x;vector<P>e;\n\
    \        for(int i=0;i<n;++i){string s;cin>>s;for(int j=0;j<n;++j)if(s[j]=='Y')e.emplace_back(i,j);}\n\
    \        FewestFlightsRichestSouvenirs index(v,e);cin>>k;while(k--){int a,b;cin>>a>>b;auto\
    \ z=index.query(a-1,b-1);if(z)cout<<z->flights<<\" \"<<z->value<<\"\\n\";else\
    \ cout<<\"Impossible\\n\";}}\n    else if(key==\"arc090_c\"){int a,b;cin>>n>>m>>a>>b;vector<OpposingTripRoad>e(m);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}cout<<opposing_shortest_routes_no_collision(n,e,a-1,b-1,1000000007);}\n\
    \    else return 1;\n}\n"
  code: "#include \"daily/algorithm/SemesterCappedPrerequisitePlan.hpp\"\n#include\
    \ \"daily/algorithm/MaximumAdjacentTierGrouping.hpp\"\n#include \"daily/algorithm/FavoriteNeighborCircleInvites.hpp\"\
    \n#include \"daily/algorithm/ResendingNetworkIdleTime.hpp\"\n#include \"daily/algorithm/BranchDivisibleServerPairs.hpp\"\
    \n#include \"daily/algorithm/NoRevisitTreeJumpProbability.hpp\"\n#include \"daily/algorithm/OutdegreeOneRoadOrientations.hpp\"\
    \n#include \"daily/algorithm/UniformJumpPowerToReachAll.hpp\"\n#include \"daily/algorithm/FewestFlightsRichestSouvenirs.hpp\"\
    \n#include \"daily/algorithm/OpposingShortestRoutesNoCollision.hpp\"\n#include\
    \ <cassert>\n#include <iomanip>\n#include <iostream>\n#include <string>\nusing\
    \ namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;\n\
    int main(int argc,char**argv){\n    if(argc!=2)return 1;\n    string key=argv[1];int\
    \ n,m,k;\n    auto edges=[&](int count,int base){vector<P>e(count);for(auto&[u,v]:e){cin>>u>>v;u-=base;v-=base;}return\
    \ e;};\n    auto rooted=[&](const vector<P>& e){vector<vector<P>>g(n);for(int\
    \ i=0;i<int(e.size());++i){auto[u,v]=e[i];g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \        V p(n,-1),q{0},id(n,-1);for(size_t i=0;i<q.size();++i){int v=q[i];for(auto[u,j]:g[v])if(u!=p[v]){p[u]=v;id[u]=j;q.push_back(u);}}return\
    \ pair{p,id};};\n    if(key==\"lc1494\"){cin>>n>>m>>k;auto e=edges(m,1);auto r=semester_capped_prerequisite_plan(n,e,k);assert(r);V\
    \ term(n,-1);\n        for(int i=0;i<int(r->size());++i){assert(int((*r)[i].size())<=k);for(int\
    \ v:(*r)[i]){assert(term[v]<0);term[v]=i;}}\n        for(auto[a,b]:e)assert(term[a]<term[b]);\n\
    \        cout<<r->size();}\n    else if(key==\"lc2493\"){cin>>n>>m;auto e=edges(m,1);auto\
    \ r=maximum_adjacent_tier_grouping(n,e);if(r){for(auto[a,b]:e)assert(abs(r->tier[a]-r->tier[b])==1);cout<<r->groups;}else\
    \ cout<<-1;}\n    else if(key==\"lc2127\"){cin>>n;V f(n);for(int&v:f)cin>>v;auto\
    \ circle=favorite_neighbor_circle_invites(f);int k2=int(circle.size());V seen(n);\n\
    \        for(int i=0;i<k2;++i){int a=circle[i];assert(!seen[a]++);assert(f[a]==circle[(i+1)%k2]||f[a]==circle[(i+k2-1)%k2]);}cout<<k2;}\n\
    \    else if(key==\"lc2039\"){cin>>n>>m;vector<uint32_t> pat(n);for(auto&v:pat)cin>>v;auto\
    \ e=edges(m,0);cout<<resending_network_idle_time(n,e,pat);}\n    else if(key==\"\
    lc3067\"){uint32_t speed;cin>>n>>speed;vector<P>e(n-1);vector<uint32_t> w(n-1),cost(n);\n\
    \        for(int i=0;i<n-1;++i)cin>>e[i].first>>e[i].second>>w[i];\n        auto\
    \ [p,id]=rooted(e);for(int i=1;i<n;++i)cost[i]=w[id[i]];for(auto x:branch_divisible_server_pairs(p,cost,speed))cout<<x<<\"\
    \ \";}\n    else if(key==\"lc1377\"){int t,target;cin>>n>>t>>target;auto [p,id]=rooted(edges(n-1,1));cout<<setprecision(17)<<no_revisit_tree_jump_probability(p,target-1,t).approximate();}\n\
    \    else if(key==\"abc226_e\"){cin>>n>>m;auto e=edges(m,1);cout<<outdegree_one_road_orientations(n,e,998244353);}\n\
    \    else if(key==\"abc257_d\"){cin>>n;vector<JumpPlatform>a(n);for(auto&x:a)cin>>x.x>>x.y>>x.power;cout<<uniform_jump_power_to_reach_all(a).first;}\n\
    \    else if(key==\"abc286_e\"){cin>>n;vector<uint64_t> v(n);for(auto&x:v)cin>>x;vector<P>e;\n\
    \        for(int i=0;i<n;++i){string s;cin>>s;for(int j=0;j<n;++j)if(s[j]=='Y')e.emplace_back(i,j);}\n\
    \        FewestFlightsRichestSouvenirs index(v,e);cin>>k;while(k--){int a,b;cin>>a>>b;auto\
    \ z=index.query(a-1,b-1);if(z)cout<<z->flights<<\" \"<<z->value<<\"\\n\";else\
    \ cout<<\"Impossible\\n\";}}\n    else if(key==\"arc090_c\"){int a,b;cin>>n>>m>>a>>b;vector<OpposingTripRoad>e(m);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}cout<<opposing_shortest_routes_no_collision(n,e,a-1,b-1,1000000007);}\n\
    \    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/SemesterCappedPrerequisitePlan.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/MaximumAdjacentTierGrouping.hpp
  - daily/algorithm/FavoriteNeighborCircleInvites.hpp
  - daily/algorithm/ResendingNetworkIdleTime.hpp
  - daily/algorithm/BranchDivisibleServerPairs.hpp
  - daily/algorithm/NoRevisitTreeJumpProbability.hpp
  - daily/algorithm/OutdegreeOneRoadOrientations.hpp
  - daily/algorithm/UniformJumpPowerToReachAll.hpp
  - daily/algorithm/FewestFlightsRichestSouvenirs.hpp
  - daily/algorithm/OpposingShortestRoutesNoCollision.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_17.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_17.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_17.cpp
- /library/tests/sequence_transport/official2_17.cpp.html
title: tests/sequence_transport/official2_17.cpp
---

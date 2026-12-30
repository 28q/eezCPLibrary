---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingPhaseParticlePairs.hpp
    title: "\u7B49\u5DEE\u7684\u306A\u5411\u304D\u53CD\u8EE2\u533A\u9593\u3092\u6301\
      \u3064\u4E00\u6B21\u5143\u70B9\u5217\u306E\u885D\u7A81\u6D88\u6EC5\u306E\u89B3\
      \u6E2C\u756A\u53F7"
  - icon: ':warning:'
    path: daily/algorithm/BackwardTimeFlightArrivals.hpp
    title: "\u904E\u53BB\u3078\u5411\u304B\u3046\u6642\u523B\u4ED8\u304D\u8FBA\u3082\
      \u8A31\u3059\u6700\u65E9\u5230\u9054\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/FirstVisitWeightedTreeService.hpp
    title: "\u6728\u306E\u6700\u77ED\u5168\u57DF\u5DE1\u56DE\u306B\u304A\u3051\u308B\
      \u521D\u56DE\u8A2A\u554F\u6642\u523B\u306E\u91CD\u307F\u4ED8\u304D\u548C\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LastGroupMemberDispatch.hpp
    title: "\u96C6\u5408\u306E\u672A\u9078\u629E\u8981\u7D20\u304C\u4E00\u3064\u306E\
      \u3068\u304D\u8FFD\u52A0\u3059\u308B\u9589\u5305"
  - icon: ':warning:'
    path: daily/algorithm/ListedThreeColorTreeStations.hpp
    title: "\u4E00\u90E8\u306E\u9802\u70B9\u8272\u3092\u56FA\u5B9A\u3057\u305F\u6728\
      \u306E\u9069\u6B63\u5F69\u8272\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MovingLaneFrontlineObservation.hpp
    title: "\u4E00\u6B21\u5143\u904B\u52D5\u3059\u308B\u5358\u4F4D\u533A\u9593\u306E\
      \u89B3\u6E2C\u7DDA\u4E0A\u306E\u6700\u512A\u5148\u51FA\u73FE\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/NoWaitDagMeetingTime.hpp
    title: "\u4E8C\u3064\u306E\u91CD\u307F\u4F53\u7CFB\u306E DAG \u3067\u540C\u3058\
      \u7DCF\u91CD\u307F\u3068\u306A\u308B\u6700\u5C0F\u7D4C\u8DEF\u9577"
  - icon: ':warning:'
    path: daily/algorithm/SpacetimeOneShotPickups.hpp
    title: "\u4E00\u6B21\u5143\u6642\u7A7A\u306E\u5230\u9054\u53EF\u80FD\u6027\u3092\
      \u8FBA\u3068\u3059\u308B\u6700\u5927\u4E00\u5BFE\u4E00\u30DE\u30C3\u30C1\u30F3\
      \u30B0"
  - icon: ':warning:'
    path: daily/algorithm/TreeRouteXorPairProfile.hpp
    title: "\u6728\u306E\u8FBA XOR \u306E\u5168\u9802\u70B9\u5BFE\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/UniformSuccessorStationColors.hpp
    title: "\u540C\u8272\u9802\u70B9\u306E\u5168\u5F8C\u7D99\u304C\u540C\u8272\u3068\
      \u306A\u308B\u9802\u70B9\u5F69\u8272\u306E\u6700\u5927\u8272\u6570"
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
  bundledCode: "#line 2 \"daily/algorithm/NoWaitDagMeetingTime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitDagMeetingTime.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoWaitDagMeetingTime.hpp\"\
    \n#include <optional>\n#include <array>\n\nnamespace eez::daily {\nstruct NoWaitDagMeetingTime\
    \ {\n    struct Road{int from,to,time_a,time_b;};\n    static std::optional<int>\
    \ earliest(int n,std::span<const Road> roads,int s,int t,int horizon){\n     \
    \   using transport_detail::check;check(0<=s&&s<=t&&t<n&&horizon>=0);std::size_t\
    \ lim=std::size_t(horizon)+1;\n        std::vector<std::vector<Road>>g(n);for(auto\
    \ e:roads){check(0<=e.from&&e.from<e.to&&e.to<n&&e.time_a>=0&&e.time_b>=0);g[e.from].push_back(e);}\n\
    \        std::vector<std::vector<std::array<bool,2>>>dp(n,std::vector<std::array<bool,2>>(lim));dp[s][0]={true,true};\n\
    \        for(int u=s;u<t;++u)for(auto e:g[u])for(int i=0;i<2;++i){auto w=std::size_t(i?e.time_b:e.time_a);\n\
    \            if(w<lim)for(std::size_t j=0;j<lim-w;++j)if(dp[u][j][i])dp[e.to][j+w][i]=true;}\n\
    \        for(std::size_t j=0;j<lim;++j)if(dp[t][j][0]&&dp[t][j][1])return int(j);\n\
    \        return {};\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TreeRouteXorPairProfile.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRouteXorPairProfile.hpp.html\n\
    #line 5 \"daily/algorithm/TreeRouteXorPairProfile.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TreeRouteXorPairProfile {\n    using U=std::uint64_t;struct Result{std::array<U,64>\
    \ one_pairs{};\n        std::uint32_t sum_mod(std::uint32_t mod)const{transport_detail::check(mod>0);U\
    \ a=0;\n            for(int i=64;i-->0;)a=(2*a+one_pairs[i]%mod)%mod;\n      \
    \      return static_cast<std::uint32_t>(a);}};\n    static Result profile(std::span<const\
    \ int> p,std::span<const U> weight){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==weight.size());Result\
    \ a;std::vector<U> val(t.n);\n        for(int v:t.order){if(p[v]>=0)val[v]=val[p[v]]^weight[v];for(int\
    \ i=0;i<64;++i)a.one_pairs[i]+=(val[v]>>i)&1;}\n        for(auto& c:a.one_pairs)c*=U(t.n)-c;\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ListedThreeColorTreeStations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ListedThreeColorTreeStations.hpp.html\n\
    #line 5 \"daily/algorithm/ListedThreeColorTreeStations.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ListedThreeColorTreeStations {\n    static int count(std::span<const\
    \ int> p,std::span<const int> masks,int mod=1000000007){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(p.size()==masks.size()&&mod>0);std::vector<std::array<std::int64_t,3>>dp(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;transport_detail::check(0<=masks[v]&&masks[v]<8);\n\
    \            for(int c=0;c<3;++c){auto& f=dp[v][c];f=((masks[v]>>c)&1)%mod;for(int\
    \ u:t.child[v])f=f*((dp[u][(c+1)%3]+dp[u][(c+2)%3])%mod)%mod;}}\n        const\
    \ auto& r=dp[t.root];return int((r[0]+r[1]+r[2])%mod);\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/UniformSuccessorStationColors.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSuccessorStationColors.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 6 \"daily/algorithm/UniformSuccessorStationColors.hpp\"\
    \n\nnamespace eez::daily {\nstruct UniformSuccessorStationColors {\n    using\
    \ Arc=std::pair<int,int>;\n    static std::vector<int> classify(int n,std::span<const\
    \ Arc> edges){\n        using transport_detail::check;check(n>=0);UnionFind uf(n);std::vector<int>dest(n,-1);std::vector<Arc>\
    \ pairs;\n        for(auto[u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);if(dest[u]>=0)pairs.emplace_back(dest[u],v);else\
    \ dest[u]=v;}\n        for(std::size_t i=0;i<pairs.size();++i){auto [u,v]=pairs[i];int\
    \ a=uf.leader(u),b=uf.leader(v);if(a==b)continue;\n            int x=dest[a],y=dest[b];if(x>=0&&y>=0)pairs.emplace_back(x,y);uf.merge(a,b);dest[uf.leader(a)]=x<0?y:x;}\n\
    \        std::vector<int>color(n,-1),out(n);int next=0;for(int i=0;i<n;++i){auto&\
    \ c=color[uf.leader(i)];if(c<0)c=next++;out[i]=c;}\n        return out;\n    }\n\
    };\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SpacetimeOneShotPickups.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SpacetimeOneShotPickups.hpp.html\n\
    #line 4 \"daily/algorithm/SpacetimeOneShotPickups.hpp\"\n#include <map>\n#include\
    \ <tuple>\n\nnamespace eez::daily {\nstruct SpacetimeOneShotPickups {\n    struct\
    \ Event{std::uint32_t time;std::int32_t position;std::uint32_t count;bool worker;};\n\
    \    static std::uint64_t maximum(std::span<const Event> events){\n        using\
    \ I=std::int64_t;using U=std::uint64_t;(void)transport_detail::size(events.size());std::vector<std::tuple<I,bool,I,U>>\
    \ a;\n        for(auto[t,x,q,w]:events)a.emplace_back(I(t)+x,!w,I(t)-x,q);\n \
    \       std::sort(a.begin(),a.end());std::map<I,U> available;U ans=0;\n      \
    \  for(auto[u,item,v,count]:a){(void)u;if(!item){available[v]+=count;continue;}\n\
    \            while(count){auto it=available.upper_bound(v);if(it==available.begin())break;--it;\n\
    \                U z=std::min(count,it->second);count-=z;it->second-=z;ans+=z;if(!it->second)available.erase(it);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BackwardTimeFlightArrivals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BackwardTimeFlightArrivals.hpp.html\n\
    #line 5 \"daily/algorithm/BackwardTimeFlightArrivals.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BackwardTimeFlightArrivals {\n    using Time=std::uint32_t;struct\
    \ Flight{int from;Time depart;int to;Time arrive;};\n    static std::vector<std::optional<Time>>\
    \ earliest(std::span<const Time> lag,std::span<const Flight> flights,int s,Time\
    \ start){\n        using namespace transport_detail;int n=size(lag.size());check(0<=s&&s<n);std::vector<std::vector<Flight>>g(n);\n\
    \        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}for(auto&r:g)std::sort(r.begin(),r.end(),[](auto\
    \ x,auto y){return x.depart<y.depart;});\n        std::vector<std::optional<Time>>\
    \ a(n);std::vector<U> ready(n,std::numeric_limits<U>::max());std::vector<int>q{s};ready[s]=start;a[s]=start;\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];auto&r=g[u];while(!r.empty()&&r.back().depart>=ready[u]){\n\
    \                auto f=r.back();r.pop_back();int v=f.to;if(!a[v]||f.arrive<*a[v])a[v]=f.arrive;\n\
    \                U threshold=U(f.arrive)+lag[v];if(threshold<ready[v]){ready[v]=threshold;q.push_back(v);}}}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FirstVisitWeightedTreeService.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstVisitWeightedTreeService.hpp.html\n\
    #line 4 \"daily/algorithm/FirstVisitWeightedTreeService.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FirstVisitWeightedTreeService {\n    using U=std::uint64_t;struct\
    \ Result{U time,cost;};\n    static Result minimum(std::span<const int> p,std::span<const\
    \ std::uint32_t> rate,bool return_to_root){\n        using namespace transport_detail;Tree\
    \ t(p);check(p.size()==rate.size()&&t.n<=200000);for(auto x:rate)check(x<=100000000);\n\
    \        std::vector<U> weight(rate.begin(),rate.end()),size(t.n,1),closed(t.n),open(t.n);std::vector<int>\
    \ height(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;auto& children=t.child[v];\n            std::sort(children.begin(),children.end(),[&](int\
    \ a,int b){U left=size[a]*weight[b],right=size[b]*weight[a];return left!=right?left<right:a<b;});\n\
    \            U time=0;for(int c:children){closed[v]+=closed[c]+(time+1)*weight[c];time+=2*size[c];size[v]+=size[c];weight[v]+=weight[c];height[v]=std::max(height[v],height[c]+1);}\n\
    \            if(children.empty())continue;\n            U tail_time=0,tail_weight=0;open[v]=std::numeric_limits<U>::max();\n\
    \            for(auto jt=children.rbegin();jt!=children.rend();++jt){int c=*jt;if(height[c]+1==height[v]){\n\
    \                    U cost=closed[v]-closed[c]-(2*size[c])*tail_weight+tail_time*weight[c]+open[c];open[v]=std::min(open[v],cost);}\n\
    \                tail_time+=2*size[c];tail_weight+=weight[c];}}\n        int r=t.root;return\
    \ {2*(size[r]-1)-(return_to_root?0:height[r]),return_to_root?closed[r]:open[r]};\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LastGroupMemberDispatch.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastGroupMemberDispatch.hpp.html\n\
    #line 4 \"daily/algorithm/LastGroupMemberDispatch.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LastGroupMemberDispatch {\n    static std::vector<int> members(int\
    \ n,const std::vector<std::vector<int>>& groups,std::span<const int> seed){\n\
    \        using namespace transport_detail;check(n>=0);int m=size(groups.size());std::vector<std::vector<int>>member(n);std::vector<int>last(n,-1),count(m),val(m);\n\
    \        for(int j=0;j<m;++j){count[j]=size(groups[j].size());check(count[j]>=2);for(int\
    \ x:groups[j]){check(0<=x&&x<n&&last[x]!=j);last[x]=j;member[x].push_back(j);val[j]^=x;}}\n\
    \        std::vector<bool> seen(n);std::vector<int>q;auto offer=[&](int x){if(!seen[x]){seen[x]=true;q.push_back(x);}};\n\
    \        for(int x:seed){check(0<=x&&x<n);offer(x);}for(std::size_t i=0;i<q.size();++i){int\
    \ x=q[i];for(int j:member[x]){val[j]^=x;if(--count[j]==1)offer(val[j]);}}\n  \
    \      q.clear();for(int x=0;x<n;++x)if(seen[x])q.push_back(x);\n        return\
    \ q;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AlternatingPhaseParticlePairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPhaseParticlePairs.hpp.html\n\
    #line 4 \"daily/algorithm/AlternatingPhaseParticlePairs.hpp\"\n#include <queue>\n\
    #line 6 \"daily/algorithm/AlternatingPhaseParticlePairs.hpp\"\n#include <functional>\n\
    \nnamespace eez::daily {\nstruct AlternatingPhaseParticlePairs {\n    using U=std::uint64_t;\n\
    \    static std::vector<U> rounds(std::span<const U> p,std::span<const std::uint32_t>\
    \ speed){\n        using namespace transport_detail;int n=size(p.size());check(n%2==0&&p.size()==speed.size());std::vector<int>prev(n),next(n);std::vector<U>ans(n);\n\
    \        for(int i=0;i<n;++i){check(speed[i]>0&&p[i]<=1000000000000000000ULL&&(!i||p[i]>p[i-1]));prev[i]=i-1;next[i]=i+1;}\n\
    \        using Item=std::tuple<U,int,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>q;\n\
    \        auto push=[&](int a,int b){if(a<0||b>=n)return;U gap=p[b]-p[a],v=U(speed[a])+speed[b];U\
    \ d=gap/v+(gap%v!=0);q.emplace(2*d-(a%2==0),a,b);};\n        for(int i=1;i<n;++i)push(i-1,i);\n\
    \        while(!q.empty()){auto [t,a,b]=q.top();q.pop();if(ans[a]||ans[b]||next[a]!=b)continue;\n\
    \            ans[a]=ans[b]=t;int l=prev[a],r=next[b];if(l>=0)next[l]=r;if(r<n)prev[r]=l;push(l,r);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MovingLaneFrontlineObservation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MovingLaneFrontlineObservation.hpp.html\n\
    #line 4 \"daily/algorithm/MovingLaneFrontlineObservation.hpp\"\n#include <set>\n\
    #line 6 \"daily/algorithm/MovingLaneFrontlineObservation.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MovingLaneFrontlineObservation {\n    using U=std::uint64_t;struct\
    \ Runner{std::uint32_t back;int depth;std::uint32_t unit_time;};\n    static std::vector<int>\
    \ visible(std::span<const Runner> runners){\n        using namespace transport_detail;int\
    \ n=size(runners.size());std::set<int>depth;std::vector<std::tuple<U,bool,int>>events;\n\
    \        for(int i=0;i<n;++i){auto [b,z,r]=runners[i];check(b>0&&r>0&&depth.insert(z).second);events.emplace_back(U(b-1)*r,true,i);events.emplace_back(U(b)*r,false,i);}\n\
    \        std::sort(events.begin(),events.end());std::set<std::pair<int,int>> active;std::vector<bool>seen(n);\n\
    \        for(std::size_t j=0;j<events.size();){auto time=std::get<0>(events[j]);do{auto[t,start,i]=events[j++];(void)t;auto\
    \ key=std::pair{runners[i].depth,i};\n                if(start)active.insert(key);else\
    \ active.erase(key);}while(j<events.size()&&std::get<0>(events[j])==time);\n \
    \           if(j<events.size()&&!active.empty())seen[active.begin()->second]=true;}\n\
    \        std::vector<int> ans;for(int i=0;i<n;++i)if(seen[i])ans.push_back(i);\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch2_33.cpp\"\
    \n#include <cassert>\n#include <bit>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#line 17 \"tests/sequence_transport/batch2_33.cpp\"\nusing\
    \ namespace std;using namespace eez::daily;using E=pair<int,int>;mt19937 rng(3301);int\
    \ checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}\n\
    void graph(){for(int t=0;t<1200;++t){int n=2+R(7),lim=R(18);using P=NoWaitDagMeetingTime;vector<P::Road>e;vector<vector<P::Road>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(2)){P::Road r{i,j,R(8),R(8)};e.push_back(r);g[i].push_back(r);}set<int>x,y;auto\
    \ walk=[&](auto&&rec,int u,int a,int b)->void{if(u==n-1){x.insert(a);y.insert(b);}else\
    \ for(auto r:g[u])rec(rec,r.to,a+r.time_a,b+r.time_b);};walk(walk,0,0,0);optional<int>z;for(int\
    \ i:x)if(i<=lim&&y.count(i)){z=i;break;}ck(z==P::earliest(n,e,0,n-1,lim));}\n\
    \    for(int t=0;t<1000;++t){int n=1+R(7);vector<int>p(n,-1),mask(n);vector<uint64_t>w(n);vector<vector<pair<int,uint64_t>>>\
    \ g(n);for(int i=1;i<n;++i){p[i]=R(i);w[i]=(uint64_t(rng())<<32)|rng();g[i].emplace_back(p[i],w[i]);g[p[i]].emplace_back(i,w[i]);}for(int&i:mask)i=R(8);int\
    \ mod=1+R(60);\n        auto a=TreeRouteXorPairProfile::profile(p,w);array<uint64_t,64>freq{};uint64_t\
    \ val=0;\n        for(int i=0;i<n;++i){auto walk=[&](auto&&rec,int u,int par,uint64_t\
    \ h)->void{if(u>i){for(int j=0;j<64;++j)freq[j]+=(h>>j)&1;val=(val+h%mod)%mod;}for(auto[v,x]:g[u])if(v!=par)rec(rec,v,u,h^x);};walk(walk,i,-1,0);}ck(a.one_pairs==freq&&a.sum_mod(mod)==val);\n\
    \        vector<int>c(n);int count=0;auto rec=[&](auto&&f,int i)->void{if(i==n){++count;return;}for(int\
    \ j=0;j<3;++j)if((mask[i]>>j&1)&&(p[i]<0||c[p[i]]!=j)){c[i]=j;f(f,i+1);}};rec(rec,0);ck(ListedThreeColorTreeStations::count(p,mask,mod)==count%mod);}\n\
    \    for(int t=0;t<650;++t){int n=1+R(6);vector<E>e;for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)if(R(4)==0)e.emplace_back(i,j);vector<int>p(n),ans;int best=-1;\n\
    \        auto visit=[&](auto&&f,int i,int next)->void{if(i<n){for(int c=0;c<=next;++c){p[i]=c;f(f,i+1,max(c+1,next));}return;}vector<int>out(n,-1);for(auto[u,v]:e){int&x=out[p[u]];if(x>=0&&x!=p[v])return;x=p[v];}if(next>best){best=next;ans=p;}};visit(visit,0,0);ck(ans==UniformSuccessorStationColors::classify(n,e));}\n\
    }\nvoid dispatch(){for(int t=0;t<1400;++t){using P=SpacetimeOneShotPickups;int\
    \ m=R(8);vector<P::Event>e;vector<E>w,item;for(int j=0;j<m;++j){int tm=R(11),x=R(11)-5,k=1+R(2);bool\
    \ worker=R(2);e.push_back({unsigned(tm),x,unsigned(k),worker});for(int i=0;i<k;++i)(worker?w:item).emplace_back(tm,x);}\n\
    \        int best=0;auto dfs=[&](auto&&f,int i,int mask,int count)->void{if(i==int(w.size())){best=max(best,count);return;}f(f,i+1,mask,count);for(int\
    \ j=0;j<int(item.size());++j)if(!(mask>>j&1)&&abs(item[j].second-w[i].second)<=item[j].first-w[i].first)f(f,i+1,mask|(1<<j),count+1);};dfs(dfs,0,0,0);ck(P::maximum(e)==unsigned(best));}\n\
    \    for(int z=0;z<2200;++z){using P=BackwardTimeFlightArrivals;int n=1+R(7),m=R(22),s=R(n),start=R(11);vector<uint32_t>lag(n);for(auto&v:lag)v=R(7);vector<P::Flight>es;for(int\
    \ i=0;i<m;++i)es.push_back({R(n),unsigned(R(18)),R(n),unsigned(R(18))});\n   \
    \     vector<bool>used(m);bool any=true;while(any){any=false;for(int i=0;i<m;++i)if(!used[i]){auto\
    \ e=es[i];bool ok=e.from==s&&e.depart>=unsigned(start);for(int j=0;j<m&&!ok;++j)if(used[j]&&es[j].to==e.from&&es[j].arrive+lag[e.from]<=e.depart)ok=true;if(ok){used[i]=true;any=true;}}}\n\
    \        vector<optional<uint32_t>>a(n);a[s]=start;for(int i=0;i<m;++i)if(used[i]){auto[e,r,v,time]=es[i];(void)e;(void)r;if(!a[v]||*a[v]>time)a[v]=time;}ck(a==P::earliest(lag,es,s,start));}\n\
    \    for(int t=0;t<1000;++t){int n=2+R(7),m=R(9),initial=R(1<<n);vector<vector<int>>g;vector<int>masks,seed;for(int\
    \ i=0;i<n;++i)if(initial>>i&1)seed.push_back(i);for(int j=0;j<m;++j){int mask=R(1<<n);if(popcount(unsigned(mask))<2)continue;vector<int>a;for(int\
    \ i=0;i<n;++i)if(mask>>i&1)a.push_back(i);masks.push_back(mask);g.push_back(a);}\n\
    \        int required=(1<<n)-1;for(int a=0;a<(1<<n);++a)if((a&initial)==initial){bool\
    \ ok=true;for(int h:masks)if(popcount(unsigned(h&~a))==1)ok=false;if(ok)required&=a;}int\
    \ got=0;for(int x:LastGroupMemberDispatch::members(n,g,seed))got|=1<<x;ck(required==got);}\n\
    }\nvoid service(){for(int t=0;t<750;++t){int n=1+R(9),all=(1<<n)-1;vector<int>p(n,-1);vector<uint32_t>w(n);vector<vector<int>>g(n);for(int\
    \ j=1;j<n;++j){p[j]=R(j);g[p[j]].push_back(j);g[j].push_back(p[j]);}for(auto&x:w)x=R(12);const\
    \ int inf=1000000;\n        vector<vector<int>>a(1<<n,vector<int>(n,inf));a[1][0]=0;int\
    \ ot=-1,ct=-1,oc=0,cc=0;for(int tm=0;tm<=2*(n-1);++tm){int z=*min_element(a[all].begin(),a[all].end());if(z<inf&&ot<0){ot=tm;oc=z;}if(a[all][0]<inf&&ct<0){ct=tm;cc=a[all][0];}if(ct>=0)break;\n\
    \            vector<vector<int>>b(1<<n,vector<int>(n,inf));for(int mask=1;mask<=all;++mask)for(int\
    \ i=0;i<n;++i)if(a[mask][i]<inf)for(int v:g[i]){int k=mask|(1<<v),val=a[mask][i]+(k==mask?0:(tm+1)*int(w[v]));b[k][v]=min(b[k][v],val);}a.swap(b);}\n\
    \        auto open=FirstVisitWeightedTreeService::minimum(p,w,false),closed=FirstVisitWeightedTreeService::minimum(p,w,true);ck(open.time==unsigned(ot)&&open.cost==unsigned(oc));ck(closed.time==unsigned(ct)&&closed.cost==unsigned(cc));}\n\
    }\nvoid events(){for(int t=0;t<1300;++t){int n=2+2*R(5);vector<uint64_t>x(n);vector<uint32_t>s(n);vector<int>pos(n),vel(n),res(n);for(int\
    \ i=0;i<n;++i){pos[i]=(i?pos[i-1]:0)+1+R(8);x[i]=pos[i];s[i]=1+R(6);vel[i]=int(s[i])*(i%2?-1:1);}int\
    \ left=n;\n        for(int step=1;step<160&&left;step++){vector<tuple<int,int,int,int>>hits;for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!res[i]&&!res[j]&&vel[i]>vel[j]&&(i%2!=j%2)){int\
    \ dx=pos[j]-pos[i],dv=vel[i]-vel[j];if(dx>=0&&dx<=step*dv)hits.emplace_back(dx,dv,i,j);}\n\
    \            sort(hits.begin(),hits.end(),[](auto a,auto b){return get<0>(a)*get<1>(b)<get<0>(b)*get<1>(a);});\n\
    \            for(auto[dx,dv,i,j]:hits){(void)dx;(void)dv;if(res[i]||res[j])continue;bool\
    \ adjacent=true;for(int v=i+1;v<j;++v)if(!res[v])adjacent=false;if(adjacent){res[i]=res[j]=step;left-=2;}}\n\
    \            for(int i=0;i<n;++i){pos[i]+=step*vel[i];vel[i]=-vel[i];}}\n    \
    \    auto got=AlternatingPhaseParticlePairs::rounds(x,s);ck(left==0&&equal(got.begin(),got.end(),res.begin(),[](auto\
    \ a,int b){return a==uint64_t(b);}));}\n    for(int t=0;t<1600;++t){using P=MovingLaneFrontlineObservation;int\
    \ n=R(12);vector<P::Runner>a(n);vector<int>z(n);iota(z.begin(),z.end(),0);shuffle(z.begin(),z.end(),rng);for(int\
    \ i=0;i<n;++i)a[i]={unsigned(1+R(12)),z[i],unsigned(1+R(6))};set<int>seen;\n \
    \       for(int tm=0;tm<75;++tm){int best=-1;for(int i=0;i<n;++i){auto [b,y,r]=a[i];if((b-1)*r<=unsigned(tm)&&unsigned(tm)<b*r&&(best<0||y<a[best].depth))best=i;}if(best>=0)seen.insert(best);}auto\
    \ got=P::visible(a);ck(got==vector<int>(seen.begin(),seen.end()));}\n}\nint main(){graph();dispatch();service();events();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/NoWaitDagMeetingTime.hpp\"\n#include \"daily/algorithm/TreeRouteXorPairProfile.hpp\"\
    \n#include \"daily/algorithm/ListedThreeColorTreeStations.hpp\"\n#include \"daily/algorithm/UniformSuccessorStationColors.hpp\"\
    \n#include \"daily/algorithm/SpacetimeOneShotPickups.hpp\"\n#include \"daily/algorithm/BackwardTimeFlightArrivals.hpp\"\
    \n#include \"daily/algorithm/FirstVisitWeightedTreeService.hpp\"\n#include \"\
    daily/algorithm/LastGroupMemberDispatch.hpp\"\n#include \"daily/algorithm/AlternatingPhaseParticlePairs.hpp\"\
    \n#include \"daily/algorithm/MovingLaneFrontlineObservation.hpp\"\n#include <cassert>\n\
    #include <bit>\n#include <iostream>\n#include <numeric>\n#include <random>\n#include\
    \ <set>\nusing namespace std;using namespace eez::daily;using E=pair<int,int>;mt19937\
    \ rng(3301);int checks=0;int R(int n){return int(rng()%n);}void ck(bool v){assert(v);++checks;}\n\
    void graph(){for(int t=0;t<1200;++t){int n=2+R(7),lim=R(18);using P=NoWaitDagMeetingTime;vector<P::Road>e;vector<vector<P::Road>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(R(2)){P::Road r{i,j,R(8),R(8)};e.push_back(r);g[i].push_back(r);}set<int>x,y;auto\
    \ walk=[&](auto&&rec,int u,int a,int b)->void{if(u==n-1){x.insert(a);y.insert(b);}else\
    \ for(auto r:g[u])rec(rec,r.to,a+r.time_a,b+r.time_b);};walk(walk,0,0,0);optional<int>z;for(int\
    \ i:x)if(i<=lim&&y.count(i)){z=i;break;}ck(z==P::earliest(n,e,0,n-1,lim));}\n\
    \    for(int t=0;t<1000;++t){int n=1+R(7);vector<int>p(n,-1),mask(n);vector<uint64_t>w(n);vector<vector<pair<int,uint64_t>>>\
    \ g(n);for(int i=1;i<n;++i){p[i]=R(i);w[i]=(uint64_t(rng())<<32)|rng();g[i].emplace_back(p[i],w[i]);g[p[i]].emplace_back(i,w[i]);}for(int&i:mask)i=R(8);int\
    \ mod=1+R(60);\n        auto a=TreeRouteXorPairProfile::profile(p,w);array<uint64_t,64>freq{};uint64_t\
    \ val=0;\n        for(int i=0;i<n;++i){auto walk=[&](auto&&rec,int u,int par,uint64_t\
    \ h)->void{if(u>i){for(int j=0;j<64;++j)freq[j]+=(h>>j)&1;val=(val+h%mod)%mod;}for(auto[v,x]:g[u])if(v!=par)rec(rec,v,u,h^x);};walk(walk,i,-1,0);}ck(a.one_pairs==freq&&a.sum_mod(mod)==val);\n\
    \        vector<int>c(n);int count=0;auto rec=[&](auto&&f,int i)->void{if(i==n){++count;return;}for(int\
    \ j=0;j<3;++j)if((mask[i]>>j&1)&&(p[i]<0||c[p[i]]!=j)){c[i]=j;f(f,i+1);}};rec(rec,0);ck(ListedThreeColorTreeStations::count(p,mask,mod)==count%mod);}\n\
    \    for(int t=0;t<650;++t){int n=1+R(6);vector<E>e;for(int i=0;i<n;++i)for(int\
    \ j=0;j<n;++j)if(R(4)==0)e.emplace_back(i,j);vector<int>p(n),ans;int best=-1;\n\
    \        auto visit=[&](auto&&f,int i,int next)->void{if(i<n){for(int c=0;c<=next;++c){p[i]=c;f(f,i+1,max(c+1,next));}return;}vector<int>out(n,-1);for(auto[u,v]:e){int&x=out[p[u]];if(x>=0&&x!=p[v])return;x=p[v];}if(next>best){best=next;ans=p;}};visit(visit,0,0);ck(ans==UniformSuccessorStationColors::classify(n,e));}\n\
    }\nvoid dispatch(){for(int t=0;t<1400;++t){using P=SpacetimeOneShotPickups;int\
    \ m=R(8);vector<P::Event>e;vector<E>w,item;for(int j=0;j<m;++j){int tm=R(11),x=R(11)-5,k=1+R(2);bool\
    \ worker=R(2);e.push_back({unsigned(tm),x,unsigned(k),worker});for(int i=0;i<k;++i)(worker?w:item).emplace_back(tm,x);}\n\
    \        int best=0;auto dfs=[&](auto&&f,int i,int mask,int count)->void{if(i==int(w.size())){best=max(best,count);return;}f(f,i+1,mask,count);for(int\
    \ j=0;j<int(item.size());++j)if(!(mask>>j&1)&&abs(item[j].second-w[i].second)<=item[j].first-w[i].first)f(f,i+1,mask|(1<<j),count+1);};dfs(dfs,0,0,0);ck(P::maximum(e)==unsigned(best));}\n\
    \    for(int z=0;z<2200;++z){using P=BackwardTimeFlightArrivals;int n=1+R(7),m=R(22),s=R(n),start=R(11);vector<uint32_t>lag(n);for(auto&v:lag)v=R(7);vector<P::Flight>es;for(int\
    \ i=0;i<m;++i)es.push_back({R(n),unsigned(R(18)),R(n),unsigned(R(18))});\n   \
    \     vector<bool>used(m);bool any=true;while(any){any=false;for(int i=0;i<m;++i)if(!used[i]){auto\
    \ e=es[i];bool ok=e.from==s&&e.depart>=unsigned(start);for(int j=0;j<m&&!ok;++j)if(used[j]&&es[j].to==e.from&&es[j].arrive+lag[e.from]<=e.depart)ok=true;if(ok){used[i]=true;any=true;}}}\n\
    \        vector<optional<uint32_t>>a(n);a[s]=start;for(int i=0;i<m;++i)if(used[i]){auto[e,r,v,time]=es[i];(void)e;(void)r;if(!a[v]||*a[v]>time)a[v]=time;}ck(a==P::earliest(lag,es,s,start));}\n\
    \    for(int t=0;t<1000;++t){int n=2+R(7),m=R(9),initial=R(1<<n);vector<vector<int>>g;vector<int>masks,seed;for(int\
    \ i=0;i<n;++i)if(initial>>i&1)seed.push_back(i);for(int j=0;j<m;++j){int mask=R(1<<n);if(popcount(unsigned(mask))<2)continue;vector<int>a;for(int\
    \ i=0;i<n;++i)if(mask>>i&1)a.push_back(i);masks.push_back(mask);g.push_back(a);}\n\
    \        int required=(1<<n)-1;for(int a=0;a<(1<<n);++a)if((a&initial)==initial){bool\
    \ ok=true;for(int h:masks)if(popcount(unsigned(h&~a))==1)ok=false;if(ok)required&=a;}int\
    \ got=0;for(int x:LastGroupMemberDispatch::members(n,g,seed))got|=1<<x;ck(required==got);}\n\
    }\nvoid service(){for(int t=0;t<750;++t){int n=1+R(9),all=(1<<n)-1;vector<int>p(n,-1);vector<uint32_t>w(n);vector<vector<int>>g(n);for(int\
    \ j=1;j<n;++j){p[j]=R(j);g[p[j]].push_back(j);g[j].push_back(p[j]);}for(auto&x:w)x=R(12);const\
    \ int inf=1000000;\n        vector<vector<int>>a(1<<n,vector<int>(n,inf));a[1][0]=0;int\
    \ ot=-1,ct=-1,oc=0,cc=0;for(int tm=0;tm<=2*(n-1);++tm){int z=*min_element(a[all].begin(),a[all].end());if(z<inf&&ot<0){ot=tm;oc=z;}if(a[all][0]<inf&&ct<0){ct=tm;cc=a[all][0];}if(ct>=0)break;\n\
    \            vector<vector<int>>b(1<<n,vector<int>(n,inf));for(int mask=1;mask<=all;++mask)for(int\
    \ i=0;i<n;++i)if(a[mask][i]<inf)for(int v:g[i]){int k=mask|(1<<v),val=a[mask][i]+(k==mask?0:(tm+1)*int(w[v]));b[k][v]=min(b[k][v],val);}a.swap(b);}\n\
    \        auto open=FirstVisitWeightedTreeService::minimum(p,w,false),closed=FirstVisitWeightedTreeService::minimum(p,w,true);ck(open.time==unsigned(ot)&&open.cost==unsigned(oc));ck(closed.time==unsigned(ct)&&closed.cost==unsigned(cc));}\n\
    }\nvoid events(){for(int t=0;t<1300;++t){int n=2+2*R(5);vector<uint64_t>x(n);vector<uint32_t>s(n);vector<int>pos(n),vel(n),res(n);for(int\
    \ i=0;i<n;++i){pos[i]=(i?pos[i-1]:0)+1+R(8);x[i]=pos[i];s[i]=1+R(6);vel[i]=int(s[i])*(i%2?-1:1);}int\
    \ left=n;\n        for(int step=1;step<160&&left;step++){vector<tuple<int,int,int,int>>hits;for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j)if(!res[i]&&!res[j]&&vel[i]>vel[j]&&(i%2!=j%2)){int\
    \ dx=pos[j]-pos[i],dv=vel[i]-vel[j];if(dx>=0&&dx<=step*dv)hits.emplace_back(dx,dv,i,j);}\n\
    \            sort(hits.begin(),hits.end(),[](auto a,auto b){return get<0>(a)*get<1>(b)<get<0>(b)*get<1>(a);});\n\
    \            for(auto[dx,dv,i,j]:hits){(void)dx;(void)dv;if(res[i]||res[j])continue;bool\
    \ adjacent=true;for(int v=i+1;v<j;++v)if(!res[v])adjacent=false;if(adjacent){res[i]=res[j]=step;left-=2;}}\n\
    \            for(int i=0;i<n;++i){pos[i]+=step*vel[i];vel[i]=-vel[i];}}\n    \
    \    auto got=AlternatingPhaseParticlePairs::rounds(x,s);ck(left==0&&equal(got.begin(),got.end(),res.begin(),[](auto\
    \ a,int b){return a==uint64_t(b);}));}\n    for(int t=0;t<1600;++t){using P=MovingLaneFrontlineObservation;int\
    \ n=R(12);vector<P::Runner>a(n);vector<int>z(n);iota(z.begin(),z.end(),0);shuffle(z.begin(),z.end(),rng);for(int\
    \ i=0;i<n;++i)a[i]={unsigned(1+R(12)),z[i],unsigned(1+R(6))};set<int>seen;\n \
    \       for(int tm=0;tm<75;++tm){int best=-1;for(int i=0;i<n;++i){auto [b,y,r]=a[i];if((b-1)*r<=unsigned(tm)&&unsigned(tm)<b*r&&(best<0||y<a[best].depth))best=i;}if(best>=0)seen.insert(best);}auto\
    \ got=P::visible(a);ck(got==vector<int>(seen.begin(),seen.end()));}\n}\nint main(){graph();dispatch();service();events();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}"
  dependsOn:
  - daily/algorithm/NoWaitDagMeetingTime.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/TreeRouteXorPairProfile.hpp
  - daily/algorithm/ListedThreeColorTreeStations.hpp
  - daily/algorithm/UniformSuccessorStationColors.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/SpacetimeOneShotPickups.hpp
  - daily/algorithm/BackwardTimeFlightArrivals.hpp
  - daily/algorithm/FirstVisitWeightedTreeService.hpp
  - daily/algorithm/LastGroupMemberDispatch.hpp
  - daily/algorithm/AlternatingPhaseParticlePairs.hpp
  - daily/algorithm/MovingLaneFrontlineObservation.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch2_33.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_33.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_33.cpp
- /library/tests/sequence_transport/batch2_33.cpp.html
title: tests/sequence_transport/batch2_33.cpp
---

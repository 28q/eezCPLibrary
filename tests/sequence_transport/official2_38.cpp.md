---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DescendingStopsWithTurnEnergy.hpp
    title: "\u964D\u4E0B\u3059\u308B\u884C\u7A0B\u3067\u5411\u304D\u66FF\u3048\u8CBB\
      \u7528\u3092\u5F15\u3044\u305F\u56DE\u53CE\u70B9\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ExactSlidingRouteCountNetwork.hpp
    title: "\u59CB\u70B9\u304B\u3089\u7D42\u70B9\u307E\u3067\u306E\u9053\u6570\u304C\
      \u6307\u5B9A\u5024\u306B\u306A\u308B\u6ED1\u308A\u53F0\u7DB2"
  - icon: ':warning:'
    path: daily/algorithm/LevelEqualizingWaterContainers.hpp
    title: "\u6728\u72B6\u306E\u9023\u901A\u5BB9\u5668\u3067\u5B8C\u5168\u306B\u6E80\
      \u3061\u305F\u5BB9\u5668\u6570\u3092\u7167\u4F1A"
  - icon: ':warning:'
    path: daily/algorithm/NoPassingDownhillArrival.hpp
    title: "\u5148\u884C\u8ECA\u3092\u8FFD\u3044\u8D8A\u305B\u306A\u3044\u52A0\u901F\
      \u8D70\u884C\u306E\u6700\u65E9\u5230\u7740"
  - icon: ':warning:'
    path: daily/algorithm/OriginOnlyOutfitColorVisits.hpp
    title: "\u539F\u70B9\u3067\u306E\u307F\u88C5\u5099\u3092\u66FF\u3048\u3066\u8272\
      \u5225\u306E\u5730\u70B9\u3092\u5DE1\u308B\u6700\u77ED\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/ScheduledCorridorSightseeing.hpp
    title: "\u5B9A\u671F\u4FBF\u306E\u5217\u3092\u4E57\u308A\u7D99\u304E\u7DE0\u5207\
      \u5185\u306E\u89B3\u5149\u99C5\u6570\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
    title: "\u5F97\u70B9\u7BC4\u56F2\u3092\u5B88\u3063\u3066\u96A3\u63A5\u99C5\u3092\
      \u958B\u8A2D\u3059\u308B\u6709\u52B9\u306A\u9806\u5E8F\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp
    title: "\u6728\u306E\u706F\u53F0\u304C\u7167\u3089\u3059\u99C5\u306E\u7B26\u53F7\
      \u4ED8\u304D\u4FA1\u5024\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
    title: "\u7A4D\u8F09\u91CF\u3092\u95BE\u5024\u3068\u3057\u3066\u5E30\u8DEF\u306B\
      \u304B\u304B\u308B\u901A\u884C\u6599\u306E\u6700\u5927\u516C\u7D04\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u7956\u5148\u30B8\u30E3\u30F3\u30D7\u3067\u5857\
      \u3089\u308C\u308B\u99C5\u6570\u306E\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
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
  bundledCode: "#line 2 \"daily/algorithm/NoPassingDownhillArrival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingDownhillArrival.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoPassingDownhillArrival.hpp\"\
    \n#include <cmath>\n\nnamespace eez::daily {\nclass NoPassingDownhillArrival {\n\
    public:\n    struct Observation{long double time,position;};\nprivate:\n    long\
    \ double end_;std::vector<Observation> points_;\npublic:\n    NoPassingDownhillArrival(long\
    \ double distance,const std::vector<Observation>& observations):end_(distance)\
    \ {\n        using transport_detail::check;check(std::isfinite(distance)&&distance>0&&!observations.empty()&&observations.front().time==0);\n\
    \        for(std::size_t i=0;i<observations.size();++i){auto [t,x]=observations[i];check(std::isfinite(t)&&std::isfinite(x)&&x>=0);\n\
    \            if(i)check(observations[i-1].time<t&&observations[i-1].position<=x);}\n\
    \        check(observations.back().position>=distance);\n        for(auto z:observations){if(z.position<distance){points_.push_back(z);continue;}\n\
    \            if(points_.empty())points_.push_back({0,distance});else{auto p=points_.back();long\
    \ double f=(distance-p.position)/(z.position-p.position);points_.push_back({p.time+f*(z.time-p.time),distance});}break;}\n\
    \    }\n    long double earliest(long double acceleration) const {\n        using\
    \ transport_detail::check;check(std::isfinite(acceleration)&&acceleration>0);\n\
    \        long double scale=std::sqrt(2.L)/std::sqrt(acceleration),anim=std::sqrt(end_)*scale,delay=0;\n\
    \        for(auto [t,x]:points_)delay=std::max(delay,t-std::sqrt(x)*scale);\n\
    \        long double out=delay+anim;if(!std::isfinite(out))throw std::overflow_error(\"\
    travel time\");return out;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExactSlidingRouteCountNetwork.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSlidingRouteCountNetwork.hpp.html\n\
    #line 4 \"daily/algorithm/ExactSlidingRouteCountNetwork.hpp\"\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct ExactSlidingRouteCountNetwork\
    \ {\n    static std::optional<std::vector<std::pair<int,int>>> build(int n,std::uint64_t\
    \ m) {\n        using namespace transport_detail;check(2<=n&&n<=66);int bits=n-2;bool\
    \ full=false;\n        if(bits<64){U cap=U{1}<<bits;if(m>cap)return std::nullopt;full=m==cap;}\n\
    \        std::vector<std::pair<int,int>>edges;for(int i=1;i<n;++i)for(int j=i+1;j<n;++j)edges.emplace_back(i,j);\n\
    \        if(full){for(int j=1;j<n;++j)edges.emplace_back(0,j);}\n        else\
    \ for(int bit=0;bit<bits;++bit)if((m>>bit)&1U)edges.emplace_back(0,n-2-bit);\n\
    \        return edges;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp.html\n\
    #line 5 \"daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct TwoStrideAncestorPaintingExpectation {\n    static std::vector<int>\
    \ visits(const std::vector<int>& p,int step) {\n        using namespace transport_detail;Tree\
    \ t(p);check(step>0);std::vector<int>ancestor(t.n,-1),path,counts(t.n,1);\n  \
    \      std::vector<std::pair<int,bool>>stack{{t.root,false}};while(!stack.empty()){auto[v,end]=stack.back();stack.pop_back();if(end){path.pop_back();continue;}\n\
    \            if(t.depth[v]>=step)ancestor[v]=path[t.depth[v]-step];\n        \
    \    path.push_back(v);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(ancestor[*it]>=0)counts[ancestor[*it]]+=counts[*it];\n\
    \        return counts;\n    }\n    static long double expected(const std::vector<int>&\
    \ p,int a,int b) {\n        auto x=visits(p,a),y=visits(p,b);long double n=p.size(),ans=0;\n\
    \        for(std::size_t i=0;i<x.size();++i){long double px=x[i]/n,py=y[i]/n;ans+=px+py*(1-px);}return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OriginOnlyOutfitColorVisits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OriginOnlyOutfitColorVisits.hpp.html\n\
    #line 4 \"daily/algorithm/OriginOnlyOutfitColorVisits.hpp\"\n#include <map>\n\
    #include <array>\n\nnamespace eez::daily {\nstruct OriginOnlyOutfitColorVisits\
    \ {\n    struct Stop{std::uint32_t position;int color;};\n    static std::uint64_t\
    \ minimum(const std::vector<Stop>& stops,int k) {\n        using namespace transport_detail;check(k>=0&&k<=size(stops.size()));std::map<int,std::vector<std::uint32_t>>group;\n\
    \        for(auto [x,c]:stops)group[c].push_back(x);\n        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::array<U,2>>dp(std::size_t(k)+1,{inf,inf});dp[0][0]=0;\n\
    \        for(auto& [color,row]:group){(void)color;std::sort(row.begin(),row.end());auto\
    \ next=dp;\n            for(int i=0;i<k;++i)for(int j=1;j<=std::min(k-i,size(row.size()));++j){U\
    \ x=row[j-1];\n                for(int used=0;used<2;++used)if(dp[i][used]!=inf)next[i+j][used]=std::min(next[i+j][used],dp[i][used]+2*x);\n\
    \                if(dp[i][0]!=inf)next[i+j][1]=std::min(next[i+j][1],dp[i][0]+x);}\n\
    \            dp.swap(next);}\n        return std::min(dp[k][0],dp[k][1]);\n  \
    \  }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp.html\n\
    #line 5 \"daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct SignedNeighborhoodLighthouseBenefit {\n    static std::int64_t\
    \ maximum(const std::vector<int>& p,const std::vector<std::int32_t>& beauty) {\n\
    \        using namespace transport_detail;Tree t(p);check(p.size()==beauty.size());using\
    \ I=std::int64_t;\n        constexpr I none=std::numeric_limits<I>::min();std::vector<std::array<std::array<I,2>,2>>dp(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int\
    \ self=0;self<2;++self){I all_off=0,some=none;\n            for(int u:t.child[v]){auto\
    \ [off,on]=dp[u][self];I S=all_off+on;if(some!=none)S=std::max(S,some+std::max(on,off));some=S;all_off+=off;}\n\
    \            for(int parent=0;parent<2;++parent){I val=all_off+((self||parent)?beauty[v]:0);if(some!=none)val=std::max(val,some+beauty[v]);dp[v][parent][self]=val;}}}\n\
    \        return std::max(dp[t.root][0][0],dp[t.root][0][1]);\n    }\n};\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/DescendingStopsWithTurnEnergy.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingStopsWithTurnEnergy.hpp.html\n\
    #line 4 \"daily/algorithm/DescendingStopsWithTurnEnergy.hpp\"\n#include <tuple>\n\
    \nnamespace eez::daily {\nstruct DescendingStopsWithTurnEnergy {\n    struct Stop{std::uint32_t\
    \ x,y,gain;};\n    static std::int64_t maximum(std::vector<Stop> p,std::uint32_t\
    \ turn_cost) {\n        using namespace transport_detail;using I=std::int64_t;int\
    \ n=size(p.size());if(!n)return 0;std::vector<std::uint32_t>xs;for(auto z:p)xs.push_back(z.x);\n\
    \        std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());int\
    \ c=size(xs.size());\n        std::sort(p.begin(),p.end(),[](Stop a,Stop b){return\
    \ a.y!=b.y?a.y>b.y:a.x<b.x;});\n        constexpr I neg=std::numeric_limits<I>::min()/2;std::vector<I>r(std::size_t(c)+1,neg),l=r,rv(n),lv(n);std::vector<int>ix(n);\n\
    \        for(int i=0;i<n;++i)ix[i]=int(std::lower_bound(xs.begin(),xs.end(),p[i].x)-xs.begin())+1;\n\
    \        auto query=[&](const auto& tree,int k){I v=neg;for(;k;k-=k&-k)v=std::max(v,tree[k]);return\
    \ v;};\n        auto put=[&](auto& tree,int k,I v){for(std::size_t j=static_cast<unsigned>(k);j<tree.size();j+=j&-j)tree[j]=std::max(tree[j],v);};\n\
    \        I hiR=0,hiL=-I(turn_cost),fee=turn_cost;for(int a=0;a<n;){int b=a+1;while(b<n&&p[b].y==p[a].y)++b;\n\
    \            I v=std::max({I{0},hiL-fee,hiR-2*fee});for(int j=a;j<b;++j){v=std::max(v,query(r,ix[j]))+p[j].gain;rv[j]=v;}\n\
    \            v=std::max(hiR-fee,hiL-2*fee);for(int j=b;j-- >a;){v=std::max(v,query(l,c-ix[j]+1))+p[j].gain;lv[j]=v;}\n\
    \            for(int j=a;j<b;++j){put(r,ix[j],rv[j]);put(l,c-ix[j]+1,lv[j]);hiR=std::max(hiR,rv[j]);hiL=std::max(hiL,lv[j]);}a=b;}\n\
    \        return std::max(hiR,hiL);\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/LevelEqualizingWaterContainers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LevelEqualizingWaterContainers.hpp.html\n\
    #line 4 \"daily/algorithm/LevelEqualizingWaterContainers.hpp\"\n#include <numeric>\n\
    \nnamespace eez::daily {\nclass LevelEqualizingWaterContainers {\n    std::vector<int>\
    \ levels_;\npublic:\n    explicit LevelEqualizingWaterContainers(const std::vector<int>&\
    \ parent) {\n        transport_detail::Tree t(parent);levels_.resize(std::size_t(*std::max_element(t.depth.begin(),t.depth.end()))+1);\n\
    \        for(int d:t.depth)++levels_[d];\n        std::partial_sum(levels_.begin(),levels_.end(),levels_.begin());\n\
    \    }\n    int full(std::uint64_t total) const {\n        if(total>=static_cast<unsigned>(levels_.back()))return\
    \ levels_.back();\n        auto it=std::upper_bound(levels_.begin(),levels_.end(),static_cast<int>(total));return\
    \ it==levels_.begin()?0:*--it;\n    }\n};\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/ScheduledCorridorSightseeing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledCorridorSightseeing.hpp.html\n\
    #line 5 \"daily/algorithm/ScheduledCorridorSightseeing.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ScheduledCorridorSightseeing {\n    struct Leg{std::uint32_t first,period,travel;};struct\
    \ Plan{int stops;std::uint64_t arrival;};\n    static std::optional<Plan> best(const\
    \ std::vector<Leg>& legs,std::uint32_t visit,std::uint64_t deadline) {\n     \
    \   using namespace transport_detail;int n=size(legs.size());std::vector<std::optional<U>>dp(1,U{0});\n\
    \        for(int i=0;i<n;++i){auto [first,f,tr]=legs[i];check(f>0);std::vector<std::optional<U>>next(std::size_t(i)+2);\n\
    \            for(int j=0;j<=i;++j)if(dp[j])for(int take=0;take<2;++take){U v=*dp[j],stop=take?visit:0;if(stop>deadline-v)continue;v+=stop;\n\
    \                U wait=v<first?first-v:(f-(v-first)%f)%f;if(wait>deadline-v)continue;v+=wait;if(tr>deadline-v)continue;v+=tr;\n\
    \                auto& d=next[j+take];if(!d||v<*d)d=v;}\n            dp.swap(next);}\n\
    \        for(int j=n;;--j){if(dp[j])return Plan{j,*dp[j]};if(!j)break;}return\
    \ std::nullopt;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
    #line 5 \"daily/algorithm/detail/TransportPreorder.hpp\"\nnamespace eez::daily::transport_detail\
    \ {\nstruct Preorder{\n    std::vector<int> first,past,at;\n    explicit Preorder(const\
    \ Tree& t):first(t.n),past(t.n){\n        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 5 \"daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct ThresholdTruckTollsOnRootRoad {\n    struct Order{int station;std::uint32_t\
    \ weight;};\n    static std::vector<std::uint64_t> answer(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& limit,const std::vector<std::uint64_t>&\
    \ toll,const std::vector<Order>& orders) {\n        using namespace transport_detail;Tree\
    \ t(p);check(p.size()==limit.size()&&p.size()==toll.size()&&!limit[t.root]&&!toll[t.root]);Preorder\
    \ tour(t);\n        auto edges=t.order;edges.erase(edges.begin());std::sort(edges.begin(),edges.end(),[&](int\
    \ x,int y){return limit[x]<limit[y];});\n        std::vector<int>idx(size(orders.size()));std::iota(idx.begin(),idx.end(),0);for(auto\
    \ z:orders)check(0<=z.station&&z.station<t.n);\n        std::sort(idx.begin(),idx.end(),[&](int\
    \ a,int b){return orders[a].weight<orders[b].weight;});\n        std::size_t n=p.size(),j=0;std::vector<U>seg(2*n),res(orders.size());\n\
    \        auto mark=[&](int v){auto l=n+tour.first[v],r=n+tour.past[v];for(;l<r;l/=2,r/=2){if(l%2){seg[l]=std::gcd(seg[l],toll[v]);++l;}if(r%2){--r;seg[r]=std::gcd(seg[r],toll[v]);}}};\n\
    \        for(int id:idx){auto z=orders[id];while(j<edges.size()&&limit[edges[j]]<=z.weight)mark(edges[j++]);\n\
    \            for(auto i=n+tour.first[z.station];i;i/=2)res[id]=std::gcd(res[id],seg[i]);}\n\
    \        return res;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp.html\n\
    #line 4 \"daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\"\n#include <bit>\n\
    #line 6 \"daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct ScoreWindowConnectedRoadOpenings {\n    struct Station{std::uint32_t\
    \ low,high,gain;};\n    static std::uint64_t count(const std::vector<Station>&\
    \ stations,const std::vector<std::pair<int,int>>& roads,std::uint64_t goal) {\n\
    \        using namespace transport_detail;int n=size(stations.size());if(n>20)throw\
    \ std::length_error(\"at most 20 stations\");\n        std::vector<unsigned>adj(n);for(auto\
    \ z:stations)check(z.low<=z.high);for(auto[u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);adj[u]|=1U<<v;adj[v]|=1U<<u;}\n\
    \        unsigned lim=1U<<n;std::vector<U>ways(lim),sum(lim);std::vector<unsigned>border(lim);for(int\
    \ v=0;v<n;++v)ways[1U<<v]=1;\n        U total=0;for(unsigned s=1;s<lim;++s){int\
    \ v=std::countr_zero(s);unsigned prev=s&(s-1);sum[s]=sum[prev]+stations[v].gain;border[s]=border[prev]|adj[v];\n\
    \            if(sum[s]==goal)total+=ways[s];\n            if(!ways[s]||sum[s]>goal)continue;\n\
    \            for(unsigned can=border[s]&~s;can;can&=can-1){int u=std::countr_zero(can);if(sum[s]>=stations[u].low&&sum[s]<=stations[u].high)ways[s|(1U<<u)]+=ways[s];}}\n\
    \        return total;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_38.cpp\"\
    \n#include <iostream>\n#include <iomanip>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;using E=pair<int,int>;int I(){int x;cin>>x;return\
    \ x;}\nvector<pair<int,int>> roads(int m,int base){vector<E>e(m);for(auto&[u,v]:e){u=I()-base;v=I()-base;}return\
    \ e;}\nvector<int> parents(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}vector<int>q{0},p(n,-1);for(size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}return\
    \ p;}\nint main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int\
    \ cases=I();cout<<setprecision(17);for(int tc=1;tc<=cases;++tc){cout<<\"Case #\"\
    <<tc<<\":\";\nif(id==\"gcj2012r1coutofgas\"){long double d;cin>>d;int n=I(),a=I();vector<NoPassingDownhillArrival::Observation>p(n);for(auto&[t,x]:p)cin>>t>>x;NoPassingDownhillArrival\
    \ s(d,p);while(a--){long double accel;cin>>accel;cout<<'\\n'<<s.earliest(accel);}}\n\
    else if(id==\"gcj2016r1cslides\"){int n=I();uint64_t m;cin>>m;auto z=ExactSlidingRouteCountNetwork::build(n,m);if(!z)cout<<\"\
    \ IMPOSSIBLE\";else{cout<<\" POSSIBLE\";vector<string>rows(n,string(n,'0'));for(auto[u,v]:*z)rows[u][v]='1';for(auto&\
    \ r:rows)cout<<'\\n'<<r;}}\nelse if(id==\"gs2020dbeautyoftree\"){int n=I(),a=I(),b=I();vector<int>p(n,-1);for(int\
    \ i=1;i<n;++i)p[i]=I()-1;cout<<' '<<TwoStrideAncestorPaintingExpectation::expected(p,a,b);}\n\
    else if(id==\"gs2019ccatchsome\"){int n=I(),k=I();vector<OriginOnlyOutfitColorVisits::Stop>s(n);for(auto&\
    \ z:s)cin>>z.position;for(auto&z:s)z.color=I();cout<<' '<<OriginOnlyOutfitColorVisits::minimum(s,k);}\n\
    else if(id==\"gs2019fspectatingvillages\"){int n=I();vector<int32_t>w(n);for(auto&x:w)cin>>x;auto\
    \ p=parents(n,roads(n-1,1));cout<<' '<<SignedNeighborhoodLighthouseBenefit::maximum(p,w);}\n\
    else if(id==\"gs2022gcutelittlebutterfly\"){int n=I(),fee=I();vector<DescendingStopsWithTurnEnergy::Stop>f(n);for(auto&[x,y,r]:f)cin>>x>>y>>r;cout<<'\
    \ '<<DescendingStopsWithTurnEnergy::maximum(f,fee);}\nelse if(id==\"gs2022fwatercontainersystem\"\
    ){int n=I(),q=I();auto p=parents(n,roads(n-1,1));for(int i=0;i<q;++i)I();cout<<'\
    \ '<<LevelEqualizingWaterContainers(p).full(unsigned(q));}\nelse if(id==\"gs2017dsightseeing\"\
    ){int n=I(),t=I(),d=I();vector<ScheduledCorridorSightseeing::Leg>l(n-1);for(auto&[a,b,c]:l)cin>>a>>b>>c;auto\
    \ z=ScheduledCorridorSightseeing::best(l,t,unsigned(d));if(z)cout<<' '<<z->stops;else\
    \ cout<<\" IMPOSSIBLE\";}\nelse if(id==\"gs2021btruckdelivery\"){int n=I(),q=I();vector<E>e;vector<uint32_t>l(n);vector<uint64_t>toll(n);vector<pair<uint32_t,uint64_t>>cost(n-1);for(auto&[k,w]:cost){int\
    \ u=I()-1,v=I()-1;cin>>k>>w;e.emplace_back(u,v);}auto p=parents(n,e);for(int i=0;i<n-1;++i){auto\
    \ [a,b]=e[i];int u=p[a]==b?a:b;l[u]=cost[i].first;toll[u]=cost[i].second;}vector<ThresholdTruckTollsOnRootRoad::Order>o(q);for(auto&[u,w]:o){u=I()-1;cin>>w;}for(auto\
    \ x:ThresholdTruckTollsOnRootRoad::answer(p,l,toll,o))cout<<' '<<x;}\nelse if(id==\"\
    gs2021fgraphtravel\"){int n=I(),m=I(),target=I();vector<ScoreWindowConnectedRoadOpenings::Station>s(n);for(auto&[l,r,a]:s)cin>>l>>r>>a;auto\
    \ e=roads(m,0);cout<<' '<<ScoreWindowConnectedRoadOpenings::count(s,e,unsigned(target));}\n\
    else return 3;\ncout<<'\\n';}}\n"
  code: '#include "daily/algorithm/NoPassingDownhillArrival.hpp"

    #include "daily/algorithm/ExactSlidingRouteCountNetwork.hpp"

    #include "daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp"

    #include "daily/algorithm/OriginOnlyOutfitColorVisits.hpp"

    #include "daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp"

    #include "daily/algorithm/DescendingStopsWithTurnEnergy.hpp"

    #include "daily/algorithm/LevelEqualizingWaterContainers.hpp"

    #include "daily/algorithm/ScheduledCorridorSightseeing.hpp"

    #include "daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp"

    #include "daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp"

    #include <iostream>

    #include <iomanip>

    #include <string>

    using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int
    x;cin>>x;return x;}

    vector<pair<int,int>> roads(int m,int base){vector<E>e(m);for(auto&[u,v]:e){u=I()-base;v=I()-base;}return
    e;}

    vector<int> parents(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}vector<int>q{0},p(n,-1);for(size_t
    i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}return
    p;}

    int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int cases=I();cout<<setprecision(17);for(int
    tc=1;tc<=cases;++tc){cout<<"Case #"<<tc<<":";

    if(id=="gcj2012r1coutofgas"){long double d;cin>>d;int n=I(),a=I();vector<NoPassingDownhillArrival::Observation>p(n);for(auto&[t,x]:p)cin>>t>>x;NoPassingDownhillArrival
    s(d,p);while(a--){long double accel;cin>>accel;cout<<''\n''<<s.earliest(accel);}}

    else if(id=="gcj2016r1cslides"){int n=I();uint64_t m;cin>>m;auto z=ExactSlidingRouteCountNetwork::build(n,m);if(!z)cout<<"
    IMPOSSIBLE";else{cout<<" POSSIBLE";vector<string>rows(n,string(n,''0''));for(auto[u,v]:*z)rows[u][v]=''1'';for(auto&
    r:rows)cout<<''\n''<<r;}}

    else if(id=="gs2020dbeautyoftree"){int n=I(),a=I(),b=I();vector<int>p(n,-1);for(int
    i=1;i<n;++i)p[i]=I()-1;cout<<'' ''<<TwoStrideAncestorPaintingExpectation::expected(p,a,b);}

    else if(id=="gs2019ccatchsome"){int n=I(),k=I();vector<OriginOnlyOutfitColorVisits::Stop>s(n);for(auto&
    z:s)cin>>z.position;for(auto&z:s)z.color=I();cout<<'' ''<<OriginOnlyOutfitColorVisits::minimum(s,k);}

    else if(id=="gs2019fspectatingvillages"){int n=I();vector<int32_t>w(n);for(auto&x:w)cin>>x;auto
    p=parents(n,roads(n-1,1));cout<<'' ''<<SignedNeighborhoodLighthouseBenefit::maximum(p,w);}

    else if(id=="gs2022gcutelittlebutterfly"){int n=I(),fee=I();vector<DescendingStopsWithTurnEnergy::Stop>f(n);for(auto&[x,y,r]:f)cin>>x>>y>>r;cout<<''
    ''<<DescendingStopsWithTurnEnergy::maximum(f,fee);}

    else if(id=="gs2022fwatercontainersystem"){int n=I(),q=I();auto p=parents(n,roads(n-1,1));for(int
    i=0;i<q;++i)I();cout<<'' ''<<LevelEqualizingWaterContainers(p).full(unsigned(q));}

    else if(id=="gs2017dsightseeing"){int n=I(),t=I(),d=I();vector<ScheduledCorridorSightseeing::Leg>l(n-1);for(auto&[a,b,c]:l)cin>>a>>b>>c;auto
    z=ScheduledCorridorSightseeing::best(l,t,unsigned(d));if(z)cout<<'' ''<<z->stops;else
    cout<<" IMPOSSIBLE";}

    else if(id=="gs2021btruckdelivery"){int n=I(),q=I();vector<E>e;vector<uint32_t>l(n);vector<uint64_t>toll(n);vector<pair<uint32_t,uint64_t>>cost(n-1);for(auto&[k,w]:cost){int
    u=I()-1,v=I()-1;cin>>k>>w;e.emplace_back(u,v);}auto p=parents(n,e);for(int i=0;i<n-1;++i){auto
    [a,b]=e[i];int u=p[a]==b?a:b;l[u]=cost[i].first;toll[u]=cost[i].second;}vector<ThresholdTruckTollsOnRootRoad::Order>o(q);for(auto&[u,w]:o){u=I()-1;cin>>w;}for(auto
    x:ThresholdTruckTollsOnRootRoad::answer(p,l,toll,o))cout<<'' ''<<x;}

    else if(id=="gs2021fgraphtravel"){int n=I(),m=I(),target=I();vector<ScoreWindowConnectedRoadOpenings::Station>s(n);for(auto&[l,r,a]:s)cin>>l>>r>>a;auto
    e=roads(m,0);cout<<'' ''<<ScoreWindowConnectedRoadOpenings::count(s,e,unsigned(target));}

    else return 3;

    cout<<''\n'';}}

    '
  dependsOn:
  - daily/algorithm/NoPassingDownhillArrival.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/ExactSlidingRouteCountNetwork.hpp
  - daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
  - daily/algorithm/OriginOnlyOutfitColorVisits.hpp
  - daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp
  - daily/algorithm/DescendingStopsWithTurnEnergy.hpp
  - daily/algorithm/LevelEqualizingWaterContainers.hpp
  - daily/algorithm/ScheduledCorridorSightseeing.hpp
  - daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_38.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_38.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_38.cpp
- /library/tests/sequence_transport/official2_38.cpp.html
title: tests/sequence_transport/official2_38.cpp
---

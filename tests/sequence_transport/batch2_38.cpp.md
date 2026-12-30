---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DescendingStopsWithTurnEnergy.hpp
    title: "\u4E0B\u5411\u304D\u5358\u8ABF\u79FB\u52D5\u3068\u6C34\u5E73\u79FB\u52D5\
      \u65B9\u5411\u53CD\u8EE2\u8CBB\u7528\u4ED8\u304D\u6700\u5927\u91CD\u307F\u7D4C\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/ExactSlidingRouteCountNetwork.hpp
    title: "\u59CB\u70B9\u7D42\u70B9\u9593\u306E\u7D4C\u8DEF\u6570\u3092 M \u306B\u3059\
      \u308B N \u9802\u70B9DAG\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/LevelEqualizingWaterContainers.hpp
    title: "\u6728\u306E\u6DF1\u3055\u5225\u9802\u70B9\u6570\u3068\u7D2F\u7A4D\u8CC7\
      \u6E90\u91CF\u304B\u3089\u6E80\u5BB9\u91CF\u306E\u9802\u70B9\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NoPassingDownhillArrival.hpp
    title: "\u533A\u5206\u7DDA\u5F62\u306A\u4F4D\u7F6E\u4E0A\u9650\u3068\u52A0\u901F\
      \u5EA6\u4E0A\u9650\u306E\u6700\u65E9\u5230\u9054\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/OriginOnlyOutfitColorVisits.hpp
    title: "\u539F\u70B9\u3067\u306E\u307F\u30E9\u30D9\u30EB\u3092\u5909\u66F4\u3067\
      \u304D\u308B\u4E00\u6B21\u5143 K \u70B9\u8A2A\u554F\u6700\u77ED\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/ScheduledCorridorSightseeing.hpp
    title: "\u5468\u671F\u8FBA\u306E\u5217\u306B\u304A\u3051\u308B\u56FA\u5B9A\u5F85\
      \u6A5F\u6642\u9593\u4ED8\u304D\u9078\u629E\u306E\u7DE0\u5207\u5185\u6700\u5927\
      \u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
    title: "\u63A5\u982D\u8F9E\u91CD\u307F\u548C\u304C\u8A31\u5BB9\u533A\u9593\u5185\
      \u3068\u306A\u308B\u9023\u7D50\u9802\u70B9\u8FFD\u52A0\u9806\u306E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp
    title: "\u6728\u306E\u9589\u8FD1\u508D\u548C\u96C6\u5408\u306E\u7B26\u53F7\u4ED8\
      \u304D\u91CD\u307F\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
    title: "\u6839\u30D1\u30B9\u306E\u95BE\u5024\u6761\u4EF6\u4ED8\u304D\u8FBA\u91CD\
      \u307FGCD\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
    title: "\u72EC\u7ACB\u4E00\u69D8\u306A\u59CB\u70B9\u304B\u3089\u4E8C\u7A2E\u985E\
      \u306E\u56FA\u5B9A\u8DDD\u96E2\u7956\u5148\u30B8\u30E3\u30F3\u30D7\u3067\u8A2A\
      \u554F\u3059\u308B\u9802\u70B9\u6570\u306E\u671F\u5F85\u5024"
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
    \        return total;\n    }\n};\n} // namespace eez::daily\n#line 12 \"tests/sequence_transport/batch2_38.cpp\"\
    \n#include <cassert>\n#line 14 \"tests/sequence_transport/batch2_38.cpp\"\n#include\
    \ <iostream>\n#line 16 \"tests/sequence_transport/batch2_38.cpp\"\n#include <random>\n\
    #include <set>\nusing namespace std;using namespace eez::daily;using E=pair<int,int>;using\
    \ U=uint64_t;\nmt19937 rng(38023);int checks=0;int R(int n){return int(rng()%n);}void\
    \ ck(bool ok){assert(ok);++checks;}\nvoid acceleration(){for(int trial=0;trial<320;++trial){using\
    \ P=NoPassingDownhillArrival;int n=2+R(7);vector<P::Observation>s{{0,(long double)R(3)}};for(int\
    \ j=1;j<n;++j)s.push_back({s.back().time+1+R(4),s.back().position+1+R(4)});long\
    \ double D=1+R(int(s.back().position)),a=1+R(9);P api(D,s);long double free=sqrtl(2*D/a),lo=free,hi=free+s.back().time+1;\n\
    \    auto good=[&](long double finish){long double delay=finish-free;auto check=[&](long\
    \ double t,long double x){long double dt=max(0.L,t-delay);return .5L*a*dt*dt<=x+1e-15L;};if(s[0].position>=D)return\
    \ true;\n        for(int j=1;j<n;++j){auto p=s[j-1],q=s[j];long double stop=min(q.position,D),last=p.time+(q.time-p.time)*(stop-p.position)/(q.position-p.position);\n\
    \            for(int k=0;k<=8;++k){long double v=(long double)k/8;if(!check(p.time+(last-p.time)*v,p.position+(stop-p.position)*v))return\
    \ false;}\n            if(stop==D)break;}return true;};\n    for(int k=0;k<80;++k){long\
    \ double mid=(lo+hi)/2;if(good(mid))hi=mid;else lo=mid;}ck(abs(api.earliest(a)-hi)<1e-10L);}}\n\
    void slides(){for(int n=2;n<=10;++n){int cap=1<<(n-2);for(int m=0;m<=cap+2;++m){auto\
    \ z=ExactSlidingRouteCountNetwork::build(n,m);ck(bool(z)==(m<=cap));if(z){vector<vector<int>>g(n);for(auto\
    \ [u,v]:*z){ck(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}vector<int>on(n);auto\
    \ walk=[&](auto&&f,int v)->int{if(v==n-1)return 1;assert(!on[v]);on[v]=1;int sum=0;for(int\
    \ u:g[v])sum+=f(f,u);on[v]=0;return sum;};ck(walk(walk,0)==m);}}}\n    auto big=ExactSlidingRouteCountNetwork::build(66,UINT64_MAX);ck(bool(big));vector<U>dp(66);dp[0]=1;for(int\
    \ v=0;v<66;++v)for(auto[a,b]:*big)if(a==v){ck(UINT64_MAX-dp[b]>=dp[a]);dp[b]+=dp[a];}ck(dp[65]==UINT64_MAX);}\n\
    void trees(){for(int trial=0;trial<420;++trial){int n=1+R(10);vector<int>p(n,-1),dep(n);vector<int32_t>w(n);vector<uint32_t>load(n);vector<U>toll(n);for(int\
    \ i=0;i<n;++i){w[i]=R(25)-12;if(i){p[i]=R(i);dep[i]=dep[p[i]]+1;load[i]=R(6);toll[i]=R(20);}}\n\
    \    int a=1+R(6),b=1+R(6);auto walk=[&](int v,int step){int mask=0;while(v>=0){mask|=1<<v;for(int\
    \ j=0;v>=0&&j<step;++j)v=p[v];}return mask;};vector<int>vis(n);U total=0;\n  \
    \  for(int i=0;i<n;++i){int x=walk(i,a);for(int j=0;j<n;++j){vis[j]+=(x>>j)&1;total+=popcount(unsigned(x|walk(j,b)));}}ck(vis==TwoStrideAncestorPaintingExpectation::visits(p,a));ck(abs(TwoStrideAncestorPaintingExpectation::expected(p,a,b)-static_cast<long\
    \ double>(total)/(n*n))<1e-12L);\n    int best=0;for(int mask=0;mask<(1<<n);++mask){int\
    \ seen=mask;for(int v=1;v<n;++v){if(mask>>v&1)seen|=1<<p[v];if(mask>>p[v]&1)seen|=1<<v;}int\
    \ value=0;for(int j=0;j<n;++j)if(seen>>j&1)value+=w[j];best=max(best,value);}ck(SignedNeighborhoodLighthouseBenefit::maximum(p,w)==best);\n\
    \    LevelEqualizingWaterContainers fluid(p);for(int liters=0;liters<=n+3;++liters){int\
    \ filled=0,left=liters;for(int level=0;level<n;++level){int group=int(count(dep.begin(),dep.end(),level));if(group>left)break;left-=group;filled+=group;}ck(fluid.full(liters)==filled);}\n\
    \    vector<ThresholdTruckTollsOnRootRoad::Order>orders;vector<U>ans;for(int j=0;j<40;++j){int\
    \ v=R(n);unsigned weight=R(6);orders.push_back({v,weight});U x=0;while(p[v]>=0){if(load[v]<=weight)x=gcd(x,toll[v]);v=p[v];}ans.push_back(x);}ck(ThresholdTruckTollsOnRootRoad::answer(p,load,toll,orders)==ans);\n\
    }}\nvoid colors(){for(int trial=0;trial<210;++trial){int n=1+R(7),k=R(n+1);using\
    \ A=OriginOnlyOutfitColorVisits;vector<A::Stop>s(n);for(auto&[x,c]:s){x=R(8);c=R(4);}unsigned\
    \ best=10000;auto perm=[&](auto&&self,int last,unsigned tm,int seen,int todo)->void{if(!todo){best=min(best,tm);return;}for(int\
    \ i=0;i<n;++i)if(!(seen>>i&1)){unsigned cost=last<0?s[i].position:s[i].color==s[last].color?unsigned(abs(int(s[i].position)-int(s[last].position))):s[i].position+s[last].position;self(self,i,tm+cost,seen|(1<<i),todo-1);}};perm(perm,-1,0,0,k);ck(A::minimum(s,k)==best);}}\n\
    void flight(){for(int t=0;t<320;++t){int n=1+R(7),fee=R(12);using A=DescendingStopsWithTurnEnergy;vector<A::Stop>s(n);for(auto&[x,y,g]:s){x=R(6);y=R(5);g=R(10);}int\
    \ best=0;auto walk=[&](auto&&self,int x,int y,int dir,int mask,int profit)->void{best=max(best,profit);\n\
    \    for(int i=0;i<n;++i)if(!(mask>>i&1)&&int(s[i].y)<=y){int u=int(s[i].x),next=u==x?dir:u>x?1:-1;self(self,u,int(s[i].y),next,mask|(1<<i),profit+int(s[i].gain)-(next!=dir?fee:0));}};walk(walk,0,100,1,0,0);ck(A::maximum(s,fee)==best);}}\n\
    void bus(){for(int t=0;t<580;++t){using S=ScheduledCorridorSightseeing;int n=R(8),visit=R(6),bound=R(40);vector<S::Leg>legs(n);for(auto&[a,b,c]:legs){a=R(8);b=1+R(7);c=R(5);}int\
    \ best=-1,arrival=-1;for(int m=0;m<(1<<n);++m){int tm=0;for(int i=0;i<n;++i){tm+=((m>>i)&1)*visit;auto\
    \ [a,b,c]=legs[i];while(unsigned(tm)<a||(unsigned(tm)-a)%b!=0)++tm;tm+=int(c);}int\
    \ k=popcount(unsigned(m));if(tm<=bound&&(k>best||(k==best&&tm<arrival))){best=k;arrival=tm;}}auto\
    \ z=S::best(legs,visit,bound);ck(bool(z)==(best>=0));if(z)ck(z->stops==best&&z->arrival==unsigned(arrival));}}\n\
    void opening(){for(int t=0;t<360;++t){using A=ScoreWindowConnectedRoadOpenings;int\
    \ n=1+R(7),goal=R(12);vector<A::Station>s(n);vector<E>e;vector<vector<int>>road(n,vector<int>(n));for(int\
    \ i=0;i<n;++i){int lo=R(7);s[i]={unsigned(lo),unsigned(lo+R(7)),unsigned(R(5))};for(int\
    \ j=0;j<i;++j)if(R(2)){e.emplace_back(i,j);road[i][j]=road[j][i]=1;}}\n    U ways=0;vector<int>used(n);auto\
    \ extend=[&](auto&&self,int score,int k)->void{if(k&&score==goal)++ways;for(int\
    \ v=0;v<n;++v)if(!used[v]){bool yes=!k;for(int j=0;j<n;++j)yes|=used[j]&&road[j][v];if(!yes||(k&&(unsigned(score)<s[v].low||unsigned(score)>s[v].high)))continue;used[v]=1;self(self,score+int(s[v].gain),k+1);used[v]=0;}};extend(extend,0,0);ck(A::count(s,e,goal)==ways);}}\n\
    int main(){acceleration();slides();trees();colors();flight();bus();opening();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
  code: "#include \"daily/algorithm/NoPassingDownhillArrival.hpp\"\n#include \"daily/algorithm/ExactSlidingRouteCountNetwork.hpp\"\
    \n#include \"daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp\"\n#include\
    \ \"daily/algorithm/OriginOnlyOutfitColorVisits.hpp\"\n#include \"daily/algorithm/SignedNeighborhoodLighthouseBenefit.hpp\"\
    \n#include \"daily/algorithm/DescendingStopsWithTurnEnergy.hpp\"\n#include \"\
    daily/algorithm/LevelEqualizingWaterContainers.hpp\"\n#include \"daily/algorithm/ScheduledCorridorSightseeing.hpp\"\
    \n#include \"daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp\"\n#include \"\
    daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <cmath>\n#include <iostream>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\nusing namespace std;using namespace eez::daily;using\
    \ E=pair<int,int>;using U=uint64_t;\nmt19937 rng(38023);int checks=0;int R(int\
    \ n){return int(rng()%n);}void ck(bool ok){assert(ok);++checks;}\nvoid acceleration(){for(int\
    \ trial=0;trial<320;++trial){using P=NoPassingDownhillArrival;int n=2+R(7);vector<P::Observation>s{{0,(long\
    \ double)R(3)}};for(int j=1;j<n;++j)s.push_back({s.back().time+1+R(4),s.back().position+1+R(4)});long\
    \ double D=1+R(int(s.back().position)),a=1+R(9);P api(D,s);long double free=sqrtl(2*D/a),lo=free,hi=free+s.back().time+1;\n\
    \    auto good=[&](long double finish){long double delay=finish-free;auto check=[&](long\
    \ double t,long double x){long double dt=max(0.L,t-delay);return .5L*a*dt*dt<=x+1e-15L;};if(s[0].position>=D)return\
    \ true;\n        for(int j=1;j<n;++j){auto p=s[j-1],q=s[j];long double stop=min(q.position,D),last=p.time+(q.time-p.time)*(stop-p.position)/(q.position-p.position);\n\
    \            for(int k=0;k<=8;++k){long double v=(long double)k/8;if(!check(p.time+(last-p.time)*v,p.position+(stop-p.position)*v))return\
    \ false;}\n            if(stop==D)break;}return true;};\n    for(int k=0;k<80;++k){long\
    \ double mid=(lo+hi)/2;if(good(mid))hi=mid;else lo=mid;}ck(abs(api.earliest(a)-hi)<1e-10L);}}\n\
    void slides(){for(int n=2;n<=10;++n){int cap=1<<(n-2);for(int m=0;m<=cap+2;++m){auto\
    \ z=ExactSlidingRouteCountNetwork::build(n,m);ck(bool(z)==(m<=cap));if(z){vector<vector<int>>g(n);for(auto\
    \ [u,v]:*z){ck(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}vector<int>on(n);auto\
    \ walk=[&](auto&&f,int v)->int{if(v==n-1)return 1;assert(!on[v]);on[v]=1;int sum=0;for(int\
    \ u:g[v])sum+=f(f,u);on[v]=0;return sum;};ck(walk(walk,0)==m);}}}\n    auto big=ExactSlidingRouteCountNetwork::build(66,UINT64_MAX);ck(bool(big));vector<U>dp(66);dp[0]=1;for(int\
    \ v=0;v<66;++v)for(auto[a,b]:*big)if(a==v){ck(UINT64_MAX-dp[b]>=dp[a]);dp[b]+=dp[a];}ck(dp[65]==UINT64_MAX);}\n\
    void trees(){for(int trial=0;trial<420;++trial){int n=1+R(10);vector<int>p(n,-1),dep(n);vector<int32_t>w(n);vector<uint32_t>load(n);vector<U>toll(n);for(int\
    \ i=0;i<n;++i){w[i]=R(25)-12;if(i){p[i]=R(i);dep[i]=dep[p[i]]+1;load[i]=R(6);toll[i]=R(20);}}\n\
    \    int a=1+R(6),b=1+R(6);auto walk=[&](int v,int step){int mask=0;while(v>=0){mask|=1<<v;for(int\
    \ j=0;v>=0&&j<step;++j)v=p[v];}return mask;};vector<int>vis(n);U total=0;\n  \
    \  for(int i=0;i<n;++i){int x=walk(i,a);for(int j=0;j<n;++j){vis[j]+=(x>>j)&1;total+=popcount(unsigned(x|walk(j,b)));}}ck(vis==TwoStrideAncestorPaintingExpectation::visits(p,a));ck(abs(TwoStrideAncestorPaintingExpectation::expected(p,a,b)-static_cast<long\
    \ double>(total)/(n*n))<1e-12L);\n    int best=0;for(int mask=0;mask<(1<<n);++mask){int\
    \ seen=mask;for(int v=1;v<n;++v){if(mask>>v&1)seen|=1<<p[v];if(mask>>p[v]&1)seen|=1<<v;}int\
    \ value=0;for(int j=0;j<n;++j)if(seen>>j&1)value+=w[j];best=max(best,value);}ck(SignedNeighborhoodLighthouseBenefit::maximum(p,w)==best);\n\
    \    LevelEqualizingWaterContainers fluid(p);for(int liters=0;liters<=n+3;++liters){int\
    \ filled=0,left=liters;for(int level=0;level<n;++level){int group=int(count(dep.begin(),dep.end(),level));if(group>left)break;left-=group;filled+=group;}ck(fluid.full(liters)==filled);}\n\
    \    vector<ThresholdTruckTollsOnRootRoad::Order>orders;vector<U>ans;for(int j=0;j<40;++j){int\
    \ v=R(n);unsigned weight=R(6);orders.push_back({v,weight});U x=0;while(p[v]>=0){if(load[v]<=weight)x=gcd(x,toll[v]);v=p[v];}ans.push_back(x);}ck(ThresholdTruckTollsOnRootRoad::answer(p,load,toll,orders)==ans);\n\
    }}\nvoid colors(){for(int trial=0;trial<210;++trial){int n=1+R(7),k=R(n+1);using\
    \ A=OriginOnlyOutfitColorVisits;vector<A::Stop>s(n);for(auto&[x,c]:s){x=R(8);c=R(4);}unsigned\
    \ best=10000;auto perm=[&](auto&&self,int last,unsigned tm,int seen,int todo)->void{if(!todo){best=min(best,tm);return;}for(int\
    \ i=0;i<n;++i)if(!(seen>>i&1)){unsigned cost=last<0?s[i].position:s[i].color==s[last].color?unsigned(abs(int(s[i].position)-int(s[last].position))):s[i].position+s[last].position;self(self,i,tm+cost,seen|(1<<i),todo-1);}};perm(perm,-1,0,0,k);ck(A::minimum(s,k)==best);}}\n\
    void flight(){for(int t=0;t<320;++t){int n=1+R(7),fee=R(12);using A=DescendingStopsWithTurnEnergy;vector<A::Stop>s(n);for(auto&[x,y,g]:s){x=R(6);y=R(5);g=R(10);}int\
    \ best=0;auto walk=[&](auto&&self,int x,int y,int dir,int mask,int profit)->void{best=max(best,profit);\n\
    \    for(int i=0;i<n;++i)if(!(mask>>i&1)&&int(s[i].y)<=y){int u=int(s[i].x),next=u==x?dir:u>x?1:-1;self(self,u,int(s[i].y),next,mask|(1<<i),profit+int(s[i].gain)-(next!=dir?fee:0));}};walk(walk,0,100,1,0,0);ck(A::maximum(s,fee)==best);}}\n\
    void bus(){for(int t=0;t<580;++t){using S=ScheduledCorridorSightseeing;int n=R(8),visit=R(6),bound=R(40);vector<S::Leg>legs(n);for(auto&[a,b,c]:legs){a=R(8);b=1+R(7);c=R(5);}int\
    \ best=-1,arrival=-1;for(int m=0;m<(1<<n);++m){int tm=0;for(int i=0;i<n;++i){tm+=((m>>i)&1)*visit;auto\
    \ [a,b,c]=legs[i];while(unsigned(tm)<a||(unsigned(tm)-a)%b!=0)++tm;tm+=int(c);}int\
    \ k=popcount(unsigned(m));if(tm<=bound&&(k>best||(k==best&&tm<arrival))){best=k;arrival=tm;}}auto\
    \ z=S::best(legs,visit,bound);ck(bool(z)==(best>=0));if(z)ck(z->stops==best&&z->arrival==unsigned(arrival));}}\n\
    void opening(){for(int t=0;t<360;++t){using A=ScoreWindowConnectedRoadOpenings;int\
    \ n=1+R(7),goal=R(12);vector<A::Station>s(n);vector<E>e;vector<vector<int>>road(n,vector<int>(n));for(int\
    \ i=0;i<n;++i){int lo=R(7);s[i]={unsigned(lo),unsigned(lo+R(7)),unsigned(R(5))};for(int\
    \ j=0;j<i;++j)if(R(2)){e.emplace_back(i,j);road[i][j]=road[j][i]=1;}}\n    U ways=0;vector<int>used(n);auto\
    \ extend=[&](auto&&self,int score,int k)->void{if(k&&score==goal)++ways;for(int\
    \ v=0;v<n;++v)if(!used[v]){bool yes=!k;for(int j=0;j<n;++j)yes|=used[j]&&road[j][v];if(!yes||(k&&(unsigned(score)<s[v].low||unsigned(score)>s[v].high)))continue;used[v]=1;self(self,score+int(s[v].gain),k+1);used[v]=0;}};extend(extend,0,0);ck(A::count(s,e,goal)==ways);}}\n\
    int main(){acceleration();slides();trees();colors();flight();bus();opening();cout<<checks<<\"\
    \ independent oracle comparisons\\n\";}\n"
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
  path: tests/sequence_transport/batch2_38.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch2_38.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch2_38.cpp
- /library/tests/sequence_transport/batch2_38.cpp.html
title: tests/sequence_transport/batch2_38.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DisjointPeakProfitTerritories.hpp
    title: "\u4E92\u3044\u306B\u7D20\u306A\u975E\u7A7A\u9023\u7D50\u90E8\u5206\u96C6\
      \u5408\u306E\u4E00\u533A\u753B\u5E73\u5747\u5229\u76CA\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/DownstreamLeafLoadCap.hpp
    title: "\u9802\u70B9\u91CD\u307F\u3092\u5B50\u5B6B\u8449\u306B\u914D\u5206\u3059\
      \u308B\u6700\u5927\u8449\u91CD\u307F\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/HitEveryRequestedTreeRoute.hpp
    title: "\u5168\u6307\u5B9A\u6728\u30D1\u30B9\u3068\u4EA4\u5DEE\u3059\u308B\u8FBA\
      \u90E8\u5206\u96C6\u5408\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/IncomparableTreeCrewPairs.hpp
    title: "\u7956\u5148\u95A2\u4FC2\u306B\u306A\u3044\u9802\u70B9\u306E\u6700\u5927\
      \u975E\u91CD\u8907\u30DA\u30A2\u6570"
  - icon: ':warning:'
    path: daily/algorithm/IntervalStationLevelDifferences.hpp
    title: "\u6728\u306E\u5404\u9802\u70B9\u306B\u533A\u9593\u5185\u5024\u3092\u5272\
      \u308A\u5F53\u3066\u308B\u96A3\u63A5\u7D76\u5BFE\u5DEE\u548C\u306E\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/MinimumTreeToLineRewires.hpp
    title: "\u6728\u306E\u8FBA\u3092\u4ED8\u3051\u66FF\u3048\u3066\u30D1\u30B9\u30B0\
      \u30E9\u30D5\u306B\u3059\u308B\u6700\u5C11\u64CD\u4F5C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrderedRoadDiscoverySweeps.hpp
    title: "\u9806\u5E8F\u56FA\u5B9A\u306E\u8FBA\u7DE9\u548C\u3092\u53CD\u5FA9\u3057\
      \u3066\u5168\u6728\u9802\u70B9\u3092\u767A\u898B\u3059\u308B\u6700\u5C11\u8D70\
      \u67FB\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
    title: "\u6728\u3067\u4EFB\u610F\u4E8C\u9802\u70B9\u304C\u540C\u8DDD\u96E2\u3068\
      \u306A\u308B K \u9802\u70B9\u96C6\u5408\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PricedTreeRoadHalvings.hpp
    title: "\u8CBB\u75281\u30FB2\u306E\u8FBA\u91CD\u307F\u534A\u6E1B\u64CD\u4F5C\u3067\
      \u6839\u304B\u3089\u8449\u3078\u306E\u8DDD\u96E2\u548C\u3092\u95BE\u5024\u4EE5\
      \u4E0B\u306B\u3059\u308B\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/SingleRetreatCapitalLayers.hpp
    title: "\u59CB\u70B9\u8DDD\u96E2\u975E\u5897\u52A0\u306E\u8FBA\u3092\u9AD8\u3005\
      \u4E00\u5EA6\u901A\u308B\u6700\u5C0F\u5230\u9054\u8DDD\u96E2\u5C64"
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
  bundledCode: "#line 2 \"daily/algorithm/SingleRetreatCapitalLayers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRetreatCapitalLayers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SingleRetreatCapitalLayers.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> single_retreat_capital_layers(int\
    \ n,const std::vector<std::pair<int,int>>& arcs,int capital){\n    using namespace\
    \ transport_detail;\n    check(capital>=0 && capital<n);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:arcs){check(u>=0 && u<n && v>=0 && v<n);g[u].push_back(v);}\n\
    \    std::vector<int> q{capital},d(n,-1);d[capital]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}\n    check(size(q.size())==n);auto\
    \ best=d;\n    for(auto it=q.rbegin();it!=q.rend();++it){int u=*it;for(int v:g[u])best[u]=std::min(best[u],d[u]<d[v]?best[v]:d[v]);}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HitEveryRequestedTreeRoute.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HitEveryRequestedTreeRoute.hpp.html\n\
    #line 4 \"daily/algorithm/HitEveryRequestedTreeRoute.hpp\"\n#include <bit>\n#line\
    \ 6 \"daily/algorithm/HitEveryRequestedTreeRoute.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t hit_every_requested_tree_route(const std::vector<int>&\
    \ p,const std::vector<std::pair<int,int>>& paths){\n    using namespace transport_detail;\n\
    \    Tree t(p);if(t.n>64 || paths.size()>24)throw std::length_error(\"tree route\
    \ counting bounds\");\n    std::vector<U> mask(t.n),req;int bit=0;\n    for(int\
    \ v:t.order)if(v!=t.root)mask[v]=mask[p[v]]|(U(1)<<bit++);\n    for(auto [u,v]:paths){check(0<=u\
    \ && u<t.n && 0<=v && v<t.n);req.push_back(mask[u]^mask[v]);}\n    if(std::find(req.begin(),req.end(),U(0))!=req.end())return\
    \ 0;\n    U ans=0;auto rec=[&](auto&& self,std::size_t i,U used,bool neg)->void{\n\
    \        if(i==req.size()){U ways=U(1)<<(t.n-1-std::popcount(used));if(neg)ans-=ways;else\
    \ ans+=ways;return;}\n        self(self,i+1,used,neg);self(self,i+1,used|req[i],!neg);\n\
    \    };\n    rec(rec,0,0,false);return ans;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/PairwiseEquidistantTreeMeetings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairwiseEquidistantTreeMeetings.hpp.html\n\
    #line 4 \"daily/algorithm/PairwiseEquidistantTreeMeetings.hpp\"\n#include <tuple>\n\
    \nnamespace eez::daily {\ninline std::uint32_t pairwise_equidistant_tree_meetings(const\
    \ std::vector<int>& p,int k,std::uint32_t mod){\n    using namespace transport_detail;\n\
    \    Tree t(p);check(k>=0 && mod);\n    if(k>t.n)return 0;\n    if(k==0)return\
    \ 1%mod;\n    if(k==1)return t.n%mod;\n    if(k==2)return U(t.n)*(t.n-1)/2%mod;\n\
    \    auto adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n\
    \    U ans=0;\n    for(int center=0;center<t.n;++center){\n        if(size(adj[center].size())<k)continue;\n\
    \        std::vector<std::vector<int>> by(t.n);\n        for(int u:adj[center]){\n\
    \            std::vector<int> freq(2);std::vector<std::tuple<int,int,int>> stack{{u,center,1}};\n\
    \            while(!stack.empty()){auto [v,prev,d]=stack.back();stack.pop_back();if(d>=size(freq.size()))freq.push_back(0);\n\
    \                ++freq[d];for(int w:adj[v])if(w!=prev)stack.emplace_back(w,v,d+1);}\n\
    \            for(int d=1;d<size(freq.size());++d)by[d].push_back(freq[d]);\n \
    \       }\n        for(const auto& counts:by)if(size(counts.size())>=k){\n   \
    \         std::vector<U> ways(k+1);ways[0]=1%mod;\n            for(int cnt:counts)for(int\
    \ i=k;i>0;--i)ways[i]=(ways[i]+ways[i-1]*U(cnt))%mod;\n            ans=(ans+ways[k])%mod;\n\
    \        }\n    }\n    return static_cast<std::uint32_t>(ans);\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/IntervalStationLevelDifferences.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStationLevelDifferences.hpp.html\n\
    #line 4 \"daily/algorithm/IntervalStationLevelDifferences.hpp\"\n#include <array>\n\
    #line 6 \"daily/algorithm/IntervalStationLevelDifferences.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StationDifferencePlan { std::uint64_t score;std::vector<std::int32_t>\
    \ level; };\ninline StationDifferencePlan interval_station_level_differences(const\
    \ std::vector<int>& p,const std::vector<std::pair<std::int32_t,std::int32_t>>&\
    \ bounds){\n    using namespace transport_detail;\n    Tree t(p);check(p.size()==bounds.size());\n\
    \    for(auto [a,b]:bounds)check(a<=b);\n    auto level=[&](int v,int x){return\
    \ x?bounds[v].second:bounds[v].first;};\n    auto diff=[](std::int32_t x,std::int32_t\
    \ y)->U{std::int64_t z=std::int64_t(x)-y;return U(z>=0?z:-z);};\n    std::vector<std::array<U,2>>\
    \ dp(t.n);std::vector<std::array<int,2>> pick(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        for(int u:t.child[v])for(int i=0;i<2;++i){U a=dp[u][0]+diff(level(v,i),level(u,0)),b=dp[u][1]+diff(level(v,i),level(u,1));\n\
    \            pick[u][i]=b>a;dp[v][i]+=std::max(a,b);}\n    }\n    std::vector<int>\
    \ side(t.n);side[t.root]=dp[t.root][1]>dp[t.root][0];\n    StationDifferencePlan\
    \ plan{dp[t.root][side[t.root]],std::vector<std::int32_t>(t.n)};\n    for(int\
    \ v:t.order){if(v!=t.root)side[v]=pick[v][side[p[v]]];plan.level[v]=level(v,side[v]);}\n\
    \    return plan;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedRoadDiscoverySweeps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRoadDiscoverySweeps.hpp.html\n\
    #line 5 \"daily/algorithm/OrderedRoadDiscoverySweeps.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int ordered_road_discovery_sweeps(int n,const std::vector<std::pair<int,int>>&\
    \ roads,int start){\n    using namespace transport_detail;\n    check(0<=start\
    \ && start<n && size(roads.size())==n-1);\n    std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n    for(int i=0;i<n-1;++i){auto [u,v]=roads[i];check(u>=0 && u<n && v>=0\
    \ && v<n && u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n    std::vector<int>\
    \ prev(n,-2),turn(n,1),q{start};prev[start]=-1;\n    int answer=0;for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];for(auto[v,id]:g[u])if(prev[v]==-2){\n      \
    \  prev[v]=id;turn[v]=turn[u]+(id<prev[u]);answer=std::max(answer,turn[v]);q.push_back(v);\n\
    \    }}\n    check(size(q.size())==n);return answer;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/DisjointPeakProfitTerritories.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPeakProfitTerritories.hpp.html\n\
    #line 4 \"daily/algorithm/DisjointPeakProfitTerritories.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PeakProfitTerritories {std::int64_t average;int count;std::int64_t\
    \ total;};\ninline PeakProfitTerritories disjoint_peak_profit_territories(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& w){\n    using namespace\
    \ transport_detail;\n    Tree t(p);check(p.size()==w.size());\n    std::vector<std::int64_t>\
    \ dp(t.n);\n    std::int64_t best=std::numeric_limits<std::int64_t>::min();int\
    \ count=0;\n    for(int pass=0;pass<2;++pass)for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;std::int64_t x=w[v];for(int u:t.child[v])if(dp[u]>0)x+=dp[u];\n\
    \        if(pass==0)best=std::max(best,x);\n        if(pass==1 && x==best){++count;x=0;}\n\
    \        dp[v]=x;\n    }\n    return {best,count,best*count};\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MinimumTreeToLineRewires.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTreeToLineRewires.hpp.html\n\
    #line 7 \"daily/algorithm/MinimumTreeToLineRewires.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RewireToLine {int old_u,old_v,new_u,new_v;};\ninline std::vector<RewireToLine>\
    \ minimum_tree_to_line_rewires(const std::vector<int>& p){\n    using namespace\
    \ transport_detail;\n    Tree t(p);std::vector<std::array<int,2>> dp(t.n),pick(t.n,{-1,-1});\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,base=0,k=0;\n\
    \        for(int u:t.child[v]){base+=dp[u][0];int gain=1+dp[u][1]-dp[u][0];\n\
    \            if(gain>0 && k<2)pick[v][k++]=u;}\n        dp[v]={base+k,base+(k>0)};\n\
    \    }\n    std::vector<int> kept(t.n);std::vector<std::vector<int>> path(t.n);\n\
    \    for(int v:t.order){int cap=2-kept[v];for(int j=0;j<cap;++j){\n        int\
    \ u=pick[v][j];if(u<0)break;kept[u]=1;path[v].push_back(u);path[u].push_back(v);\n\
    \    }}\n    using P=std::pair<int,int>;std::vector<int> id(t.n,-1);std::vector<P>\
    \ ends;\n    for(int r=0;r<t.n;++r)if(id[r]<0 && path[r].size()<=1){\n       \
    \ int prev=-1,v=r,c=size(ends.size());for(;;){id[v]=c;int next=-1;for(int u:path[v])if(u!=prev)next=u;\n\
    \            if(next==-1)break;\n            prev=v;v=next;\n        }\n     \
    \   ends.emplace_back(r,v);\n    }\n    std::vector<std::vector<std::tuple<int,int,int>>>\
    \ adj(ends.size());\n    for(int v:t.order)if(v!=t.root && !kept[v]){int u=p[v],a=id[u],b=id[v];adj[a].emplace_back(b,u,v);adj[b].emplace_back(a,v,u);}\n\
    \    std::vector<int> par(ends.size(),-1),q{0};int tail=ends[0].second;std::vector<RewireToLine>\
    \ out;\n    for(std::size_t i=0;i<q.size();++i){int a=q[i];for(auto [b,u,v]:adj[a])if(b!=par[a]){\n\
    \        par[b]=a;q.push_back(b);out.push_back({u,v,tail,ends[b].first});tail=ends[b].second;\n\
    \    }}\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IncomparableTreeCrewPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncomparableTreeCrewPairs.hpp.html\n\
    #line 4 \"daily/algorithm/IncomparableTreeCrewPairs.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int incomparable_tree_crew_pairs(const std::vector<int>& p){\n   \
    \ using namespace transport_detail;\n    Tree t(p);std::vector<int> sz(t.n,1),pairs(t.n);\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,h=-1;\n \
    \       for(int u:t.child[v]){sz[v]+=sz[u];if(h<0 || sz[u]>sz[h])h=u;}\n     \
    \   if(h>=0){int s=sz[v]-1;pairs[v]=std::min(s/2,s-sz[h]+pairs[h]);}\n    }\n\
    \    return pairs[t.root];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DownstreamLeafLoadCap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DownstreamLeafLoadCap.hpp.html\n\
    #line 4 \"daily/algorithm/DownstreamLeafLoadCap.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t downstream_leaf_load_cap(const std::vector<int>& p,const\
    \ std::vector<std::uint32_t>& people){\n    using namespace transport_detail;\n\
    \    Tree t(p);check(people.size()==p.size());std::vector<U> total(people.begin(),people.end()),leaves(t.n);U\
    \ best=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty())leaves[v]=1;\n\
    \        for(int u:t.child[v]){total[v]+=total[u];leaves[v]+=leaves[u];}\n   \
    \     best=std::max(best,total[v]/leaves[v]+U(total[v]%leaves[v]!=0));\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PricedTreeRoadHalvings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedTreeRoadHalvings.hpp.html\n\
    #line 5 \"daily/algorithm/PricedTreeRoadHalvings.hpp\"\n#include <functional>\n\
    \nnamespace eez::daily {\ninline std::uint64_t priced_tree_road_halvings(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<int>&\
    \ price,std::uint64_t budget){\n    using namespace transport_detail;\n    Tree\
    \ t(p);check(length.size()==p.size() && price.size()==p.size() && !length[t.root]\
    \ && !price[t.root]);\n    std::vector<U> leaves(t.n);std::array<std::vector<U>,2>\
    \ savings;U total=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        if(t.child[v].empty())leaves[v]=1;\n        if(v==t.root)continue;\n\
    \        leaves[p[v]]+=leaves[v];check(price[v]==1 || price[v]==2);U w=length[v];total=add(total,w*leaves[v]);\n\
    \        for(;w;w/=2)savings[price[v]-1].push_back((w-w/2)*leaves[v]);\n    }\n\
    \    if(total<=budget)return 0;\n    U target=total-budget;\n    for(auto& a:savings){std::sort(a.begin(),a.end(),std::greater<U>());U\
    \ sum=0;\n        for(auto& x:a){U inc=x;x=sum;sum+=inc;}a.push_back(sum);}\n\
    \    U best=std::numeric_limits<U>::max();const auto& a=savings[0];const auto&\
    \ b=savings[1];\n    for(std::size_t i=0;i<b.size();++i){U remaining=target> b[i]?target-b[i]:0;auto\
    \ it=std::lower_bound(a.begin(),a.end(),remaining);\n        if(it!=a.end())best=std::min(best,2*U(i)+U(it-a.begin()));}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_15.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\n#include <string>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;\n\
    int main(int argc,char**argv){\n    if(argc!=2)return 1;\n    string key=argv[1];int\
    \ n,m,k,test=1;\n    if(key!=\"abc152_f\" && key!=\"cf1088e\" && key!=\"cf1436d\"\
    )cin>>test;\n    auto edges=[&](int count){vector<P> e(count);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return\
    \ e;};\n    auto root=[&](int N,const vector<P>&edges_){vector<V>g(N);for(auto\
    \ [a,b]:edges_){g[a].push_back(b);g[b].push_back(a);}V p(N,-1),q{0};\n       \
    \ for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return\
    \ p;};\n    for(int z=0;z<test;++z){\n        if(key==\"cf1472g\"){cin>>n>>m;auto\
    \ e=edges(m);auto d=single_retreat_capital_layers(n,e,0);for(int x:d)cout<<x<<\"\
    \ \";}\n        else if(key==\"abc152_f\"){cin>>n;auto p=root(n,edges(n-1));cin>>m;auto\
    \ pairs=edges(m);cout<<hit_every_requested_tree_route(p,pairs);}\n        else\
    \ if(key==\"cf1551f\"){cin>>n>>k;auto p=root(n,edges(n-1));cout<<pairwise_equidistant_tree_meetings(p,k,1000000007);}\n\
    \        else if(key==\"cf1528a\"){cin>>n;vector<pair<int32_t,int32_t>>b(n);for(auto&[l,r]:b)cin>>l>>r;auto\
    \ p=root(n,edges(n-1));auto a=interval_station_level_differences(p,b);\n     \
    \       uint64_t score=0;for(int v=0;v<n;++v){assert(b[v].first<=a.level[v]&&a.level[v]<=b[v].second);if(p[v]!=-1)score+=abs(int64_t(a.level[v])-a.level[p[v]]);}\n\
    \            assert(a.score==score);cout<<score;}\n        else if(key==\"cf1830a\"\
    ){cin>>n;auto e=edges(n-1);cout<<ordered_road_discovery_sweeps(n,e,0);}\n    \
    \    else if(key==\"cf1088e\"){cin>>n;vector<int32_t>w(n);for(auto&v:w)cin>>v;auto\
    \ p=root(n,edges(n-1));auto x=disjoint_peak_profit_territories(p,w);cout<<x.total<<\"\
    \ \"<<x.count;}\n        else if(key==\"cf1521d\"){cin>>n;auto e=edges(n-1);auto\
    \ p=root(n,e);auto ops=minimum_tree_to_line_rewires(p);\n            auto norm=[](int\
    \ a,int b)->P{return {min(a,b),max(a,b)};};set<P> s;for(auto[a,b]:e)s.insert(norm(a,b));\n\
    \            for(auto [a,b,x,y]:ops){assert(s.erase(norm(a,b))==1);assert(x>=0&&x<n&&y>=0&&y<n&&x!=y);assert(s.insert(norm(x,y)).second);\n\
    \                vector<V>g(n);for(auto[u,v]:s){g[u].push_back(v);g[v].push_back(u);}V\
    \ seen(n),q{0};seen[0]=1;\n                for(size_t i=0;i<q.size();++i)for(int\
    \ v:g[q[i]])if(!seen[v]){seen[v]=1;q.push_back(v);}\n                assert(int(q.size())==n);}\n\
    \            V deg(n);for(auto[a,b]:s){++deg[a];++deg[b];}assert(*max_element(deg.begin(),deg.end())<=2);cout<<ops.size();}\n\
    \        else if(key==\"cf1914f\" || key==\"cf1436d\"){cin>>n;V p(n,-1);for(int\
    \ v=1;v<n;++v){cin>>p[v];--p[v];}\n            if(key==\"cf1914f\")cout<<incomparable_tree_crew_pairs(p);else{vector<uint32_t>\
    \ w(n);for(auto&x:w)cin>>x;cout<<downstream_leaf_load_cap(p,w);}}\n        else\
    \ if(key==\"cf1399e2\"){uint64_t budget;cin>>n>>budget;vector<P>e(n-1);vector<uint32_t>length(n),w(n-1);V\
    \ c(n-1),price(n);\n            for(int i=0;i<n-1;++i){auto&[a,b]=e[i];cin>>a>>b>>w[i]>>c[i];--a;--b;}auto\
    \ p=root(n,e);\n            for(int i=0;i<n-1;++i){auto [a,b]=e[i];int v=p[a]==b?a:b;length[v]=w[i];price[v]=c[i];}\n\
    \            cout<<priced_tree_road_halvings(p,length,price,budget);}\n      \
    \  else return 1;\n        cout<<\"\\n\";\n    }\n}\n"
  code: "#include \"daily/algorithm/SingleRetreatCapitalLayers.hpp\"\n#include \"\
    daily/algorithm/HitEveryRequestedTreeRoute.hpp\"\n#include \"daily/algorithm/PairwiseEquidistantTreeMeetings.hpp\"\
    \n#include \"daily/algorithm/IntervalStationLevelDifferences.hpp\"\n#include \"\
    daily/algorithm/OrderedRoadDiscoverySweeps.hpp\"\n#include \"daily/algorithm/DisjointPeakProfitTerritories.hpp\"\
    \n#include \"daily/algorithm/MinimumTreeToLineRewires.hpp\"\n#include \"daily/algorithm/IncomparableTreeCrewPairs.hpp\"\
    \n#include \"daily/algorithm/DownstreamLeafLoadCap.hpp\"\n#include \"daily/algorithm/PricedTreeRoadHalvings.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <set>\n#include <string>\n\
    using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;\n\
    int main(int argc,char**argv){\n    if(argc!=2)return 1;\n    string key=argv[1];int\
    \ n,m,k,test=1;\n    if(key!=\"abc152_f\" && key!=\"cf1088e\" && key!=\"cf1436d\"\
    )cin>>test;\n    auto edges=[&](int count){vector<P> e(count);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return\
    \ e;};\n    auto root=[&](int N,const vector<P>&edges_){vector<V>g(N);for(auto\
    \ [a,b]:edges_){g[a].push_back(b);g[b].push_back(a);}V p(N,-1),q{0};\n       \
    \ for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return\
    \ p;};\n    for(int z=0;z<test;++z){\n        if(key==\"cf1472g\"){cin>>n>>m;auto\
    \ e=edges(m);auto d=single_retreat_capital_layers(n,e,0);for(int x:d)cout<<x<<\"\
    \ \";}\n        else if(key==\"abc152_f\"){cin>>n;auto p=root(n,edges(n-1));cin>>m;auto\
    \ pairs=edges(m);cout<<hit_every_requested_tree_route(p,pairs);}\n        else\
    \ if(key==\"cf1551f\"){cin>>n>>k;auto p=root(n,edges(n-1));cout<<pairwise_equidistant_tree_meetings(p,k,1000000007);}\n\
    \        else if(key==\"cf1528a\"){cin>>n;vector<pair<int32_t,int32_t>>b(n);for(auto&[l,r]:b)cin>>l>>r;auto\
    \ p=root(n,edges(n-1));auto a=interval_station_level_differences(p,b);\n     \
    \       uint64_t score=0;for(int v=0;v<n;++v){assert(b[v].first<=a.level[v]&&a.level[v]<=b[v].second);if(p[v]!=-1)score+=abs(int64_t(a.level[v])-a.level[p[v]]);}\n\
    \            assert(a.score==score);cout<<score;}\n        else if(key==\"cf1830a\"\
    ){cin>>n;auto e=edges(n-1);cout<<ordered_road_discovery_sweeps(n,e,0);}\n    \
    \    else if(key==\"cf1088e\"){cin>>n;vector<int32_t>w(n);for(auto&v:w)cin>>v;auto\
    \ p=root(n,edges(n-1));auto x=disjoint_peak_profit_territories(p,w);cout<<x.total<<\"\
    \ \"<<x.count;}\n        else if(key==\"cf1521d\"){cin>>n;auto e=edges(n-1);auto\
    \ p=root(n,e);auto ops=minimum_tree_to_line_rewires(p);\n            auto norm=[](int\
    \ a,int b)->P{return {min(a,b),max(a,b)};};set<P> s;for(auto[a,b]:e)s.insert(norm(a,b));\n\
    \            for(auto [a,b,x,y]:ops){assert(s.erase(norm(a,b))==1);assert(x>=0&&x<n&&y>=0&&y<n&&x!=y);assert(s.insert(norm(x,y)).second);\n\
    \                vector<V>g(n);for(auto[u,v]:s){g[u].push_back(v);g[v].push_back(u);}V\
    \ seen(n),q{0};seen[0]=1;\n                for(size_t i=0;i<q.size();++i)for(int\
    \ v:g[q[i]])if(!seen[v]){seen[v]=1;q.push_back(v);}\n                assert(int(q.size())==n);}\n\
    \            V deg(n);for(auto[a,b]:s){++deg[a];++deg[b];}assert(*max_element(deg.begin(),deg.end())<=2);cout<<ops.size();}\n\
    \        else if(key==\"cf1914f\" || key==\"cf1436d\"){cin>>n;V p(n,-1);for(int\
    \ v=1;v<n;++v){cin>>p[v];--p[v];}\n            if(key==\"cf1914f\")cout<<incomparable_tree_crew_pairs(p);else{vector<uint32_t>\
    \ w(n);for(auto&x:w)cin>>x;cout<<downstream_leaf_load_cap(p,w);}}\n        else\
    \ if(key==\"cf1399e2\"){uint64_t budget;cin>>n>>budget;vector<P>e(n-1);vector<uint32_t>length(n),w(n-1);V\
    \ c(n-1),price(n);\n            for(int i=0;i<n-1;++i){auto&[a,b]=e[i];cin>>a>>b>>w[i]>>c[i];--a;--b;}auto\
    \ p=root(n,e);\n            for(int i=0;i<n-1;++i){auto [a,b]=e[i];int v=p[a]==b?a:b;length[v]=w[i];price[v]=c[i];}\n\
    \            cout<<priced_tree_road_halvings(p,length,price,budget);}\n      \
    \  else return 1;\n        cout<<\"\\n\";\n    }\n}\n"
  dependsOn:
  - daily/algorithm/SingleRetreatCapitalLayers.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/HitEveryRequestedTreeRoute.hpp
  - daily/algorithm/PairwiseEquidistantTreeMeetings.hpp
  - daily/algorithm/IntervalStationLevelDifferences.hpp
  - daily/algorithm/OrderedRoadDiscoverySweeps.hpp
  - daily/algorithm/DisjointPeakProfitTerritories.hpp
  - daily/algorithm/MinimumTreeToLineRewires.hpp
  - daily/algorithm/IncomparableTreeCrewPairs.hpp
  - daily/algorithm/DownstreamLeafLoadCap.hpp
  - daily/algorithm/PricedTreeRoadHalvings.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_15.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_15.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_15.cpp
- /library/tests/sequence_transport/official2_15.cpp.html
title: tests/sequence_transport/official2_15.cpp
---

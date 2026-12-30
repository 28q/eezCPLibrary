---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
    title: "\u5404\u624B\u306B\u6575\u5BFE\u7684\u306A\u9802\u70B9\u5831\u916C\u524A\
      \u9664\u304C\u3042\u308B\u6839\u4ED8\u304D\u6728\u306E\u6700\u5927\u4FDD\u8A3C\
      \u4E0B\u964D\u5F97\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/EnduranceLimitedRelayHorses.hpp
    title: "\u9802\u70B9\u5225\u901F\u5EA6\u30FB\u6700\u5927\u8DDD\u96E2\u5236\u7D04\
      \u4ED8\u304D\u591A\u6BB5\u4E57\u63DB\u306E\u5168\u9802\u70B9\u5BFE\u6700\u77ED\
      \u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/EvenBoundaryStationMarkings.hpp
    title: "\u5883\u754C\u8FBA\u6570\u304C\u5076\u6570\u3068\u306A\u308B K \u9802\u70B9\
      \u90E8\u5206\u96C6\u5408\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FewestFullBinaryTreePrunings.hpp
    title: "\u6839\u3092\u9078\u3073\u5404\u9802\u70B9\u306E\u5B50\u306E\u500B\u6570\
      \u30920\u304B2\u306B\u3059\u308B\u6728\u306E\u6700\u5C11\u9802\u70B9\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/IsolatedStationRoadUpdates.hpp
    title: "\u8FBA\u8FFD\u52A0\u30FB\u6307\u5B9A\u9802\u70B9\u306E\u5168\u63A5\u7D9A\
      \u8FBA\u524A\u9664\u5F8C\u306E\u5B64\u7ACB\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MinimumRingJumpRoadCost.hpp
    title: "\u5186\u74B0\u7FA4\u4E0A\u306E\u56FA\u5B9A\u5DEE\u8FBA\u306E\u6700\u5C0F\
      \u5168\u57DF\u6728"
  - icon: ':warning:'
    path: daily/algorithm/NoWaitBrewingLineStarts.hpp
    title: "\u5DE5\u7A0B\u9593\u5F85\u6A5F\u4E0D\u53EF\u30FB\u9806\u5E8F\u56FA\u5B9A\
      \u306E\u30D5\u30ED\u30FC\u30B7\u30E7\u30C3\u30D7\u6700\u77ED\u5B8C\u4E86\u6642\
      \u523B"
  - icon: ':warning:'
    path: daily/algorithm/OneRoadCubicCycleAdditions.hpp
    title: "\u6728\u306B\u4E00\u8FBA\u8FFD\u52A0\u3057\u3066\u5168\u9802\u70B9\u6B21\
      \u65703\u306E\u552F\u4E00\u9589\u8DEF\u3092\u4F5C\u308B\u9802\u70B9\u5BFE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
    title: "\u4E8C\u59CB\u70B9\u304B\u3089\u540C\u4E00\u7D42\u70B9\u306B\u9054\u3059\
      \u308B\u6700\u5C0F\u91CD\u307F\u6709\u5411\u90E8\u5206\u30B0\u30E9\u30D5"
  - icon: ':warning:'
    path: daily/algorithm/ShortestParityVisitProfile.hpp
    title: "\u5168\u8A2A\u554F\u56DE\u6570\u5076\u5947\u30DE\u30B9\u30AF\u306E\u6700\
      \u77ED\u6B69\u9053\u9577"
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
  bundledCode: "#line 2 \"daily/algorithm/IsolatedStationRoadUpdates.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedStationRoadUpdates.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IsolatedStationRoadUpdates.hpp\"\
    \n#include <set>\n\nnamespace eez::daily {\nclass IsolatedStationRoadUpdates{\n\
    \    std::vector<std::set<int>> adj_;int count_;\n    void check_station(int v)const{transport_detail::check(v>=0\
    \ && std::size_t(v)<adj_.size());}\npublic:\n    explicit IsolatedStationRoadUpdates(int\
    \ n):count_(n){transport_detail::check(n>=0);adj_.resize(n);}\n    int isolated()const{return\
    \ count_;}\n    int add(int a,int b){check_station(a);check_station(b);transport_detail::check(a!=b);if(adj_[a].contains(b))return\
    \ count_;\n        count_-=int(adj_[a].empty())+int(adj_[b].empty());adj_[a].insert(b);adj_[b].insert(a);return\
    \ count_;}\n    int isolate(int a){check_station(a);if(!adj_[a].empty())++count_;\n\
    \        for(int v:adj_[a]){adj_[v].erase(a);if(adj_[v].empty())++count_;}adj_[a].clear();return\
    \ count_;}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumRingJumpRoadCost.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRingJumpRoadCost.hpp.html\n\
    #line 4 \"daily/algorithm/MinimumRingJumpRoadCost.hpp\"\n#include <numeric>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct RingRoadPlan{std::uint64_t\
    \ cost;std::vector<std::uint32_t> counts;};\ninline std::optional<RingRoadPlan>\
    \ minimum_ring_jump_road_cost(std::uint32_t n,const std::vector<std::pair<std::uint32_t,std::uint32_t>>&\
    \ options){\n    using namespace transport_detail;check(n>0);std::vector<std::size_t>\
    \ order(options.size());std::iota(order.begin(),order.end(),std::size_t(0));\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return options[i].second!=options[j].second?options[i].second<options[j].second:i<j;});\n\
    \    RingRoadPlan plan{0,std::vector<std::uint32_t>(options.size())};std::uint32_t\
    \ g=n;\n    for(auto i:order){auto [a,c]=options[i];auto next=std::gcd(g,a);plan.counts[i]=g-next;plan.cost+=U(g-next)*c;g=next;}\n\
    \    if(g!=1)return std::nullopt;\n    return plan;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ShortestParityVisitProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestParityVisitProfile.hpp.html\n\
    #line 5 \"daily/algorithm/ShortestParityVisitProfile.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> shortest_parity_visit_profile(int n,const std::vector<std::pair<int,int>>&\
    \ roads){\n    using namespace transport_detail;check(n>=0);if(n>18)throw std::length_error(\"\
    parity itinerary state limit\");\n    std::vector<std::vector<int>> g(n);for(auto[a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n    int masks=1<<n;std::vector<int>\
    \ dist(n*masks,-1),best(masks,-1),q;best[0]=0;\n    for(int v=0;v<n;++v){int st=(1<<v)*n+v;dist[st]=1;q.push_back(st);}\n\
    \    for(std::size_t i=0;i<q.size();++i){int state=q[i],v=state%n,mask=state/n;if(best[mask]<0)best[mask]=dist[state];\n\
    \        for(int u:g[v]){int next=(mask^(1<<u))*n+u;if(dist[next]<0){dist[next]=dist[state]+1;q.push_back(next);}}}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EvenBoundaryStationMarkings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenBoundaryStationMarkings.hpp.html\n\
    #line 5 \"daily/algorithm/EvenBoundaryStationMarkings.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t even_boundary_station_markings(int n,const std::vector<std::pair<int,int>>&\
    \ roads,int k){\n    using namespace transport_detail;constexpr U mod=998244353;check(n>=0\
    \ && U(n)<mod && k>=0 && k<=n);std::vector<int> parity(n);\n    for(auto [a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);parity[a]^=1;parity[b]^=1;}\n    int odd=0;for(int x:parity)odd+=x;\n\
    \    std::vector<U> f(n+1,1),inv(n+1,1);for(int i=1;i<=n;++i)f[i]=f[i-1]*i%mod;\n\
    \    U x=f[n];for(U e=mod-2;e;e/=2){if(e%2)inv[n]=inv[n]*x%mod;x=x*x%mod;}\n \
    \   for(int i=n;i>0;--i)inv[i-1]=inv[i]*i%mod;\n    auto choose=[&](int a,int\
    \ b)->U{if(b<0 || b>a)return 0;return f[a]*inv[b]%mod*inv[a-b]%mod;};U ans=0;\n\
    \    for(int i=0;i<=std::min(k,odd);i+=2)ans=(ans+choose(odd,i)*choose(n-odd,k-i))%mod;\n\
    \    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/OneRoadCubicCycleAdditions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneRoadCubicCycleAdditions.hpp.html\n\
    #line 4 \"daily/algorithm/OneRoadCubicCycleAdditions.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t one_road_cubic_cycle_additions(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);auto adj=t.child;for(int\
    \ v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n    std::vector<char> seen(t.n);U\
    \ ans=0;\n    for(int r=0;r<t.n;++r)if(adj[r].size()==3 && !seen[r]){std::vector<int>\
    \ q{r};seen[r]=1;U boundary=0;\n        for(std::size_t i=0;i<q.size();++i)for(int\
    \ v:adj[q[i]]){if(adj[v].size()==2)++boundary;else if(adj[v].size()==3 && !seen[v]){seen[v]=1;q.push_back(v);}}\n\
    \        if(boundary)ans+=boundary*(boundary-1)/2;\n    }\n    return ans;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp.html\n\
    #line 4 \"daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp\"\n\nnamespace\
    \ eez::daily {\ninline std::uint32_t adversarial_prize_erasure_tree_descent(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& prize){\n    using namespace\
    \ transport_detail;Tree t(p);check(t.n>=2 && p.size()==prize.size() && prize[t.root]==0);auto\
    \ values=prize;\n    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto can=[&](std::uint32_t goal){std::vector<int> need(t.n);\n        for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,s=0;for(int u:t.child[v])s+=need[u];need[v]=std::max(0,s-1)+(v!=t.root\
    \ && prize[v]>=goal);}\n        return need[t.root]>0;};\n    int lo=0,hi=size(values.size())-1;while(lo<hi){int\
    \ d=hi-lo,mid=lo+d/2+d%2;if(can(values[mid]))lo=mid;else hi=mid-1;}\n    return\
    \ values[lo];\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp.html\n\
    #line 4 \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\n#include <functional>\n\
    #line 6 \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\n#include <queue>\n\
    #line 8 \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PurchasedRouteArc{int from,to;std::uint32_t cost;};\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ shared_two_origin_road_subgraph(int n,const std::vector<PurchasedRouteArc>&\
    \ roads,int s,int t,int goal){\n    using namespace transport_detail;check(s>=0\
    \ && s<n && t>=0 && t<n && goal>=0 && goal<n);using E=std::pair<int,std::uint32_t>;\n\
    \    std::vector<std::vector<E>> forw(n),rev(n);for(auto[a,b,c]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);forw[a].emplace_back(b,c);rev[b].emplace_back(a,c);}\n\
    \    const U inf=std::numeric_limits<U>::max();auto run=[&](int start,const auto&\
    \ g){std::vector<U> d(n,inf);using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n        d[start]=0;q.emplace(0,start);while(!q.empty()){auto [x,v]=q.top();q.pop();if(d[v]!=x)continue;for(auto[u,w]:g[v])if(x+w<d[u]){d[u]=x+w;q.emplace(d[u],u);}}\n\
    \        return d;};\n    auto a=run(s,forw),b=run(t,forw),c=run(goal,rev);std::optional<std::pair<U,int>>\
    \ ans;\n    for(int v=0;v<n;++v)if(a[v]!=inf && b[v]!=inf && c[v]!=inf && a[v]<=inf-b[v]\
    \ && a[v]+b[v]<=inf-c[v]){\n        std::pair<U,int> candidate{a[v]+b[v]+c[v],v};if(!ans\
    \ || candidate<*ans)ans=candidate;}\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/NoWaitBrewingLineStarts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitBrewingLineStarts.hpp.html\n\
    #line 4 \"daily/algorithm/NoWaitBrewingLineStarts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BrewingLinePlan {std::uint64_t finish;std::vector<std::uint64_t> starts;};\n\
    inline BrewingLinePlan no_wait_brewing_line_starts(const std::vector<std::uint32_t>&\
    \ skill,const std::vector<std::uint32_t>& weight){\n    using namespace transport_detail;check(weight.empty()\
    \ || !skill.empty());std::vector<U> occupied(skill.size());BrewingLinePlan result{0,{}};\n\
    \    for(U x:weight){U start=0,prefix=0;for(std::size_t i=0;i<skill.size();++i){if(occupied[i]>prefix)start=std::max(start,occupied[i]-prefix);prefix=add(prefix,x*skill[i]);}\n\
    \        result.starts.push_back(start);U at=start;for(std::size_t i=0;i<skill.size();++i){at=add(at,x*skill[i]);occupied[i]=at;}result.finish=at;}\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FewestFullBinaryTreePrunings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFullBinaryTreePrunings.hpp.html\n\
    #line 4 \"daily/algorithm/FewestFullBinaryTreePrunings.hpp\"\n#include <array>\n\
    #line 6 \"daily/algorithm/FewestFullBinaryTreePrunings.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FullBinaryPruningPlan{int removed,root;std::vector<int> kept;};\n\
    inline FullBinaryPruningPlan fewest_full_binary_tree_prunings(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);using P=std::pair<int,int>;\n\
    \    std::vector<std::array<P,3>> best(t.n);std::vector<int> down(t.n,1),up(t.n,1);\n\
    \    auto push=[](auto& top,P x){for(auto& y:top)if(x.first>y.first)std::swap(x,y);};\n\
    \    auto choice=[](const auto& a,int avoid){std::array<P,2> pair{};int j=0;for(auto\
    \ entry:a)if(entry.first && entry.second!=avoid && j<2)pair[j++]=entry;return\
    \ pair;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int\
    \ u:t.child[v])push(best[v],{down[u],u});\n        if(best[v][1].first)down[v]+=best[v][0].first+best[v][1].first;}\n\
    \    int root=t.root,num=0;\n    for(int v:t.order){if(v!=t.root)push(best[v],{up[v],p[v]});auto\
    \ opt=choice(best[v],-1);int save=1+(opt[1].first?opt[0].first+opt[1].first:0);\n\
    \        if(save>num){num=save;root=v;}\n        for(int u:t.child[v]){auto c=choice(best[v],u);if(c[1].first)up[u]+=c[0].first+c[1].first;}}\n\
    \    FullBinaryPruningPlan out{t.n-num,root,{}};std::vector<P> q{{root,-1}};\n\
    \    for(std::size_t i=0;i<q.size();++i){auto[v,prev]=q[i];out.kept.push_back(v);auto\
    \ c=choice(best[v],prev);\n        if(c[1].first){q.emplace_back(c[0].second,v);q.emplace_back(c[1].second,v);}}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EnduranceLimitedRelayHorses.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EnduranceLimitedRelayHorses.hpp.html\n\
    #line 5 \"daily/algorithm/EnduranceLimitedRelayHorses.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RelayHorse{std::uint64_t endurance;std::uint32_t speed;};\nstruct\
    \ HorseRoad{int from,to;std::uint32_t length;};\nclass EnduranceLimitedRelayHorses{\n\
    \    int n_;std::vector<std::vector<long double>> at_;\npublic:\n    EnduranceLimitedRelayHorses(const\
    \ std::vector<RelayHorse>& horses,const std::vector<HorseRoad>& roads):n_(transport_detail::size(horses.size())),\n\
    \        at_(n_,std::vector<long double>(n_,std::numeric_limits<long double>::infinity())){\n\
    \        using namespace transport_detail;const U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>\
    \ dist(n_,std::vector<U>(n_,inf));\n        for(int i=0;i<n_;++i){check(horses[i].speed>0);dist[i][i]=0;}\n\
    \        for(auto[a,b,w]:roads){check(a>=0 && a<n_ && b>=0 && b<n_);dist[a][b]=std::min(dist[a][b],U(w));}\n\
    \        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)if(dist[i][k]!=inf)for(int\
    \ j=0;j<n_;++j)if(dist[k][j]!=inf)dist[i][j]=std::min(dist[i][j],dist[i][k]+dist[k][j]);\n\
    \        for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)if(dist[i][j]!=inf && dist[i][j]<=horses[i].endurance)\n\
    \            at_[i][j]=static_cast<long double>(dist[i][j])/horses[i].speed;\n\
    \        for(int k=0;k<n_;++k)for(int i=0;i<n_;++i)for(int j=0;j<n_;++j)at_[i][j]=std::min(at_[i][j],at_[i][k]+at_[k][j]);\n\
    \    }\n    std::optional<long double> time(int a,int b)const{\n        transport_detail::check(a>=0\
    \ && a<n_ && b>=0 && b<n_);auto z=at_[a][b];if(z==std::numeric_limits<long double>::infinity())return\
    \ std::nullopt;return z;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_19.cpp\"\
    \n#include <cassert>\n#include <iomanip>\n#include <iostream>\n#line 15 \"tests/sequence_transport/official2_19.cpp\"\
    \n#include <string>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;\nint main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int\
    \ n,m,k;\n    auto edges=[&](int count){vector<P> e(count);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return\
    \ e;};\n    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V\
    \ p(n,-1),q{0};\n        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return\
    \ p;};\n    if(key==\"abc302_e\"){cin>>n>>m;IsolatedStationRoadUpdates z(n);while(m--){int\
    \ t,a;cin>>t>>a;--a;\n            if(t==1){int b;cin>>b;cout<<z.add(a,b-1)<<\"\
    \\n\";}else cout<<z.isolate(a)<<\"\\n\";}}\n    else if(key==\"abc210_e\"){uint32_t\
    \ size;cin>>size>>m;vector<pair<uint32_t,uint32_t>> opt(m);for(auto&[a,c]:opt)cin>>a>>c;auto\
    \ x=minimum_ring_jump_road_cost(size,opt);\n        if(x)cout<<x->cost;else cout<<-1;}\n\
    \    else if(key==\"abc244_f\"){cin>>n>>m;auto e=edges(m);auto v=shortest_parity_visit_profile(n,e);assert(*min_element(v.begin(),v.end())>=0);\n\
    \        cout<<accumulate(v.begin(),v.end(),int64_t(0));}\n    else if(key==\"\
    abc262_e\"){cin>>n>>m>>k;auto e=edges(m);cout<<even_boundary_station_markings(n,e,k);}\n\
    \    else if(key==\"abc378_f\"){cin>>n;auto p=root(edges(n-1));cout<<one_road_cubic_cycle_additions(p);}\n\
    \    else if(key==\"abc246_g\"){cin>>n;vector<uint32_t>prize(n);for(int j=1;j<n;++j)cin>>prize[j];auto\
    \ p=root(edges(n-1));cout<<adversarial_prize_erasure_tree_descent(p,prize);}\n\
    \    else if(key==\"lc2203\"){int s,t,d;cin>>n>>m>>s>>t>>d;vector<PurchasedRouteArc>e(m);for(auto&[a,b,w]:e)cin>>a>>b>>w;\n\
    \        auto z=shared_two_origin_road_subgraph(n,e,s,t,d);if(z)cout<<z->first;else\
    \ cout<<-1;}\n    else if(key==\"lc3494\"){cin>>n>>m;vector<uint32_t>skill(n),w(m);for(auto&x:skill)cin>>x;for(auto&x:w)cin>>x;cout<<no_wait_brewing_line_starts(skill,w).finish;}\n\
    \    else if(key==\"gcjfull\"){int test;cin>>test;for(int tt=1;tt<=test;++tt){cin>>n;auto\
    \ p=root(edges(n-1));auto plan=fewest_full_binary_tree_prunings(p);cout<<\"Case\
    \ #\"<<tt<<\": \"<<plan.removed<<\"\\n\";}}\n    else if(key==\"gcjpony\"){int\
    \ test;cin>>test;cout<<setprecision(16);for(int tt=1;tt<=test;++tt){cin>>n>>k;vector<RelayHorse>h(n);for(auto&[d,s]:h)cin>>d>>s;\n\
    \            vector<HorseRoad>roads;for(int i=0;i<n;++i)for(int j=0;j<n;++j){int64_t\
    \ w;cin>>w;if(w>=0)roads.push_back({i,j,uint32_t(w)});}\n            EnduranceLimitedRelayHorses\
    \ index(h,roads);cout<<\"Case #\"<<tt<<\":\";for(auto[a,b]:edges(k))cout<<\" \"\
    <<*index.time(a,b);cout<<\"\\n\";}}\n    else return 1;\n}\n"
  code: "#include \"daily/algorithm/IsolatedStationRoadUpdates.hpp\"\n#include \"\
    daily/algorithm/MinimumRingJumpRoadCost.hpp\"\n#include \"daily/algorithm/ShortestParityVisitProfile.hpp\"\
    \n#include \"daily/algorithm/EvenBoundaryStationMarkings.hpp\"\n#include \"daily/algorithm/OneRoadCubicCycleAdditions.hpp\"\
    \n#include \"daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp\"\n#include\
    \ \"daily/algorithm/SharedTwoOriginRoadSubgraph.hpp\"\n#include \"daily/algorithm/NoWaitBrewingLineStarts.hpp\"\
    \n#include \"daily/algorithm/FewestFullBinaryTreePrunings.hpp\"\n#include \"daily/algorithm/EnduranceLimitedRelayHorses.hpp\"\
    \n#include <cassert>\n#include <iomanip>\n#include <iostream>\n#include <numeric>\n\
    #include <string>\nusing namespace std;using namespace eez::daily;using V=vector<int>;using\
    \ P=pair<int,int>;\nint main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int\
    \ n,m,k;\n    auto edges=[&](int count){vector<P> e(count);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}return\
    \ e;};\n    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V\
    \ p(n,-1),q{0};\n        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return\
    \ p;};\n    if(key==\"abc302_e\"){cin>>n>>m;IsolatedStationRoadUpdates z(n);while(m--){int\
    \ t,a;cin>>t>>a;--a;\n            if(t==1){int b;cin>>b;cout<<z.add(a,b-1)<<\"\
    \\n\";}else cout<<z.isolate(a)<<\"\\n\";}}\n    else if(key==\"abc210_e\"){uint32_t\
    \ size;cin>>size>>m;vector<pair<uint32_t,uint32_t>> opt(m);for(auto&[a,c]:opt)cin>>a>>c;auto\
    \ x=minimum_ring_jump_road_cost(size,opt);\n        if(x)cout<<x->cost;else cout<<-1;}\n\
    \    else if(key==\"abc244_f\"){cin>>n>>m;auto e=edges(m);auto v=shortest_parity_visit_profile(n,e);assert(*min_element(v.begin(),v.end())>=0);\n\
    \        cout<<accumulate(v.begin(),v.end(),int64_t(0));}\n    else if(key==\"\
    abc262_e\"){cin>>n>>m>>k;auto e=edges(m);cout<<even_boundary_station_markings(n,e,k);}\n\
    \    else if(key==\"abc378_f\"){cin>>n;auto p=root(edges(n-1));cout<<one_road_cubic_cycle_additions(p);}\n\
    \    else if(key==\"abc246_g\"){cin>>n;vector<uint32_t>prize(n);for(int j=1;j<n;++j)cin>>prize[j];auto\
    \ p=root(edges(n-1));cout<<adversarial_prize_erasure_tree_descent(p,prize);}\n\
    \    else if(key==\"lc2203\"){int s,t,d;cin>>n>>m>>s>>t>>d;vector<PurchasedRouteArc>e(m);for(auto&[a,b,w]:e)cin>>a>>b>>w;\n\
    \        auto z=shared_two_origin_road_subgraph(n,e,s,t,d);if(z)cout<<z->first;else\
    \ cout<<-1;}\n    else if(key==\"lc3494\"){cin>>n>>m;vector<uint32_t>skill(n),w(m);for(auto&x:skill)cin>>x;for(auto&x:w)cin>>x;cout<<no_wait_brewing_line_starts(skill,w).finish;}\n\
    \    else if(key==\"gcjfull\"){int test;cin>>test;for(int tt=1;tt<=test;++tt){cin>>n;auto\
    \ p=root(edges(n-1));auto plan=fewest_full_binary_tree_prunings(p);cout<<\"Case\
    \ #\"<<tt<<\": \"<<plan.removed<<\"\\n\";}}\n    else if(key==\"gcjpony\"){int\
    \ test;cin>>test;cout<<setprecision(16);for(int tt=1;tt<=test;++tt){cin>>n>>k;vector<RelayHorse>h(n);for(auto&[d,s]:h)cin>>d>>s;\n\
    \            vector<HorseRoad>roads;for(int i=0;i<n;++i)for(int j=0;j<n;++j){int64_t\
    \ w;cin>>w;if(w>=0)roads.push_back({i,j,uint32_t(w)});}\n            EnduranceLimitedRelayHorses\
    \ index(h,roads);cout<<\"Case #\"<<tt<<\":\";for(auto[a,b]:edges(k))cout<<\" \"\
    <<*index.time(a,b);cout<<\"\\n\";}}\n    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/IsolatedStationRoadUpdates.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/MinimumRingJumpRoadCost.hpp
  - daily/algorithm/ShortestParityVisitProfile.hpp
  - daily/algorithm/EvenBoundaryStationMarkings.hpp
  - daily/algorithm/OneRoadCubicCycleAdditions.hpp
  - daily/algorithm/AdversarialPrizeErasureTreeDescent.hpp
  - daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
  - daily/algorithm/NoWaitBrewingLineStarts.hpp
  - daily/algorithm/FewestFullBinaryTreePrunings.hpp
  - daily/algorithm/EnduranceLimitedRelayHorses.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_19.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_19.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_19.cpp
- /library/tests/sequence_transport/official2_19.cpp.html
title: tests/sequence_transport/official2_19.cpp
---

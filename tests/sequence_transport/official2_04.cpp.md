---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingBarterChain.hpp
    title: "\u4EA4\u4E92\u306E\u8D08\u7B54\u3067\u4FA1\u5024\u5DEE\u6761\u4EF6\u3092\
      \u4FDD\u3061\u7D42\u7AEF\u306E\u54C1\u306B\u3064\u306A\u3052\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CyclicPreferredServer.hpp
    title: "\u9806\u7E70\u308A\u306B\u6307\u540D\u3055\u308C\u308B\u30B5\u30FC\u30D0\
      \u30FC\u304C\u6E80\u54E1\u306A\u3089\u4F9D\u983C\u3092\u7834\u68C4\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DailyOpenRoadMigration.hpp
    title: "\u6BCE\u65E5\u4E00\u672C\u958B\u304F\u533A\u9593\u3092\u4F7F\u3044\u5404\
      \u65C5\u884C\u8005\u304C\u5230\u7740\u3059\u308B\u6700\u521D\u306E\u65E5"
  - icon: ':warning:'
    path: daily/algorithm/JointWalkRadioCost.hpp
    title: "\u4E8C\u4EBA\u304C\u6240\u5B9A\u30EB\u30FC\u30C8\u4E0A\u3067\u5F85\u3061\
      \u5408\u308F\u305B\u306A\u304C\u3089\u901A\u4FE1\u8CBB\u3092\u6700\u5C0F\u306B\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RouteOrderedTrade.hpp
    title: "\u524D\u5411\u304D\u8857\u9053\u3067\u79FB\u52D5\u524D\u5F8C\u306B\u4E00\
      \u5EA6\u305A\u3064\u53D6\u5F15\u3059\u308B\u3068\u304D\u306E\u6700\u5927\u5DEE\
      \u76CA"
  - icon: ':warning:'
    path: daily/algorithm/SimultaneousMeetingNews.hpp
    title: "\u540C\u6642\u523B\u306E\u9762\u4F1A\u3092\u4F1D\u3063\u3066\u77E5\u3089\
      \u305B\u304C\u5C4A\u304F\u6700\u521D\u306E\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/SingleModeSwitchTrip.hpp
    title: "\u9014\u4E2D\u3067\u4E00\u5EA6\u3060\u3051\u8ECA\u304B\u3089\u5217\u8ECA\
      \u3078\u4E57\u308A\u63DB\u3048\u308B\u6700\u5C11\u6599\u91D1"
  - icon: ':warning:'
    path: daily/algorithm/StackWashableArrivalPrefix.hpp
    title: "\u98DF\u5668\u3092\u4EEE\u7F6E\u304D\u3057\u3066\u756A\u53F7\u9806\u306B\
      \u56DE\u53CE\u3067\u304D\u308B\u6700\u9577\u5230\u7740\u5217"
  - icon: ':warning:'
    path: daily/algorithm/UniformForkClosure.hpp
    title: "\u7121\u4F5C\u70BA\u5206\u5C90\u3067\u901A\u308B\u4E00\u8FBA\u3092\u9589\
      \u9396\u3057\u3066\u6700\u5C11\u671F\u5F85\u5230\u7740\u624B\u6570\u306B\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/WheelLastProfitableTurn.hpp
    title: "\u5F85\u3061\u5BA2\u3092\u8F09\u305B\u308B\u89B3\u89A7\u8ECA\u306E\u5229\
      \u76CA\u304C\u6700\u5927\u306B\u306A\u308B\u904B\u8EE2\u56DE\u6570"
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
  bundledCode: "#line 2 \"daily/algorithm/SimultaneousMeetingNews.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousMeetingNews.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SimultaneousMeetingNews.hpp\"\
    \n#include <optional>\n#include <queue>\n\nnamespace eez::daily {\nstruct NewsMeeting{int\
    \ a,b;std::uint64_t time;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ meeting_news(int n,std::span<const NewsMeeting>events,std::span<const int>initial){\n\
    \    using namespace transport_detail;check(n>=0);std::vector<NewsMeeting> e(events.begin(),events.end());size(e.size());\n\
    \    for(auto w:e)check(w.a>=0&&w.a<n&&w.b>=0&&w.b<n);\n    std::sort(e.begin(),e.end(),[](auto\
    \ a,auto b){return a.time<b.time;});\n    std::vector<std::optional<U>>d(n);for(int\
    \ u:initial){check(u>=0&&u<n);d[u]=0;}\n    std::vector<std::vector<int>>g(n);std::vector<int>stamp(n,-1);\n\
    \    for(int l=0,r=0;l<int(e.size());l=r){while(r<int(e.size())&&e[r].time==e[l].time)++r;\n\
    \        std::vector<int>touched;for(int i=l;i<r;++i){auto [u,v,time]=e[i];(void)time;\n\
    \            for(int x:{u,v})if(stamp[x]!=l){stamp[x]=l;touched.push_back(x);}\n\
    \            g[u].push_back(v);g[v].push_back(u);}\n        std::queue<int>q;for(int\
    \ u:touched)if(d[u])q.push(u);\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v:g[u])if(!d[v]){d[v]=e[l].time;q.push(v);}}\n        for(int u:touched)g[u].clear();}\n\
    \    return d;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SingleModeSwitchTrip.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleModeSwitchTrip.hpp.html\n\
    #line 5 \"daily/algorithm/SingleModeSwitchTrip.hpp\"\n#include <utility>\n\nnamespace\
    \ eez::daily {\ninline std::pair<std::uint64_t,int> single_switch_trip(const std::vector<std::vector<std::uint32_t>>&d,std::uint32_t\
    \ a,std::uint32_t b,std::uint32_t c,int s,int t){\n    using namespace transport_detail;int\
    \ n=size(d.size());check(s>=0&&s<n&&t>=0&&t<n);for(auto& row:d)check(row.size()==d.size());\n\
    \    constexpr U hi=std::numeric_limits<U>::max();auto shortest=[&](int start,bool\
    \ rev){\n        std::vector<std::optional<U>>p(n);std::vector<bool>done(n);p[start]=0;\n\
    \        for(int it=0;it<n;++it){int u=-1;for(int j=0;j<n;++j)if(p[j]&&!done[j]&&(u<0||*p[j]<*p[u]))u=j;\n\
    \            if(u<0)break;\n            done[u]=true;\n            for(int v=0;v<n;++v){U\
    \ w=rev?U(d[v][u])*b+c:U(d[u][v])*a;\n                if(*p[u]<=hi-w){U x=*p[u]+w;if(!p[v]||x<*p[v])p[v]=x;}}}return\
    \ p;};\n    auto p=shortest(s,false),q=shortest(t,true);int at=-1;U val=0;for(int\
    \ i=0;i<n;++i)if(p[i]&&q[i]&&*p[i]<=hi-*q[i]){\n        U x=*p[i]+*q[i];if(at<0||x<val){at=i;val=x;}}\n\
    \    if(at<0)throw std::overflow_error(\"switch trip total fare\");\n    return\
    \ {val,at};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UniformForkClosure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformForkClosure.hpp.html\n\
    #line 5 \"daily/algorithm/UniformForkClosure.hpp\"\n\nnamespace eez::daily {\n\
    inline std::pair<long double,int> uniform_fork_closure(int n,std::span<const std::pair<int,int>>arcs,int\
    \ start){\n    using namespace transport_detail;check(start>=0&&start<n);int m=size(arcs.size());std::vector<std::vector<int>>g(n);\n\
    \    for(int i=0;i<m;++i){auto [u,v]=arcs[i];check(u>=0&&u<v&&v<n);g[u].push_back(i);}\n\
    \    std::vector<long double> e(n),p(n);for(int u=n-2;u>=0;--u){check(!g[u].empty());long\
    \ double sum=0;\n        for(int id:g[u])sum+=e[arcs[id].second];\n        e[u]=1+sum/g[u].size();}\n\
    \    p[start]=1;std::pair<long double,int>res{e[start],-1};\n    for(int u=start;u<n-1;++u){long\
    \ double share=p[u]/g[u].size();int worst=g[u].front();for(int id:g[u]){\n   \
    \         int v=arcs[id].second;p[v]+=share;if(e[v]>e[arcs[worst].second])worst=id;}\n\
    \        if(g[u].size()>1){long double delta=(e[arcs[worst].second]-(e[u]-1))/(g[u].size()-1);\n\
    \            long double val=e[start]-p[u]*delta;if(val<res.first)res={val,worst};}}\n\
    \    return res;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RouteOrderedTrade.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RouteOrderedTrade.hpp.html\n\
    #line 5 \"daily/algorithm/RouteOrderedTrade.hpp\"\n#include <tuple>\n#line 7 \"\
    daily/algorithm/RouteOrderedTrade.hpp\"\n\nnamespace eez::daily {\ninline std::optional<std::tuple<std::int64_t,int,int>>\
    \ route_ordered_trade(std::span<const std::int32_t> prices,std::span<const std::pair<int,int>>\
    \ roads){\n    using namespace transport_detail;int n=size(prices.size());std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<v&&v<n);g[u].push_back(v);}\n    std::vector<int>buy(n,-1);using\
    \ A=std::tuple<std::int64_t,int,int>;std::optional<A>ans;\n    auto better=[&](int\
    \ u,int v){return v<0||std::pair{prices[u],u}<std::pair{prices[v],v};};\n    for(int\
    \ u=0;u<n;++u){int b=buy[u];if(b>=0){A cur{std::int64_t(prices[u])-prices[b],-b,-u};if(!ans||cur>*ans)ans=cur;}\n\
    \        if(better(u,b))b=u;\n        for(int v:g[u])if(better(b,buy[v]))buy[v]=b;}\n\
    \    if(ans){std::get<1>(*ans)=-std::get<1>(*ans);std::get<2>(*ans)=-std::get<2>(*ans);}return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicPreferredServer.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPreferredServer.hpp.html\n\
    #line 4 \"daily/algorithm/CyclicPreferredServer.hpp\"\n#include <set>\n#line 6\
    \ \"daily/algorithm/CyclicPreferredServer.hpp\"\n#include <functional>\n#line\
    \ 8 \"daily/algorithm/CyclicPreferredServer.hpp\"\n\nnamespace eez::daily {\n\
    struct CyclicDispatch{std::vector<int> assignment,counts;};\ninline CyclicDispatch\
    \ cyclic_preferred_servers(int k,std::span<const std::uint64_t>a,std::span<const\
    \ std::uint64_t>b){\n    using namespace transport_detail;check(k>0&&a.size()==b.size()&&std::is_sorted(a.begin(),a.end()));int\
    \ n=size(a.size());\n    std::set<int> idle;for(int i=0;i<k;++i)idle.insert(idle.end(),i);\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;CyclicDispatch\
    \ ans{std::vector<int>(n,-1),std::vector<int>(k)};\n    for(int i=0;i<n;++i){while(!q.empty()&&q.top().first<=a[i]){idle.insert(q.top().second);q.pop();}if(idle.empty())continue;\n\
    \        auto it=idle.lower_bound(i%k);if(it==idle.end())it=idle.begin();int v=*it;idle.erase(it);\n\
    \        ++ans.counts[v];ans.assignment[i]=v;q.emplace(add(a[i],b[i]),v);}\n \
    \   return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WheelLastProfitableTurn.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WheelLastProfitableTurn.hpp.html\n\
    #line 5 \"daily/algorithm/WheelLastProfitableTurn.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,std::uint64_t> best_wheel_turn(std::span<const\
    \ std::uint32_t> a,std::uint32_t capacity,std::uint32_t fare,std::uint32_t cost){\n\
    \    using namespace transport_detail;check(capacity>0);size(a.size());using I=std::int64_t;using\
    \ P=std::pair<I,U>;\n    // If a full turn never pays then no nonempty prefix\
    \ can beat not starting.\n    if(U(capacity)*fare<=cost)return {0,0};\n    constexpr\
    \ U hi=U(std::numeric_limits<I>::max());I profit=0;U waiting=0,turn=0;P best{0,0};\n\
    \    auto run=[&](U boarded,U times){if(!times)return;U take=boarded*fare;\n \
    \       if(take>=cost){U x=take-cost;U room=hi-U(profit);if(x&&times>room/x)throw\
    \ std::overflow_error(\"wheel profit overflow\");\n            U gain=x*times;\n\
    \            if(profit<0&&gain>hi){U lost=U(0)-U(profit);profit=I(gain-lost);}else\
    \ profit+=I(gain);\n        }else{I loss=I(cost-take);if(times>hi/U(loss)||profit<std::numeric_limits<I>::min()+I(times*loss))throw\
    \ std::overflow_error(\"wheel profit underflow\");profit-=I(times*loss);}\n  \
    \      turn+=times;if(profit>best.first)best={profit,turn};};\n    for(auto x:a){waiting+=x;U\
    \ riders=std::min<U>(capacity,waiting);waiting-=riders;run(riders,1);}\n    run(capacity,waiting/capacity);if(waiting%capacity)run(waiting%capacity,1);return\
    \ best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StackWashableArrivalPrefix.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StackWashableArrivalPrefix.hpp.html\n\
    #line 5 \"daily/algorithm/StackWashableArrivalPrefix.hpp\"\n\nnamespace eez::daily\
    \ {\ninline int stack_washable_prefix(std::span<const std::int64_t>a){\n    using\
    \ namespace transport_detail;int n=size(a.size());std::vector<std::int64_t> sorted(a.begin(),a.end());std::sort(sorted.begin(),sorted.end());\n\
    \    check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());std::vector<std::int64_t>bottom;\n\
    \    std::vector<std::vector<std::int64_t>> piles;std::optional<std::int64_t>\
    \ washed;\n    for(int i=0;i<n;++i){auto x=a[i];if(washed&&x<*washed)return i;\n\
    \        auto it=std::lower_bound(bottom.begin(),bottom.end(),x);std::size_t j=std::size_t(it-bottom.begin());\n\
    \        if(j==bottom.size()){bottom.push_back(x);piles.emplace_back();}\n   \
    \     auto& p=piles[j];while(!p.empty()&&p.back()<x){washed=p.back();p.pop_back();}p.push_back(x);\n\
    \    }return n;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DailyOpenRoadMigration.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyOpenRoadMigration.hpp.html\n\
    #line 5 \"daily/algorithm/DailyOpenRoadMigration.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> daily_open_road_arrivals(std::span<const std::pair<std::int64_t,std::int64_t>>\
    \ intervals,\n        std::span<const std::pair<std::int64_t,std::int64_t>> journeys){\n\
    \    using namespace transport_detail;int days=size(intervals.size());for(auto\
    \ [l,r]:intervals)check(l<=r);\n    std::vector<int>out;out.reserve(journeys.size());for(auto\
    \ [x,t]:journeys){\n        int day=x==t?0:-1;for(int j=0;j<days&&day==-1;++j){auto\
    \ [l,r]=intervals[j];if(l<=x&&x<=r){\n            x=std::clamp(t,l,r);if(x==t)day=j+1;}}out.push_back(day);}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AlternatingBarterChain.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingBarterChain.hpp.html\n\
    #line 7 \"daily/algorithm/AlternatingBarterChain.hpp\"\n#include <array>\n\nnamespace\
    \ eez::daily {\nstruct BarterValue{std::uint32_t left,right;};\ninline std::pair<std::vector<int>,std::vector<int>>\
    \ alternating_barter_chains(std::span<const BarterValue> l,std::span<const BarterValue>\
    \ r,std::uint32_t gap){\n    using namespace transport_detail;int n=size(l.size()),m=size(r.size());check(n<=std::numeric_limits<int>::max()-m);\n\
    \    std::array<std::set<std::pair<std::uint32_t,int>>,2> free;\n    std::array<std::span<const\
    \ BarterValue>,2> goods{l,r};std::array<std::vector<int>,2>d{std::vector<int>(n,-1),std::vector<int>(m,-1)};\n\
    \    std::queue<std::pair<int,int>>q;for(int s=0;s<2;++s)for(int i=0;i<int(goods[s].size());++i){\n\
    \        auto p=goods[s][i];auto v=s?p.left:p.right;if(!v){d[s][i]=1;q.emplace(s,i);}else\
    \ free[s].emplace(v,i);}\n    while(!q.empty()){auto [s,i]=q.front();q.pop();auto\
    \ p=goods[s][i];auto upper=s?p.right:p.left;auto& bag=free[1-s];\n        auto\
    \ it=bag.lower_bound({upper>gap?upper-gap:0,-1});\n        while(it!=bag.end()&&it->first<=upper){int\
    \ j=it->second;it=bag.erase(it);d[1-s][j]=d[s][i]+1;q.emplace(1-s,j);}}\n    return\
    \ {std::move(d[0]),std::move(d[1])};\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/JointWalkRadioCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/JointWalkRadioCost.hpp.html\n\
    #line 6 \"daily/algorithm/JointWalkRadioCost.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint64_t joint_walk_radio_cost(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ a,std::span<const std::pair<std::int32_t,std::int32_t>> b){\n    using namespace\
    \ transport_detail;check(!a.empty()&&!b.empty());if(a.size()<b.size())std::swap(a,b);constexpr\
    \ U hi=std::numeric_limits<U>::max();\n    std::vector<std::optional<U>> d(b.size());for(std::size_t\
    \ i=0;i<a.size();++i){std::optional<U> diag;\n        for(std::size_t j=0;j<b.size();++j){auto\
    \ above=d[j];if(i==0&&j==0)d[j]=0;else {\n            auto prev=above;auto take=[&](std::optional<U>\
    \ x){if(x&&(!prev||*x<*prev))prev=x;};take(diag);if(j)take(d[j-1]);d[j].reset();\n\
    \            auto sq=[](std::int32_t x,std::int32_t y){auto e=std::int64_t(x)-y;U\
    \ abs=U(e<0?-e:e);return abs*abs;};\n            U x=sq(a[i].first,b[j].first),y=sq(a[i].second,b[j].second);\n\
    \            if(prev&&x<=hi-y&&*prev<=hi-x-y)d[j]=*prev+x+y;}\n            diag=above;}}\n\
    \    if(!d.back())throw std::overflow_error(\"joint walk cost\");\n    return\
    \ *d.back();\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_04.cpp\"\
    \n#include <iostream>\n#include <iomanip>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;string mode=argv[1];int n;cin>>n;\n    if(mode==\"abc325_e\"){uint32_t a,b,c;cin>>a>>b>>c;vector<vector<uint32_t>>d(n,vector<uint32_t>(n));for(auto&\
    \ row:d)for(auto& x:row)cin>>x;cout<<single_switch_trip(d,a,b,c,0,n-1).first<<\"\
    \\n\";}\n    else if(mode==\"abc144_f\"){int m;cin>>m;vector<pair<int,int>>e(m);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cout<<setprecision(18)<<uniform_fork_closure(n,e,0).first<<\"\
    \\n\";}\n    else if(mode==\"abc188_e\"){int m;cin>>m;vector<int32_t>v(n);for(auto&x:v)cin>>x;vector<pair<int,int>>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}cout<<get<0>(route_ordered_trade(v,e).value())<<\"\
    \\n\";}\n    else if(mode==\"abc024_c\"){int days,k;cin>>days>>k;using P=pair<int64_t,int64_t>;vector<P>e(days),q(k);for(auto&[u,v]:e)cin>>u>>v;for(auto&[u,v]:q)cin>>u>>v;for(int\
    \ x:daily_open_road_arrivals(e,q))cout<<x<<\"\\n\";}\n    else if(mode==\"usaco_dishes\"\
    ){vector<int64_t>a(n);for(auto&x:a)cin>>x;cout<<stack_washable_prefix(a)<<\"\\\
    n\";}\n    else if(mode==\"usaco_piepie\"){uint32_t d;cin>>d;vector<BarterValue>a(n),b(n);for(auto&x:a)cin>>x.left>>x.right;for(auto&x:b)cin>>x.left>>x.right;for(int\
    \ x:alternating_barter_chains(a,b,d).first)cout<<x<<\"\\n\";}\n    else if(mode==\"\
    usaco_radio\"){int m;cin>>m;using P=pair<int32_t,int32_t>;vector<P>a(1),b(1);cin>>a[0].first>>a[0].second>>b[0].first>>b[0].second;\n\
    \        auto road=[&](auto& p){string z;cin>>z;for(char c:z){auto [x,y]=p.back();p.emplace_back(x+(c=='E')-(c=='W'),y+(c=='N')-(c=='S'));}};road(a);road(b);cout<<joint_walk_radio_cost(a,b)<<\"\
    \\n\";}\n    else return 1;\n}\n"
  code: "#include \"daily/algorithm/SimultaneousMeetingNews.hpp\"\n#include \"daily/algorithm/SingleModeSwitchTrip.hpp\"\
    \n#include \"daily/algorithm/UniformForkClosure.hpp\"\n#include \"daily/algorithm/RouteOrderedTrade.hpp\"\
    \n#include \"daily/algorithm/CyclicPreferredServer.hpp\"\n#include \"daily/algorithm/WheelLastProfitableTurn.hpp\"\
    \n#include \"daily/algorithm/StackWashableArrivalPrefix.hpp\"\n#include \"daily/algorithm/DailyOpenRoadMigration.hpp\"\
    \n#include \"daily/algorithm/AlternatingBarterChain.hpp\"\n#include \"daily/algorithm/JointWalkRadioCost.hpp\"\
    \n#include <iostream>\n#include <iomanip>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 1;string mode=argv[1];int n;cin>>n;\n    if(mode==\"abc325_e\"){uint32_t a,b,c;cin>>a>>b>>c;vector<vector<uint32_t>>d(n,vector<uint32_t>(n));for(auto&\
    \ row:d)for(auto& x:row)cin>>x;cout<<single_switch_trip(d,a,b,c,0,n-1).first<<\"\
    \\n\";}\n    else if(mode==\"abc144_f\"){int m;cin>>m;vector<pair<int,int>>e(m);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cout<<setprecision(18)<<uniform_fork_closure(n,e,0).first<<\"\
    \\n\";}\n    else if(mode==\"abc188_e\"){int m;cin>>m;vector<int32_t>v(n);for(auto&x:v)cin>>x;vector<pair<int,int>>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}cout<<get<0>(route_ordered_trade(v,e).value())<<\"\
    \\n\";}\n    else if(mode==\"abc024_c\"){int days,k;cin>>days>>k;using P=pair<int64_t,int64_t>;vector<P>e(days),q(k);for(auto&[u,v]:e)cin>>u>>v;for(auto&[u,v]:q)cin>>u>>v;for(int\
    \ x:daily_open_road_arrivals(e,q))cout<<x<<\"\\n\";}\n    else if(mode==\"usaco_dishes\"\
    ){vector<int64_t>a(n);for(auto&x:a)cin>>x;cout<<stack_washable_prefix(a)<<\"\\\
    n\";}\n    else if(mode==\"usaco_piepie\"){uint32_t d;cin>>d;vector<BarterValue>a(n),b(n);for(auto&x:a)cin>>x.left>>x.right;for(auto&x:b)cin>>x.left>>x.right;for(int\
    \ x:alternating_barter_chains(a,b,d).first)cout<<x<<\"\\n\";}\n    else if(mode==\"\
    usaco_radio\"){int m;cin>>m;using P=pair<int32_t,int32_t>;vector<P>a(1),b(1);cin>>a[0].first>>a[0].second>>b[0].first>>b[0].second;\n\
    \        auto road=[&](auto& p){string z;cin>>z;for(char c:z){auto [x,y]=p.back();p.emplace_back(x+(c=='E')-(c=='W'),y+(c=='N')-(c=='S'));}};road(a);road(b);cout<<joint_walk_radio_cost(a,b)<<\"\
    \\n\";}\n    else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/SimultaneousMeetingNews.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/SingleModeSwitchTrip.hpp
  - daily/algorithm/UniformForkClosure.hpp
  - daily/algorithm/RouteOrderedTrade.hpp
  - daily/algorithm/CyclicPreferredServer.hpp
  - daily/algorithm/WheelLastProfitableTurn.hpp
  - daily/algorithm/StackWashableArrivalPrefix.hpp
  - daily/algorithm/DailyOpenRoadMigration.hpp
  - daily/algorithm/AlternatingBarterChain.hpp
  - daily/algorithm/JointWalkRadioCost.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_04.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_04.cpp
- /library/tests/sequence_transport/official2_04.cpp.html
title: tests/sequence_transport/official2_04.cpp
---

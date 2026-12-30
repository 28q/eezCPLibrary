---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BatchDumpSiding.hpp
    title: "\u30B9\u30BF\u30C3\u30AF\u3078\u306E\u633F\u5165\u30FB\u5168\u8981\u7D20\
      \u4E00\u62EC\u524A\u9664\u306B\u3088\u308B\u6307\u5B9A\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/BridgeTorchCrossing.hpp
    title: "\u6700\u5927\u4E8C\u8981\u7D20\u306E\u540C\u6642\u79FB\u9001\u3068\u5171\
      \u901A\u5E30\u9084\u8CC7\u6E90\u306B\u3088\u308B\u6700\u77ED\u5168\u79FB\u9001\
      \u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/CircularBeltDispatch.hpp
    title: "\u5FAA\u74B0\u5217\u306E\u56DE\u8EE2\u3068\u524A\u9664\u306B\u3088\u308B\
      \u6307\u5B9A\u9806\u5217\u306E\u53D6\u5F97"
  - icon: ':warning:'
    path: daily/algorithm/DoubleStackRailYard.hpp
    title: "\u4E8C\u672C\u306E\u4E26\u5217\u30B9\u30BF\u30C3\u30AF\u306B\u3088\u308B\
      \u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/LoadedDequeDispatch.hpp
    title: "Deque \u306E\u4E21\u7AEF\u524A\u9664\u306B\u3088\u308B\u6307\u5B9A\u9806\
      \u5217\u306E\u53D6\u5F97"
  - icon: ':warning:'
    path: daily/algorithm/OrderedPortDelivery.hpp
    title: "\u9806\u5E8F\u56FA\u5B9A\u8981\u7D20\u306E\u5BB9\u91CF\u30FB\u8DDD\u96E2\
      \u5236\u7D04\u4ED8\u304D\u6700\u5C0F\u79FB\u52D5\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ParallelFifoYard.hpp
    title: "\u8907\u6570FIFO\u30AD\u30E5\u30FC\u306B\u3088\u308B\u9806\u5217\u5909\
      \u63DB"
  - icon: ':warning:'
    path: daily/algorithm/StreamingDequeDispatch.hpp
    title: "Deque \u306E\u7247\u7AEF\u633F\u5165\u30FB\u4E21\u7AEF\u524A\u9664\u306B\
      \u3088\u308B\u6307\u5B9A\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/TimedFerryConvoys.hpp
    title: "\u5230\u7740\u6642\u523B\u4ED8\u304DFIFO\u5217\u306E\u5BB9\u91CF\u5236\
      \u9650\u4ED8\u304D\u5F80\u5FA9\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0"
  - icon: ':warning:'
    path: daily/algorithm/TwoLaneFerryLoading.hpp
    title: "\u4E8C\u5BB9\u91CF\u306E\u9806\u5E8F\u56FA\u5B9A\u63A5\u982D\u8F9E\u5272\
      \u5F53\u306E\u6700\u5927\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/YardRanks.hpp
    title: daily/algorithm/detail/YardRanks.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BatchDumpSiding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchDumpSiding.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BatchDumpSiding.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Load a consecutive nonempty\
    \ block then empty the entire LIFO siding, with no interleaving.\ninline std::optional<std::vector<int>>\
    \ batch_dump_siding(std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    const auto n=static_cast<std::size_t>(transport_detail::size(p.size()));const\
    \ auto inf=n+1;\n    std::vector<std::size_t> best(n+1,inf),link(n+1),match(n+1);best[0]=0;\n\
    \    for(std::size_t j=1;j<=n;++j){\n        for(std::size_t i=0;i<n;++i)\n  \
    \          match[i]=(p[i]==q[j-1])?1+match[i+1]:0;\n        for(std::size_t i=0;i<j;++i)if(match[i]>=j-i\
    \ && best[i]<best[j]-1){\n            best[j]=best[i]+1;link[j]=i;\n        }\n\
    \    }\n    if(best[n]==inf)return std::nullopt;\n    std::vector<int> ends;for(auto\
    \ j=n;j>0;j=link[j])ends.push_back(static_cast<int>(j));\n    std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\n}\n#line 2 \"daily/algorithm/BridgeTorchCrossing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BridgeTorchCrossing.hpp.html\n\
    #line 4 \"daily/algorithm/BridgeTorchCrossing.hpp\"\n#include <utility>\nnamespace\
    \ eez::daily {\nstruct BridgeTorchPlan {std::uint64_t time=0;std::vector<std::pair<int,int>>\
    \ crossings;};\n// At most two cross with the torch; the crossing takes the slower\
    \ person's time.\ninline BridgeTorchPlan bridge_torch_crossing(std::span<const\
    \ std::uint32_t> times){\n    using U=std::uint64_t;int n=transport_detail::size(times.size());\n\
    \    std::vector<std::pair<U,int>> a;for(int i=0;i<n;++i)a.emplace_back(times[i],i);std::sort(a.begin(),a.end());\n\
    \    BridgeTorchPlan ans;auto cross=[&](int x,int y){ans.time+=std::max(a[x].first,a[y].first);ans.crossings.emplace_back(a[x].second,a[y].second);};\n\
    \    while(n>=4){\n        int c=n-2,d=n-1;\n        if(2*a[1].first<=a[0].first+a[c].first){cross(0,1);cross(0,0);cross(c,d);cross(1,1);}\n\
    \        else {cross(0,d);cross(0,0);cross(0,c);cross(0,0);}\n        n-=2;\n\
    \    }\n    if(n==3){cross(0,2);cross(0,0);cross(0,1);}\n    if(n==2)cross(0,1);\n\
    \    if(n==1)cross(0,0);\n    return ans;\n}\n}\n#line 2 \"daily/algorithm/CircularBeltDispatch.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBeltDispatch.hpp.html\n\
    #line 2 \"daily/algorithm/detail/YardRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html\n\
    #line 4 \"daily/algorithm/detail/YardRanks.hpp\"\n#include <map>\n#line 6 \"daily/algorithm/detail/YardRanks.hpp\"\
    \nnamespace eez::daily::transport_detail {\ninline std::optional<std::vector<int>>\
    \ ranks(std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    int n=size(q.size());std::map<int,int> pos;\n    for(int\
    \ i=0;i<n;++i) check(pos.emplace(q[i],i).second);\n    std::vector<int> a(n);std::vector<char>\
    \ seen(n);\n    for(int i=0;i<n;++i){auto it=pos.find(p[i]);if(it==pos.end())return\
    \ std::nullopt;\n        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}\n \
    \   return a;\n}\n}\n#line 4 \"daily/algorithm/CircularBeltDispatch.hpp\"\nnamespace\
    \ eez::daily {\nstruct CircularBeltPlan {std::uint64_t rotations=0;std::vector<int>\
    \ turns;};\n// A rotation advances the live front by one car in either direction;\
    \ pop only at the front.\ninline std::optional<CircularBeltPlan> circular_belt_dispatch(std::span<const\
    \ int> p,std::span<const int> q){\n    auto r=transport_detail::ranks(p,q);if(!r)return\
    \ std::nullopt;\n    const auto n=r->size();std::vector<int> bit(n+1),pos(n);\n\
    \    for(std::size_t i=1;i<=n;++i){bit[i]=int(i&-i);pos[(*r)[i-1]]=static_cast<int>(i-1);}\n\
    \    auto sum=[&](std::size_t i){int s=0;for(;i;i-=i&-i)s+=bit[i];return s;};\n\
    \    int f=0;CircularBeltPlan ans;\n    for(std::size_t j=0;j<n;++j){int k=sum(pos[j]);const\
    \ int live=static_cast<int>(n-j);\n        int cw=k-f;if(cw<0)cw+=live;int turn=cw<=live-cw?cw:cw-live;\n\
    \        ans.rotations+=static_cast<std::uint64_t>(turn>=0?turn:-turn);ans.turns.push_back(turn);\n\
    \        for(auto i=std::size_t(pos[j])+1;i<=n;i+=i&-i)--bit[i];\n        f=k==live-1?0:k;\n\
    \    }\n    return ans;\n}\n}\n#line 2 \"daily/algorithm/DoubleStackRailYard.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleStackRailYard.hpp.html\n\
    #line 4 \"daily/algorithm/DoubleStackRailYard.hpp\"\nnamespace eez::daily {\n\
    struct DoubleStackRailAction {int source,stack;bool push;};\ninline std::optional<std::vector<DoubleStackRailAction>>\
    \ double_stack_rail_yard(\n        std::span<const int> arrival,std::span<const\
    \ int> departure) {\n    auto r=transport_detail::ranks(arrival,departure);if(!r)return\
    \ std::nullopt;\n    const auto& a=*r;const int n=static_cast<int>(a.size());std::vector<int>\
    \ suffix(std::size_t(n)+1,n),color(n,-1);\n    std::vector<std::vector<int>> g(n);\n\
    \    for(int i=n;i--;)suffix[i]=std::min(a[i],suffix[i+1]);\n    for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)\n        if(suffix[j+1]<a[i] && a[i]<a[j]){g[i].push_back(j);g[j].push_back(i);}\n\
    \    for(int i=0;i<n;++i)if(color[i]==-1){\n        color[i]=0;std::vector<int>\
    \ q{i};for(std::size_t k=0;k<q.size();++k)for(int v:g[q[k]]){\n            if(color[v]<0){color[v]=1-color[q[k]];q.push_back(v);}\n\
    \            else if(color[v]==color[q[k]])return std::nullopt;\n        }\n \
    \   }\n    std::vector<int> st[2];std::vector<DoubleStackRailAction> ans;int need=0;\n\
    \    for(int i=0;i<n;++i){\n        int c=color[i];st[c].push_back(i);ans.push_back({i,c,true});\n\
    \        for(;;){\n            int h=-1;for(int s=0;s<2;++s)if(!st[s].empty()\
    \ && a[st[s].back()]==need){h=s;break;}\n            if(h<0)break;\n         \
    \   ans.push_back({st[h].back(),h,false});st[h].pop_back();++need;\n        }\n\
    \    }\n    if(need<n)return std::nullopt;\n    return ans;\n}\n}\n#line 2 \"\
    daily/algorithm/LoadedDequeDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LoadedDequeDispatch.hpp.html\n\
    #line 5 \"daily/algorithm/LoadedDequeDispatch.hpp\"\n#include <string>\nnamespace\
    \ eez::daily {\n// Initially all cars are parked. A car exits at either end; equal\
    \ labels allowed.\ninline std::optional<std::string> loaded_deque_dispatch(std::span<const\
    \ int> p,std::span<const int> q) {\n    if(p.size()!=q.size())return std::nullopt;\n\
    \    const int n=transport_detail::size(p.size());\n    // stage k, left removals\
    \ i: record one last move. Triangular storage.\n    std::vector<std::string> dir(std::size_t(n)+1);dir[0]=\"\
    *\";\n    for(int k=0;k<n;++k){\n        auto& next=dir[k+1];next.assign(std::size_t(k)+2,'?');bool\
    \ any=false;\n        for(int i=0;i<=k;++i)if(dir[k][i]!='?'){\n            if(p[i]==q[k]){next[i+1]='L';any=true;}\n\
    \            if(p[n-1-k+i]==q[k]){next[i]='R';any=true;}\n        }\n        if(!any)return\
    \ std::nullopt;\n    }\n    std::size_t i=dir[n].find_first_not_of('?');std::string\
    \ out(n,'?');\n    for(int k=n;k>0;--k){out[k-1]=dir[k][i];i-=out[k-1]=='L';}\n\
    \    return out;\n}\n}\n#line 2 \"daily/algorithm/OrderedPortDelivery.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPortDelivery.hpp.html\n\
    #line 5 \"daily/algorithm/OrderedPortDelivery.hpp\"\n#include <deque>\n#line 7\
    \ \"daily/algorithm/OrderedPortDelivery.hpp\"\nnamespace eez::daily {\nstruct\
    \ PortDeliveryPlan {std::int64_t legs;std::vector<int> ends;};\n// Load boxes\
    \ in input order; a trip visits their ports in that order then returns to storage.\n\
    inline std::optional<PortDeliveryPlan> ordered_port_delivery(std::span<const int>\
    \ ports,\n        std::span<const std::uint64_t> weights,int max_boxes,std::uint64_t\
    \ max_weight) {\n    using namespace transport_detail;using I=std::int64_t;\n\
    \    const int n=size(ports.size());check(weights.size()==ports.size() && max_boxes>=0);\n\
    \    std::vector<I> dp(std::size_t(n)+1);std::vector<int> par(dp.size());std::deque<std::pair<int,I>>\
    \ dq;\n    int left=0;I changes=0;U load=0;\n    for(int j=0;j<n;++j){U w=weights[j];if(w>max_weight\
    \ || !max_boxes)return std::nullopt;\n        while(left<j && (j-left>=max_boxes\
    \ || load>max_weight-w)){load-=weights[left++];}\n        load+=w;changes+=j>0\
    \ && ports[j-1]!=ports[j];\n        I val=dp[j]-changes;\n        while(!dq.empty()\
    \ && dq.back().second>=val)dq.pop_back();\n        dq.emplace_back(j,val);\n \
    \       while(dq.front().first<left)dq.pop_front();\n        dp[j+1]=dq.front().second+changes+2;par[j+1]=dq.front().first;\n\
    \    }\n    PortDeliveryPlan ans{dp[n],{}};for(int i=n;i;i=par[i])ans.ends.push_back(i);std::reverse(ans.ends.begin(),ans.ends.end());return\
    \ ans;\n}\n}\n#line 2 \"daily/algorithm/ParallelFifoYard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelFifoYard.hpp.html\n\
    #line 4 \"daily/algorithm/ParallelFifoYard.hpp\"\nnamespace eez::daily {\nstruct\
    \ FifoYardPlan {int lanes=0;std::vector<int> lane;};\ninline std::optional<FifoYardPlan>\
    \ parallel_fifo_yard(std::span<const int> arrival,\n        std::span<const int>\
    \ departure){\n    auto r=transport_detail::ranks(arrival,departure);if(!r)return\
    \ std::nullopt;\n    FifoYardPlan ans;std::map<int,int> tails;\n    for(int x:*r){auto\
    \ it=tails.lower_bound(x);int id;\n        if(it==tails.begin())id=ans.lanes++;\n\
    \        else {--it;id=it->second;tails.erase(it);}\n        tails.emplace(x,id);ans.lane.push_back(id);\n\
    \    }\n    return ans;\n}\n}\n#line 2 \"daily/algorithm/StreamingDequeDispatch.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingDequeDispatch.hpp.html\n\
    #line 6 \"daily/algorithm/StreamingDequeDispatch.hpp\"\nnamespace eez::daily {\n\
    // Arrivals only at the back; dispatch from either end (distinct labels).\ninline\
    \ std::optional<std::string> streaming_deque_dispatch(std::span<const int> p,std::span<const\
    \ int> q){\n    auto r=transport_detail::ranks(p,q);if(!r)return std::nullopt;\n\
    \    std::deque<int> line;std::size_t idx=0;std::string out;\n    std::vector<bool>\
    \ present(q.size());for(int k=0;k<static_cast<int>(q.size());++k){\n        while(!present[k]){int\
    \ x=(*r)[idx++];present[x]=true;line.push_back(x);out+='P';}\n        if(line.front()==k){line.pop_front();out+='L';}\n\
    \        else if(line.back()==k){line.pop_back();out+='R';}\n        else return\
    \ std::nullopt;\n    }\n    return out;\n}\n}\n#line 2 \"daily/algorithm/TimedFerryConvoys.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedFerryConvoys.hpp.html\n\
    #line 5 \"daily/algorithm/TimedFerryConvoys.hpp\"\nnamespace eez::daily {\nstruct\
    \ TimedFerryPlan {std::uint64_t finish=0;struct Trip {int end;std::uint64_t depart;};std::vector<Trip>\
    \ trips;};\n// All cars start at one bank; empty return; minimize last arrival\
    \ then number of trips.\ninline std::optional<TimedFerryPlan> timed_ferry_convoys(std::span<const\
    \ std::uint64_t> arrivals,\n        int capacity,std::uint64_t crossing){\n  \
    \  using namespace transport_detail;const int n=size(arrivals.size());check(capacity>=0);\n\
    \    check(std::is_sorted(arrivals.begin(),arrivals.end()));TimedFerryPlan ans;if(n==0)return\
    \ ans;if(!capacity)return std::nullopt;\n    int end=1+(n-1)%capacity;U ready=0;\n\
    \    for(;;){U depart=std::max(ready,arrivals[end-1]);ans.trips.push_back({end,depart});\n\
    \        ans.finish=add(depart,crossing);if(end==n)break;\n        ready=add(ans.finish,crossing);end+=capacity;\n\
    \    }\n    return ans;\n}\n}\n#line 2 \"daily/algorithm/TwoLaneFerryLoading.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLaneFerryLoading.hpp.html\n\
    #line 5 \"daily/algorithm/TwoLaneFerryLoading.hpp\"\nnamespace eez::daily {\n\
    // Maximize the loaded prefix; every car goes on exactly one of the independent\
    \ decks.\ninline std::string two_lane_ferry_loading(std::span<const int> cars,int\
    \ left,int right){\n    using namespace transport_detail;check(left>=0 && right>=0);size(cars.size());\n\
    \    for(int x:cars)check(x>0);\n    std::vector<std::string> row(1,std::string(std::size_t(left)+1,'?'));row[0][0]='*';\n\
    \    std::int64_t pref=0;\n    for(int w:cars){\n        const auto& prev=row.back();std::string\
    \ next(prev.size(),'?');bool any=false;\n        for(std::size_t l=0;l<prev.size();++l)if(prev[l]!='?'){\n\
    \            if(w<=left-int(l)){next[l+std::size_t(w)]='L';any=true;}\n      \
    \      if(pref-std::int64_t(l)+w<=right){next[l]='R';any=true;}\n        }\n \
    \       if(!any)break;\n        pref+=w;row.push_back(std::move(next));\n    }\n\
    \    const auto count=row.size()-1;std::string ans(count,'?');\n    auto l=row.back().find_first_not_of('?');\n\
    \    for(auto k=count;k>0;--k){ans[k-1]=row[k][l];if(ans[k-1]=='L')l-=cars[k-1];}\n\
    \    return ans;\n}\n}\n#line 11 \"tests/sequence_transport/batch02.cpp\"\n#include\
    \ <iostream>\n#include <queue>\n#include <set>\n#include <numeric>\n#include <random>\n\
    #include <cstdlib>\nusing namespace std;using namespace eez::daily;\nusing V=vector<int>;using\
    \ U=uint64_t;long long checks=0;\nvoid ck(bool x){++checks;if(!x)abort();}\nV\
    \ bits(int n,int mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;return a;}\n\
    void yards(int n){V p(n);iota(p.begin(),p.end(),0);\n    set<V> stacks,deques;\n\
    \    auto two=[&](auto&& self,int i,V a,V b,V out)->void{\n        if(int(out.size())==n){stacks.insert(out);return;}\n\
    \        if(i<n){a.push_back(i);self(self,i+1,a,b,out);a.pop_back();b.push_back(i);self(self,i+1,a,b,out);b.pop_back();}\n\
    \        if(!a.empty()){int x=a.back();out.push_back(x);a.pop_back();self(self,i,a,b,out);a.push_back(x);out.pop_back();}\n\
    \        if(!b.empty()){int x=b.back();out.push_back(x);b.pop_back();self(self,i,a,b,out);}\n\
    \    };two(two,0,{},{},{});\n    auto dq=[&](auto&& self,int i,deque<int> line,V\
    \ out)->void{\n        if(int(out.size())==n){deques.insert(out);return;}\n  \
    \      if(i<n){line.push_back(i);self(self,i+1,line,out);line.pop_back();}\n \
    \       if(!line.empty()){int x=line.front();line.pop_front();out.push_back(x);self(self,i,line,out);out.pop_back();line.push_front(x);\n\
    \            x=line.back();line.pop_back();out.push_back(x);self(self,i,line,out);}\n\
    \    };dq(dq,0,{},{});\n    V q=p;do{\n        auto a=double_stack_rail_yard(p,q);ck(bool(a)==bool(stacks.count(q)));if(a){V\
    \ out,s[2];int next=0;for(auto x:*a){\n            if(x.push){ck(x.source==next++);s[x.stack].push_back(x.source);}else{ck(!s[x.stack].empty()&&s[x.stack].back()==x.source);out.push_back(x.source);s[x.stack].pop_back();}\n\
    \        }ck(out==q);}\n        auto b=streaming_deque_dispatch(p,q);ck(bool(b)==bool(deques.count(q)));if(b){deque<int>\
    \ line;V out;int next=0;for(char c:*b){\n            if(c=='P')line.push_back(next++);else\
    \ if(c=='L'){out.push_back(line.front());line.pop_front();}else{out.push_back(line.back());line.pop_back();}\n\
    \        }ck(out==q);}\n        auto f=parallel_fifo_yard(p,q);int minimum=n;V\
    \ ranks(n),tail;for(int j=0;j<n;++j)ranks[q[j]]=j;\n        auto assign=[&](auto&&\
    \ self,int i)->void{if(i==n){minimum=min(minimum,int(tail.size()));return;}\n\
    \            for(int s=0;s<int(tail.size());++s)if(tail[s]<ranks[i]){int orig=tail[s];tail[s]=ranks[i];self(self,i+1);tail[s]=orig;}\n\
    \            if(int(tail.size())<minimum){tail.push_back(ranks[i]);self(self,i+1);tail.pop_back();}\n\
    \        };assign(assign,0);ck(f&&f->lanes==minimum);vector<deque<int>> lanes(minimum);\n\
    \        for(int j=0;j<n;++j)lanes[f->lane[j]].push_back(j);\n        for(int\
    \ u:q){auto& l=lanes[f->lane[u]];ck(l.front()==u);l.pop_front();}\n        auto\
    \ belt=circular_belt_dispatch(p,q);deque<int> beltq(p.begin(),p.end());U cost=0;\n\
    \        for(int j=0;j<n;++j){int at=int(find(beltq.begin(),beltq.end(),q[j])-beltq.begin()),m=int(beltq.size());cost+=min(at,m-at);\n\
    \            for(int k=0;k<abs(belt->turns[j]);++k)if(belt->turns[j]>0){beltq.push_back(beltq.front());beltq.pop_front();}\n\
    \                else{beltq.push_front(beltq.back());beltq.pop_back();}\n    \
    \        ck(beltq.front()==q[j]);beltq.pop_front();\n        }ck(belt->rotations==cost);\n\
    \    }while(next_permutation(q.begin(),q.end()));\n}\nvoid duplicate_yards(int\
    \ n){\n    for(int m=0;m<(1<<n);++m){auto p=bits(n,m);map<V,int>dumps;set<V>ends;\n\
    \        for(int cuts=0;cuts<(1<<max(0,n-1));++cuts){V out;int l=0,tr=0;for(int\
    \ i=0;i<n;++i)if(i+1==n||(cuts>>i&1)){++tr;for(int j=i;j>=l;--j)out.push_back(p[j]);l=i+1;}\n\
    \            auto [it,newone]=dumps.emplace(out,tr);if(!newone)it->second=min(it->second,tr);}\n\
    \        for(int cr=0;cr<(1<<n);++cr){int l=0,r=n;V out;for(int j=0;j<n;++j)out.push_back(cr>>j&1?p[l++]:p[--r]);ends.insert(out);}\n\
    \        for(int k=0;k<(1<<n);++k){auto q=bits(n,k);auto a=batch_dump_siding(p,q);ck(bool(a)==bool(dumps.count(q)));\n\
    \            if(a){ck(int(a->size())==dumps[q]);V sim=p;int first=0;for(auto e:*a){reverse(sim.begin()+first,sim.begin()+e);first=e;}ck(sim==q);}\n\
    \            auto b=loaded_deque_dispatch(p,q);ck(bool(b)==bool(ends.count(q)));if(b){V\
    \ out;int l=0,r=n;for(char c:*b)out.push_back(c=='L'?p[l++]:p[--r]);ck(out==q);}\n\
    \        }\n    }\n}\nvoid bridge(mt19937&r){for(int sample=0;sample<300;++sample){int\
    \ n=r()%9;vector<uint32_t>a(n);for(auto&x:a)x=r()%18;\n    auto sol=bridge_torch_crossing(a);if(!n){ck(sol.time==0&&sol.crossings.empty());continue;}\n\
    \    int levels=1<<n;V dist(2*levels,1000000);using S=pair<int,int>;priority_queue<S,vector<S>,greater<S>>pq;dist[0]=0;pq.push({0,0});\n\
    \    while(!pq.empty()){auto [t,s]=pq.top();pq.pop();if(t!=dist[s])continue;int\
    \ side=s/levels,mask=s%levels;\n        for(int u=0;u<n;++u)if((mask>>u&1)==side)for(int\
    \ v=u;v<n;++v)if((mask>>v&1)==side){\n            int next=(1-side)*levels+(mask^((1<<u)|(1<<v)));int\
    \ cost=t+int(max(a[u],a[v]));\n            if(cost<dist[next]){dist[next]=cost;pq.push({cost,next});}\n\
    \        }}ck(sol.time==U(dist.back()));int mask=0,side=0;U total=0;for(auto [u,v]:sol.crossings){ck((mask>>u&1)==side\
    \ && (mask>>v&1)==side);\n            total+=max(a[u],a[v]);mask^=(1<<u)|(1<<v);side^=1;}ck(total==sol.time\
    \ && mask==levels-1);\n}}\nvoid boxes(mt19937&r){\n    for(int rep=0;rep<4500;++rep){int\
    \ n=r()%10,cap=r()%7,L=r()%17,R=r()%14;U W=r()%15,t=r()%6;\n        vector<U>w(n),a(n);V\
    \ ports(n),cars(n);for(int i=0;i<n;++i){w[i]=r()%8;a[i]=(i?a[i-1]:0)+r()%8;ports[i]=int(r()%4);cars[i]=1+int(r()%6);}\n\
    \        int cost=100000;pair<U,int> best{1000000,100};for(int cuts=0;cuts<(1<<max(0,n-1));++cuts){\n\
    \            int s=0,legs=0,tr=0;U tm=0;bool okp=true,okf=true;\n            for(int\
    \ i=0;i<n;++i)if(i+1==n||(cuts>>i&1)){++tr;int sz=i-s+1;\n                okp&=sz<=cap\
    \ && accumulate(w.begin()+s,w.begin()+i+1,U(0))<=W;okf&=sz<=cap;\n           \
    \     legs+=2;for(int j=s+1;j<=i;++j)legs+=ports[j]!=ports[j-1];tm=max(a[i],(tr==1?0:tm+t))+t;s=i+1;}\n\
    \            if(okp)cost=min(cost,legs);\n            if(okf)best=min(best,make_pair(tm,tr));\n\
    \        }\n        auto del=ordered_port_delivery(ports,w,cap,W);ck(bool(del)==(cost<100000));if(del){\n\
    \            ck(del->legs==cost);int l=0,sum=0;for(int e:del->ends){ck(e>l &&\
    \ e-l<=cap && accumulate(w.begin()+l,w.begin()+e,U(0))<=W);\n                sum+=2;for(int\
    \ i=l+1;i<e;++i)sum+=ports[i]!=ports[i-1];l=e;}ck(l==n&&sum==cost);\n        }\n\
    \        auto fe=timed_ferry_convoys(a,cap,t);ck(bool(fe)==(best.first<1000000));\n\
    \        if(fe){ck(fe->finish==best.first&&int(fe->trips.size())==best.second);int\
    \ l=0;U ready=0;for(auto tr:fe->trips){ck(tr.end-l<=cap && tr.end>l && tr.depart>=max(ready,a[tr.end-1]));ready=tr.depart+2*t;l=tr.end;}ck(l==n);}\n\
    \        int maxn=0;for(int m=0;m<(1<<n);++m){int l=0,rr=0,j=0;for(;j<n;++j){if(m>>j&1)l+=cars[j];else\
    \ rr+=cars[j];if(l>L || rr>R)break;}maxn=max(maxn,j);}\n        auto plan=two_lane_ferry_loading(cars,L,R);ck(int(plan.size())==maxn);int\
    \ ls=0,rs=0;for(int j=0;j<maxn;++j)(plan[j]=='L'?ls:rs)+=cars[j];ck(ls<=L&&rs<=R);\n\
    \    }\n}\nint main(){mt19937 rng(20261225);for(int n=0;n<=7;++n)yards(n);\n \
    \   for(int n=0;n<=7;++n)duplicate_yards(n);\n    bridge(rng);boxes(rng);\n  \
    \  vector<uint64_t>w{UINT64_MAX,0,UINT64_MAX};ck(ordered_port_delivery(V{0,0,1},w,2,UINT64_MAX)->legs==4);\n\
    \    ck(timed_ferry_convoys(vector<U>{UINT64_MAX},1,0)->finish==UINT64_MAX);bool\
    \ ov=false;\n    try{(void)timed_ferry_convoys(vector<U>{UINT64_MAX},1,1);}catch(const\
    \ overflow_error&){ov=true;}ck(ov);\n    cout<<\"sequence yards and transport:\
    \ \"<<checks<<\" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/BatchDumpSiding.hpp\"\n#include \"../../daily/algorithm/BridgeTorchCrossing.hpp\"\
    \n#include \"../../daily/algorithm/CircularBeltDispatch.hpp\"\n#include \"../../daily/algorithm/DoubleStackRailYard.hpp\"\
    \n#include \"../../daily/algorithm/LoadedDequeDispatch.hpp\"\n#include \"../../daily/algorithm/OrderedPortDelivery.hpp\"\
    \n#include \"../../daily/algorithm/ParallelFifoYard.hpp\"\n#include \"../../daily/algorithm/StreamingDequeDispatch.hpp\"\
    \n#include \"../../daily/algorithm/TimedFerryConvoys.hpp\"\n#include \"../../daily/algorithm/TwoLaneFerryLoading.hpp\"\
    \n#include <iostream>\n#include <queue>\n#include <set>\n#include <numeric>\n\
    #include <random>\n#include <cstdlib>\nusing namespace std;using namespace eez::daily;\n\
    using V=vector<int>;using U=uint64_t;long long checks=0;\nvoid ck(bool x){++checks;if(!x)abort();}\n\
    V bits(int n,int mask){V a(n);for(int i=0;i<n;++i)a[i]=mask>>i&1;return a;}\n\
    void yards(int n){V p(n);iota(p.begin(),p.end(),0);\n    set<V> stacks,deques;\n\
    \    auto two=[&](auto&& self,int i,V a,V b,V out)->void{\n        if(int(out.size())==n){stacks.insert(out);return;}\n\
    \        if(i<n){a.push_back(i);self(self,i+1,a,b,out);a.pop_back();b.push_back(i);self(self,i+1,a,b,out);b.pop_back();}\n\
    \        if(!a.empty()){int x=a.back();out.push_back(x);a.pop_back();self(self,i,a,b,out);a.push_back(x);out.pop_back();}\n\
    \        if(!b.empty()){int x=b.back();out.push_back(x);b.pop_back();self(self,i,a,b,out);}\n\
    \    };two(two,0,{},{},{});\n    auto dq=[&](auto&& self,int i,deque<int> line,V\
    \ out)->void{\n        if(int(out.size())==n){deques.insert(out);return;}\n  \
    \      if(i<n){line.push_back(i);self(self,i+1,line,out);line.pop_back();}\n \
    \       if(!line.empty()){int x=line.front();line.pop_front();out.push_back(x);self(self,i,line,out);out.pop_back();line.push_front(x);\n\
    \            x=line.back();line.pop_back();out.push_back(x);self(self,i,line,out);}\n\
    \    };dq(dq,0,{},{});\n    V q=p;do{\n        auto a=double_stack_rail_yard(p,q);ck(bool(a)==bool(stacks.count(q)));if(a){V\
    \ out,s[2];int next=0;for(auto x:*a){\n            if(x.push){ck(x.source==next++);s[x.stack].push_back(x.source);}else{ck(!s[x.stack].empty()&&s[x.stack].back()==x.source);out.push_back(x.source);s[x.stack].pop_back();}\n\
    \        }ck(out==q);}\n        auto b=streaming_deque_dispatch(p,q);ck(bool(b)==bool(deques.count(q)));if(b){deque<int>\
    \ line;V out;int next=0;for(char c:*b){\n            if(c=='P')line.push_back(next++);else\
    \ if(c=='L'){out.push_back(line.front());line.pop_front();}else{out.push_back(line.back());line.pop_back();}\n\
    \        }ck(out==q);}\n        auto f=parallel_fifo_yard(p,q);int minimum=n;V\
    \ ranks(n),tail;for(int j=0;j<n;++j)ranks[q[j]]=j;\n        auto assign=[&](auto&&\
    \ self,int i)->void{if(i==n){minimum=min(minimum,int(tail.size()));return;}\n\
    \            for(int s=0;s<int(tail.size());++s)if(tail[s]<ranks[i]){int orig=tail[s];tail[s]=ranks[i];self(self,i+1);tail[s]=orig;}\n\
    \            if(int(tail.size())<minimum){tail.push_back(ranks[i]);self(self,i+1);tail.pop_back();}\n\
    \        };assign(assign,0);ck(f&&f->lanes==minimum);vector<deque<int>> lanes(minimum);\n\
    \        for(int j=0;j<n;++j)lanes[f->lane[j]].push_back(j);\n        for(int\
    \ u:q){auto& l=lanes[f->lane[u]];ck(l.front()==u);l.pop_front();}\n        auto\
    \ belt=circular_belt_dispatch(p,q);deque<int> beltq(p.begin(),p.end());U cost=0;\n\
    \        for(int j=0;j<n;++j){int at=int(find(beltq.begin(),beltq.end(),q[j])-beltq.begin()),m=int(beltq.size());cost+=min(at,m-at);\n\
    \            for(int k=0;k<abs(belt->turns[j]);++k)if(belt->turns[j]>0){beltq.push_back(beltq.front());beltq.pop_front();}\n\
    \                else{beltq.push_front(beltq.back());beltq.pop_back();}\n    \
    \        ck(beltq.front()==q[j]);beltq.pop_front();\n        }ck(belt->rotations==cost);\n\
    \    }while(next_permutation(q.begin(),q.end()));\n}\nvoid duplicate_yards(int\
    \ n){\n    for(int m=0;m<(1<<n);++m){auto p=bits(n,m);map<V,int>dumps;set<V>ends;\n\
    \        for(int cuts=0;cuts<(1<<max(0,n-1));++cuts){V out;int l=0,tr=0;for(int\
    \ i=0;i<n;++i)if(i+1==n||(cuts>>i&1)){++tr;for(int j=i;j>=l;--j)out.push_back(p[j]);l=i+1;}\n\
    \            auto [it,newone]=dumps.emplace(out,tr);if(!newone)it->second=min(it->second,tr);}\n\
    \        for(int cr=0;cr<(1<<n);++cr){int l=0,r=n;V out;for(int j=0;j<n;++j)out.push_back(cr>>j&1?p[l++]:p[--r]);ends.insert(out);}\n\
    \        for(int k=0;k<(1<<n);++k){auto q=bits(n,k);auto a=batch_dump_siding(p,q);ck(bool(a)==bool(dumps.count(q)));\n\
    \            if(a){ck(int(a->size())==dumps[q]);V sim=p;int first=0;for(auto e:*a){reverse(sim.begin()+first,sim.begin()+e);first=e;}ck(sim==q);}\n\
    \            auto b=loaded_deque_dispatch(p,q);ck(bool(b)==bool(ends.count(q)));if(b){V\
    \ out;int l=0,r=n;for(char c:*b)out.push_back(c=='L'?p[l++]:p[--r]);ck(out==q);}\n\
    \        }\n    }\n}\nvoid bridge(mt19937&r){for(int sample=0;sample<300;++sample){int\
    \ n=r()%9;vector<uint32_t>a(n);for(auto&x:a)x=r()%18;\n    auto sol=bridge_torch_crossing(a);if(!n){ck(sol.time==0&&sol.crossings.empty());continue;}\n\
    \    int levels=1<<n;V dist(2*levels,1000000);using S=pair<int,int>;priority_queue<S,vector<S>,greater<S>>pq;dist[0]=0;pq.push({0,0});\n\
    \    while(!pq.empty()){auto [t,s]=pq.top();pq.pop();if(t!=dist[s])continue;int\
    \ side=s/levels,mask=s%levels;\n        for(int u=0;u<n;++u)if((mask>>u&1)==side)for(int\
    \ v=u;v<n;++v)if((mask>>v&1)==side){\n            int next=(1-side)*levels+(mask^((1<<u)|(1<<v)));int\
    \ cost=t+int(max(a[u],a[v]));\n            if(cost<dist[next]){dist[next]=cost;pq.push({cost,next});}\n\
    \        }}ck(sol.time==U(dist.back()));int mask=0,side=0;U total=0;for(auto [u,v]:sol.crossings){ck((mask>>u&1)==side\
    \ && (mask>>v&1)==side);\n            total+=max(a[u],a[v]);mask^=(1<<u)|(1<<v);side^=1;}ck(total==sol.time\
    \ && mask==levels-1);\n}}\nvoid boxes(mt19937&r){\n    for(int rep=0;rep<4500;++rep){int\
    \ n=r()%10,cap=r()%7,L=r()%17,R=r()%14;U W=r()%15,t=r()%6;\n        vector<U>w(n),a(n);V\
    \ ports(n),cars(n);for(int i=0;i<n;++i){w[i]=r()%8;a[i]=(i?a[i-1]:0)+r()%8;ports[i]=int(r()%4);cars[i]=1+int(r()%6);}\n\
    \        int cost=100000;pair<U,int> best{1000000,100};for(int cuts=0;cuts<(1<<max(0,n-1));++cuts){\n\
    \            int s=0,legs=0,tr=0;U tm=0;bool okp=true,okf=true;\n            for(int\
    \ i=0;i<n;++i)if(i+1==n||(cuts>>i&1)){++tr;int sz=i-s+1;\n                okp&=sz<=cap\
    \ && accumulate(w.begin()+s,w.begin()+i+1,U(0))<=W;okf&=sz<=cap;\n           \
    \     legs+=2;for(int j=s+1;j<=i;++j)legs+=ports[j]!=ports[j-1];tm=max(a[i],(tr==1?0:tm+t))+t;s=i+1;}\n\
    \            if(okp)cost=min(cost,legs);\n            if(okf)best=min(best,make_pair(tm,tr));\n\
    \        }\n        auto del=ordered_port_delivery(ports,w,cap,W);ck(bool(del)==(cost<100000));if(del){\n\
    \            ck(del->legs==cost);int l=0,sum=0;for(int e:del->ends){ck(e>l &&\
    \ e-l<=cap && accumulate(w.begin()+l,w.begin()+e,U(0))<=W);\n                sum+=2;for(int\
    \ i=l+1;i<e;++i)sum+=ports[i]!=ports[i-1];l=e;}ck(l==n&&sum==cost);\n        }\n\
    \        auto fe=timed_ferry_convoys(a,cap,t);ck(bool(fe)==(best.first<1000000));\n\
    \        if(fe){ck(fe->finish==best.first&&int(fe->trips.size())==best.second);int\
    \ l=0;U ready=0;for(auto tr:fe->trips){ck(tr.end-l<=cap && tr.end>l && tr.depart>=max(ready,a[tr.end-1]));ready=tr.depart+2*t;l=tr.end;}ck(l==n);}\n\
    \        int maxn=0;for(int m=0;m<(1<<n);++m){int l=0,rr=0,j=0;for(;j<n;++j){if(m>>j&1)l+=cars[j];else\
    \ rr+=cars[j];if(l>L || rr>R)break;}maxn=max(maxn,j);}\n        auto plan=two_lane_ferry_loading(cars,L,R);ck(int(plan.size())==maxn);int\
    \ ls=0,rs=0;for(int j=0;j<maxn;++j)(plan[j]=='L'?ls:rs)+=cars[j];ck(ls<=L&&rs<=R);\n\
    \    }\n}\nint main(){mt19937 rng(20261225);for(int n=0;n<=7;++n)yards(n);\n \
    \   for(int n=0;n<=7;++n)duplicate_yards(n);\n    bridge(rng);boxes(rng);\n  \
    \  vector<uint64_t>w{UINT64_MAX,0,UINT64_MAX};ck(ordered_port_delivery(V{0,0,1},w,2,UINT64_MAX)->legs==4);\n\
    \    ck(timed_ferry_convoys(vector<U>{UINT64_MAX},1,0)->finish==UINT64_MAX);bool\
    \ ov=false;\n    try{(void)timed_ferry_convoys(vector<U>{UINT64_MAX},1,1);}catch(const\
    \ overflow_error&){ov=true;}ck(ov);\n    cout<<\"sequence yards and transport:\
    \ \"<<checks<<\" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BatchDumpSiding.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/BridgeTorchCrossing.hpp
  - daily/algorithm/CircularBeltDispatch.hpp
  - daily/algorithm/detail/YardRanks.hpp
  - daily/algorithm/DoubleStackRailYard.hpp
  - daily/algorithm/LoadedDequeDispatch.hpp
  - daily/algorithm/OrderedPortDelivery.hpp
  - daily/algorithm/ParallelFifoYard.hpp
  - daily/algorithm/StreamingDequeDispatch.hpp
  - daily/algorithm/TimedFerryConvoys.hpp
  - daily/algorithm/TwoLaneFerryLoading.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch02.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch02.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch02.cpp
- /library/tests/sequence_transport/batch02.cpp.html
title: tests/sequence_transport/batch02.cpp
---

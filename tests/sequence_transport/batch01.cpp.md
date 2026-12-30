---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LineRepairDepots.hpp
    title: "\u4E00\u6B21\u5143\u70B9\u306E\u5BB9\u91CF\u4ED8\u304D\u5272\u5F53\u306B\
      \u3088\u308B\u7D76\u5BFE\u5DEE\u548C\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LineSweepAgents.hpp
    title: "\u8907\u6570\u59CB\u70B9\u306E\u6570\u76F4\u7DDA\u4E0A\u6307\u5B9A\u70B9\
      \u88AB\u8986\u306E\u6700\u77ED\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/PathIndependentTokenSlide.hpp
    title: "\u72EC\u7ACB\u96C6\u5408\u3092\u4FDD\u3064\u96A3\u63A5\u9802\u70B9\u3078\
      \u306E\u30C8\u30FC\u30AF\u30F3\u30B9\u30E9\u30A4\u30C9"
  - icon: ':warning:'
    path: daily/algorithm/TreeCarpoolGather.hpp
    title: "\u6728\u306E\u5404\u9802\u70B9\u304B\u3089\u6839\u3078\u306E\u5B9A\u54E1\
      \u4ED8\u304D\u79FB\u9001\u306E\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/TreeHoleSlide.hpp
    title: "\u6728\u4E0A\u306E\u4E00\u7A7A\u9802\u70B9\u3068\u306E\u96A3\u63A5\u4EA4\
      \u63DB\u306B\u3088\u308B\u914D\u7F6E\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/TreePacketEvacuation.hpp
    title: "\u6728\u306E\u5404\u8FBA\u6BCE\u66421\u5358\u4F4D\u306E\u5BB9\u91CF\u5236\
      \u7D04\u4ED8\u304D\u6839\u65B9\u5411\u79FB\u9001"
  - icon: ':warning:'
    path: daily/algorithm/TreePathReorientation.hpp
    title: "\u6709\u5411\u6728\u306E\u30D1\u30B9\u5168\u8FBA\u53CD\u8EE2\u306B\u3088\
      \u308B\u8FBA\u5411\u304D\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/TreePebbleGather.hpp
    title: "\u6728\u4E0A\u306E\u7247\u65B9\u5411\u306E\u30C8\u30FC\u30AF\u30F3\u4F75\
      \u5408\u306B\u3088\u308B\u96C6\u7D04"
  - icon: ':warning:'
    path: daily/algorithm/TreeRadiusCollectionWalk.hpp
    title: "\u6728\u306E\u6307\u5B9A\u70B9\u3092\u8DDD\u96E2\u5236\u7D04\u5185\u304B\
      \u3089\u56DE\u53CE\u3059\u308B\u9589\u6B69\u9053\u6700\u77ED\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/algorithm/TreeTelephoneInform.hpp
    title: "\u6728\u4E0A\u306E\u6642\u523B\u3054\u3068\u306E\u4E00\u5BFE\u4E00\u4F1D\
      \u64AD\u3067\u6307\u5B9A\u70B9\u3092\u8986\u3046\u6700\u77ED\u6642\u9593"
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
  bundledCode: "#line 2 \"daily/algorithm/TreeHoleSlide.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeHoleSlide.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TreeHoleSlide.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n// Swap the sole blank (-1) with\
    \ one neighbor; repeated nonblank labels are allowed.\ninline std::optional<std::vector<int>>\
    \ tree_hole_slide(std::span<const int> parent,\n        std::span<const int> p,std::span<const\
    \ int> q) {\n    using namespace transport_detail;\n    Tree t(parent); check(p.size()==parent.size()\
    \ && q.size()==p.size());\n    auto hole=[](auto a){ auto it=std::find(a.begin(),a.end(),-1);\n\
    \        check(it!=a.end() && std::find(it+1,a.end(),-1)==a.end()); return int(it-a.begin());\
    \ };\n    int x=hole(p),y=hole(q); std::vector<int> a,b;\n    while(x!=y) {\n\
    \        if(t.depth[x]>=t.depth[y]) {a.push_back(x);x=parent[x];}\n        else\
    \ {b.push_back(y);y=parent[y];}\n    }\n    a.push_back(x);a.insert(a.end(),b.rbegin(),b.rend());\n\
    \    std::vector<int> res(p.begin(),p.end());\n    for(std::size_t i=1;i<a.size();++i)\
    \ std::swap(res[a[i-1]],res[a[i]]);\n    if(!std::equal(res.begin(),res.end(),q.begin()))\
    \ return std::nullopt;\n    return a; // blank positions including its starting\
    \ vertex\n}\n}\n#line 2 \"daily/algorithm/PathIndependentTokenSlide.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/PathIndependentTokenSlide.hpp.html\n\
    #line 5 \"daily/algorithm/PathIndependentTokenSlide.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct IndependentSlidePlan {std::uint64_t moves=0;\
    \ std::vector<std::pair<int,int>> runs;};\n// Slide one occupied vertex by one\
    \ edge at a time; no two occupied vertices may touch.\ninline std::optional<IndependentSlidePlan>\
    \ path_independent_token_slide(\n        std::span<const int> occupied,std::span<const\
    \ int> target) {\n    using namespace transport_detail;\n    const int n=size(occupied.size());\
    \ check(target.size()==occupied.size());\n    auto positions=[n](auto a){\n  \
    \      bits(a);\n        std::vector<int> x;\n        for(int i=0;i<n;++i) {\n\
    \            if(a[i]) {\n                check(!i || !a[i-1]);\n             \
    \   x.push_back(i);\n            }\n        }\n        return x;\n    };\n   \
    \ auto p=positions(occupied),q=positions(target);\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    IndependentSlidePlan out;\n    auto move=[&](std::size_t\
    \ i){out.moves+=static_cast<U>(std::max(p[i],q[i])-std::min(p[i],q[i]));\n   \
    \     out.runs.emplace_back(p[i],q[i]);};\n    for(std::size_t i=0;i<p.size();++i)\
    \ if(q[i]<p[i]) move(i);\n    for(std::size_t i=p.size();i--;) if(q[i]>p[i]) move(i);\n\
    \    return out;\n}\n}\n#line 2 \"daily/algorithm/TreePathReorientation.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathReorientation.hpp.html\n\
    #line 4 \"daily/algorithm/TreePathReorientation.hpp\"\n\nnamespace eez::daily\
    \ {\n// Bit at a nonroot vertex: 1 = child -> parent, 0 = parent -> child.\ninline\
    \ std::vector<std::vector<int>> tree_path_reorient(std::span<const int> parent,\n\
    \        std::span<const int> before,std::span<const int> after) {\n    using\
    \ namespace transport_detail;\n    Tree t(parent);check(before.size()==parent.size()\
    \ && after.size()==parent.size());\n    bits(before);bits(after);\n    std::vector<std::vector<int>>\
    \ in(t.n),out(t.n),ans;\n    std::vector<int> dest(t.n),next(t.n,-1),start(t.n,-1);\n\
    \    for(int i=0;i<t.n;++i) if(i!=t.root && before[i]!=after[i]) {\n        const\
    \ int x=before[i]?i:parent[i], y=before[i]?parent[i]:i;\n        in[y].push_back(i);out[x].push_back(i);dest[i]=y;\n\
    \    }\n    for(int v=0;v<t.n;++v) {\n        auto len=std::min(in[v].size(),out[v].size());\n\
    \        for(std::size_t i=0;i<len;++i)next[in[v][i]]=out[v][i];\n        for(std::size_t\
    \ i=len;i<out[v].size();++i)start[out[v][i]]=v;\n    }\n    for(int i=0;i<t.n;++i)if(start[i]!=-1)\
    \ {\n        auto& row=ans.emplace_back();row.push_back(start[i]);\n        for(int\
    \ e=i;e!=-1;e=next[e])row.push_back(dest[e]);\n    }\n    return ans;\n}\n}\n\
    #line 2 \"daily/algorithm/TreeTelephoneInform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeTelephoneInform.hpp.html\n\
    #line 4 \"daily/algorithm/TreeTelephoneInform.hpp\"\n#include <tuple>\n\nnamespace\
    \ eez::daily {\nstruct TreeTelephoneSchedule {int rounds; std::vector<std::tuple<int,int,int>>\
    \ calls;};\n// One informed vertex calls at most one neighbor per synchronous\
    \ round.\ninline TreeTelephoneSchedule tree_telephone_inform(std::span<const int>\
    \ parent,\n        std::span<const int> required) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);check(required.size()==parent.size());bits(required);\n  \
    \  std::vector<int> tail(t.n,-1),start(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ {\n        int v=*it,slot=0;auto& ch=t.child[v];\n        std::sort(ch.begin(),ch.end(),[&](int\
    \ a,int b){return tail[a]>tail[b];});\n        if(required[v])tail[v]=0;\n   \
    \     for(int u:ch)if(tail[u]>=0)tail[v]=std::max(tail[v],++slot+tail[u]);\n \
    \   }\n    TreeTelephoneSchedule ans{std::max(0,tail[t.root]),{}};\n    for(int\
    \ v:t.order) {\n        int slot=0;for(int u:t.child[v])if(tail[u]>=0){\n    \
    \        start[u]=start[v]+(++slot);\n            ans.calls.emplace_back(start[u],v,u);\n\
    \        }\n    }\n    return ans; // calls carry one-based round numbers; order\
    \ is not chronological\n}\n}\n#line 2 \"daily/algorithm/TreePebbleGather.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePebbleGather.hpp.html\n\
    #line 4 \"daily/algorithm/TreePebbleGather.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TreePebbleGather {std::uint64_t collected;std::vector<std::uint64_t> trips;};\n\
    // Consume k[v] units at v and create one unit at its parent.\ninline TreePebbleGather\
    \ tree_pebble_gather(std::span<const int> parent,\n        std::span<const std::uint64_t>\
    \ stock,std::span<const std::uint64_t> k) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);check(stock.size()==parent.size() && k.size()==stock.size());\n\
    \    // Work with quotients and remainders, so a child with k>1 can temporarily\n\
    \    // hold more than UINT64_MAX without an intermediate stock overflow.\n  \
    \  std::vector<U> carry(t.n),rem(t.n);\n    auto insert=[&](int v,U amount){\n\
    \        if(v==t.root){carry[v]=add(carry[v],amount);return;}\n        check(k[v]!=0);carry[v]=add(carry[v],amount/k[v]);const\
    \ U r=amount%k[v];\n        if(r>=k[v]-rem[v]){carry[v]=add(carry[v],1);rem[v]=r-(k[v]-rem[v]);}\n\
    \        else rem[v]+=r;\n    };\n    for(int v=0;v<t.n;++v) insert(v,stock[v]);\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(*it!=t.root)insert(parent[*it],carry[*it]);\n\
    \    const U all=carry[t.root];carry[t.root]=0;return {all,std::move(carry)};\n\
    }\n}\n#line 2 \"daily/algorithm/TreePacketEvacuation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePacketEvacuation.hpp.html\n\
    #line 5 \"daily/algorithm/TreePacketEvacuation.hpp\"\n\nnamespace eez::daily {\n\
    struct TreePacketSchedule {\n    std::uint64_t rounds;\n    // For stock[v] packets\
    \ at v!=root, assigned arrival rounds are first[v]+j.\n    std::vector<std::uint64_t>\
    \ first;\n};\ninline TreePacketSchedule tree_packet_evacuation(std::span<const\
    \ int> parent,\n        std::span<const std::uint64_t> stock) {\n    using namespace\
    \ transport_detail;\n    Tree t(parent);check(stock.size()==parent.size());\n\
    \    std::vector<int> branch(t.n);\n    std::vector<U> last(t.n); TreePacketSchedule\
    \ ans{0,std::vector<U>(t.n)};\n    for(int v:t.order)if(v!=t.root) {\n       \
    \ branch[v]=parent[v]==t.root?v:branch[parent[v]];\n        if(!stock[v])continue;\n\
    \        auto& end=last[branch[v]];\n        ans.first[v]=std::max(U(t.depth[v]),add(end,1));\n\
    \        end=add(ans.first[v],stock[v]-1);\n        ans.rounds=std::max(end,ans.rounds);\n\
    \    }\n    return ans;\n}\n}\n#line 2 \"daily/algorithm/TreeCarpoolGather.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeCarpoolGather.hpp.html\n\
    #line 4 \"daily/algorithm/TreeCarpoolGather.hpp\"\n\nnamespace eez::daily {\n\
    struct TreeCarpoolGather {std::uint64_t trips;std::vector<std::uint64_t> by_child;};\n\
    // Each upward trip carries up to seats[v] passengers, who can transfer at stops.\n\
    inline TreeCarpoolGather tree_carpool_gather(std::span<const int> parent,\n  \
    \      std::span<const std::uint64_t> people,std::span<const std::uint64_t> seats)\
    \ {\n    using namespace transport_detail;Tree t(parent);\n    check(people.size()==parent.size()\
    \ && seats.size()==parent.size());\n    std::vector<U> a(people.begin(),people.end());TreeCarpoolGather\
    \ ans{0,std::vector<U>(t.n)};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)\
    \ if(*it!=t.root) {\n        int v=*it;check(seats[v]>0);\n        U cnt=a[v]/seats[v]+(a[v]%seats[v]!=0);ans.by_child[v]=cnt;\n\
    \        ans.trips=add(ans.trips,cnt);\n        if(parent[v]!=t.root)a[parent[v]]=add(a[parent[v]],a[v]);\n\
    \    }\n    return ans;\n}\n}\n#line 2 \"daily/algorithm/TreeRadiusCollectionWalk.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRadiusCollectionWalk.hpp.html\n\
    #line 4 \"daily/algorithm/TreeRadiusCollectionWalk.hpp\"\n#include <queue>\n#line\
    \ 6 \"daily/algorithm/TreeRadiusCollectionWalk.hpp\"\n\nnamespace eez::daily {\n\
    // Start anywhere, collect marked vertices within radius of ANY visited vertex,\
    \ and return.\ninline std::vector<int> tree_radius_collection_walk(std::span<const\
    \ int> parent,\n        std::span<const int> marked,int radius) {\n    using namespace\
    \ transport_detail;Tree t(parent);\n    check(marked.size()==parent.size() &&\
    \ radius>=0);bits(marked);\n    if(std::find(marked.begin(),marked.end(),1)==marked.end())\
    \ return {t.root};\n    std::vector<std::vector<int>> adj=t.child;\n    std::vector<int>\
    \ degree(t.n);std::vector<char> live(t.n,1);\n    std::queue<int> q;\n    for(int\
    \ v=0;v<t.n;++v){if(v!=t.root)adj[v].push_back(parent[v]);\n        degree[v]=static_cast<int>(adj[v].size());\
    \ if(degree[v]<=1 && !marked[v])q.push(v);}\n    while(!q.empty()){\n        int\
    \ v=q.front();q.pop();live[v]=0;\n        for(int u:adj[v])if(live[u] && --degree[u]==1\
    \ && !marked[u])q.push(u);\n    }\n    for(int v=0;v<t.n;++v)if(live[v] && degree[v]<=1)q.push(v);\n\
    \    int here=q.front();\n    while(radius-->0 && !q.empty()){\n        for(auto\
    \ k=q.size();k--;) {\n            int v=q.front();q.pop();here=v;live[v]=0;\n\
    \            for(int u:adj[v])if(live[u] && --degree[u]==1)q.push(u);\n      \
    \  }\n    }\n    auto it=std::find(live.begin(),live.end(),1);\n    if(it==live.end())return\
    \ {here};\n    const int root=static_cast<int>(it-live.begin());\n    struct Frame\
    \ {int v,p;std::size_t i;};std::vector<Frame> st{{root,-1,0}};\n    std::vector<int>\
    \ walk{root};\n    while(!st.empty()){\n        auto& f=st.back(); if(f.i==adj[f.v].size()){\n\
    \            st.pop_back();if(!st.empty())walk.push_back(st.back().v);continue;\n\
    \        }\n        int u=adj[f.v][f.i++];if(live[u] && u!=f.p){walk.push_back(u);st.push_back({u,f.v,0});}\n\
    \    }\n    return walk;\n}\n}\n#line 2 \"daily/algorithm/LineSweepAgents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineSweepAgents.hpp.html\n\
    #line 6 \"daily/algorithm/LineSweepAgents.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ LineSweepPlan {\n    std::int64_t time;\n    struct Trip {int agent;std::int32_t\
    \ first,last;};\n    std::vector<Trip> trips; // from the named agent via first\
    \ to last\n};\ninline std::optional<LineSweepPlan> line_sweep_agents(std::span<const\
    \ std::int32_t> agents,\n        std::span<const std::int32_t> targets) {\n  \
    \  using namespace transport_detail;using I=std::int64_t;\n    if(targets.empty())return\
    \ LineSweepPlan{0,{}};\n    if(agents.empty())return std::nullopt;\n    std::vector<std::pair<std::int32_t,int>>\
    \ a;std::vector<std::int32_t> p(targets.begin(),targets.end());\n    for(int i=0,n=size(agents.size());i<n;++i)a.emplace_back(agents[i],i);\n\
    \    std::sort(p.begin(),p.end());std::sort(a.begin(),a.end());\n    auto cover=[&](I\
    \ time,LineSweepPlan* plan){\n        std::size_t j=0;\n        for(auto [xx,id]:a)\
    \ {\n            if(j==p.size())break;\n            const I x=xx,l=p[j],d=std::max<I>(0,x-l);\n\
    \            if(d>time)return false;\n            const bool left=time-2*d >=\
    \ (time-d)/2;\n            const I reach=x+(left?time-2*d:(time-d)/2);\n     \
    \       const auto b=j;while(j<p.size() && p[j]<=reach)++j;\n            if(plan\
    \ && b<j)plan->trips.push_back({id,left?p[b]:p[j-1],left?p[j-1]:p[b]});\n    \
    \    }\n        return j==p.size();\n    };\n    I lo=-1,hi=2*(I(std::max(a.back().first,p.back()))-std::min(a.front().first,p.front()));\n\
    \    while(hi-lo>1){I m=lo+(hi-lo)/2;if(cover(m,nullptr))hi=m;else lo=m;}\n  \
    \  LineSweepPlan ans{hi,{}};cover(hi,&ans);return ans;\n}\n}\n#line 2 \"daily/algorithm/LineRepairDepots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineRepairDepots.hpp.html\n\
    #line 4 \"daily/algorithm/LineRepairDepots.hpp\"\n#include <deque>\n#line 7 \"\
    daily/algorithm/LineRepairDepots.hpp\"\n\nnamespace eez::daily {\n// Assign robots\
    \ to factories of fixed capacity on a line; minimize total distance.\ninline std::optional<std::int64_t>\
    \ line_repair_depots(std::span<const std::int32_t> robots,\n        std::vector<std::pair<std::int32_t,int>>\
    \ factories) {\n    using namespace transport_detail;using I=std::int64_t;\n \
    \   const int n=size(robots.size());std::vector<std::int32_t>a(robots.begin(),robots.end());\n\
    \    std::sort(a.begin(),a.end());std::sort(factories.begin(),factories.end());\n\
    \    const I inf=std::numeric_limits<I>::max();std::vector<I> dp(std::size_t(n)+1,inf),next(dp);dp[0]=0;\n\
    \    for(auto [x,k]:factories){\n        check(k>=0);if(!k) continue;\n      \
    \  std::deque<std::pair<std::size_t,I>> deq;I pref=0;\n        for(std::size_t\
    \ j=0;j<dp.size();++j){\n            if(j){I d=I(x)-a[j-1];pref+=std::max(d,-d);}\n\
    \            while(!deq.empty() && j-deq.front().first>static_cast<std::size_t>(k))deq.pop_front();\n\
    \            if(dp[j]!=inf){I val=dp[j]-pref;while(!deq.empty() && deq.back().second>=val)deq.pop_back();\n\
    \                deq.emplace_back(j,val);}\n            next[j]=deq.empty()?inf:pref+deq.front().second;\n\
    \        }\n        dp.swap(next);\n    }\n    if(dp[n]==inf)return std::nullopt;\n\
    \    return dp[n];\n}\n}\n#line 11 \"tests/sequence_transport/batch01.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <set>\n#include <functional>\n#include <random>\n\nusing namespace std;\n\
    using namespace eez::daily;\nusing V = vector<int>;\nusing U = uint64_t;\nusing\
    \ M = vector<vector<int>>;\nlong long queries = 0;\nvoid ck(bool ok) {\n    ++queries;\n\
    \    assert(ok);\n    if (!ok)\n        abort();\n}\nV bits(int n, int m) {\n\
    \    V x(n);\n    for (int i = 0; i < n; ++i)\n        x[i] = (m >> i) & 1;\n\
    \    return x;\n}\nM adj(const V &p) {\n    M g(p.size());\n    for (int i = 0;\
    \ i < int(p.size()); ++i)\n        if (p[i] >= 0) {\n            g[i].push_back(p[i]);\n\
    \            g[p[i]].push_back(i);\n        }\n    return g;\n}\ntemplate <class\
    \ S, class F> map<S, int> bfs(S start, F gen) {\n    queue<S> q;\n    map<S, int>\
    \ dist;\n    q.push(start);\n    dist[start] = 0;\n    while (!q.empty()) {\n\
    \        auto s = q.front();\n        q.pop();\n        auto visit = [&](const\
    \ S &y) {\n            if (dist.emplace(y, dist.at(s) + 1).second)\n         \
    \       q.push(y);\n        };\n        gen(s, visit);\n    }\n    return dist;\n\
    }\nvoid hole(const V &p) {\n    auto g = adj(p);\n    V a(p.size());\n    iota(a.begin(),\
    \ a.end(), 0);\n    a[0] = -1;\n    if (a.size() > 3)\n        a[2] = a[1];\n\
    \    auto d = bfs(a, [&](V s, auto add) {\n        auto u = int(find(s.begin(),\
    \ s.end(), -1) - s.begin());\n        for (int v : g[u]) {\n            swap(s[u],\
    \ s[v]);\n            add(s);\n            swap(s[u], s[v]);\n        }\n    });\n\
    \    V b = a;\n    sort(b.begin(), b.end());\n    do {\n        auto r = tree_hole_slide(p,\
    \ a, b);\n        ck(bool(r) == bool(d.count(b)));\n        if (!r)\n        \
    \    continue;\n        ck(int(r->size()) - 1 == d.at(b));\n        auto s = a;\n\
    \        for (size_t j = 1; j < r->size(); ++j) {\n            int u = r->at(j\
    \ - 1), v = r->at(j);\n            ck(s[u] == -1 && find(g[u].begin(), g[u].end(),\
    \ v) != g[u].end());\n            swap(s[u], s[v]);\n        }\n        ck(s ==\
    \ b);\n    } while (next_permutation(b.begin(), b.end()));\n}\nvoid slide() {\n\
    \    for (int n = 0; n <= 9; ++n)\n        for (int a = 0; a < (1 << n); ++a)\n\
    \            if (!(a & (a >> 1))) {\n                auto d = bfs(a, [n](int s,\
    \ auto add) {\n                    for (int i = 0; i + 1 < n; ++i)\n         \
    \               if (((s >> i) ^ (s >> (i + 1))) & 1) {\n                     \
    \       int v = s ^ (3 << i);\n                            if (!(v & (v >> 1)))\n\
    \                                add(v);\n                        }\n        \
    \        });\n                for (int b = 0; b < (1 << n); ++b)\n           \
    \         if (!(b & (b >> 1))) {\n                        auto r = path_independent_token_slide(bits(n,\
    \ a), bits(n, b));\n                        ck(bool(r) == bool(d.count(b)));\n\
    \                        if (!r)\n                            continue;\n    \
    \                    ck(r->moves == U(d.at(b)));\n                        int\
    \ cur = a;\n                        for (auto [u, v] : r->runs)\n            \
    \                while (u != v) {\n                                int w = u +\
    \ (v > u ? 1 : -1);\n                                ck((cur >> u & 1) && !(cur\
    \ >> w & 1));\n                                cur ^= (1 << u) | (1 << w);\n \
    \                               ck(!(cur & (cur >> 1)));\n                   \
    \             u = w;\n                            }\n                        ck(cur\
    \ == b);\n                    }\n            }\n}\nvoid orient(const V &p) {\n\
    \    int n = int(p.size());\n    auto g = adj(p);\n    for (int a = 0; a < (1\
    \ << n); a += 2) {\n        auto d = bfs(a, [&](int s, auto add) {\n         \
    \   for (int start = 0; start < n; ++start) {\n                auto walk = [&](auto\
    \ &&self, int u, int par, int mask) -> void {\n                    if (mask)\n\
    \                        add(s ^ mask);\n                    for (int v : g[u])\n\
    \                        if (v != par) {\n                            int e =\
    \ p[u] == v ? u : v;\n                            if (bool((s >> e) & 1) == (e\
    \ == u))\n                                self(self, v, u, mask ^ (1 << e));\n\
    \                        }\n                };\n                walk(walk, start,\
    \ -1, 0);\n            }\n        });\n        for (int b = 0; b < (1 << n); b\
    \ += 2) {\n            auto r = tree_path_reorient(p, bits(n, a), bits(n, b));\n\
    \            ck(int(r.size()) == d.at(b));\n            int s = a;\n         \
    \   for (auto &row : r) {\n                int flip = 0;\n                for\
    \ (size_t i = 1; i < row.size(); ++i) {\n                    int u = row[i - 1],\
    \ v = row[i], e = p[u] == v ? u : v;\n                    ck((p[u] == v || p[v]\
    \ == u) && ((s >> e & 1) == (e == u)));\n                    flip ^= 1 << e;\n\
    \                }\n                s ^= flip;\n            }\n            ck(s\
    \ == b);\n        }\n    }\n}\nvoid phone(const V &p) {\n    int n = int(p.size());\n\
    \    auto g = adj(p);\n    auto d = bfs(1, [&](int s, auto add) {\n        auto\
    \ next = [&](auto &&self, int v, int ns) -> void {\n            if (v == n) {\n\
    \                add(ns);\n                return;\n            }\n          \
    \  self(self, v + 1, ns);\n            if (s >> v & 1)\n                for (int\
    \ u : g[v])\n                    if (!(ns >> u & 1))\n                       \
    \ self(self, v + 1, ns | 1 << u);\n        };\n        next(next, 0, s);\n   \
    \ });\n    for (int marks = 0; marks < (1 << n); ++marks) {\n        int opt =\
    \ n;\n        for (auto [s, k] : d)\n            if ((s & marks) == marks)\n \
    \               opt = min(opt, k);\n        auto r = tree_telephone_inform(p,\
    \ bits(n, marks));\n        ck(r.rounds == opt);\n        sort(r.calls.begin(),\
    \ r.calls.end());\n        int s = 1;\n        for (int t = 1; t <= r.rounds;\
    \ ++t) {\n            int ns = s, used = 0;\n            for (auto [rt, u, v]\
    \ : r.calls)\n                if (rt == t) {\n                    ck((s >> u &\
    \ 1) && !(ns >> v & 1) && !(used >> u & 1) && p[v] == u);\n                  \
    \  used |= 1 << u;\n                    ns |= 1 << v;\n                }\n   \
    \         s = ns;\n        }\n        ck((s & marks) == marks);\n    }\n}\nvoid\
    \ collect(const V &p) {\n    int n = int(p.size());\n    auto g = adj(p);\n  \
    \  M dist(n, V(n, n));\n    for (int i = 0; i < n; ++i) {\n        dist[i][i]\
    \ = 0;\n        for (int v : g[i])\n            dist[i][v] = 1;\n    }\n    for\
    \ (int k = 0; k < n; ++k)\n        for (int i = 0; i < n; ++i)\n            for\
    \ (int j = 0; j < n; ++j)\n                dist[i][j] = min(dist[i][j], dist[i][k]\
    \ + dist[k][j]);\n    for (int rad = 0; rad <= n; ++rad) {\n        V mask(n);\n\
    \        for (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\n\
    \                if (dist[i][j] <= rad)\n                    mask[i] |= 1 << j;\n\
    \        V opt(1 << n, 2 * n);\n        for (int start = 0; start < n; ++start)\
    \ {\n            auto d = bfs(pair{start, mask[start]}, [&](pair<int, int> s,\
    \ auto add) {\n                for (int v : g[s.first])\n                    add({v,\
    \ mask[v] | s.second});\n            });\n            for (auto [s, k] : d)\n\
    \                if (s.first == start)\n                    for (int sub = s.second;;\
    \ sub = (sub - 1) & s.second) {\n                        opt[sub] = min(opt[sub],\
    \ k);\n                        if (!sub)\n                            break;\n\
    \                    }\n        }\n        for (int m = 0; m < (1 << n); ++m)\
    \ {\n            auto r = tree_radius_collection_walk(p, bits(n, m), rad);\n \
    \           ck(int(r.size()) == 1 + opt[m] && r.front() == r.back());\n      \
    \      int seen = 0;\n            for (size_t i = 0; i < r.size(); ++i) {\n  \
    \              seen |= mask[r[i]];\n                if (i)\n                 \
    \   ck(dist[r[i - 1]][r[i]] == 1);\n            }\n            ck((seen & m) ==\
    \ m);\n        }\n    }\n}\nvoid shipments(const V &p, mt19937 &rng) {\n    int\
    \ n = int(p.size());\n    for (int rep = 0; rep < 24; ++rep) {\n        V a(n),\
    \ factor(n);\n        int mass = 0;\n        for (int j = 0; j < 4; ++j) {\n \
    \           ++a[rng() % n];\n            ++mass;\n        }\n        for (auto\
    \ &k : factor) {\n            k = 1 + int(rng() % 3);\n        }\n        vector<U>\
    \ x(a.begin(), a.end()), k(factor.begin(), factor.end());\n        auto pebbles\
    \ = bfs(a, [&](V s, auto add) {\n            for (int v = 1; v < n; ++v)\n   \
    \             if (s[v] >= factor[v]) {\n                    s[v] -= factor[v];\n\
    \                    ++s[p[v]];\n                    add(s);\n               \
    \     --s[p[v]];\n                    s[v] += factor[v];\n                }\n\
    \        });\n        int best = 0;\n        for (auto &kv : pebbles)\n      \
    \      best = max(best, kv.first[0]);\n        auto pe = tree_pebble_gather(p,\
    \ x, k);\n        ck(pe.collected == U(best));\n        V play = a;\n        for\
    \ (int v = n - 1; v > 0; --v) {\n            int batches = int(pe.trips[v]);\n\
    \            ck(play[v] >= batches * factor[v]);\n            play[v] -= batches\
    \ * factor[v];\n            play[p[v]] += batches;\n        }\n        ck(play[0]\
    \ == best);\n        auto cars = bfs(a, [&](V s, auto add) {\n            for\
    \ (int v = 1; v < n; ++v)\n                for (int j = 1; j <= min(factor[v],\
    \ s[v]); ++j) {\n                    s[v] -= j;\n                    s[p[v]] +=\
    \ j;\n                    add(s);\n                    s[p[v]] -= j;\n       \
    \             s[v] += j;\n                }\n        });\n        V goal(n);\n\
    \        goal[0] = mass;\n        auto car = tree_carpool_gather(p, x, k);\n \
    \       ck(car.trips == U(cars.at(goal)));\n        auto pack = bfs(a, [&](const\
    \ V &s, auto add) {\n            for (int m = 0; m < (1 << (n - 1)); ++m) {\n\
    \                V tmp = s;\n                bool ok = true;\n               \
    \ for (int v = 1; v < n; ++v)\n                    if (m >> (v - 1) & 1) {\n \
    \                       if (!s[v]) {\n                            ok = false;\n\
    \                            break;\n                        }\n             \
    \           --tmp[v];\n                        ++tmp[p[v]];\n                \
    \    }\n                if (ok)\n                    add(tmp);\n            }\n\
    \        });\n        auto q = tree_packet_evacuation(p, x);\n        ck(q.rounds\
    \ == U(pack.at(goal)));\n        set<pair<int, U>> occupied;\n        for (int\
    \ v = 1; v < n; ++v)\n            for (U j = 0; j < x[v]; ++j) {\n           \
    \     U tick = q.first[v] + j;\n                vector<int> path;\n          \
    \      for (int u = v; u; u = p[u])\n                    path.push_back(u);\n\
    \                reverse(path.begin(), path.end());\n                for (int\
    \ step : path) {\n                    ck(tick > 0 && occupied.emplace(step, tick).second);\n\
    \                    --tick;\n                }\n            }\n    }\n}\nvoid\
    \ lines(mt19937 &rng) {\n    for (int rep = 0; rep < 1800; ++rep) {\n        int\
    \ n = rng() % 5, m = rng() % 6;\n        V a(n), p(m);\n        for (auto &x :\
    \ a)\n            x = int(rng() % 9) - 4;\n        for (auto &x : p)\n       \
    \     x = int(rng() % 9) - 4;\n        auto s = line_sweep_agents(a, p);\n   \
    \     int best = 999;\n        V left = a, right = a;\n        auto sweep = [&](auto\
    \ &&self, int i) -> void {\n            if (i == m) {\n                int tm\
    \ = 0;\n                for (int v = 0; v < n; ++v)\n                    tm =\
    \ max(tm, right[v] - left[v] + min(right[v] - a[v], a[v] - left[v]));\n      \
    \          best = min(best, tm);\n                return;\n            }\n   \
    \         for (int v = 0; v < n; ++v) {\n                int l = left[v], r =\
    \ right[v];\n                left[v] = min(l, p[i]);\n                right[v]\
    \ = max(r, p[i]);\n                self(self, i + 1);\n                left[v]\
    \ = l;\n                right[v] = r;\n            }\n        };\n        sweep(sweep,\
    \ 0);\n        ck(bool(s) == (best != 999));\n        if (s) {\n            ck(s->time\
    \ == best);\n            V seen(m);\n            for (auto tr : s->trips) {\n\
    \                int x = a[tr.agent];\n                ck(abs(x - tr.first) +\
    \ abs(tr.first - tr.last) <= s->time);\n                for (int i = 0; i < m;\
    \ ++i)\n                    if (min({x, int(tr.first), int(tr.last)}) <= p[i]\
    \ &&\n                        p[i] <= max({x, int(tr.first), int(tr.last)}))\n\
    \                        seen[i] = 1;\n            }\n            ck(find(seen.begin(),\
    \ seen.end(), 0) == seen.end());\n        }\n        V cap(n);\n        vector<pair<int,\
    \ int>> f;\n        for (int j = 0; j < n; ++j) {\n            cap[j] = int(rng()\
    \ % 4);\n            f.emplace_back(a[j], cap[j]);\n        }\n        best =\
    \ 999;\n        auto assign = [&](auto &&self, int i, int c) -> void {\n     \
    \       if (i == m) {\n                best = min(best, c);\n                return;\n\
    \            }\n            for (int v = 0; v < n; ++v)\n                if (cap[v])\
    \ {\n                    --cap[v];\n                    self(self, i + 1, c +\
    \ abs(a[v] - p[i]));\n                    ++cap[v];\n                }\n     \
    \   };\n        assign(assign, 0, 0);\n        auto opt = line_repair_depots(p,\
    \ f);\n        ck(bool(opt) == (best != 999));\n        if (opt)\n           \
    \ ck(*opt == best);\n    }\n}\nint main() {\n    std::mt19937 rng(20261225);\n\
    \    slide();\n    lines(rng);\n    for (int n = 1; n <= 6; ++n)\n        for\
    \ (int rep = 0; rep < (n == 6 ? 5 : 9); ++rep) {\n            V p(n, -1);\n  \
    \          for (int i = 1; i < n; ++i)\n                p[i] = int(rng() % i);\n\
    \            hole(p);\n            orient(p);\n            phone(p);\n       \
    \     collect(p);\n            shipments(p, rng);\n        }\n    V p{-1, 0, 1},\
    \ req{0, 0, 1};\n    vector<U> a{0, 0, UINT64_MAX}, k{0, 2, 1};\n    ck(tree_pebble_gather(p,\
    \ a, k).collected == UINT64_MAX / 2);\n    a[1] = 1;\n    ck(tree_pebble_gather(p,\
    \ a, k).collected == UINT64_MAX / 2 + 1);\n    bool overflow = false;\n    try\
    \ {\n        (void)tree_packet_evacuation(p, a);\n    } catch (const overflow_error\
    \ &) {\n        overflow = true;\n    }\n    ck(overflow);\n    ck(line_repair_depots(V{INT32_MIN},\
    \ {{INT32_MAX, 1}}) == 4294967295LL);\n    ck(line_sweep_agents(V{INT32_MIN},\
    \ V{INT32_MAX})->time == 4294967295LL);\n    try {\n        tree_telephone_inform(V{-1,\
    \ 2, 1}, req);\n        ck(false);\n    } catch (const invalid_argument &) {\n\
    \    }\n    int n = 200000;\n    V chain(n), m(n);\n    iota(chain.begin(), chain.end(),\
    \ -1);\n    m.back() = 1;\n    vector<U> stock(n);\n    stock.back() = 1000;\n\
    \    ck(tree_telephone_inform(chain, m).rounds == n - 1 &&\n       tree_packet_evacuation(chain,\
    \ stock).rounds == U(n + 998));\n    cout << \"sequence transport: \" << queries\
    \ << \" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/TreeHoleSlide.hpp\"\n#include \"../../daily/algorithm/PathIndependentTokenSlide.hpp\"\
    \n#include \"../../daily/algorithm/TreePathReorientation.hpp\"\n#include \"../../daily/algorithm/TreeTelephoneInform.hpp\"\
    \n#include \"../../daily/algorithm/TreePebbleGather.hpp\"\n#include \"../../daily/algorithm/TreePacketEvacuation.hpp\"\
    \n#include \"../../daily/algorithm/TreeCarpoolGather.hpp\"\n#include \"../../daily/algorithm/TreeRadiusCollectionWalk.hpp\"\
    \n#include \"../../daily/algorithm/LineSweepAgents.hpp\"\n#include \"../../daily/algorithm/LineRepairDepots.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <numeric>\n\
    #include <set>\n#include <functional>\n#include <random>\n\nusing namespace std;\n\
    using namespace eez::daily;\nusing V = vector<int>;\nusing U = uint64_t;\nusing\
    \ M = vector<vector<int>>;\nlong long queries = 0;\nvoid ck(bool ok) {\n    ++queries;\n\
    \    assert(ok);\n    if (!ok)\n        abort();\n}\nV bits(int n, int m) {\n\
    \    V x(n);\n    for (int i = 0; i < n; ++i)\n        x[i] = (m >> i) & 1;\n\
    \    return x;\n}\nM adj(const V &p) {\n    M g(p.size());\n    for (int i = 0;\
    \ i < int(p.size()); ++i)\n        if (p[i] >= 0) {\n            g[i].push_back(p[i]);\n\
    \            g[p[i]].push_back(i);\n        }\n    return g;\n}\ntemplate <class\
    \ S, class F> map<S, int> bfs(S start, F gen) {\n    queue<S> q;\n    map<S, int>\
    \ dist;\n    q.push(start);\n    dist[start] = 0;\n    while (!q.empty()) {\n\
    \        auto s = q.front();\n        q.pop();\n        auto visit = [&](const\
    \ S &y) {\n            if (dist.emplace(y, dist.at(s) + 1).second)\n         \
    \       q.push(y);\n        };\n        gen(s, visit);\n    }\n    return dist;\n\
    }\nvoid hole(const V &p) {\n    auto g = adj(p);\n    V a(p.size());\n    iota(a.begin(),\
    \ a.end(), 0);\n    a[0] = -1;\n    if (a.size() > 3)\n        a[2] = a[1];\n\
    \    auto d = bfs(a, [&](V s, auto add) {\n        auto u = int(find(s.begin(),\
    \ s.end(), -1) - s.begin());\n        for (int v : g[u]) {\n            swap(s[u],\
    \ s[v]);\n            add(s);\n            swap(s[u], s[v]);\n        }\n    });\n\
    \    V b = a;\n    sort(b.begin(), b.end());\n    do {\n        auto r = tree_hole_slide(p,\
    \ a, b);\n        ck(bool(r) == bool(d.count(b)));\n        if (!r)\n        \
    \    continue;\n        ck(int(r->size()) - 1 == d.at(b));\n        auto s = a;\n\
    \        for (size_t j = 1; j < r->size(); ++j) {\n            int u = r->at(j\
    \ - 1), v = r->at(j);\n            ck(s[u] == -1 && find(g[u].begin(), g[u].end(),\
    \ v) != g[u].end());\n            swap(s[u], s[v]);\n        }\n        ck(s ==\
    \ b);\n    } while (next_permutation(b.begin(), b.end()));\n}\nvoid slide() {\n\
    \    for (int n = 0; n <= 9; ++n)\n        for (int a = 0; a < (1 << n); ++a)\n\
    \            if (!(a & (a >> 1))) {\n                auto d = bfs(a, [n](int s,\
    \ auto add) {\n                    for (int i = 0; i + 1 < n; ++i)\n         \
    \               if (((s >> i) ^ (s >> (i + 1))) & 1) {\n                     \
    \       int v = s ^ (3 << i);\n                            if (!(v & (v >> 1)))\n\
    \                                add(v);\n                        }\n        \
    \        });\n                for (int b = 0; b < (1 << n); ++b)\n           \
    \         if (!(b & (b >> 1))) {\n                        auto r = path_independent_token_slide(bits(n,\
    \ a), bits(n, b));\n                        ck(bool(r) == bool(d.count(b)));\n\
    \                        if (!r)\n                            continue;\n    \
    \                    ck(r->moves == U(d.at(b)));\n                        int\
    \ cur = a;\n                        for (auto [u, v] : r->runs)\n            \
    \                while (u != v) {\n                                int w = u +\
    \ (v > u ? 1 : -1);\n                                ck((cur >> u & 1) && !(cur\
    \ >> w & 1));\n                                cur ^= (1 << u) | (1 << w);\n \
    \                               ck(!(cur & (cur >> 1)));\n                   \
    \             u = w;\n                            }\n                        ck(cur\
    \ == b);\n                    }\n            }\n}\nvoid orient(const V &p) {\n\
    \    int n = int(p.size());\n    auto g = adj(p);\n    for (int a = 0; a < (1\
    \ << n); a += 2) {\n        auto d = bfs(a, [&](int s, auto add) {\n         \
    \   for (int start = 0; start < n; ++start) {\n                auto walk = [&](auto\
    \ &&self, int u, int par, int mask) -> void {\n                    if (mask)\n\
    \                        add(s ^ mask);\n                    for (int v : g[u])\n\
    \                        if (v != par) {\n                            int e =\
    \ p[u] == v ? u : v;\n                            if (bool((s >> e) & 1) == (e\
    \ == u))\n                                self(self, v, u, mask ^ (1 << e));\n\
    \                        }\n                };\n                walk(walk, start,\
    \ -1, 0);\n            }\n        });\n        for (int b = 0; b < (1 << n); b\
    \ += 2) {\n            auto r = tree_path_reorient(p, bits(n, a), bits(n, b));\n\
    \            ck(int(r.size()) == d.at(b));\n            int s = a;\n         \
    \   for (auto &row : r) {\n                int flip = 0;\n                for\
    \ (size_t i = 1; i < row.size(); ++i) {\n                    int u = row[i - 1],\
    \ v = row[i], e = p[u] == v ? u : v;\n                    ck((p[u] == v || p[v]\
    \ == u) && ((s >> e & 1) == (e == u)));\n                    flip ^= 1 << e;\n\
    \                }\n                s ^= flip;\n            }\n            ck(s\
    \ == b);\n        }\n    }\n}\nvoid phone(const V &p) {\n    int n = int(p.size());\n\
    \    auto g = adj(p);\n    auto d = bfs(1, [&](int s, auto add) {\n        auto\
    \ next = [&](auto &&self, int v, int ns) -> void {\n            if (v == n) {\n\
    \                add(ns);\n                return;\n            }\n          \
    \  self(self, v + 1, ns);\n            if (s >> v & 1)\n                for (int\
    \ u : g[v])\n                    if (!(ns >> u & 1))\n                       \
    \ self(self, v + 1, ns | 1 << u);\n        };\n        next(next, 0, s);\n   \
    \ });\n    for (int marks = 0; marks < (1 << n); ++marks) {\n        int opt =\
    \ n;\n        for (auto [s, k] : d)\n            if ((s & marks) == marks)\n \
    \               opt = min(opt, k);\n        auto r = tree_telephone_inform(p,\
    \ bits(n, marks));\n        ck(r.rounds == opt);\n        sort(r.calls.begin(),\
    \ r.calls.end());\n        int s = 1;\n        for (int t = 1; t <= r.rounds;\
    \ ++t) {\n            int ns = s, used = 0;\n            for (auto [rt, u, v]\
    \ : r.calls)\n                if (rt == t) {\n                    ck((s >> u &\
    \ 1) && !(ns >> v & 1) && !(used >> u & 1) && p[v] == u);\n                  \
    \  used |= 1 << u;\n                    ns |= 1 << v;\n                }\n   \
    \         s = ns;\n        }\n        ck((s & marks) == marks);\n    }\n}\nvoid\
    \ collect(const V &p) {\n    int n = int(p.size());\n    auto g = adj(p);\n  \
    \  M dist(n, V(n, n));\n    for (int i = 0; i < n; ++i) {\n        dist[i][i]\
    \ = 0;\n        for (int v : g[i])\n            dist[i][v] = 1;\n    }\n    for\
    \ (int k = 0; k < n; ++k)\n        for (int i = 0; i < n; ++i)\n            for\
    \ (int j = 0; j < n; ++j)\n                dist[i][j] = min(dist[i][j], dist[i][k]\
    \ + dist[k][j]);\n    for (int rad = 0; rad <= n; ++rad) {\n        V mask(n);\n\
    \        for (int i = 0; i < n; ++i)\n            for (int j = 0; j < n; ++j)\n\
    \                if (dist[i][j] <= rad)\n                    mask[i] |= 1 << j;\n\
    \        V opt(1 << n, 2 * n);\n        for (int start = 0; start < n; ++start)\
    \ {\n            auto d = bfs(pair{start, mask[start]}, [&](pair<int, int> s,\
    \ auto add) {\n                for (int v : g[s.first])\n                    add({v,\
    \ mask[v] | s.second});\n            });\n            for (auto [s, k] : d)\n\
    \                if (s.first == start)\n                    for (int sub = s.second;;\
    \ sub = (sub - 1) & s.second) {\n                        opt[sub] = min(opt[sub],\
    \ k);\n                        if (!sub)\n                            break;\n\
    \                    }\n        }\n        for (int m = 0; m < (1 << n); ++m)\
    \ {\n            auto r = tree_radius_collection_walk(p, bits(n, m), rad);\n \
    \           ck(int(r.size()) == 1 + opt[m] && r.front() == r.back());\n      \
    \      int seen = 0;\n            for (size_t i = 0; i < r.size(); ++i) {\n  \
    \              seen |= mask[r[i]];\n                if (i)\n                 \
    \   ck(dist[r[i - 1]][r[i]] == 1);\n            }\n            ck((seen & m) ==\
    \ m);\n        }\n    }\n}\nvoid shipments(const V &p, mt19937 &rng) {\n    int\
    \ n = int(p.size());\n    for (int rep = 0; rep < 24; ++rep) {\n        V a(n),\
    \ factor(n);\n        int mass = 0;\n        for (int j = 0; j < 4; ++j) {\n \
    \           ++a[rng() % n];\n            ++mass;\n        }\n        for (auto\
    \ &k : factor) {\n            k = 1 + int(rng() % 3);\n        }\n        vector<U>\
    \ x(a.begin(), a.end()), k(factor.begin(), factor.end());\n        auto pebbles\
    \ = bfs(a, [&](V s, auto add) {\n            for (int v = 1; v < n; ++v)\n   \
    \             if (s[v] >= factor[v]) {\n                    s[v] -= factor[v];\n\
    \                    ++s[p[v]];\n                    add(s);\n               \
    \     --s[p[v]];\n                    s[v] += factor[v];\n                }\n\
    \        });\n        int best = 0;\n        for (auto &kv : pebbles)\n      \
    \      best = max(best, kv.first[0]);\n        auto pe = tree_pebble_gather(p,\
    \ x, k);\n        ck(pe.collected == U(best));\n        V play = a;\n        for\
    \ (int v = n - 1; v > 0; --v) {\n            int batches = int(pe.trips[v]);\n\
    \            ck(play[v] >= batches * factor[v]);\n            play[v] -= batches\
    \ * factor[v];\n            play[p[v]] += batches;\n        }\n        ck(play[0]\
    \ == best);\n        auto cars = bfs(a, [&](V s, auto add) {\n            for\
    \ (int v = 1; v < n; ++v)\n                for (int j = 1; j <= min(factor[v],\
    \ s[v]); ++j) {\n                    s[v] -= j;\n                    s[p[v]] +=\
    \ j;\n                    add(s);\n                    s[p[v]] -= j;\n       \
    \             s[v] += j;\n                }\n        });\n        V goal(n);\n\
    \        goal[0] = mass;\n        auto car = tree_carpool_gather(p, x, k);\n \
    \       ck(car.trips == U(cars.at(goal)));\n        auto pack = bfs(a, [&](const\
    \ V &s, auto add) {\n            for (int m = 0; m < (1 << (n - 1)); ++m) {\n\
    \                V tmp = s;\n                bool ok = true;\n               \
    \ for (int v = 1; v < n; ++v)\n                    if (m >> (v - 1) & 1) {\n \
    \                       if (!s[v]) {\n                            ok = false;\n\
    \                            break;\n                        }\n             \
    \           --tmp[v];\n                        ++tmp[p[v]];\n                \
    \    }\n                if (ok)\n                    add(tmp);\n            }\n\
    \        });\n        auto q = tree_packet_evacuation(p, x);\n        ck(q.rounds\
    \ == U(pack.at(goal)));\n        set<pair<int, U>> occupied;\n        for (int\
    \ v = 1; v < n; ++v)\n            for (U j = 0; j < x[v]; ++j) {\n           \
    \     U tick = q.first[v] + j;\n                vector<int> path;\n          \
    \      for (int u = v; u; u = p[u])\n                    path.push_back(u);\n\
    \                reverse(path.begin(), path.end());\n                for (int\
    \ step : path) {\n                    ck(tick > 0 && occupied.emplace(step, tick).second);\n\
    \                    --tick;\n                }\n            }\n    }\n}\nvoid\
    \ lines(mt19937 &rng) {\n    for (int rep = 0; rep < 1800; ++rep) {\n        int\
    \ n = rng() % 5, m = rng() % 6;\n        V a(n), p(m);\n        for (auto &x :\
    \ a)\n            x = int(rng() % 9) - 4;\n        for (auto &x : p)\n       \
    \     x = int(rng() % 9) - 4;\n        auto s = line_sweep_agents(a, p);\n   \
    \     int best = 999;\n        V left = a, right = a;\n        auto sweep = [&](auto\
    \ &&self, int i) -> void {\n            if (i == m) {\n                int tm\
    \ = 0;\n                for (int v = 0; v < n; ++v)\n                    tm =\
    \ max(tm, right[v] - left[v] + min(right[v] - a[v], a[v] - left[v]));\n      \
    \          best = min(best, tm);\n                return;\n            }\n   \
    \         for (int v = 0; v < n; ++v) {\n                int l = left[v], r =\
    \ right[v];\n                left[v] = min(l, p[i]);\n                right[v]\
    \ = max(r, p[i]);\n                self(self, i + 1);\n                left[v]\
    \ = l;\n                right[v] = r;\n            }\n        };\n        sweep(sweep,\
    \ 0);\n        ck(bool(s) == (best != 999));\n        if (s) {\n            ck(s->time\
    \ == best);\n            V seen(m);\n            for (auto tr : s->trips) {\n\
    \                int x = a[tr.agent];\n                ck(abs(x - tr.first) +\
    \ abs(tr.first - tr.last) <= s->time);\n                for (int i = 0; i < m;\
    \ ++i)\n                    if (min({x, int(tr.first), int(tr.last)}) <= p[i]\
    \ &&\n                        p[i] <= max({x, int(tr.first), int(tr.last)}))\n\
    \                        seen[i] = 1;\n            }\n            ck(find(seen.begin(),\
    \ seen.end(), 0) == seen.end());\n        }\n        V cap(n);\n        vector<pair<int,\
    \ int>> f;\n        for (int j = 0; j < n; ++j) {\n            cap[j] = int(rng()\
    \ % 4);\n            f.emplace_back(a[j], cap[j]);\n        }\n        best =\
    \ 999;\n        auto assign = [&](auto &&self, int i, int c) -> void {\n     \
    \       if (i == m) {\n                best = min(best, c);\n                return;\n\
    \            }\n            for (int v = 0; v < n; ++v)\n                if (cap[v])\
    \ {\n                    --cap[v];\n                    self(self, i + 1, c +\
    \ abs(a[v] - p[i]));\n                    ++cap[v];\n                }\n     \
    \   };\n        assign(assign, 0, 0);\n        auto opt = line_repair_depots(p,\
    \ f);\n        ck(bool(opt) == (best != 999));\n        if (opt)\n           \
    \ ck(*opt == best);\n    }\n}\nint main() {\n    std::mt19937 rng(20261225);\n\
    \    slide();\n    lines(rng);\n    for (int n = 1; n <= 6; ++n)\n        for\
    \ (int rep = 0; rep < (n == 6 ? 5 : 9); ++rep) {\n            V p(n, -1);\n  \
    \          for (int i = 1; i < n; ++i)\n                p[i] = int(rng() % i);\n\
    \            hole(p);\n            orient(p);\n            phone(p);\n       \
    \     collect(p);\n            shipments(p, rng);\n        }\n    V p{-1, 0, 1},\
    \ req{0, 0, 1};\n    vector<U> a{0, 0, UINT64_MAX}, k{0, 2, 1};\n    ck(tree_pebble_gather(p,\
    \ a, k).collected == UINT64_MAX / 2);\n    a[1] = 1;\n    ck(tree_pebble_gather(p,\
    \ a, k).collected == UINT64_MAX / 2 + 1);\n    bool overflow = false;\n    try\
    \ {\n        (void)tree_packet_evacuation(p, a);\n    } catch (const overflow_error\
    \ &) {\n        overflow = true;\n    }\n    ck(overflow);\n    ck(line_repair_depots(V{INT32_MIN},\
    \ {{INT32_MAX, 1}}) == 4294967295LL);\n    ck(line_sweep_agents(V{INT32_MIN},\
    \ V{INT32_MAX})->time == 4294967295LL);\n    try {\n        tree_telephone_inform(V{-1,\
    \ 2, 1}, req);\n        ck(false);\n    } catch (const invalid_argument &) {\n\
    \    }\n    int n = 200000;\n    V chain(n), m(n);\n    iota(chain.begin(), chain.end(),\
    \ -1);\n    m.back() = 1;\n    vector<U> stock(n);\n    stock.back() = 1000;\n\
    \    ck(tree_telephone_inform(chain, m).rounds == n - 1 &&\n       tree_packet_evacuation(chain,\
    \ stock).rounds == U(n + 998));\n    cout << \"sequence transport: \" << queries\
    \ << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TreeHoleSlide.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/PathIndependentTokenSlide.hpp
  - daily/algorithm/TreePathReorientation.hpp
  - daily/algorithm/TreeTelephoneInform.hpp
  - daily/algorithm/TreePebbleGather.hpp
  - daily/algorithm/TreePacketEvacuation.hpp
  - daily/algorithm/TreeCarpoolGather.hpp
  - daily/algorithm/TreeRadiusCollectionWalk.hpp
  - daily/algorithm/LineSweepAgents.hpp
  - daily/algorithm/LineRepairDepots.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch01.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:59:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch01.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch01.cpp
- /library/tests/sequence_transport/batch01.cpp.html
title: tests/sequence_transport/batch01.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BracketPathAttendancePurchases.hpp
    title: "\u5B8C\u5168\u4E8C\u5206\u6728\u306E\u6839\u8449\u30D1\u30B9\u306B\u9078\
      \u629E\u6570\u4E0B\u9650\u3092\u8AB2\u3059\u6700\u5C0F\u91CD\u307F\u9078\u629E"
  - icon: ':warning:'
    path: daily/algorithm/CircularCapacityUnitHandoffs.hpp
    title: "\u5BB9\u91CF\u4ED8\u304D\u5186\u74B0\u306E\u65B9\u5411\u6307\u5B9A\u5358\
      \u4F4D\u79FB\u9001\u306E\u53CD\u5FA9\u5F8C\u306E\u7DCF\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/ConcaveFareReassignmentLoss.hpp
    title: "\u51F9\u8CBB\u7528\u306E\u59CB\u7D42\u70B9\u5BFE\u5FDC\u4ED8\u3051\u306B\
      \u3088\u308B\u7DCF\u8CBB\u7528\u6700\u5C0F\u5316\u306E\u6539\u5584\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/CyclicGroupCapacityRides.hpp
    title: "\u5BB9\u91CF\u4E0A\u9650\u4ED8\u304D\u5DE1\u56DE\u63A5\u982D\u8F9E\u79FB\
      \u52D5\u306E\u7D2F\u8A08\u9078\u629E\u8981\u7D20\u91CD\u307F"
  - icon: ':warning:'
    path: daily/algorithm/IrredundantPositiveRoadMetric.hpp
    title: "\u5168\u9802\u70B9\u5BFE\u6B63\u8DDD\u96E2\u884C\u5217\u3092\u5B9F\u73FE\
      \u3059\u308B\u6700\u5C0F\u91CD\u307F\u30B0\u30E9\u30D5"
  - icon: ':warning:'
    path: daily/algorithm/LateSectionAccelerations.hpp
    title: "\u89E3\u7981\u6642\u523B\u5F8C\u306E\u500D\u901F\u5316\u533A\u9593\u6570\
      \u4E0A\u9650\u4ED8\u304D\u6700\u77ED\u79FB\u52D5\u6642\u9593"
  - icon: ':warning:'
    path: daily/algorithm/LeafDeparturesUntilTarget.hpp
    title: "\u8449\u524A\u9664\u3067\u6307\u5B9A\u9802\u70B9\u3092\u9664\u53BB\u3067\
      \u304D\u308B\u307E\u3067\u306E\u6700\u5C11\u9802\u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NoPassingCruiseSpeed.hpp
    title: "\u524D\u306E\u8D70\u8005\u3092\u8FFD\u3044\u8D8A\u3055\u306A\u3044\u6700\
      \u5927\u4E00\u5B9A\u901F\u5EA6"
  - icon: ':warning:'
    path: daily/algorithm/OneWayTransferExitOnLine.hpp
    title: "\u6570\u76F4\u7DDA\u4E0A\u306E\u59CB\u7D42\u70B9\u5BFE\u306E\u7121\u6599\
      \u8EE2\u9001\u5148\u3092\u5171\u901A\u306B\u9078\u3076\u8DDD\u96E2\u548C\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PriorityPrefixServiceLineup.hpp
    title: "\u5217\u306E\u9806\u5E8F\u5236\u7D04\u306E\u6700\u5927\u63A5\u982D\u8F9E\
      \u3092\u6E80\u305F\u3059\u8F9E\u66F8\u9806\u6700\u5C0F\u30C8\u30DD\u30ED\u30B8\
      \u30AB\u30EB\u9806\u5E8F"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ConcaveFareReassignmentLoss.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConcaveFareReassignmentLoss.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ConcaveFareReassignmentLoss.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct ConcaveFareReassignmentLoss\
    \ {\n    using I=std::int64_t;struct Group{int from,to;std::uint32_t count;};\n\
    \    static int loss(int n,std::span<const Group> groups,int mod=1000002013){\n\
    \        using namespace transport_detail;check(n>0&&mod>0);(void)size(groups.size());\n\
    \        auto fare=[&](int d){return (I(n)*d-I(d)*(d-1)/2)%mod;};\n        std::vector<std::tuple<int,int,std::uint32_t>>\
    \ events;I ans=0;\n        for(auto[a,b,c]:groups){check(0<=a&&a<b&&b<n);if(c){events.emplace_back(a,0,c);events.emplace_back(b,1,c);ans=(ans+fare(b-a)*(c%std::uint32_t(mod)))%mod;}}\n\
    \        std::sort(events.begin(),events.end());std::vector<std::pair<int,std::uint32_t>>\
    \ open;\n        for(auto[x,close,c]:events){if(!close){open.emplace_back(x,c);continue;}while(c){auto\
    \ &[a,k]=open.back();auto z=std::min(k,c);\n                ans=(ans-fare(x-a)*(z%std::uint32_t(mod)))%mod;c-=z;k-=z;if(k==0)open.pop_back();}}\n\
    \        return int((ans+mod)%mod);\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/CyclicGroupCapacityRides.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGroupCapacityRides.hpp.html\n\
    #line 4 \"daily/algorithm/CyclicGroupCapacityRides.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CyclicGroupCapacityRides {\n    using U=std::uint64_t;struct Result{U\
    \ boardings;int next;};\n    static Result run(std::span<const std::uint32_t>\
    \ a,U cap,U rides){\n        using namespace transport_detail;int n=size(a.size());check(n>0);for(auto\
    \ v:a)check(v>0&&v<=cap);\n        std::vector<int> next(n);std::vector<U> load(n),seen(n),before(n);std::vector<bool>\
    \ done(n);\n        std::size_t r=0;U sum=0;for(std::size_t l=0;l<a.size();++l){while(r-l<a.size()&&a[r%a.size()]<=cap-sum){sum+=a[r%a.size()];++r;}\n\
    \            load[l]=sum;next[l]=int(r%a.size());sum-=a[l];}\n        int h=0;U\
    \ count=0,total=0;while(count<rides&&!done[h]){done[h]=true;seen[h]=count;before[h]=total;total=add(total,load[h]);h=next[h];++count;}\n\
    \        if(count<rides){U len=count-seen[h],gain=total-before[h],q=(rides-count)/len;\n\
    \            if(q&&gain>(std::numeric_limits<U>::max()-total)/q)throw std::overflow_error(\"\
    cumulative boardings\");\n            total+=q*gain;count+=q*len;while(count<rides){total=add(total,load[h]);h=next[h];++count;}}\n\
    \        return {total,h};\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LateSectionAccelerations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LateSectionAccelerations.hpp.html\n\
    #line 4 \"daily/algorithm/LateSectionAccelerations.hpp\"\n#include <functional>\n\
    \nnamespace eez::daily {\nstruct LateSectionAccelerations {\n    using U=std::uint64_t;\n\
    \    static U twice_time(std::span<const std::uint32_t> a,U unlock,std::size_t\
    \ limit){\n        using namespace transport_detail;(void)size(a.size());U base=0;std::vector<U>\
    \ gains;for(auto d:a){U end=add(base,2*U(d));\n            if(end>unlock)gains.push_back(end-std::max(base,unlock));\n\
    \            base=end;}\n        std::sort(gains.begin(),gains.end(),std::greater<U>{});U\
    \ save=0;for(std::size_t i=0;i<std::min(limit,gains.size());++i)save+=gains[i];\n\
    \        return add(base,base-save);\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/NoPassingCruiseSpeed.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingCruiseSpeed.hpp.html\n\
    #line 4 \"daily/algorithm/NoPassingCruiseSpeed.hpp\"\n#include <numeric>\n#include\
    \ <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct NoPassingCruiseSpeed\
    \ {\n    using U=std::uint64_t;struct Leader{std::uint32_t position,speed;};\n\
    \    static std::optional<std::pair<U,U>> maximum(std::uint32_t goal,std::span<const\
    \ Leader> leaders){\n        using transport_detail::check;check(goal>0);U time_num=0,time_den=1;for(auto[x,s]:leaders){check(x<goal&&s>0);U\
    \ d=goal-x;\n            if(d*time_den>time_num*s){time_num=d;time_den=s;}}\n\
    \        if(leaders.empty())return {};\n        U u=U(goal)*time_den,g=std::gcd(u,time_num);return\
    \ std::pair<U,U>{u/g,time_num/g};\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/BracketPathAttendancePurchases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BracketPathAttendancePurchases.hpp.html\n\
    #line 4 \"daily/algorithm/BracketPathAttendancePurchases.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily {\nstruct BracketPathAttendancePurchases {\n    using U=std::uint64_t;\n\
    \    static U minimum(std::span<const int> miss,std::span<const std::uint32_t>\
    \ price){\n        using namespace transport_detail;(void)size(miss.size());std::size_t\
    \ n=miss.size();check(n>0&&std::has_single_bit(n)&&price.size()==n-1);\n     \
    \   int h=static_cast<int>(std::bit_width(n)-1);for(int m:miss)check(m>=0);constexpr\
    \ U inf=std::numeric_limits<U>::max();\n        std::vector<std::vector<U>> dp(n*2,std::vector<U>(h+2,inf));\n\
    \        for(std::size_t i=0;i<n;++i)for(int j=0;j<=std::min(miss[i],h);++j)dp[n+i][j]=0;\n\
    \        for(std::size_t i=n;i-->1;){for(int j=0;j<=h;++j){auto both=[&](int k,U\
    \ cost){U a=dp[2*i][k],b=dp[2*i+1][k];return a==inf||b==inf?inf:a+b+cost;};\n\
    \                dp[i][j]=std::min(both(j,price[i-1]),both(j+1,0));}}\n      \
    \  return dp[1][0];\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IrredundantPositiveRoadMetric.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IrredundantPositiveRoadMetric.hpp.html\n\
    #line 6 \"daily/algorithm/IrredundantPositiveRoadMetric.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct IrredundantPositiveRoadMetric {\n    using U=std::uint64_t;struct\
    \ Plan{std::vector<std::tuple<int,int,U>> edges;U total=0;};\n    static std::optional<Plan>\
    \ realize(const std::vector<std::vector<U>>&d){\n        using namespace transport_detail;int\
    \ n=size(d.size());for(auto&r:d)check(r.size()==d.size());\n        for(int i=0;i<n;++i){if(d[i][i])return\
    \ {};for(int j=0;j<i;++j)if(!d[i][j]||d[i][j]!=d[j][i])return {};}\n        Plan\
    \ a;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto w=d[i][j];bool split=false;for(int\
    \ k=0;k<n;++k)if(k!=i&&k!=j&&d[i][k]<=w){\n                U need=w-d[i][k];if(d[k][j]<need)return\
    \ {};if(d[k][j]==need)split=true;}\n            if(!split)a.edges.emplace_back(j,i,w);}\n\
    \        for(auto [u,v,w]:a.edges){(void)u;(void)v;a.total=add(a.total,w);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LeafDeparturesUntilTarget.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafDeparturesUntilTarget.hpp.html\n\
    #line 4 \"daily/algorithm/LeafDeparturesUntilTarget.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct LeafDeparturesUntilTarget {\n    static std::vector<int> counts(std::span<const\
    \ int> p){\n        transport_detail::Tree t(p);std::vector<int> sub(t.n,1),largest(t.n),ans(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it;if(p[u]>=0){sub[p[u]]+=sub[u];largest[p[u]]=std::max(largest[p[u]],sub[u]);}}\n\
    \        for(int i=0;i<t.n;++i)ans[i]=t.n-std::max(largest[i],t.n-sub[i]);\n \
    \       return ans;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneWayTransferExitOnLine.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTransferExitOnLine.hpp.html\n\
    #line 4 \"daily/algorithm/OneWayTransferExitOnLine.hpp\"\n#include <cstdlib>\n\
    #line 6 \"daily/algorithm/OneWayTransferExitOnLine.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct OneWayTransferExitOnLine {\n    using I=std::int64_t;using Trip=std::pair<std::int32_t,std::int32_t>;struct\
    \ Result{I total,exit;};\n    static Result minimum(std::span<const Trip> trips){\n\
    \        (void)transport_detail::size(trips.size());std::vector<std::pair<I,int>>\
    \ events;I base=0;\n        for(auto[a,b]:trips){I d=std::abs(I(a)-b),h=d-std::abs(I(a));base+=d;if(h>0){events.emplace_back(I(b)-h,1);events.emplace_back(b,-2);events.emplace_back(I(b)+h,1);}}\n\
    \        std::sort(events.begin(),events.end());I pos=0,last=0,slope=0,value=0,best=0;for(auto[x,change]:events){value+=slope*(x-last);\n\
    \            if(value>best){best=value;pos=x;}slope+=change;last=x;}\n       \
    \ return {base-best,pos};\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PriorityPrefixServiceLineup.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityPrefixServiceLineup.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 4 \"daily/graph/TopologicalSort.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/TopologicalSort.hpp\"\
    \n#include <queue>\n#line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits\
    \ the repeated closing vertex\n    bool unique; // false if the graph is cyclic\n\
    \    bool acyclic() const { return cycle.empty(); }\n};\n\ninline TopologicalOrder\
    \ topological_sort(const std::vector<std::vector<int>>& g,\n                 \
    \                        bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n\
    \    std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int\
    \ v : row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn\
    \ = [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v])\
    \ q.push(v);\n        while (!q.empty()) {\n            r.unique &= q.size() ==\
    \ 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n           \
    \ for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/algorithm/PriorityPrefixServiceLineup.hpp\"\
    \n\nnamespace eez::daily {\nstruct PriorityPrefixServiceLineup {\n    struct Result{std::size_t\
    \ prefix;std::vector<int> order;};\n    static Result solve(int n,const std::vector<std::vector<int>>&a){\n\
    \        using transport_detail::check;check(n>=0);for(auto&r:a)for(int x:r)check(x>=0&&x<n);\n\
    \        auto order=[&](std::size_t k,bool lex){std::vector<std::vector<int>>g(n);for(std::size_t\
    \ i=0;i<k;++i)for(std::size_t j=1;j<a[i].size();++j)g[a[i][j-1]].push_back(a[i][j]);\n\
    \            return topological_sort(g,lex);};\n        std::size_t l=0,r=a.size();while(l<r){auto\
    \ m=l+(r-l)/2+(r-l)%2;if(order(m,false).acyclic())l=m;else r=m-1;}\n        return\
    \ {l,order(l,true).order};\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CircularCapacityUnitHandoffs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCapacityUnitHandoffs.hpp.html\n\
    #line 4 \"daily/algorithm/CircularCapacityUnitHandoffs.hpp\"\n#include <string_view>\n\
    \nnamespace eez::daily {\nstruct CircularCapacityUnitHandoffs {\n    using U=std::uint64_t;\n\
    \    static U remaining(std::span<const std::uint32_t> cap,std::string_view dir,U\
    \ minutes){\n        using namespace transport_detail;int n=size(cap.size());check(dir.size()==cap.size());U\
    \ total=0;std::size_t start=0;\n        for(int i=0;i<n;++i){check(cap[i]>0&&(dir[i]=='L'||dir[i]=='R'));total+=cap[i];if(i&&dir[i]!=dir[i-1])start=std::size_t(i);}\n\
    \        if(!start)return total;\n        for(std::size_t t=0;t<cap.size();){std::size_t\
    \ first=(start+t)%cap.size(),end=first;char d=dir[first];U sum=0;\n          \
    \  do{end=(start+t)%cap.size();sum+=cap[end];++t;}while(t<cap.size()&&dir[(start+t)%cap.size()]==d);\n\
    \            U branch=sum-cap[d=='R'?end:first];total-=std::min(minutes,branch);}\n\
    \        return total;\n    }\n};\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/official2_31.cpp\"\
    \n#include <iomanip>\n#include <iostream>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;int I(){int x;cin>>x;return x;}\nint main(int\
    \ argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();\n    if(id==\"\
    abc074_d\"){using P=IrredundantPositiveRoadMetric;vector<vector<P::U>>d(n,vector<P::U>(n));for(auto&r:d)for(auto&x:r)cin>>x;auto\
    \ a=P::realize(d);if(a)cout<<a->total;else cout<<-1;}\n    else if(id==\"abc333_d\"\
    ){vector<vector<int>>g(n);for(int i=1;i<n;++i){int a=I()-1,b=I()-1;g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t\
    \ j=0;j<q.size();++j)for(int x:g[q[j]])if(x!=p[q[j]]){p[x]=q[j];q.push_back(x);}cout<<LeafDeparturesUntilTarget::counts(p)[0];}\n\
    \    else if(id==\"tele\"){vector<OneWayTransferExitOnLine::Trip>v(n);for(auto&[a,b]:v)cin>>a>>b;cout<<OneWayTransferExitOnLine::minimum(v).total;}\n\
    \    else if(id==\"order\"){int m=I();vector<vector<int>>v(m);for(auto&a:v){a.resize(I());for(auto&i:a)i=I()-1;}for(int\
    \ x:PriorityPrefixServiceLineup::solve(n,v).order)cout<<x+1<<' ';}\n    else if(id==\"\
    milk\"){uint64_t k;string dir;cin>>k>>dir;vector<uint32_t>v(n);for(auto&i:v)cin>>i;cout<<CircularCapacityUnitHandoffs::remaining(v,dir,k);}\n\
    \    else for(int t=1;t<=n;++t){cout<<\"Case #\"<<t<<\": \";\n        if(id==\"\
    tickets\"){int l=I(),m=I();vector<ConcaveFareReassignmentLoss::Group>v(m);for(auto&[a,b,c]:v){a=I()-1;b=I()-1;cin>>c;}cout<<ConcaveFareReassignmentLoss::loss(l,v);}\n\
    \        else if(id==\"park\"){uint64_t k,cap;cin>>k>>cap;vector<uint32_t>v(I());for(auto&i:v)cin>>i;cout<<CyclicGroupCapacityRides::run(v,cap,k).boardings;}\n\
    \        else if(id==\"boost\"){int l=I();uint64_t time;cin>>time;int len=I(),c=I();vector<uint32_t>p(c),a(len);for(auto&i:p)cin>>i;for(int\
    \ i=0;i<len;++i)a[i]=p[i%c];auto out=LateSectionAccelerations::twice_time(a,time,l);if(out%2)cout<<out/2<<\"\
    .5\";else cout<<out/2;}\n        else if(id==\"cruise\"){auto d=uint32_t(I());int\
    \ c=I();vector<NoPassingCruiseSpeed::Leader>a(c);for(auto&[x,v]:a)cin>>x>>v;auto\
    \ out=NoPassingCruiseSpeed::maximum(d,a).value();cout<<fixed<<setprecision(6)<<double(out.first)/double(out.second);}\n\
    \        else if(id==\"cup\"){int h=I(),len=1<<h;vector<int>m(len);for(auto&x:m)x=I();vector<uint32_t>prices(len-1);for(int\
    \ l=len/2;l>0;l/=2)for(int i=0;i<l;++i)cin>>prices[l+i-1];cout<<BracketPathAttendancePurchases::minimum(m,prices);}else\
    \ return 2;\n        cout<<'\\n';}\n}\n"
  code: "#include \"daily/algorithm/ConcaveFareReassignmentLoss.hpp\"\n#include \"\
    daily/algorithm/CyclicGroupCapacityRides.hpp\"\n#include \"daily/algorithm/LateSectionAccelerations.hpp\"\
    \n#include \"daily/algorithm/NoPassingCruiseSpeed.hpp\"\n#include \"daily/algorithm/BracketPathAttendancePurchases.hpp\"\
    \n#include \"daily/algorithm/IrredundantPositiveRoadMetric.hpp\"\n#include \"\
    daily/algorithm/LeafDeparturesUntilTarget.hpp\"\n#include \"daily/algorithm/OneWayTransferExitOnLine.hpp\"\
    \n#include \"daily/algorithm/PriorityPrefixServiceLineup.hpp\"\n#include \"daily/algorithm/CircularCapacityUnitHandoffs.hpp\"\
    \n#include <iomanip>\n#include <iostream>\n#include <string>\nusing namespace\
    \ std;using namespace eez::daily;int I(){int x;cin>>x;return x;}\nint main(int\
    \ argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();\n    if(id==\"\
    abc074_d\"){using P=IrredundantPositiveRoadMetric;vector<vector<P::U>>d(n,vector<P::U>(n));for(auto&r:d)for(auto&x:r)cin>>x;auto\
    \ a=P::realize(d);if(a)cout<<a->total;else cout<<-1;}\n    else if(id==\"abc333_d\"\
    ){vector<vector<int>>g(n);for(int i=1;i<n;++i){int a=I()-1,b=I()-1;g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t\
    \ j=0;j<q.size();++j)for(int x:g[q[j]])if(x!=p[q[j]]){p[x]=q[j];q.push_back(x);}cout<<LeafDeparturesUntilTarget::counts(p)[0];}\n\
    \    else if(id==\"tele\"){vector<OneWayTransferExitOnLine::Trip>v(n);for(auto&[a,b]:v)cin>>a>>b;cout<<OneWayTransferExitOnLine::minimum(v).total;}\n\
    \    else if(id==\"order\"){int m=I();vector<vector<int>>v(m);for(auto&a:v){a.resize(I());for(auto&i:a)i=I()-1;}for(int\
    \ x:PriorityPrefixServiceLineup::solve(n,v).order)cout<<x+1<<' ';}\n    else if(id==\"\
    milk\"){uint64_t k;string dir;cin>>k>>dir;vector<uint32_t>v(n);for(auto&i:v)cin>>i;cout<<CircularCapacityUnitHandoffs::remaining(v,dir,k);}\n\
    \    else for(int t=1;t<=n;++t){cout<<\"Case #\"<<t<<\": \";\n        if(id==\"\
    tickets\"){int l=I(),m=I();vector<ConcaveFareReassignmentLoss::Group>v(m);for(auto&[a,b,c]:v){a=I()-1;b=I()-1;cin>>c;}cout<<ConcaveFareReassignmentLoss::loss(l,v);}\n\
    \        else if(id==\"park\"){uint64_t k,cap;cin>>k>>cap;vector<uint32_t>v(I());for(auto&i:v)cin>>i;cout<<CyclicGroupCapacityRides::run(v,cap,k).boardings;}\n\
    \        else if(id==\"boost\"){int l=I();uint64_t time;cin>>time;int len=I(),c=I();vector<uint32_t>p(c),a(len);for(auto&i:p)cin>>i;for(int\
    \ i=0;i<len;++i)a[i]=p[i%c];auto out=LateSectionAccelerations::twice_time(a,time,l);if(out%2)cout<<out/2<<\"\
    .5\";else cout<<out/2;}\n        else if(id==\"cruise\"){auto d=uint32_t(I());int\
    \ c=I();vector<NoPassingCruiseSpeed::Leader>a(c);for(auto&[x,v]:a)cin>>x>>v;auto\
    \ out=NoPassingCruiseSpeed::maximum(d,a).value();cout<<fixed<<setprecision(6)<<double(out.first)/double(out.second);}\n\
    \        else if(id==\"cup\"){int h=I(),len=1<<h;vector<int>m(len);for(auto&x:m)x=I();vector<uint32_t>prices(len-1);for(int\
    \ l=len/2;l>0;l/=2)for(int i=0;i<l;++i)cin>>prices[l+i-1];cout<<BracketPathAttendancePurchases::minimum(m,prices);}else\
    \ return 2;\n        cout<<'\\n';}\n}"
  dependsOn:
  - daily/algorithm/ConcaveFareReassignmentLoss.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/CyclicGroupCapacityRides.hpp
  - daily/algorithm/LateSectionAccelerations.hpp
  - daily/algorithm/NoPassingCruiseSpeed.hpp
  - daily/algorithm/BracketPathAttendancePurchases.hpp
  - daily/algorithm/IrredundantPositiveRoadMetric.hpp
  - daily/algorithm/LeafDeparturesUntilTarget.hpp
  - daily/algorithm/OneWayTransferExitOnLine.hpp
  - daily/algorithm/PriorityPrefixServiceLineup.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/algorithm/CircularCapacityUnitHandoffs.hpp
  isVerificationFile: false
  path: tests/sequence_transport/official2_31.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/official2_31.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/official2_31.cpp
- /library/tests/sequence_transport/official2_31.cpp.html
title: tests/sequence_transport/official2_31.cpp
---

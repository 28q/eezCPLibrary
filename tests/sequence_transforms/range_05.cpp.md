---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalloonErasureSurvivors.hpp
    title: "\u524A\u9664\u8981\u7D20\u3068\u305D\u306E\u4E21\u96A3\u306E\u7A4D\u306E\
      \u5831\u916C\u306E\u6700\u5927\u5316\uFF08\u6B8B\u5B58\u5217\u6307\u5B9A\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/DyadicLiteralRepaint.hpp
    title: "\u5B8C\u5168\u4E8C\u5206\u6728\u306E\u7BC0\u70B9\u533A\u9593\u3078\u306E\
      \u4E00\u62EC\u4EE3\u5165\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/LeftmostMinSumContractions.hpp
    title: "\u6700\u5C0F\u548C\u306E\u96A3\u63A5\u5BFE\u3092\u5DE6\u512A\u5148\u3067\
      \u7E2E\u7D04\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LowerNeighborErasure.hpp
    title: "\u5024 x\u22121 \u304C\u96A3\u63A5\u3057\u3066\u3044\u308B\u8981\u7D20\
      \ x \u306E\u524A\u9664\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/MexContractionZeroCount.hpp
    title: "\u533A\u9593\u3092 MEX \u4E00\u500B\u306B\u7E2E\u3081\u3066\u6307\u5B9A\
      \u500B\u6570\u306E 0 \u3092\u6B8B\u3059"
  - icon: ':warning:'
    path: daily/algorithm/MonotonePointErasure.hpp
    title: "\u4E21\u96A3\u306E\u5024\u306E\u9593\u306B\u3042\u308B\u8981\u7D20\u306E\
      \u524A\u9664\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PricedIntervalToggles.hpp
    title: "\u8CBB\u7528\u4ED8\u304D\u6307\u5B9A\u533A\u9593\u306E\u30D3\u30C3\u30C8\
      \u53CD\u8EE2\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/StockedPricedIntervalSteps.hpp
    title: "\u4F7F\u7528\u56DE\u6570\u4E0A\u9650\u3068\u8CBB\u7528\u4ED8\u304D\u6307\
      \u5B9A\u533A\u9593 \xB11 \u306E\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/SwapUnitValueAlignment.hpp
    title: "\u96A3\u63A5\u4EA4\u63DB\u3068\u4E00\u70B9\u306E\u5358\u4F4D\u5897\u6E1B\
      \u3092\u7528\u3044\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdWindowActivation.hpp
    title: "1\u306E\u500B\u6570\u304C\u95BE\u5024\u4EE5\u4E0A\u306E\u56FA\u5B9A\u9577\
      \u533A\u9593\u3078\u306E\u4E00\u62EC\u4EE3\u51651\u306B\u3088\u308B\u5217\u5909\
      \u63DB"
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  - icon: ':warning:'
    path: daily/graph/SmallTerminalTJoin.hpp
    title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u91CD\u307F T-join (SmallTerminalTJoin)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BalloonErasureSurvivors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalloonErasureSurvivors.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BalloonErasureAnswer {std::int64_t reward;std::vector<std::size_t>\
    \ erase;};\n// Erasing i earns current_left * current_value * current_right; outside\
    \ neighbors\n// have value one. Keep exactly the requested subsequence (identities\
    \ need not be unique).\ninline std::optional<BalloonErasureAnswer> balloon_erasure_survivors(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t limit=250){\n\
    \    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(n>limit\
    \ || n>500)throw std::length_error(\"balloon DP budget\");\n    std::vector<int>\
    \ a{1};for(int v:p){if(v<0 || v>10000)throw std::out_of_range(\"balloon value\
    \ range\");a.push_back(v);}a.push_back(1);\n    const auto w=n+2;std::vector<std::int64_t>\
    \ value(w*w);std::vector<std::size_t> split(w*w);\n    for(std::size_t len=2;len<w;++len)for(std::size_t\
    \ l=0;l+len<w;++l){\n        const auto r=l+len;std::int64_t best=-1;\n      \
    \  for(auto k=l+1;k<r;++k){\n            auto v=value[l*w+k]+value[k*w+r]+std::int64_t(a[l])*a[k]*a[r];\n\
    \            if(v>best){best=v;split[l*w+r]=k;}\n        }\n        value[l*w+r]=best;\n\
    \    }\n    std::vector<std::int64_t> dp((m+1)*w,-1);std::vector<std::size_t>\
    \ back((m+1)*w);dp[0]=0;\n    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(dp[j*w+l]>=0){\n\
    \        for(auto r=l+1;r<=n;++r)if(a[r]==q[j]){\n            auto v=dp[j*w+l]+value[l*w+r];if(v>dp[(j+1)*w+r]){dp[(j+1)*w+r]=v;back[(j+1)*w+r]=l;}\n\
    \        }\n    }\n    std::int64_t best=-1;std::size_t last=0;\n    for(std::size_t\
    \ i=0;i<=n;++i)if(dp[m*w+i]>=0 && dp[m*w+i]+value[i*w+n+1]>best){best=dp[m*w+i]+value[i*w+n+1];last=i;}\n\
    \    if(best<0)return std::nullopt;\n    std::vector<std::size_t> keep{n+1,last};for(auto\
    \ j=m;j>0;--j){last=back[j*w+last];keep.push_back(last);}\n    std::reverse(keep.begin(),keep.end());BalloonErasureAnswer\
    \ result{best,{}};\n    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{\n\
    \        if(r-l<2)return;\n        auto k=split[l*w+r];self(self,l,k);self(self,k,r);result.erase.push_back(k-1);\n\
    \    };\n    for(std::size_t i=1;i<keep.size();++i)build(build,keep[i-1],keep[i]);\n\
    \    return result;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/DyadicLiteralRepaint.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicLiteralRepaint.hpp.html\n\
    #line 10 \"daily/algorithm/DyadicLiteralRepaint.hpp\"\n#include <utility>\n#line\
    \ 12 \"daily/algorithm/DyadicLiteralRepaint.hpp\"\n\nnamespace eez::daily {\n\
    struct DyadicRepaintStroke{std::size_t node;int color;};\nstruct DyadicRepaintAnswer{std::int64_t\
    \ cost;std::vector<DyadicRepaintStroke> strokes;};\n// Paint any non-disabled\
    \ dyadic tree node in a single literal color for its listed fee.\ninline std::optional<DyadicRepaintAnswer>\
    \ dyadic_literal_repaint(\n        std::span<const int> p,std::span<const int>\
    \ q,std::span<const int> price,std::size_t cell_budget=4'000'000){\n    const\
    \ auto n=p.size();if(n!=q.size() || (n && (n&(n-1))))return std::nullopt;\n  \
    \  if(n>std::size_t(std::numeric_limits<int>::max())/2)throw std::length_error(\"\
    sequence too long\");\n    if(price.size()!=2*n)return std::nullopt;\n    if(!n)return\
    \ DyadicRepaintAnswer{0,{}};\n    std::vector<int> colors(q.begin(),q.end());std::sort(colors.begin(),colors.end());\n\
    \    colors.erase(std::unique(colors.begin(),colors.end()),colors.end());const\
    \ auto c=colors.size(),w=c+1;\n    if(w>cell_budget/(2*n))throw std::length_error(\"\
    dyadic color DP budget\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> d(2*n*w,inf);std::vector<bool> paint(2*n*w);\n\
    \    std::vector<std::size_t> best(2*n,c);\n    for(std::size_t v=2*n;--v;){\n\
    \        if(price[v]<-1)return std::nullopt;\n        auto get=[&](std::size_t\
    \ col)->std::int64_t{\n            if(v>=n)return (col==c?p[v-n]:colors[col])==q[v-n]?0:inf;\n\
    \            auto a=d[2*v*w+col],b=d[(2*v+1)*w+col];return a==inf || b==inf?inf:a+b;\n\
    \        };\n        std::int64_t cheapest=inf;\n        if(price[v]>=0)for(std::size_t\
    \ j=0;j<c;++j){\n            auto base=get(j);if(base!=inf && base+price[v]<cheapest){cheapest=base+price[v];best[v]=j;}\n\
    \        }\n        for(std::size_t j=0;j<w;++j){auto same=get(j);paint[v*w+j]=cheapest<same;d[v*w+j]=std::min(same,cheapest);}\n\
    \    }\n    if(d[w+c]==inf)return std::nullopt;\n    DyadicRepaintAnswer a{d[w+c],{}};std::vector<std::pair<std::size_t,std::size_t>>\
    \ todo;todo.emplace_back(1,c);\n    while(!todo.empty()){\n        auto [v,state]=todo.back();todo.pop_back();\n\
    \        if(paint[v*w+state]){state=best[v];a.strokes.push_back({v,colors[state]});}\n\
    \        if(v<n){todo.emplace_back(2*v+1,state);todo.emplace_back(2*v,state);}\n\
    \    }\n    return a;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/LeftmostMinSumContractions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostMinSumContractions.hpp.html\n\
    #line 8 \"daily/algorithm/LeftmostMinSumContractions.hpp\"\n#include <queue>\n\
    #line 11 \"daily/algorithm/LeftmostMinSumContractions.hpp\"\n#include <tuple>\n\
    #line 13 \"daily/algorithm/LeftmostMinSumContractions.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MinSumContraction {std::size_t left,split,right;std::int64_t value;};\n\
    // Repeatedly merge the adjacent pair with least sum, ties going to the leftmost.\n\
    // Stop at the requested length; test exact equality, not merely sortedness.\n\
    inline std::optional<std::vector<MinSumContraction>> leftmost_min_sum_contractions(\n\
    \        std::span<const int> p,std::span<const std::int64_t> q){\n    const auto\
    \ n=p.size();if(q.size()>n || (!q.size() && n))return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::int64_t> val(p.begin(),p.end());std::vector<std::size_t>\
    \ prev(n),next(n),generation(n);\n    using Item=std::tuple<std::int64_t,std::size_t,std::size_t,std::size_t,std::size_t>;\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> heap;\n  \
    \  auto offer=[&](std::size_t l){if(l<n && next[l]<n){auto r=next[l];heap.emplace(val[l]+val[r],l,r,generation[l],generation[r]);}};\n\
    \    for(std::size_t i=0;i<n;++i){prev[i]=i?i-1:n;next[i]=i+1;}\n    for(std::size_t\
    \ i=0;i<n;++i)offer(i);\n    std::vector<MinSumContraction> ans;\n    while(ans.size()<n-q.size()){\n\
    \        auto [sum,l,r,a,b]=heap.top();heap.pop();\n        if(generation[l]!=a\
    \ || generation[r]!=b || next[l]!=r)continue;\n        ans.push_back({l,r,next[r],sum});++generation[l];++generation[r];\n\
    \        val[l]=sum;next[l]=next[r];if(next[l]!=n)prev[next[l]]=l;\n        offer(prev[l]);offer(l);\n\
    \    }\n    auto i=std::size_t(0);for(auto x:q){if(i==n || val[i]!=x)return std::nullopt;i=next[i];}\n\
    \    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/LowerNeighborErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LowerNeighborErasure.hpp.html\n\
    #line 11 \"daily/algorithm/LowerNeighborErasure.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PredecessorErase{std::size_t index,donor;};\n// Erase one position\
    \ x only while it is adjacent to a survivor with value x-1.\ninline std::optional<std::vector<PredecessorErase>>\
    \ lower_neighbor_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q,std::size_t limit=350){\n    const auto n=p.size(),m=q.size();if(m>n)return\
    \ std::nullopt;\n    if(n>limit || n>2000)throw std::length_error(\"neighbor deletion\
    \ DP budget\");\n    const auto w=n+2,nil=w;std::vector<std::size_t> cut(w*w,nil);\n\
    \    auto can=[&](std::size_t l,std::size_t r){return r==l+1 || cut[l*w+r]!=nil;};\n\
    \    auto donor=[&](std::size_t a,std::size_t k){return a>0 && a<=n && std::int64_t(p[a-1])+1==p[k-1];};\n\
    \    for(std::size_t len=2;len<w;++len)for(std::size_t l=0;l+len<w;++l){\n   \
    \     const auto r=l+len;for(auto k=l+1;k<r;++k)if((donor(l,k)||donor(r,k)) &&\
    \ can(l,k) && can(k,r)){\n            cut[l*w+r]=k;break;\n        }\n    }\n\
    \    std::vector<std::size_t> prev((m+1)*w,nil);prev[0]=0;\n    for(std::size_t\
    \ j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(prev[j*w+l]!=nil){\n        for(auto\
    \ r=l+1;r<=n;++r)if(q[j]==p[r-1] && can(l,r))prev[(j+1)*w+r]=l;\n    }\n    std::size_t\
    \ last=nil;for(std::size_t l=0;l<=n;++l)if(prev[m*w+l]!=nil && can(l,n+1)){last=l;break;}\n\
    \    if(last==nil)return std::nullopt;\n    std::vector<std::size_t> kept{n+1,last};\n\
    \    for(std::size_t j=m;j>0;--j){last=prev[j*w+last];kept.push_back(last);}\n\
    \    std::reverse(kept.begin(),kept.end());std::vector<PredecessorErase> ans;\n\
    \    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{\n        if(r-l<=1)return;\n\
    \        const auto k=cut[l*w+r];self(self,l,k);self(self,k,r);\n        ans.push_back({k-1,(donor(l,k)?l:r)-1});\n\
    \    };\n    for(std::size_t i=1;i<kept.size();++i)build(build,kept[i-1],kept[i]);\n\
    \    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MexContractionZeroCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MexContractionZeroCount.hpp.html\n\
    #line 11 \"daily/algorithm/MexContractionZeroCount.hpp\"\n\nnamespace eez::daily\
    \ {\n// Contract any nonempty subarray to its MEX, singletons included.\n// Return\
    \ the minimum moves to exactly m zeroes, with canonical original blocks.\nstruct\
    \ MexZeroBlock{std::size_t left,right;int operations;};\nstruct MexZeroAnswer{std::size_t\
    \ moves;std::vector<MexZeroBlock> blocks;};\ninline std::optional<MexZeroAnswer>\
    \ mex_contraction_zero_count(\n        std::span<const int> p,std::size_t m,std::size_t\
    \ cell_budget=8'000'000){\n    const auto n=p.size();for(int x:p)if(x<0)return\
    \ std::nullopt;\n    if(m>n || (!m && n))return std::nullopt;\n    if(!n)return\
    \ MexZeroAnswer{0,{}};\n    if(n>std::size_t(std::numeric_limits<int>::max())/2\
    \ || (m+1)>cell_budget/(n+1))throw std::length_error(\"MEX partition DP budget\"\
    );\n    const int inf=std::numeric_limits<int>::max();std::vector<int> prev(n+1,inf),cur(n+1);\n\
    \    std::vector<std::size_t> pred((m+1)*(n+1));prev[0]=0;\n    for(std::size_t\
    \ j=1;j<=m;++j){\n        std::fill(cur.begin(),cur.end(),inf);\n        std::pair<int,std::size_t>\
    \ before{inf,0},after{inf,0};\n        for(std::size_t i=1;i<=n;++i){\n      \
    \      after=std::min(after,std::pair{prev[i-1],i-1});\n            if(!p[i-1]){before=std::min(before,after);after={inf,0};}\n\
    \            auto set=[&](int old,std::size_t l,int cost){if(old!=inf && old+cost<cur[i]){cur[i]=old+cost;pred[j*(n+1)+i]=l;}};\n\
    \            if(!p[i-1])set(prev[i-1],i-1,0);\n            set(before.first,before.second,2);set(after.first,after.second,1);\n\
    \        }\n        prev.swap(cur);\n    }\n    MexZeroAnswer a{std::size_t(prev[n]),{}};auto\
    \ r=n;\n    for(auto j=m;j>0;--j){\n        auto l=pred[j*(n+1)+r];int k=1;\n\
    \        if(std::find(p.begin()+l,p.begin()+r,0)!=p.begin()+r)k=r==l+1?0:2;\n\
    \        a.blocks.push_back({l,r,k});r=l;\n    }\n    std::reverse(a.blocks.begin(),a.blocks.end());return\
    \ a;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MonotonePointErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotonePointErasure.hpp.html\n\
    #line 8 \"daily/algorithm/MonotonePointErasure.hpp\"\n\nnamespace eez::daily {\n\
    // Erase an interior point only when its value lies between its two CURRENT neighbors.\n\
    inline std::optional<std::vector<std::size_t>> monotone_point_erasure(\n     \
    \   std::span<const int> p,std::span<const int> q){\n    const auto n=p.size(),m=q.size();if(m>n)return\
    \ std::nullopt;\n    if(p.empty())return std::vector<std::size_t>{};\n    if(!m\
    \ || p.front()!=q.front() || p.back()!=q.back() || (n>1 && m<2))return std::nullopt;\n\
    \    if(n==1)return std::vector<std::size_t>{};\n    std::vector<std::size_t>\
    \ keep{0};std::size_t i=1;\n    for(std::size_t j=1;j+1<m;++j){\n        while(i<n-1\
    \ && p[i]!=q[j])++i;\n        if(i==n-1)return std::nullopt;\n        keep.push_back(i++);\n\
    \    }\n    keep.push_back(n-1);std::vector<std::size_t> erased;\n    for(std::size_t\
    \ k=1;k<keep.size();++k){\n        const auto l=keep[k-1],r=keep[k];const bool\
    \ up=p[l]<=p[r];\n        for(auto a=l+1;a<=r;++a){\n            if(up?p[a-1]>p[a]:p[a-1]<p[a])return\
    \ std::nullopt;\n            if(a<r)erased.push_back(a);\n        }\n    }\n \
    \   return erased;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/PricedIntervalToggles.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedIntervalToggles.hpp.html\n\
    #line 2 \"daily/graph/SmallTerminalTJoin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html\n\
    #include <bit>\n#line 6 \"daily/graph/SmallTerminalTJoin.hpp\"\n#include <functional>\n\
    #line 14 \"daily/graph/SmallTerminalTJoin.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TJoinEdge { int u,v; std::int64_t weight; };\nstruct TJoinResult { std::int64_t\
    \ weight; std::vector<std::size_t> edges; };\n\n// The odd-degree vertices of\
    \ the returned edge subset are exactly terminals.\ninline std::optional<TJoinResult>\
    \ minimum_small_terminal_t_join(\n    int n,std::span<const TJoinEdge> edges,std::span<const\
    \ int> terminals) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative T-join vertex count\");\n    if(terminals.size()>22)\
    \ throw std::length_error(\"at most 22 T-join terminals\");\n    auto check=[&](int\
    \ v) {\n        if(v<0 || v>=n) throw std::out_of_range(\"T-join vertex\");\n\
    \    };\n    std::vector<bool> marked(n);\n    for(int v:terminals) {\n      \
    \  check(v);\n        if(marked[v]) throw std::invalid_argument(\"duplicate T-join\
    \ terminal\");\n        marked[v]=true;\n    }\n    U total=0;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];check(u);check(v);\n\
    \        if(w<0) throw std::invalid_argument(\"negative T-join weight\");\n  \
    \      if(U(w)>max_cost-total) throw std::overflow_error(\"T-join input weight\
    \ sum\");\n        total+=U(w);\n        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}\n\
    \    }\n    const auto k=static_cast<unsigned>(terminals.size());\n    if(k&1U)\
    \ return std::nullopt;\n    if(!k) return TJoinResult{0,{}};\n    auto other=[&](Id\
    \ e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};\n    auto shortest=[&](int\
    \ source,std::vector<Id>* pred) {\n        using Item=std::pair<U,int>;\n    \
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;\n \
    \       std::vector<U> d(n,inf);\n        if(pred) pred->assign(n,edges.size());\n\
    \        d[source]=0;queue.emplace(0,source);\n        while(!queue.empty()) {\n\
    \            auto [dist,u]=queue.top();queue.pop();\n            if(d[u]!=dist)\
    \ continue;\n            for(Id e:adj[u]) {\n                int v=other(e,u);\n\
    \                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.\n\
    \                if(cost<=total && cost<d[v]) {\n                    d[v]=cost;\n\
    \                    if(pred) (*pred)[v]=e;\n                    queue.emplace(cost,v);\n\
    \                }\n            }\n        }\n        return d;\n    };\n    std::vector<std::vector<U>>\
    \ distance(k,std::vector<U>(k));\n    for(unsigned i=0;i+1<k;++i) {\n        const\
    \ auto d=shortest(terminals[i],nullptr);\n        for(unsigned j=i+1;j<k;++j)\
    \ distance[i][j]=d[terminals[j]];\n    }\n\n    const Mask count=Mask{1}<<k;\n\
    \    std::vector<U> dp(count,inf);\n    std::vector<unsigned char> matched(count);\n\
    \    dp[0]=0;\n    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1))\
    \ {\n        const auto i=std::countr_zero(mask);\n        const Mask rest=mask^(Mask{1}<<i);\n\
    \        for(Mask choices=rest;choices;choices&=choices-1) {\n            const\
    \ auto j=std::countr_zero(choices);\n            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];\n\
    \            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {\n           \
    \     dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);\n         \
    \   }\n        }\n    }\n    if(dp.back()==inf) return std::nullopt;\n    std::vector<bool>\
    \ selected(edges.size());\n    std::vector<Id> predecessor;\n    for(Mask mask=count-1;mask;)\
    \ {\n        const auto i=std::countr_zero(mask);\n        const auto j=matched[mask];\n\
    \        const int s=terminals[i];\n        (void)shortest(s,&predecessor);\n\
    \        for(int v=terminals[j];v!=s;) {\n            const Id e=predecessor[v];\n\
    \            selected[e]=!selected[e];v=other(e,v);\n        }\n        mask^=(Mask{1}<<i)|(Mask{1}<<j);\n\
    \    }\n    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};\n    for(Id\
    \ i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 8 \"daily/algorithm/PricedIntervalToggles.hpp\"\
    \n#include <numeric>\n#line 13 \"daily/algorithm/PricedIntervalToggles.hpp\"\n\
    \nnamespace eez::daily {\nstruct PricedToggleWindow{int left,right,price;};\n\
    struct PricedToggleSet{std::int64_t cost;std::vector<std::size_t> ids;};\n// Choose\
    \ priced binary interval toggles. The 22-odd-boundary limit applies\n// SEPARATELY\
    \ to each connected component of available interval endpoints.\ninline std::optional<PricedToggleSet>\
    \ priced_interval_toggles(\n        std::span<const int> p,std::span<const int>\
    \ q,std::span<const PricedToggleWindow> windows){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size());\n\
    \    std::vector<int> uf(n+1,-1);\n    auto root=[&](int v){int u=v;while(uf[u]>=0)u=uf[u];while(v!=u){const\
    \ int w=uf[v];uf[v]=u;v=w;}return u;};\n    for(auto [l,r,c]:windows){\n     \
    \   if(l<0 || l>r || r>n || c<0)return std::nullopt;\n        auto a=root(l),b=root(r);if(a==b)continue;if(uf[a]>uf[b])std::swap(a,b);\n\
    \        uf[a]+=uf[b];uf[b]=a;\n    }\n    std::vector<int> local(n+1),sizes(n+1);\n\
    \    std::vector<std::vector<int>> terminals(n+1);\n    int previous=0;\n    for(int\
    \ i=0;i<=n;++i){\n        int d=0;if(i<n){if((p[i]!=0 && p[i]!=1)||(q[i]!=0 &&\
    \ q[i]!=1))return std::nullopt;d=p[i]^q[i];}\n        auto a=root(i);local[i]=sizes[a]++;\n\
    \        if(d!=previous){terminals[a].push_back(local[i]);}previous=d;\n    }\n\
    \    std::vector<std::vector<TJoinEdge>> edges(n+1);std::vector<std::vector<std::size_t>>\
    \ ids(n+1);\n    for(std::size_t j=0;j<windows.size();++j){\n        const auto\
    \ [l,r,c]=windows[j];const auto a=root(l);if(terminals[a].empty() || l==r)continue;\n\
    \        edges[a].push_back({local[l],local[r],c});ids[a].push_back(j);\n    }\n\
    \    for(const auto& ts:terminals)if(ts.size()%2)return std::nullopt;\n    PricedToggleSet\
    \ out{0,{}};\n    for(int i=0;i<=n;++i)if(!terminals[i].empty()){\n        auto\
    \ s=minimum_small_terminal_t_join(sizes[i],edges[i],terminals[i]);if(!s)return\
    \ std::nullopt;\n        if(out.cost>std::numeric_limits<std::int64_t>::max()-s->weight)throw\
    \ std::overflow_error(\"toggle price overflow\");\n        out.cost+=s->weight;for(auto\
    \ id:s->edges)out.ids.push_back(ids[i][id]);\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedPricedIntervalSteps.hpp.html\n\
    #line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #line 12 \"daily/graph/MinCostFlow.hpp\"\n\nnamespace eez::daily {\n\nclass MinCostFlow\
    \ {\n    using Int = long long;\n    using Id = std::size_t;\n    static constexpr\
    \ Int lo=std::numeric_limits<Int>::min(), hi=std::numeric_limits<Int>::max();\n\
    \    struct Arc { int to; Int cap,cost; };\n    std::vector<std::vector<Id>> adj_;\n\
    \    std::vector<Arc> arc_;\n\n    void check(int v) const {\n        if (v<0\
    \ || Id(v)>=adj_.size()) throw std::out_of_range(\"min-cost flow vertex\");\n\
    \    }\n    static Int add(Int a,Int b) {\n        if ((b>0 && a>hi-b) || (b<0\
    \ && a<lo-b))\n            throw std::overflow_error(\"min-cost flow addition\
    \ overflow\");\n        return a+b;\n    }\n    static Int subtract(Int a,Int\
    \ b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n            throw std::overflow_error(\"\
    min-cost flow difference overflow\");\n        return a-b;\n    }\n    // Evaluate\
    \ a+b-c without rejecting cancellable intermediate overflow.\n    static Int reweight(Int\
    \ a,Int b,Int c) {\n        if ((a<0)==(b<0) && (a<0)==(c<0))\n            return\
    \ add(subtract(a,c),b);\n        return subtract(add(a,b),c);\n    }\n    static\
    \ Int product(Int d,Int n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"\
    min-cost flow product overflow\");\n        return d*n;\n    }\n\npublic:\n  \
    \  struct Edge { int from,to; Int capacity,flow,cost; };\n    struct Point { Int\
    \ flow,cost; };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    Id add_edge(int\
    \ u,int v,Int cap,Int cost) {\n        check(u); check(v);\n        if (cap<0\
    \ || cost==lo) throw std::invalid_argument(\"invalid capacity or cost\");\n  \
    \      Id i=arc_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i+1);\n\
    \        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});\n        return\
    \ i/2;\n    }\n\n    Id edge_count() const { return arc_.size()/2; }\n    Edge\
    \ edge(Id i) const {\n        if (i>=edge_count()) throw std::out_of_range(\"\
    min-cost flow edge\");\n        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];\n\
    \        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};\n    }\n\n    // Additional\
    \ flow/cost from the current residual graph. Consecutive\n    // augmentations\
    \ of equal marginal cost are coalesced into one segment.\n    std::vector<Point>\
    \ slope(int s,int t,Int limit) {\n        check(s); check(t);\n        if (s==t\
    \ || limit<0) throw std::invalid_argument(\"invalid terminals or limit\");\n \
    \       std::vector<Point> curve{{0,0}};\n        if (limit==0) return curve;\n\
    \        const int n=int(adj_.size());\n        std::vector<Int> h(n);\n     \
    \   if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0;\
    \ })) {\n            // Shortest distances from an implicit super-source to all\
    \ vertices.\n            for (int step=0;step<n;++step) {\n                bool\
    \ changed=false;\n                for (Id i=0;i<arc_.size();++i) {\n         \
    \           int u=arc_[i^1].to;\n                    auto [v,c,w]=arc_[i];\n \
    \                   if (c==0) continue;\n                    Int candidate=add(h[u],w);\n\
    \                    if (candidate<h[v]) {\n                        if (step==n-1)\
    \ throw std::invalid_argument(\"negative residual cycle\");\n                \
    \        h[v]=candidate; changed=true;\n                    }\n              \
    \  }\n                if (!changed) break;\n            }\n        }\n       \
    \ std::vector<std::optional<Int>> d(n);\n        std::vector<Id> prev(n);\n  \
    \      std::optional<Int> last;\n        Int f=0,cost=0;\n        while (f<limit)\
    \ {\n            std::fill(d.begin(),d.end(),std::nullopt);\n            using\
    \ Node=std::pair<Int,int>;\n            std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n            d[s]=0; q.emplace(0,s);\n            while (!q.empty()) {\n\
    \                auto [du,u]=q.top(); q.pop();\n                if (du!=*d[u])\
    \ continue;\n                for (Id i:adj_[u]) {\n                    auto [v,c,w]=arc_[i];\n\
    \                    if (c==0) continue;\n                    Int nd=add(du,reweight(w,h[u],h[v]));\n\
    \                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v);\
    \ }\n                }\n            }\n            if (!d[t]) break;\n       \
    \     for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);\n            Int send=limit-f;\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);\n\
    \            Int marginal=subtract(h[t],h[s]);\n            cost=add(cost,product(marginal,send));\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {\n                arc_[prev[v]].cap-=send;\
    \ arc_[prev[v]^1].cap+=send;\n            }\n            f+=send;\n          \
    \  if (last && *last==marginal) curve.pop_back();\n            curve.push_back({f,cost});\n\
    \            last=marginal;\n        }\n        return curve;\n    }\n\n    Point\
    \ flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }\n};\n\n} //\
    \ namespace eez::daily\n#line 11 \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\
    \n\nnamespace eez::daily {\nstruct StockedIntervalStep{int left,right,sign,inventory,price;};\n\
    struct StockedIntervalStepAnswer{std::int64_t cost;std::vector<std::int64_t> uses;};\n\
    // Each offer adds its fixed +1 or -1 to its whole interval, at a cost per use.\n\
    inline std::optional<StockedIntervalStepAnswer> stocked_priced_interval_steps(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const StockedIntervalStep>\
    \ options){\n    if(p.size()!=q.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()-3))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size()),s=n+1,t=n+2;MinCostFlow\
    \ flow(n+3);\n    for(auto [l,r,sign,cap,cost]:options){\n        if(l<0 || l>r\
    \ || r>n || (sign!=1 && sign!=-1) || cap<0 || cost<0)return std::nullopt;\n  \
    \      flow.add_edge(sign>0?l:r,sign>0?r:l,cap,cost);\n    }\n    std::int64_t\
    \ prev=0;long long total=0;\n    for(int i=0;i<=n;++i){\n        auto d=i==n?std::int64_t(0):std::int64_t(q[i])-p[i];auto\
    \ b=d-prev;prev=d;\n        if(b>0){flow.add_edge(s,i,b,0);total+=b;}else if(b<0){flow.add_edge(i,t,-b,0);}\n\
    \    }\n    auto a=flow.flow(s,t,total);if(a.flow!=total)return std::nullopt;\n\
    \    StockedIntervalStepAnswer out{a.cost,{}};\n    for(std::size_t i=0;i<options.size();++i)out.uses.push_back(flow.edge(i).flow);\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/SwapUnitValueAlignment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwapUnitValueAlignment.hpp.html\n\
    #line 12 \"daily/algorithm/SwapUnitValueAlignment.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SwapValueAlignmentAnswer{std::int64_t cost;std::vector<std::size_t>\
    \ source_for_target;};\n// Adjacent swaps cost y; changing one integer by +/-1\
    \ costs x. Both are nonnegative.\n// Return the original identities in target\
    \ order; bubble them stably, then edit values.\ninline std::optional<SwapValueAlignmentAnswer>\
    \ swap_unit_value_alignment(\n        std::span<const int> p,std::span<const int>\
    \ q,int unit_price,int swap_price){\n    if(p.size()!=q.size() || unit_price<0\
    \ || swap_price<0)return std::nullopt;\n    const auto n=p.size();if(n>20)throw\
    \ std::length_error(\"subset alignment supports at most 20 positions\");\n   \
    \ const std::size_t states=std::size_t(1)<<n;\n    constexpr auto inf=std::numeric_limits<std::uint64_t>::max();\n\
    \    std::vector<std::uint64_t> d(states,inf);std::vector<unsigned char> which(states);d[0]=0;\n\
    \    for(std::size_t mask=0;mask<states-1;++mask){\n        const auto j=std::popcount(mask);\n\
    \        for(std::size_t i=0;i<n;++i){\n            const auto bit=std::size_t(1)<<i;if(mask&bit)continue;\n\
    \            const auto delta=std::int64_t(q[j])-p[i];const auto a=std::uint64_t(delta<0?-delta:delta)*std::uint64_t(unit_price);\n\
    \            const auto b=(i-std::size_t(std::popcount(mask&(bit-1))))*std::uint64_t(swap_price);\n\
    \            if(d[mask]==inf || d[mask]>=inf-a-b)continue;\n            const\
    \ std::size_t next=mask|bit; const std::uint64_t c=d[mask]+a+b;\n            if(c<d[next]){d[next]=c;which[next]=static_cast<unsigned\
    \ char>(i);}\n        }\n    }\n    if(d.back()>std::uint64_t(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::overflow_error(\"minimum alignment cost\");\n    SwapValueAlignmentAnswer\
    \ a{std::int64_t(d.back()),{}};for(std::size_t mask=states-1;mask;){\n       \
    \ const auto i=which[mask];a.source_for_target.push_back(i);mask^=std::size_t(1)<<i;\n\
    \    }\n    std::reverse(a.source_for_target.begin(),a.source_for_target.end());return\
    \ a;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/ThresholdWindowActivation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdWindowActivation.hpp.html\n\
    #line 7 \"daily/algorithm/ThresholdWindowActivation.hpp\"\n#include <set>\n#line\
    \ 11 \"daily/algorithm/ThresholdWindowActivation.hpp\"\n\nnamespace eez::daily\
    \ {\n// A full k-window containing at least threshold ones may be filled with\
    \ ones.\n// Windows crossing final zeroes are unusable. Schedule is not claimed\
    \ shortest.\ninline std::optional<std::vector<std::size_t>> threshold_window_activation(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t\
    \ threshold){\n    const auto n=p.size();if(n!=q.size() || !k || threshold>k)return\
    \ std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<int> ones(n+1),bad(n+1);std::set<std::size_t>\
    \ missing;\n    for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1)||p[i]>q[i])return std::nullopt;\n        ones[i+1]=ones[i]+p[i];bad[i+1]=bad[i]+!q[i];if(p[i]!=q[i])missing.insert(i);\n\
    \    }\n    std::vector<std::size_t> used;if(missing.empty())return used;if(k>n)return\
    \ std::nullopt;\n    const auto w=n-k+1;std::size_t base=1;while(base<w)base*=2;\n\
    \    const int dead=-int(2*n+1);\n    std::vector<int> mx(2*base,dead),lazy(2*base);\n\
    \    for(std::size_t l=0;l<w;++l)if(bad[l]==bad[l+k])mx[base+l]=ones[l+k]-ones[l];\n\
    \    for(auto v=base;--v;)mx[v]=std::max(mx[2*v],mx[2*v+1]);\n    auto add=[&](auto&&\
    \ self,std::size_t v,std::size_t l,std::size_t r,std::size_t a,std::size_t b,int\
    \ val)->void{\n        if(r<=a || b<=l)return;\n        if(a<=l && r<=b){mx[v]+=val;lazy[v]+=val;return;}\n\
    \        const auto mid=(l+r)/2;\n        self(self,2*v,l,mid,a,b,val);self(self,2*v+1,mid,r,a,b,val);\n\
    \        mx[v]=lazy[v]+std::max(mx[2*v],mx[2*v+1]);\n    };\n    while(!missing.empty()\
    \ && mx[1]>=int(threshold)){\n        std::size_t v=1;while(v<base)v=mx[2*v]>=mx[2*v+1]?2*v:2*v+1;\n\
    \        const auto l=v-base;\n        add(add,1,0,base,l,l+1,dead); // at most\
    \ k+n subsequent gains, stays ineligible\n        auto it=missing.lower_bound(l);if(it==missing.end()\
    \ || *it>=l+k)continue;\n        used.push_back(l);\n        while(it!=missing.end()\
    \ && *it<l+k){\n            const auto i=*it;it=missing.erase(it);\n         \
    \   add(add,1,0,base,i+1>=k?i+1-k:0,std::min(w,i+1),1);\n        }\n    }\n  \
    \  return missing.empty()?std::optional{used}:std::nullopt;\n}\n}  // namespace\
    \ eez::daily\n#line 11 \"tests/sequence_transforms/range_05.cpp\"\n#include <cassert>\n\
    #include <climits>\n#line 14 \"tests/sequence_transforms/range_05.cpp\"\n#include\
    \ <iostream>\n#include <map>\n#line 18 \"tests/sequence_transforms/range_05.cpp\"\
    \n#include <random>\n#line 20 \"tests/sequence_transforms/range_05.cpp\"\nusing\
    \ namespace eez::daily;using V=std::vector<int>;using U=std::size_t;\nstatic int\
    \ power(int a,int b){int d=1;while(b--)d*=a;return d;}\nstatic V dec(int s,int\
    \ n,int b){V a(n);for(auto&x:a){x=s%b;s/=b;}return a;}\nstatic int enc(const V&v,int\
    \ b){int c=0;for(U i=v.size();i--;)c=c*b+v[i];return c;}\nstatic long long checks;\n\
    template<class N>static V dij(int states,int first,N expand){\n    V d(states,INT_MAX);using\
    \ P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>> w;\n\
    \    d[first]=0;w.emplace(0,first);\n    while(!w.empty()){auto [cost,x]=w.top();w.pop();if(d[x]!=cost)continue;expand(x,[&](int\
    \ y,int add){if(cost+add<d[y]){d[y]=cost+add;w.emplace(d[y],y);}});}return d;\n\
    }\nstatic void windows(){\n    std::mt19937 rng(455);\n    for(int it=0;it<6000;++it){int\
    \ n=int(rng()%7),m=int(rng()%8);auto p=dec(int(rng()%(1<<n)),n,2),q=dec(int(rng()%(1<<n)),n,2);\n\
    \        std::vector<PricedToggleWindow> opts;std::vector<StockedIntervalStep>\
    \ offers;\n        for(int j=0;j<m;++j){int l=int(rng()%(n+1)),r=int(rng()%(n+1));if(l>r)std::swap(l,r);\n\
    \            opts.push_back({l,r,int(rng()%6)});offers.push_back({l,r,(rng()%2?1:-1),int(rng()%3),int(rng()%5)});\n\
    \        }\n        int best=INT_MAX;for(int b=0;b<(1<<m);++b){\n            auto\
    \ v=p;int c=0;for(int j=0;j<m;++j)if(b>>j&1){auto [l,r,z]=opts[j];for(int i=l;i<r;++i)v[i]^=1;c+=z;}\n\
    \            if(v==q)best=std::min(best,c);\n        }\n        auto x=priced_interval_toggles(p,q,opts);assert((x?x->cost:INT_MAX)==best);\n\
    \        if(x){auto v=p;int c=0;for(auto j:x->ids){auto [l,r,z]=opts.at(j);c+=z;for(int\
    \ i=l;i<r;++i)v[i]^=1;}assert(c==x->cost && v==q);}\n        best=INT_MAX;auto\
    \ search=[&](auto&& self,int j,V v,int cost)->void{\n            if(j==m){if(v==q)best=std::min(best,cost);return;}\n\
    \            auto [l,r,s,cap,z]=offers[j];for(int k=0;k<=cap;++k){self(self,j+1,v,cost+k*z);for(int\
    \ i=l;i<r;++i)v[i]+=s;}\n        };\n        search(search,0,p,0);auto f=stocked_priced_interval_steps(p,q,offers);assert((f?f->cost:INT_MAX)==best);\n\
    \        if(f){auto v=p;int c=0;for(int j=0;j<m;++j){auto [l,r,s,cap,z]=offers[j];auto\
    \ k=f->uses[j];assert(k>=0 && k<=cap);\n            c+=z*int(k);for(int i=l;i<r;++i)v[i]+=s*int(k);}assert(c==f->cost\
    \ && v==q);}\n        checks+=2;\n    }\n    V p(40),q(40);std::vector<PricedToggleWindow>\
    \ o;\n    for(int i=0;i<40;i+=2){o.push_back({i,i+1,1});q[i]=1;}\n    assert(priced_interval_toggles(p,q,o)->cost==20);\
    \ // 40 global terminals, 2 in each component\n    for(int n=0;n<=7;++n)for(int\
    \ k=1;k<=n+1;++k)for(int t=0;t<=k;++t)for(int a=0;a<(1<<n);a+=n>5?5:1){\n    \
    \    auto d=dij(1<<n,a,[&](int x,auto go){for(int l=0;l+k<=n;++l){\n         \
    \   auto mask=((1<<k)-1)<<l;if(std::popcount(unsigned(x&mask))>=t)go(x|mask,1);\n\
    \        }});\n        for(int b=0;b<(1<<n);++b){\n            auto act=threshold_window_activation(dec(a,n,2),dec(b,n,2),U(k),U(t));assert(bool(act)==(d[b]!=INT_MAX));\n\
    \            if(act){auto x=a;for(auto l:*act){int mask=((1<<k)-1)<<l;assert(std::popcount(unsigned(x&mask))>=t);x|=mask;}assert(x==b);}++checks;\n\
    \        }\n    }\n}\nstatic void edits(){\n    std::mt19937 rng(96);\n    for(int\
    \ n=0;n<=4;++n){int states=power(3,n);\n        for(int a=0;a<states;++a)for(int\
    \ it=0;it<2;++it){\n            int unit=int(rng()%4),sw=int(rng()%4);auto p=dec(a,n,3);\n\
    \            auto d=dij(states,a,[&](int x,auto go){\n                auto u=dec(x,n,3);for(int\
    \ i=0;i<n;++i){\n                    for(int s:{-1,1})if(u[i]+s>=0 && u[i]+s<3){auto\
    \ v=u;v[i]+=s;go(enc(v,3),unit);}\n                    if(i){auto v=u;std::swap(v[i-1],v[i]);go(enc(v,3),sw);}\n\
    \                }\n            });\n            for(int b=0;b<states;++b){\n\
    \                auto q=dec(b,n,3);auto w=swap_unit_value_alignment(p,q,unit,sw);assert(w\
    \ && w->cost==d[b]);\n                int cost=0;auto perm=w->source_for_target;for(int\
    \ i=0;i<n;++i){\n                    cost+=unit*std::abs(p[perm[i]]-q[i]);for(int\
    \ j=0;j<i;++j)if(perm[j]>perm[i])cost+=sw;\n                }\n              \
    \  std::sort(perm.begin(),perm.end());for(int i=0;i<n;++i)assert(perm[i]==U(i));assert(cost==w->cost);++checks;\n\
    \            }\n        }\n    }\n    for(int n:{1,2,4})for(int it=0;it<16;++it){\n\
    \        V fee(2*n);for(auto& v:fee)v=int(rng()%7)-1;const int states=power(3,n);auto\
    \ a=int(rng()%states);\n        V lo(2*n),hi(2*n);for(int i=0;i<n;++i){lo[n+i]=i;hi[n+i]=i+1;}\n\
    \        for(int i=n-1;i;--i){lo[i]=lo[2*i];hi[i]=hi[2*i+1];}\n        auto p=dec(a,n,3);\n\
    \        auto d=dij(states,a,[&](int x,auto go){\n            auto u=dec(x,n,3);for(int\
    \ i=1;i<2*n;++i)if(fee[i]>=0)for(int c=0;c<3;++c){\n                auto v=u;std::fill(v.begin()+lo[i],v.begin()+hi[i],c);go(enc(v,3),fee[i]);\n\
    \            }\n        });\n        for(int b=0;b<states;++b){auto q=dec(b,n,3);auto\
    \ s=dyadic_literal_repaint(p,q,fee);assert((s?s->cost:INT_MAX)==d[b]);\n     \
    \       if(s){auto v=p;int cost=0;for(auto [node,c]:s->strokes){assert(fee[node]>=0);std::fill(v.begin()+lo[node],v.begin()+hi[node],c);cost+=fee[node];}assert(q==v\
    \ && cost==s->cost);}++checks;\n        }\n    }\n}\nstatic void deletion(){\n\
    \    for(int n=0;n<=6;++n)for(int a=0;a<power(3,n);++a){\n        auto p=dec(a,n,3);std::map<V,int>\
    \ coin;coin[p]=0;std::vector<std::set<V>> level(n+1);level[n].insert(p);\n   \
    \     std::set<V> lower{p},monotone{p};for(int len=n;len;--len){\n           \
    \ for(auto u:level[len])for(int i=0;i<len;++i){\n                auto v=u;v.erase(v.begin()+i);level[len-1].insert(v);\n\
    \                const int c=coin.at(u)+(i?u[i-1]:1)*u[i]*(i+1<len?u[i+1]:1);\n\
    \                if(!coin.contains(v) || c>coin[v])coin[v]=c;\n              \
    \  if(lower.contains(u) && ((i && u[i-1]+1==u[i])||(i+1<len && u[i+1]+1==u[i])))lower.insert(v);\n\
    \                if(monotone.contains(u) && i && i+1<len && std::min(u[i-1],u[i+1])<=u[i]\
    \ && u[i]<=std::max(u[i-1],u[i+1]))monotone.insert(v);\n            }\n      \
    \  }\n        std::vector<V> goals;for(int m=0;m<=std::min(n,2);++m)for(int b=0;b<power(3,m);++b)goals.push_back(dec(b,m,3));\n\
    \        for(const auto& [v,c]:coin){(void)c;goals.push_back(v);}\n        for(const\
    \ auto& q:goals){\n            auto s=lower_neighbor_erasure(p,q);auto mono=monotone_point_erasure(p,q);auto\
    \ b=balloon_erasure_survivors(p,q);\n            assert(bool(s)==lower.contains(q)\
    \ && bool(mono)==monotone.contains(q));\n            assert((b?b->reward:-1)==(coin.contains(q)?coin.at(q):-1));\n\
    \            for(int mode=0;mode<3;++mode){\n                if((mode==0 && !s)||(mode==1\
    \ && !mono)||(mode==2 && !b))continue;\n                std::vector<U> live(n);std::iota(live.begin(),live.end(),0);\n\
    \                auto count=mode==0?s->size():mode==1?mono->size():b->erase.size();int\
    \ reward=0;\n                for(U t=0;t<count;++t){\n                    auto\
    \ i=mode==0?s->at(t).index:mode==1?mono->at(t):b->erase.at(t);\n             \
    \       auto it=std::find(live.begin(),live.end(),i);assert(it!=live.end());\n\
    \                    auto left=it==live.begin()?U(n):*(it-1),right=it+1==live.end()?U(n):*(it+1);\n\
    \                    if(mode==0){auto j=s->at(t).donor;assert((j==left || j==right)\
    \ && j<U(n) && p[j]+1==p[i]);}\n                    if(mode==1){assert(left<U(n)\
    \ && right<U(n) && std::min(p[left],p[right])<=p[i] && p[i]<=std::max(p[left],p[right]));}\n\
    \                    if(mode==2)reward+=(left<U(n)?p[left]:1)*p[i]*(right<U(n)?p[right]:1);\n\
    \                    live.erase(it);\n                }\n                V out;for(auto\
    \ i:live)out.push_back(p[i]);assert(out==q);\n                if(mode==2)assert(reward==b->reward);\n\
    \            }\n            checks+=3;\n        }\n    }\n}\nstatic void contraction(){\n\
    \    for(int n=0;n<=5;++n)for(int a=0;a<power(3,n);++a){\n        const auto p=dec(a,n,3);std::map<V,int>\
    \ d;std::queue<V>w;d[p]=0;w.push(p);\n        while(!w.empty()){\n           \
    \ auto u=w.front();w.pop();for(U l=0;l<u.size();++l){std::set<int> seen;for(U\
    \ r=l;r<u.size();++r){\n                seen.insert(u[r]);int mex=0;while(seen.contains(mex))++mex;\n\
    \                auto v=u;v.erase(v.begin()+l+1,v.begin()+r+1);v[l]=mex;\n   \
    \             if(!d.contains(v)){d[v]=d[u]+1;w.push(v);}\n            }}\n   \
    \     }\n        for(int m=0;m<=n;++m){\n            auto q=V(m);auto ans=mex_contraction_zero_count(p,U(m));assert((ans?int(ans->moves):-1)==(d.contains(q)?d.at(q):-1));\n\
    \            if(ans){U pos=0,cost=0;for(auto [l,r,steps]:ans->blocks){assert(l==pos\
    \ && l<r);pos=r;std::set<int> vals(p.begin()+l,p.begin()+r);\n               \
    \ if(steps==0){assert(r==l+1 && p[l]==0);}else if(steps==1){assert(!vals.contains(0));}\n\
    \                else{assert(steps==2 && vals.contains(0) && r>l+1);}cost+=steps;\n\
    \            }assert(cost==ans->moves && pos==p.size());}++checks;\n        }\n\
    \        std::vector<std::int64_t> v(p.begin(),p.end());V ids(n);std::iota(ids.begin(),ids.end(),0);U\
    \ moves=0;\n        for(;;){\n            auto s=leftmost_min_sum_contractions(p,v);assert(s\
    \ && s->size()==moves);\n            if(!v.empty()){auto bad=v;++bad[0];assert(!leftmost_min_sum_contractions(p,bad));}\n\
    \            if(v.size()<2)break;\n            U i=0;for(U j=1;j+1<v.size();++j)if(v[j]+v[j+1]<v[i]+v[i+1])i=j;\n\
    \            v[i]+=v[i+1];v.erase(v.begin()+i+1);ids.erase(ids.begin()+i+1);++moves;++checks;\n\
    \        }\n    }\n}\nint main(){\n    windows();edits();deletion();contraction();\n\
    \    assert(!threshold_window_activation(V{0},V{1},2,1));\n    assert(!mex_contraction_zero_count(V{-1},1));\n\
    \    assert(!priced_interval_toggles(V{0},V{1},std::vector<PricedToggleWindow>{{0,2,1}}));\n\
    \    assert(!stocked_priced_interval_steps(V{0},V{1},std::vector<StockedIntervalStep>{{0,1,0,1,1}}));\n\
    \    assert(!dyadic_literal_repaint(V(3),V(3),V(6)));\n    std::cout<<checks<<\"\
    \ independent reference / replay checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BalloonErasureSurvivors.hpp\"\n#include \"daily/algorithm/DyadicLiteralRepaint.hpp\"\
    \n#include \"daily/algorithm/LeftmostMinSumContractions.hpp\"\n#include \"daily/algorithm/LowerNeighborErasure.hpp\"\
    \n#include \"daily/algorithm/MexContractionZeroCount.hpp\"\n#include \"daily/algorithm/MonotonePointErasure.hpp\"\
    \n#include \"daily/algorithm/PricedIntervalToggles.hpp\"\n#include \"daily/algorithm/StockedPricedIntervalSteps.hpp\"\
    \n#include \"daily/algorithm/SwapUnitValueAlignment.hpp\"\n#include \"daily/algorithm/ThresholdWindowActivation.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <functional>\n#include <iostream>\n\
    #include <map>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using V=std::vector<int>;using U=std::size_t;\n\
    static int power(int a,int b){int d=1;while(b--)d*=a;return d;}\nstatic V dec(int\
    \ s,int n,int b){V a(n);for(auto&x:a){x=s%b;s/=b;}return a;}\nstatic int enc(const\
    \ V&v,int b){int c=0;for(U i=v.size();i--;)c=c*b+v[i];return c;}\nstatic long\
    \ long checks;\ntemplate<class N>static V dij(int states,int first,N expand){\n\
    \    V d(states,INT_MAX);using P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>\
    \ w;\n    d[first]=0;w.emplace(0,first);\n    while(!w.empty()){auto [cost,x]=w.top();w.pop();if(d[x]!=cost)continue;expand(x,[&](int\
    \ y,int add){if(cost+add<d[y]){d[y]=cost+add;w.emplace(d[y],y);}});}return d;\n\
    }\nstatic void windows(){\n    std::mt19937 rng(455);\n    for(int it=0;it<6000;++it){int\
    \ n=int(rng()%7),m=int(rng()%8);auto p=dec(int(rng()%(1<<n)),n,2),q=dec(int(rng()%(1<<n)),n,2);\n\
    \        std::vector<PricedToggleWindow> opts;std::vector<StockedIntervalStep>\
    \ offers;\n        for(int j=0;j<m;++j){int l=int(rng()%(n+1)),r=int(rng()%(n+1));if(l>r)std::swap(l,r);\n\
    \            opts.push_back({l,r,int(rng()%6)});offers.push_back({l,r,(rng()%2?1:-1),int(rng()%3),int(rng()%5)});\n\
    \        }\n        int best=INT_MAX;for(int b=0;b<(1<<m);++b){\n            auto\
    \ v=p;int c=0;for(int j=0;j<m;++j)if(b>>j&1){auto [l,r,z]=opts[j];for(int i=l;i<r;++i)v[i]^=1;c+=z;}\n\
    \            if(v==q)best=std::min(best,c);\n        }\n        auto x=priced_interval_toggles(p,q,opts);assert((x?x->cost:INT_MAX)==best);\n\
    \        if(x){auto v=p;int c=0;for(auto j:x->ids){auto [l,r,z]=opts.at(j);c+=z;for(int\
    \ i=l;i<r;++i)v[i]^=1;}assert(c==x->cost && v==q);}\n        best=INT_MAX;auto\
    \ search=[&](auto&& self,int j,V v,int cost)->void{\n            if(j==m){if(v==q)best=std::min(best,cost);return;}\n\
    \            auto [l,r,s,cap,z]=offers[j];for(int k=0;k<=cap;++k){self(self,j+1,v,cost+k*z);for(int\
    \ i=l;i<r;++i)v[i]+=s;}\n        };\n        search(search,0,p,0);auto f=stocked_priced_interval_steps(p,q,offers);assert((f?f->cost:INT_MAX)==best);\n\
    \        if(f){auto v=p;int c=0;for(int j=0;j<m;++j){auto [l,r,s,cap,z]=offers[j];auto\
    \ k=f->uses[j];assert(k>=0 && k<=cap);\n            c+=z*int(k);for(int i=l;i<r;++i)v[i]+=s*int(k);}assert(c==f->cost\
    \ && v==q);}\n        checks+=2;\n    }\n    V p(40),q(40);std::vector<PricedToggleWindow>\
    \ o;\n    for(int i=0;i<40;i+=2){o.push_back({i,i+1,1});q[i]=1;}\n    assert(priced_interval_toggles(p,q,o)->cost==20);\
    \ // 40 global terminals, 2 in each component\n    for(int n=0;n<=7;++n)for(int\
    \ k=1;k<=n+1;++k)for(int t=0;t<=k;++t)for(int a=0;a<(1<<n);a+=n>5?5:1){\n    \
    \    auto d=dij(1<<n,a,[&](int x,auto go){for(int l=0;l+k<=n;++l){\n         \
    \   auto mask=((1<<k)-1)<<l;if(std::popcount(unsigned(x&mask))>=t)go(x|mask,1);\n\
    \        }});\n        for(int b=0;b<(1<<n);++b){\n            auto act=threshold_window_activation(dec(a,n,2),dec(b,n,2),U(k),U(t));assert(bool(act)==(d[b]!=INT_MAX));\n\
    \            if(act){auto x=a;for(auto l:*act){int mask=((1<<k)-1)<<l;assert(std::popcount(unsigned(x&mask))>=t);x|=mask;}assert(x==b);}++checks;\n\
    \        }\n    }\n}\nstatic void edits(){\n    std::mt19937 rng(96);\n    for(int\
    \ n=0;n<=4;++n){int states=power(3,n);\n        for(int a=0;a<states;++a)for(int\
    \ it=0;it<2;++it){\n            int unit=int(rng()%4),sw=int(rng()%4);auto p=dec(a,n,3);\n\
    \            auto d=dij(states,a,[&](int x,auto go){\n                auto u=dec(x,n,3);for(int\
    \ i=0;i<n;++i){\n                    for(int s:{-1,1})if(u[i]+s>=0 && u[i]+s<3){auto\
    \ v=u;v[i]+=s;go(enc(v,3),unit);}\n                    if(i){auto v=u;std::swap(v[i-1],v[i]);go(enc(v,3),sw);}\n\
    \                }\n            });\n            for(int b=0;b<states;++b){\n\
    \                auto q=dec(b,n,3);auto w=swap_unit_value_alignment(p,q,unit,sw);assert(w\
    \ && w->cost==d[b]);\n                int cost=0;auto perm=w->source_for_target;for(int\
    \ i=0;i<n;++i){\n                    cost+=unit*std::abs(p[perm[i]]-q[i]);for(int\
    \ j=0;j<i;++j)if(perm[j]>perm[i])cost+=sw;\n                }\n              \
    \  std::sort(perm.begin(),perm.end());for(int i=0;i<n;++i)assert(perm[i]==U(i));assert(cost==w->cost);++checks;\n\
    \            }\n        }\n    }\n    for(int n:{1,2,4})for(int it=0;it<16;++it){\n\
    \        V fee(2*n);for(auto& v:fee)v=int(rng()%7)-1;const int states=power(3,n);auto\
    \ a=int(rng()%states);\n        V lo(2*n),hi(2*n);for(int i=0;i<n;++i){lo[n+i]=i;hi[n+i]=i+1;}\n\
    \        for(int i=n-1;i;--i){lo[i]=lo[2*i];hi[i]=hi[2*i+1];}\n        auto p=dec(a,n,3);\n\
    \        auto d=dij(states,a,[&](int x,auto go){\n            auto u=dec(x,n,3);for(int\
    \ i=1;i<2*n;++i)if(fee[i]>=0)for(int c=0;c<3;++c){\n                auto v=u;std::fill(v.begin()+lo[i],v.begin()+hi[i],c);go(enc(v,3),fee[i]);\n\
    \            }\n        });\n        for(int b=0;b<states;++b){auto q=dec(b,n,3);auto\
    \ s=dyadic_literal_repaint(p,q,fee);assert((s?s->cost:INT_MAX)==d[b]);\n     \
    \       if(s){auto v=p;int cost=0;for(auto [node,c]:s->strokes){assert(fee[node]>=0);std::fill(v.begin()+lo[node],v.begin()+hi[node],c);cost+=fee[node];}assert(q==v\
    \ && cost==s->cost);}++checks;\n        }\n    }\n}\nstatic void deletion(){\n\
    \    for(int n=0;n<=6;++n)for(int a=0;a<power(3,n);++a){\n        auto p=dec(a,n,3);std::map<V,int>\
    \ coin;coin[p]=0;std::vector<std::set<V>> level(n+1);level[n].insert(p);\n   \
    \     std::set<V> lower{p},monotone{p};for(int len=n;len;--len){\n           \
    \ for(auto u:level[len])for(int i=0;i<len;++i){\n                auto v=u;v.erase(v.begin()+i);level[len-1].insert(v);\n\
    \                const int c=coin.at(u)+(i?u[i-1]:1)*u[i]*(i+1<len?u[i+1]:1);\n\
    \                if(!coin.contains(v) || c>coin[v])coin[v]=c;\n              \
    \  if(lower.contains(u) && ((i && u[i-1]+1==u[i])||(i+1<len && u[i+1]+1==u[i])))lower.insert(v);\n\
    \                if(monotone.contains(u) && i && i+1<len && std::min(u[i-1],u[i+1])<=u[i]\
    \ && u[i]<=std::max(u[i-1],u[i+1]))monotone.insert(v);\n            }\n      \
    \  }\n        std::vector<V> goals;for(int m=0;m<=std::min(n,2);++m)for(int b=0;b<power(3,m);++b)goals.push_back(dec(b,m,3));\n\
    \        for(const auto& [v,c]:coin){(void)c;goals.push_back(v);}\n        for(const\
    \ auto& q:goals){\n            auto s=lower_neighbor_erasure(p,q);auto mono=monotone_point_erasure(p,q);auto\
    \ b=balloon_erasure_survivors(p,q);\n            assert(bool(s)==lower.contains(q)\
    \ && bool(mono)==monotone.contains(q));\n            assert((b?b->reward:-1)==(coin.contains(q)?coin.at(q):-1));\n\
    \            for(int mode=0;mode<3;++mode){\n                if((mode==0 && !s)||(mode==1\
    \ && !mono)||(mode==2 && !b))continue;\n                std::vector<U> live(n);std::iota(live.begin(),live.end(),0);\n\
    \                auto count=mode==0?s->size():mode==1?mono->size():b->erase.size();int\
    \ reward=0;\n                for(U t=0;t<count;++t){\n                    auto\
    \ i=mode==0?s->at(t).index:mode==1?mono->at(t):b->erase.at(t);\n             \
    \       auto it=std::find(live.begin(),live.end(),i);assert(it!=live.end());\n\
    \                    auto left=it==live.begin()?U(n):*(it-1),right=it+1==live.end()?U(n):*(it+1);\n\
    \                    if(mode==0){auto j=s->at(t).donor;assert((j==left || j==right)\
    \ && j<U(n) && p[j]+1==p[i]);}\n                    if(mode==1){assert(left<U(n)\
    \ && right<U(n) && std::min(p[left],p[right])<=p[i] && p[i]<=std::max(p[left],p[right]));}\n\
    \                    if(mode==2)reward+=(left<U(n)?p[left]:1)*p[i]*(right<U(n)?p[right]:1);\n\
    \                    live.erase(it);\n                }\n                V out;for(auto\
    \ i:live)out.push_back(p[i]);assert(out==q);\n                if(mode==2)assert(reward==b->reward);\n\
    \            }\n            checks+=3;\n        }\n    }\n}\nstatic void contraction(){\n\
    \    for(int n=0;n<=5;++n)for(int a=0;a<power(3,n);++a){\n        const auto p=dec(a,n,3);std::map<V,int>\
    \ d;std::queue<V>w;d[p]=0;w.push(p);\n        while(!w.empty()){\n           \
    \ auto u=w.front();w.pop();for(U l=0;l<u.size();++l){std::set<int> seen;for(U\
    \ r=l;r<u.size();++r){\n                seen.insert(u[r]);int mex=0;while(seen.contains(mex))++mex;\n\
    \                auto v=u;v.erase(v.begin()+l+1,v.begin()+r+1);v[l]=mex;\n   \
    \             if(!d.contains(v)){d[v]=d[u]+1;w.push(v);}\n            }}\n   \
    \     }\n        for(int m=0;m<=n;++m){\n            auto q=V(m);auto ans=mex_contraction_zero_count(p,U(m));assert((ans?int(ans->moves):-1)==(d.contains(q)?d.at(q):-1));\n\
    \            if(ans){U pos=0,cost=0;for(auto [l,r,steps]:ans->blocks){assert(l==pos\
    \ && l<r);pos=r;std::set<int> vals(p.begin()+l,p.begin()+r);\n               \
    \ if(steps==0){assert(r==l+1 && p[l]==0);}else if(steps==1){assert(!vals.contains(0));}\n\
    \                else{assert(steps==2 && vals.contains(0) && r>l+1);}cost+=steps;\n\
    \            }assert(cost==ans->moves && pos==p.size());}++checks;\n        }\n\
    \        std::vector<std::int64_t> v(p.begin(),p.end());V ids(n);std::iota(ids.begin(),ids.end(),0);U\
    \ moves=0;\n        for(;;){\n            auto s=leftmost_min_sum_contractions(p,v);assert(s\
    \ && s->size()==moves);\n            if(!v.empty()){auto bad=v;++bad[0];assert(!leftmost_min_sum_contractions(p,bad));}\n\
    \            if(v.size()<2)break;\n            U i=0;for(U j=1;j+1<v.size();++j)if(v[j]+v[j+1]<v[i]+v[i+1])i=j;\n\
    \            v[i]+=v[i+1];v.erase(v.begin()+i+1);ids.erase(ids.begin()+i+1);++moves;++checks;\n\
    \        }\n    }\n}\nint main(){\n    windows();edits();deletion();contraction();\n\
    \    assert(!threshold_window_activation(V{0},V{1},2,1));\n    assert(!mex_contraction_zero_count(V{-1},1));\n\
    \    assert(!priced_interval_toggles(V{0},V{1},std::vector<PricedToggleWindow>{{0,2,1}}));\n\
    \    assert(!stocked_priced_interval_steps(V{0},V{1},std::vector<StockedIntervalStep>{{0,1,0,1,1}}));\n\
    \    assert(!dyadic_literal_repaint(V(3),V(3),V(6)));\n    std::cout<<checks<<\"\
    \ independent reference / replay checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BalloonErasureSurvivors.hpp
  - daily/algorithm/DyadicLiteralRepaint.hpp
  - daily/algorithm/LeftmostMinSumContractions.hpp
  - daily/algorithm/LowerNeighborErasure.hpp
  - daily/algorithm/MexContractionZeroCount.hpp
  - daily/algorithm/MonotonePointErasure.hpp
  - daily/algorithm/PricedIntervalToggles.hpp
  - daily/graph/SmallTerminalTJoin.hpp
  - daily/algorithm/StockedPricedIntervalSteps.hpp
  - daily/graph/MinCostFlow.hpp
  - daily/algorithm/SwapUnitValueAlignment.hpp
  - daily/algorithm/ThresholdWindowActivation.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_05.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:42:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_05.cpp
- /library/tests/sequence_transforms/range_05.cpp.html
title: tests/sequence_transforms/range_05.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DoubleJumpBinaryTraffic.hpp
    title: "110 \u3092 011 \u306B\u7F6E\u304D\u63DB\u3048\u308B\u4E8C\u6B69\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/algorithm/GrowingComponentFloodPaint.hpp
    title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u6975\u5927\u540C\u5024\u533A\u9593\
      \u306E\u4E00\u62EC\u4EE3\u5165\u306B\u3088\u308B\u7B49\u5024\u5316"
  - icon: ':warning:'
    path: daily/algorithm/IndivisibleWindowPrefix.hpp
    title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u5404\u70B9\u3078\u306E\u4E0D\u53EF\
      \u5206\u306A\u52A0\u7B97\u3092\u9078\u3076\u76EE\u6A19\u5217\u306E\u521D\u5230\
      \u9054\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/IntervalTicketAllocation.hpp
    title: "\u5404\u6307\u5B9A\u533A\u9593\u306E\u6709\u9650\u56DE\u6570\u306E\u4E00\
      \u70B9\u52A0\u7B97\u3067\u76EE\u6A19\u5217\u3078\u306E\u5909\u63DB\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/MinimumSubsetWindowCoupons.hpp
    title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u4E00\u70B9\u3078\u306E\u5358\u4F4D\
      \u52A0\u7B97\u3067\u76EE\u6A19\u5217\u3092\u4F5C\u308B\u6700\u5C0F\u533A\u9593\
      \u4F7F\u7528\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrderedKaryPileMerges.hpp
    title: "\u9023\u7D9A K \u9805\u3092\u548C1\u9805\u306B\u7E2E\u7D04\u3059\u308B\
      \u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/OrderedMidpointRefinement.hpp
    title: "\u96A3\u308A\u5408\u3046\u4E8C\u6574\u6570\u306E\u3061\u3087\u3046\u3069\
      \u4E2D\u70B9\u3092\u633F\u5165\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
    title: "\u63A5\u982D\u8F9E\u6700\u5C0F\u30FB\u63A5\u5C3E\u8F9E\u6700\u5927\u3078\
      \u7E2E\u3081\u3066\u4E00\u70B9\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ProperPalettePathDistance.hpp
    title: "\u96A3\u63A5\u7570\u5024\u5236\u7D04\u4ED8\u304D\u306E\u4E00\u70B9 mod\
      \ \u52A0\u6E1B\u7B97\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/SingleStrokePalette.hpp
    title: "\u5404\u6B63\u306E\u5024\u3092\u9AD8\u30051\u56DE\u4F7F\u3046\u533A\u9593\
      \u4E00\u62EC\u4EE3\u5165\u306B\u3088\u308B\u5217\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/DoubleJumpBinaryTraffic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleJumpBinaryTraffic.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DoubleJumpRun{std::size_t zero_rank;std::size_t jumps;};\n// Directed\
    \ triple rewrite 110 -> 011 (not the reverse).\ninline std::optional<std::vector<DoubleJumpRun>>\
    \ double_jump_binary_traffic(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(n!=q.size())return std::nullopt;\n  \
    \  std::vector<std::size_t> a,b;\n    for(std::size_t i=0;i<n;++i){\n        if((p[i]!=0\
    \ && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;\n        if(!p[i])a.push_back(i);\n\
    \        if(!q[i])b.push_back(i);\n    }\n    if(a.size()!=b.size())return std::nullopt;\n\
    \    std::vector<DoubleJumpRun> out;\n    for(std::size_t j=0;j<a.size();++j){\n\
    \        if(a[j]<b[j] || (a[j]-b[j])%2)return std::nullopt;\n        if(a[j]!=b[j])out.push_back({j,(a[j]-b[j])/2});\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/GrowingComponentFloodPaint.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingComponentFloodPaint.hpp.html\n\
    #include <algorithm>\n#include <array>\n#line 11 \"daily/algorithm/GrowingComponentFloodPaint.hpp\"\
    \n\nnamespace eez::daily {\nstruct GrowingFloodAnswer{std::size_t seed;std::vector<int>\
    \ colors;};\n// Choose a seed once. Recolor its ENTIRE current maximal monochromatic\
    \ run.\ninline GrowingFloodAnswer growing_component_flood_paint(\n        std::span<const\
    \ int> p,int final_color,std::size_t run_limit=1500){\n    if(p.empty())return\
    \ {0,{}};\n    std::vector<int> c;std::vector<std::size_t> first;\n    for(std::size_t\
    \ i=0;i<p.size();++i)if(!i || p[i]!=p[i-1]){c.push_back(p[i]);first.push_back(i);}\n\
    \    const auto n=c.size();if(n>run_limit || n>20000)throw std::length_error(\"\
    flood interval DP budget\");\n    using Cell=std::array<int,2>;std::vector<Cell>d(n*n);\n\
    \    auto at=[&](std::size_t l,std::size_t r)->Cell&{return d[l*n+r];};\n    for(std::size_t\
    \ len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){\n        auto r=l+len-1;const\
    \ auto a=at(l+1,r),b=at(l,r-1);\n        at(l,r)={std::min(a[0]+(c[l]!=c[l+1]),a[1]+(c[l]!=c[r])),\n\
    \                 std::min(b[0]+(c[r]!=c[l]),b[1]+(c[r]!=c[r-1]))};\n    }\n \
    \   std::size_t l=0,r=n-1;const auto pair=at(l,r);\n    int side=(pair[1]+(c[r]!=final_color)<pair[0]+(c[l]!=final_color));std::vector<int>\
    \ reverse;\n    if(c[side?r:l]!=final_color)reverse.push_back(final_color);\n\
    \    while(l<r){\n        const int terminal=c[side?r:l],old=at(l,r)[side];\n\
    \        if(side)--r;else ++l;\n        const auto smaller=at(l,r);\n        side=smaller[0]+(c[l]!=terminal)==old?0:1;\n\
    \        if(c[side?r:l]!=terminal)reverse.push_back(terminal);\n    }\n    std::reverse(reverse.begin(),reverse.end());return\
    \ {first[l],reverse};\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/IndivisibleWindowPrefix.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleWindowPrefix.hpp.html\n\
    #line 11 \"daily/algorithm/IndivisibleWindowPrefix.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct IndivisibleWindowGrant{std::size_t left,right;int amount;};\n// Each\
    \ grant offers its WHOLE amount independently to any subset of positions\n// in\
    \ its interval. Return first prefix length that can realize every target.\ninline\
    \ std::optional<std::size_t> indivisible_window_prefix(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const IndivisibleWindowGrant> grants,\n\
    \        std::size_t word_budget=2'000'000){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    for(auto [l,r,a]:grants)if(l>r || r>n || a<0)return std::nullopt;\n\
    \    std::vector<std::vector<std::uint64_t>> dp(n);std::vector<std::size_t> need(n);std::size_t\
    \ pending=0;\n    for(std::size_t i=0;i<n;++i){\n        auto d=std::int64_t(q[i])-p[i];if(d<0)return\
    \ std::nullopt;\n        need[i]=std::size_t(d);\n        if(d){const auto b=need[i]/64+1;if(b>word_budget)throw\
    \ std::length_error(\"subset rows exceed word budget\");\n            word_budget-=b;dp[i].assign(b,0);dp[i][0]=1;++pending;}\n\
    \    }\n    if(!pending)return 0;\n    for(std::size_t t=0;t<grants.size();++t){\n\
    \        auto [l,r,amount]=grants[t];const std::size_t a=std::size_t(amount);if(!a)continue;\n\
    \        for(std::size_t i=l;i<r;++i){\n            auto &v=dp[i];if(v.empty()\
    \ || a>need[i])continue;\n            const auto shift=a/64,bit=a%64;\n      \
    \      for(std::size_t j=v.size();j-->shift;){\n                auto word=v[j-shift]<<bit;\n\
    \                if(bit && j>shift)word|=v[j-shift-1]>>(64-bit);\n           \
    \     v[j]|=word;\n            }\n            if((v[need[i]/64]>>(need[i]%64))&1){v.clear();--pending;}\n\
    \        }\n        if(!pending)return t+1;\n    }\n    return std::nullopt;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/IntervalTicketAllocation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalTicketAllocation.hpp.html\n\
    #line 6 \"daily/algorithm/IntervalTicketAllocation.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/IntervalTicketAllocation.hpp\"\n#include <queue>\n#line\
    \ 12 \"daily/algorithm/IntervalTicketAllocation.hpp\"\n#include <tuple>\n#include\
    \ <utility>\n#line 15 \"daily/algorithm/IntervalTicketAllocation.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct IntervalTicketStock{std::size_t left,right;int stock;};\n\
    struct IntervalTicketUse{std::size_t group,position;std::int64_t times;};\n//\
    \ A ticket is consumed at exactly one position of its interval, adding one unit.\n\
    inline std::optional<std::vector<IntervalTicketUse>> interval_ticket_allocation(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const IntervalTicketStock>\
    \ groups){\n    if(p.size()!=q.size())return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ order;\n    for(std::size_t j=0;j<groups.size();++j){\n        const auto [l,r,c]=groups[j];if(l>r\
    \ || r>p.size() || c<0)return std::nullopt;\n        if(c)order.emplace_back(l,j);\n\
    \    }\n    std::sort(order.begin(),order.end());using E=std::tuple<std::size_t,std::size_t,std::int64_t>;\n\
    \    std::priority_queue<E,std::vector<E>,std::greater<E>> heap;\n    std::vector<IntervalTicketUse>\
    \ ans;std::size_t pos=0;\n    for(std::size_t i=0;i<p.size();++i){\n        auto\
    \ need=std::int64_t(q[i])-p[i];if(need<0)return std::nullopt;\n        while(pos<order.size()\
    \ && order[pos].first==i){\n            const auto j=order[pos++].second;heap.emplace(groups[j].right,j,groups[j].stock);\n\
    \        }\n        while(need){\n            while(!heap.empty() && std::get<0>(heap.top())<=i)heap.pop();\n\
    \            if(heap.empty())return std::nullopt;\n            auto [r,j,c]=heap.top();heap.pop();const\
    \ auto take=std::min(c,need);ans.push_back({j,i,take});\n            if(take<c)heap.emplace(r,j,c-take);\n\
    \            need-=take;\n        }\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/MinimumSubsetWindowCoupons.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSubsetWindowCoupons.hpp.html\n\
    #line 11 \"daily/algorithm/MinimumSubsetWindowCoupons.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SubsetWindowCoupon{std::size_t left,right;}; // [left,right)\n// Coupon\
    \ j may be used once: add one to any subset of its interval.\ninline std::optional<std::vector<std::size_t>>\
    \ minimum_subset_window_coupons(\n        std::span<const int> p,std::span<const\
    \ int> q,std::span<const SubsetWindowCoupon> coupons){\n    const auto n=p.size();if(q.size()!=n)return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> by_left;\n\
    \    for(std::size_t j=0;j<coupons.size();++j){\n        auto [l,r]=coupons[j];if(l>r\
    \ || r>n)return std::nullopt;by_left.emplace_back(l,j);\n    }\n    std::sort(by_left.begin(),by_left.end());\n\
    \    std::priority_queue<std::pair<std::size_t,std::size_t>> unused;\n    std::vector<std::size_t>end(n+1),chosen;std::size_t\
    \ active=0,t=0;\n    for(std::size_t i=0;i<n;++i){\n        if(q[i]<p[i])return\
    \ std::nullopt;\n        active-=end[i];\n        while(t<by_left.size() && by_left[t].first==i){\n\
    \            const auto j=by_left[t++].second;unused.emplace(coupons[j].right,j);\n\
    \        }\n        const auto need=std::uint64_t(std::int64_t(q[i])-p[i]);\n\
    \        while(active<need){\n            if(unused.empty() || unused.top().first<=i)return\
    \ std::nullopt;\n            auto [r,j]=unused.top();unused.pop();chosen.push_back(j);++end[r];++active;\n\
    \        }\n    }\n    return chosen;\n}\n}  // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/OrderedKaryPileMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedKaryPileMerges.hpp.html\n\
    #line 11 \"daily/algorithm/OrderedKaryPileMerges.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct KaryPileMerge {std::size_t left,right;}; // [left,right) original\
    \ cells\nstruct KaryPileMergeAnswer {std::int64_t cost;std::vector<KaryPileMerge>\
    \ merges;};\n// Merge exactly k consecutive piles to their sum; charge that sum\
    \ each time.\n// Source/target masses are strictly positive, so final blocks have\
    \ unique cuts.\ninline std::optional<KaryPileMergeAnswer> ordered_kary_pile_merges(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t\
    \ block_limit=400){\n    if(k<2)return std::nullopt;\n    for(int h:p)if(h<=0)return\
    \ std::nullopt;\n    for(int h:q)if(h<=0)return std::nullopt;\n    KaryPileMergeAnswer\
    \ ans{0,{}};std::size_t pos=0;\n    for(int goal:q){\n        const auto start=pos;std::int64_t\
    \ mass=0;\n        while(pos<p.size() && mass<goal)mass+=p[pos++];\n        if(mass!=goal)return\
    \ std::nullopt;\n        const auto n=pos-start;if(n==1)continue;\n        if(k>n\
    \ || (n-1)%(k-1))return std::nullopt;\n        if(n>block_limit || n>20000)throw\
    \ std::length_error(\"pile merge block DP budget\");\n        std::vector<std::int64_t>\
    \ sums(n+1),cost(n*n);std::vector<std::size_t> split(n*n);\n        for(std::size_t\
    \ i=0;i<n;++i)sums[i+1]=sums[i]+p[start+i];\n        for(std::size_t len=2;len<=n;++len)for(std::size_t\
    \ l=0;l+len<=n;++l){\n            const auto r=l+len-1;auto best=std::numeric_limits<std::int64_t>::max();\n\
    \            for(std::size_t m=l;m<r;m+=k-1){\n                auto x=cost[l*n+m]+cost[(m+1)*n+r];if(x<best){best=x;split[l*n+r]=m;}\n\
    \            }\n            cost[l*n+r]=best+((len-1)%(k-1)==0?sums[r+1]-sums[l]:0);\n\
    \        }\n        if(ans.cost>std::numeric_limits<std::int64_t>::max()-cost[n-1])throw\
    \ std::overflow_error(\"merge cost overflow\");\n        ans.cost+=cost[n-1];\n\
    \        struct Frame{std::size_t l,r;bool end;};std::vector<Frame> todo;todo.push_back({0,n-1,false});\n\
    \        while(!todo.empty()){\n            auto [l,r,end]=todo.back();todo.pop_back();if(l==r)continue;\n\
    \            if(end){if((r-l)%(k-1)==0)ans.merges.push_back({start+l,start+r+1});continue;}\n\
    \            auto m=split[l*n+r];todo.push_back({l,r,true});todo.push_back({m+1,r,false});todo.push_back({l,m,false});\n\
    \        }\n    }\n    return pos==p.size()?std::optional{ans}:std::nullopt;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedMidpointRefinement.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMidpointRefinement.hpp.html\n\
    #line 10 \"daily/algorithm/OrderedMidpointRefinement.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MidpointInsert{int left,right,value;};\n// Insert the EXACT integer\
    \ midpoint between adjacent coordinates, preserving old points.\ninline std::optional<std::vector<MidpointInsert>>\
    \ ordered_midpoint_refinement(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    auto strict=[](auto a){for(std::size_t i=1;i<a.size();++i)if(a[i-1]>=a[i])return\
    \ false;return true;};\n    if(!strict(p) || !strict(q) || q.size()<p.size())return\
    \ std::nullopt;\n    if(!p.size())return q.empty()?std::optional{std::vector<MidpointInsert>{}}:std::nullopt;\n\
    \    if(p.front()!=q.front() || p.back()!=q.back())return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ tasks;std::size_t j=0;\n    for(std::size_t i=1;i<p.size();++i){\n        const\
    \ auto old=j;while(j<q.size() && q[j]<p[i])++j;\n        if(j==q.size() || q[j]!=p[i])return\
    \ std::nullopt;\n        tasks.emplace_back(old,j);\n    }\n    std::vector<MidpointInsert>\
    \ steps;\n    while(!tasks.empty()){\n        auto [l,r]=tasks.back();tasks.pop_back();if(r-l==1)continue;\n\
    \        const auto sum=std::int64_t(q[l])+q[r];if(sum%2)return std::nullopt;\n\
    \        const int x=int(sum/2);auto it=std::lower_bound(q.begin()+l+1,q.begin()+r,x);\n\
    \        if(it==q.begin()+r || *it!=x)return std::nullopt;\n        const auto\
    \ mid=std::size_t(it-q.begin());steps.push_back({q[l],q[r],x});\n        tasks.emplace_back(l,mid);tasks.emplace_back(mid,r);\n\
    \    }\n    return steps;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/PrefixMinSuffixMaxCollapse.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp.html\n\
    #line 8 \"daily/algorithm/PrefixMinSuffixMaxCollapse.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct EndExtremeCollapse{bool prefix;std::size_t length;};\n// Contract\
    \ a prefix to its minimum OR a suffix to its maximum, reducing length.\ninline\
    \ std::optional<std::vector<EndExtremeCollapse>> prefix_min_suffix_max_collapse(\n\
    \        std::span<const int> p,int target){\n    const auto n=p.size();if(!n)return\
    \ std::nullopt;\n    std::vector<EndExtremeCollapse> a;\n    if(n==1)return p[0]==target?std::optional{a}:std::nullopt;\n\
    \    const auto [mi,ma]=std::minmax_element(p.begin(),p.end());\n    if(*mi==target){a.push_back({true,n});return\
    \ a;}if(*ma==target){a.push_back({false,n});return a;}\n    int low=p[0];\n  \
    \  for(std::size_t i=0;i<n;++i){\n        low=std::min(low,p[i]);if(p[i]!=target\
    \ || low!=target)continue;\n        if(*std::max_element(p.begin()+i+1,p.end())>=target){\n\
    \            a.push_back({false,n-i-1});a.push_back({true,i+2});\n        }else{a.push_back({true,i+1});a.push_back({false,n-i});}\n\
    \        return a;\n    }\n    int high=p[n-1];\n    for(std::size_t i=n;i--;){\n\
    \        high=std::max(high,p[i]);if(p[i]!=target || high!=target)continue;\n\
    \        if(*std::min_element(p.begin(),p.begin()+i)<=target){\n            a.push_back({true,i});a.push_back({false,n-i+1});\n\
    \        }else{a.push_back({false,n-i});a.push_back({true,i+1});}\n        return\
    \ a;\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/ProperPalettePathDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProperPalettePathDistance.hpp.html\n\
    #line 10 \"daily/algorithm/ProperPalettePathDistance.hpp\"\n\nnamespace eez::daily\
    \ {\n// Point +/-1 modulo palette, while forbidding equal adjacent colors at all\
    \ times.\n// Exact within the original contest bounds, keeping every sum within\
    \ int64.\ninline std::optional<std::int64_t> proper_palette_path_distance(\n \
    \       std::span<const int> p,std::span<const int> q,int palette){\n    if(p.size()!=q.size()\
    \ || palette<2)return std::nullopt;\n    const auto n=p.size();if(n>200000 ||\
    \ palette>1000000)throw std::length_error(\"proper path bounds\");\n    auto legal=[&](auto\
    \ a){for(std::size_t i=0;i<a.size();++i){\n        if(a[i]<0 || a[i]>=palette\
    \ || (i && a[i]==a[i-1]))return false;}\n        return true;};\n    if(!legal(p)||!legal(q))return\
    \ std::nullopt;\n    if(!n)return 0;\n    if(palette==2 && n>1)return std::equal(p.begin(),p.end(),q.begin())?std::optional<std::int64_t>{0}:std::nullopt;\n\
    \    std::int64_t a=p[0],b=q[0];std::vector<std::int64_t> diff{a-b};diff.reserve(n);\n\
    \    for(std::size_t i=1;i<n;++i){\n        a+=(p[i]-p[i-1]+palette)%palette;b+=(q[i]-q[i-1]+palette)%palette;diff.push_back(a-b);\n\
    \    }\n    std::nth_element(diff.begin(),diff.begin()+n/2,diff.end());const auto\
    \ med=diff[n/2];\n    const auto t=med/palette-(med%palette<0);\n    auto score=[&](std::int64_t\
    \ shift){std::int64_t count=0;for(auto x:diff){x-=shift;count+=x<0?-x:x;}return\
    \ count;};\n    return std::min(score(t*palette),score((t+1)*palette));\n}\n}\
    \  // namespace eez::daily\n#line 2 \"daily/algorithm/SingleStrokePalette.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStrokePalette.hpp.html\n\
    #line 5 \"daily/algorithm/SingleStrokePalette.hpp\"\n#include <map>\n#line 9 \"\
    daily/algorithm/SingleStrokePalette.hpp\"\n\nnamespace eez::daily {\nstruct SinglePaletteStroke\
    \ {std::size_t left,right;int color;};\n// Starting from background 0, paint every\
    \ positive final color at most once,\n// using one contiguous interval per color.\
    \ Background cannot be painted.\ninline std::optional<std::vector<SinglePaletteStroke>>\
    \ single_stroke_palette(std::span<const int> q){\n    std::map<int,std::size_t>\
    \ last;for(std::size_t i=0;i<q.size();++i){if(q[i]<0)return std::nullopt;last[q[i]]=i;}\n\
    \    std::vector<int> stack;std::map<int,bool> used;std::vector<SinglePaletteStroke>\
    \ result;\n    for(std::size_t i=0;i<q.size();++i){\n        const int c=q[i];\n\
    \        if(!c){if(!stack.empty())return std::nullopt;continue;}\n        if(!used[c]){used[c]=true;stack.push_back(c);result.push_back({i,last[c]+1,c});}\n\
    \        if(stack.back()!=c)return std::nullopt;\n        if(i==last[c])stack.pop_back();\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n#line 11 \"tests/sequence_transforms/range_04.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#line 16 \"tests/sequence_transforms/range_04.cpp\"\
    \n#include <random>\n#include <set>\nusing V=std::vector<int>;using U=std::size_t;using\
    \ namespace eez::daily;\nstatic int power(int b,int n){int s=1;while(n--)s*=b;return\
    \ s;}\nstatic V dec(int x,int n,int b){V a(n);for(auto &v:a){v=x%b;x/=b;}return\
    \ a;}\nstatic int enc(const V&v,int b){int x=0;for(U i=v.size();i--;)x=x*b+v[i];return\
    \ x;}\nstatic long long checks;\ntemplate<class F>static V bfs(int a,int states,F\
    \ edges){\n    V d(states,-1);std::queue<int> q;d[a]=0;q.push(a);\n    while(!q.empty()){auto\
    \ x=q.front();q.pop();edges(x,[&](int y){if(d[y]<0){d[y]=d[x]+1;q.push(y);}});}return\
    \ d;\n}\nstatic void coupons(){\n    std::mt19937 rng(314);\n    for(int it=0;it<4000;++it){\n\
    \        int n=int(rng()%6),m=int(rng()%7);V p(n),q(n);for(auto &v:q)v=int(rng()%3);\n\
    \        std::vector<SubsetWindowCoupon> windows;std::vector<IntervalTicketStock>\
    \ stocks;\n        std::vector<IndivisibleWindowGrant> grants;\n        for(int\
    \ j=0;j<m;++j){U l=rng()%(n+1),r=rng()%(n+1);if(r<l)std::swap(l,r);\n        \
    \    windows.push_back({l,r});stocks.push_back({l,r,int(rng()%3)});grants.push_back({l,r,int(rng()%4)});\n\
    \        }\n        int best=INT_MAX;\n        for(int mask=0;mask<(1<<m);++mask){\n\
    \            V cap(n);int num=0;for(int j=0;j<m;++j)if(mask>>j&1){\n         \
    \       auto [l,r]=windows[j];++num;for(U i=l;i<r;++i)++cap[i];\n            }\n\
    \            if(std::equal(q.begin(),q.end(),cap.begin(),[](int a,int b){return\
    \ a<=b;}))best=std::min(best,num);\n        }\n        auto sel=minimum_subset_window_coupons(p,q,windows);assert((sel?int(sel->size()):INT_MAX)==best);\n\
    \        if(sel){\n            V cover(n),used(m);for(auto j:*sel){assert(j<U(m)\
    \ && !used[j]++);auto [l,r]=windows[j];for(U i=l;i<r;++i)++cover[i];}\n      \
    \      for(int i=0;i<n;++i)assert(cover[i]>=q[i]);\n        }\n        std::set<V>\
    \ seen{p};for(auto [l,r,c]:stocks)for(int h=0;h<c;++h){\n            auto next=seen;for(auto\
    \ v:seen)for(U i=l;i<r;++i)if(v[i]<q[i]){++v[i];next.insert(v);--v[i];}\n    \
    \        seen.swap(next);\n        }\n        auto tick=interval_ticket_allocation(p,q,stocks);assert(bool(tick)==seen.contains(q));\n\
    \        if(tick){\n            V v=p,used(m);for(auto [j,i,t]:*tick){auto [l,r,c]=stocks.at(j);(void)c;assert(l<=i\
    \ && i<r && t>0);v[i]+=int(t);used[j]+=int(t);}\n            for(int j=0;j<m;++j){assert(used[j]<=stocks[j].stock);}assert(v==q);\n\
    \        }\n        int prefix=-1;std::vector<std::set<int>> reach(n,std::set<int>{0});\n\
    \        for(int t=0;t<=m;++t){\n            bool ok=true;for(int j=0;j<n;++j)if(!reach[j].contains(q[j]))ok=false;\n\
    \            if(ok){prefix=t;break;}if(t==m)break;\n            auto [l,r,val]=grants[t];for(U\
    \ i=l;i<r;++i){\n                auto next=reach[i];for(auto x:reach[i])next.insert(x+val);reach[i].swap(next);\n\
    \            }\n        }\n        auto pref=indivisible_window_prefix(p,q,grants);assert((pref?int(*pref):-1)==prefix);checks+=3;\n\
    \    }\n    // Cross both 64-bit boundaries and ensure a grant is never used twice.\n\
    \    std::vector<IndivisibleWindowGrant> g{{0,1,63},{0,1,1},{0,1,65}};\n    assert(indivisible_window_prefix(V{0},V{129},g)==3);\n\
    \    assert(!indivisible_window_prefix(V{0},V{126},g));\n}\nstatic void moving(){\n\
    \    for(int n=0;n<=9;++n)for(int a=0;a<(1<<n);++a){\n        auto d=bfs(a,1<<n,[&](int\
    \ x,auto go){for(int i=0;i+2<n;++i)if(((x>>i)&7)==3)go(x^(5<<i));});\n       \
    \ for(int b=0;b<(1<<n);++b){auto p=dec(a,n,2),q=dec(b,n,2);\n            auto\
    \ ans=double_jump_binary_traffic(p,q);assert(bool(ans)==(d[b]>=0));\n        \
    \    if(ans){\n                int c=0;for(auto [rank,k]:*ans){\n            \
    \        U m=0,i=0;while(i<p.size()){if(!p[i] && m++==rank)break;++i;}\n     \
    \               for(U t=0;t<k;++t){assert(i>=2 && !p[i] && p[i-1] && p[i-2]);p[i]=1;p[i-2]=0;i-=2;++c;}\n\
    \                }\n                assert(p==q && c==d[b]);\n            }++checks;\n\
    \        }\n    }\n    const int len=9;\n    auto coords=[](int m){V v;for(int\
    \ i=0;i<len;++i)if(m>>i&1)v.push_back(i-4);return v;};\n    for(int a=0;a<(1<<len);++a){\n\
    \        auto d=bfs(a,1<<len,[&](int x,auto go){int last=-1;for(int i=0;i<len;++i)if(x>>i&1){\n\
    \            if(last>=0 && (i+last)%2==0){go(x|(1<<((i+last)/2)));}last=i;\n \
    \       }});\n        auto p=coords(a);\n        for(int b=0;b<(1<<len);++b){auto\
    \ q=coords(b);auto ans=ordered_midpoint_refinement(p,q);assert((ans?int(ans->size()):-1)==d[b]);\n\
    \            if(ans){std::set<int> live(p.begin(),p.end());for(auto [l,r,x]:*ans){\n\
    \                auto f=live.find(l);assert(f!=live.end() && std::next(f)!=live.end()\
    \ && *std::next(f)==r);\n                assert(2*x==l+r && live.insert(x).second);\n\
    \            }assert(V(live.begin(),live.end())==q);}++checks;\n        }\n  \
    \  }\n}\nstatic void paints(){\n    for(int n=0;n<=5;++n){\n        const int\
    \ states=power(4,n);V seen(states);std::function<void(V,int)> paint=[&](V a,int\
    \ used){\n            seen[enc(a,4)]=1;\n            for(int c=1;c<4;++c)if(!(used>>c&1)){\n\
    \                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){auto v=a;std::fill(v.begin()+l,v.begin()+r,c);paint(v,used|(1<<c));}\n\
    \            }\n        };\n        paint(V(n),0);\n        for(int b=0;b<states;++b){V\
    \ q=dec(b,n,4);auto ans=single_stroke_palette(q);assert(bool(ans)==bool(seen[b]));\n\
    \            if(ans){V v(n),used(4);for(auto [l,r,c]:*ans){assert(!used[c]++);std::fill(v.begin()+l,v.begin()+r,c);}assert(v==q);}++checks;\n\
    \        }\n        if(!n)continue;\n        const int total=power(3,n);\n   \
    \     for(int a=0;a<total;++a){\n            auto p=dec(a,n,3);V best(3,INT_MAX);\n\
    \            auto fillrun=[](V &v,int seed,int color){\n                int l=seed,r=seed;while(l\
    \ && v[l-1]==v[seed])--l;while(r+1<int(v.size()) && v[r+1]==v[seed])++r;\n   \
    \             std::fill(v.begin()+l,v.begin()+r+1,color);\n            };\n  \
    \          for(int seed=0;seed<n;++seed){\n                auto d=bfs(a,total,[&](int\
    \ x,auto go){auto u=dec(x,n,3);for(int c=0;c<3;++c){auto v=u;fillrun(v,seed,c);go(enc(v,3));}});\n\
    \                for(int c=0;c<3;++c)best[c]=std::min(best[c],d[enc(V(n,c),3)]);\n\
    \            }\n            for(int c=0;c<3;++c){auto x=growing_component_flood_paint(p,c);assert(int(x.colors.size())==best[c]);\n\
    \                auto v=p;for(int col:x.colors)fillrun(v,int(x.seed),col);assert(v==V(n,c));++checks;}\n\
    \        }\n    }\n}\nstatic void extremes_and_merges(){\n    for(int n=0;n<=6;++n)for(int\
    \ a=0;a<power(3,n);++a){\n        auto p=dec(a,n,3);std::map<V,int> dist;std::queue<V>\
    \ seen;dist[p]=0;seen.push(p);\n        while(!seen.empty()){\n            auto\
    \ u=seen.front();seen.pop();for(U k=2;k<=u.size();++k)for(bool pref:{false,true}){\n\
    \                auto v=u;auto l=pref?v.begin():v.end()-int(k);\n            \
    \    auto score=pref?*std::min_element(l,l+k):*std::max_element(l,l+k);\n    \
    \            auto it=v.erase(l,l+k);v.insert(it,score);if(!dist.contains(v)){dist[v]=dist[u]+1;seen.push(v);}\n\
    \            }\n        }\n        for(int t=0;t<3;++t){auto q=V{t};auto s=prefix_min_suffix_max_collapse(p,t);assert((s?int(s->size()):-1)==(dist.contains(q)?dist[q]:-1));\n\
    \            if(s){auto v=p;for(auto [pref,k]:*s){assert(k>1 && k<=v.size());auto\
    \ l=pref?v.begin():v.end()-int(k);\n                const int c=pref?*std::min_element(l,l+k):*std::max_element(l,l+k);\n\
    \                auto it=v.erase(l,l+k);v.insert(it,c);\n            }assert(v==q);}++checks;\n\
    \        }\n        for(auto &v:p)++v;\n        for(int k=2;k<=4;++k){\n     \
    \       std::map<V,int> opt;std::vector<std::set<V>> by_len(n+1);opt[p]=0;by_len[n].insert(p);\n\
    \            for(int len=n;len>=k;--len)for(const auto& u:by_len[len]){\n    \
    \            for(int i=0;i+k<=len;++i){\n                    auto v=u;int sum=std::accumulate(v.begin()+i,v.begin()+i+k,0);v.erase(v.begin()+i+1,v.begin()+i+k);v[i]=sum;\n\
    \                    auto c=opt.at(u)+sum;if(!opt.contains(v) || c<opt[v]){opt[v]=c;by_len[v.size()].insert(v);}\n\
    \                }\n            }\n            std::vector<V> goals;for(const\
    \ auto& [v,c]:opt){(void)c;goals.push_back(v);}goals.push_back({2});goals.push_back({3,1});\n\
    \            for(auto& q:goals){auto s=ordered_kary_pile_merges(p,q,U(k));assert((s?s->cost:-1)==(opt.contains(q)?opt[q]:-1));\n\
    \                if(s){\n                    std::map<U,std::pair<U,int>> live;for(U\
    \ i=0;i<p.size();++i)live[i]={i+1,p[i]};int cost=0;\n                    for(auto\
    \ [l,r]:s->merges){U end=l;int sum=0;for(int j=0;j<k;++j){\n                 \
    \       auto next=live.at(end);live.erase(end);end=next.first;sum+=next.second;\n\
    \                    }assert(end==r);cost+=sum;live[l]={end,sum};}\n         \
    \           V v;for(auto [l,cell]:live){(void)l;v.push_back(cell.second);}assert(q==v\
    \ && cost==s->cost);\n                }++checks;\n            }\n        }\n \
    \   }\n}\nstatic void path(){\n    for(int n=0;n<=4;++n)for(int m=2;m<=5;++m){\n\
    \        const auto s=power(m,n);auto valid=[](const V&a){return std::adjacent_find(a.begin(),a.end())==a.end();};\n\
    \        for(int a=0;a<s;++a){auto p=dec(a,n,m);if(!valid(p))continue;\n     \
    \       auto d=bfs(a,s,[&](int x,auto go){auto u=dec(x,n,m);for(int i=0;i<n;++i)for(int\
    \ j:{1,m-1}){\n                auto v=u;v[i]=(v[i]+j)%m;if(valid(v))go(enc(v,m));\n\
    \            }});\n            for(int b=0;b<s;++b){auto q=dec(b,n,m);if(!valid(q))continue;auto\
    \ res=proper_palette_path_distance(p,q,m);\n                assert((res?*res:-1)==d[b]);++checks;}\n\
    \        }\n    }\n}\nint main(){\n    coupons();moving();paints();extremes_and_merges();path();\n\
    \    assert(!proper_palette_path_distance(V{0,0},V{1,2},3));\n    assert(!single_stroke_palette(V{1,0,1}));\n\
    \    assert(!ordered_midpoint_refinement(V{1,1},V{1,1}));\n    assert(!indivisible_window_prefix(V{2},V{1},{}));\n\
    \    assert(!ordered_kary_pile_merges(V{3},V{3},1));\n    assert(!interval_ticket_allocation(V{0},V{1},std::vector<IntervalTicketStock>{{0,1,-1}}));\n\
    \    std::cout<<checks<<\" independent reference or witness checks passed\\n\"\
    ;\n}\n"
  code: "#include \"daily/algorithm/DoubleJumpBinaryTraffic.hpp\"\n#include \"daily/algorithm/GrowingComponentFloodPaint.hpp\"\
    \n#include \"daily/algorithm/IndivisibleWindowPrefix.hpp\"\n#include \"daily/algorithm/IntervalTicketAllocation.hpp\"\
    \n#include \"daily/algorithm/MinimumSubsetWindowCoupons.hpp\"\n#include \"daily/algorithm/OrderedKaryPileMerges.hpp\"\
    \n#include \"daily/algorithm/OrderedMidpointRefinement.hpp\"\n#include \"daily/algorithm/PrefixMinSuffixMaxCollapse.hpp\"\
    \n#include \"daily/algorithm/ProperPalettePathDistance.hpp\"\n#include \"daily/algorithm/SingleStrokePalette.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <iostream>\n#include <map>\n\
    #include <queue>\n#include <random>\n#include <set>\nusing V=std::vector<int>;using\
    \ U=std::size_t;using namespace eez::daily;\nstatic int power(int b,int n){int\
    \ s=1;while(n--)s*=b;return s;}\nstatic V dec(int x,int n,int b){V a(n);for(auto\
    \ &v:a){v=x%b;x/=b;}return a;}\nstatic int enc(const V&v,int b){int x=0;for(U\
    \ i=v.size();i--;)x=x*b+v[i];return x;}\nstatic long long checks;\ntemplate<class\
    \ F>static V bfs(int a,int states,F edges){\n    V d(states,-1);std::queue<int>\
    \ q;d[a]=0;q.push(a);\n    while(!q.empty()){auto x=q.front();q.pop();edges(x,[&](int\
    \ y){if(d[y]<0){d[y]=d[x]+1;q.push(y);}});}return d;\n}\nstatic void coupons(){\n\
    \    std::mt19937 rng(314);\n    for(int it=0;it<4000;++it){\n        int n=int(rng()%6),m=int(rng()%7);V\
    \ p(n),q(n);for(auto &v:q)v=int(rng()%3);\n        std::vector<SubsetWindowCoupon>\
    \ windows;std::vector<IntervalTicketStock> stocks;\n        std::vector<IndivisibleWindowGrant>\
    \ grants;\n        for(int j=0;j<m;++j){U l=rng()%(n+1),r=rng()%(n+1);if(r<l)std::swap(l,r);\n\
    \            windows.push_back({l,r});stocks.push_back({l,r,int(rng()%3)});grants.push_back({l,r,int(rng()%4)});\n\
    \        }\n        int best=INT_MAX;\n        for(int mask=0;mask<(1<<m);++mask){\n\
    \            V cap(n);int num=0;for(int j=0;j<m;++j)if(mask>>j&1){\n         \
    \       auto [l,r]=windows[j];++num;for(U i=l;i<r;++i)++cap[i];\n            }\n\
    \            if(std::equal(q.begin(),q.end(),cap.begin(),[](int a,int b){return\
    \ a<=b;}))best=std::min(best,num);\n        }\n        auto sel=minimum_subset_window_coupons(p,q,windows);assert((sel?int(sel->size()):INT_MAX)==best);\n\
    \        if(sel){\n            V cover(n),used(m);for(auto j:*sel){assert(j<U(m)\
    \ && !used[j]++);auto [l,r]=windows[j];for(U i=l;i<r;++i)++cover[i];}\n      \
    \      for(int i=0;i<n;++i)assert(cover[i]>=q[i]);\n        }\n        std::set<V>\
    \ seen{p};for(auto [l,r,c]:stocks)for(int h=0;h<c;++h){\n            auto next=seen;for(auto\
    \ v:seen)for(U i=l;i<r;++i)if(v[i]<q[i]){++v[i];next.insert(v);--v[i];}\n    \
    \        seen.swap(next);\n        }\n        auto tick=interval_ticket_allocation(p,q,stocks);assert(bool(tick)==seen.contains(q));\n\
    \        if(tick){\n            V v=p,used(m);for(auto [j,i,t]:*tick){auto [l,r,c]=stocks.at(j);(void)c;assert(l<=i\
    \ && i<r && t>0);v[i]+=int(t);used[j]+=int(t);}\n            for(int j=0;j<m;++j){assert(used[j]<=stocks[j].stock);}assert(v==q);\n\
    \        }\n        int prefix=-1;std::vector<std::set<int>> reach(n,std::set<int>{0});\n\
    \        for(int t=0;t<=m;++t){\n            bool ok=true;for(int j=0;j<n;++j)if(!reach[j].contains(q[j]))ok=false;\n\
    \            if(ok){prefix=t;break;}if(t==m)break;\n            auto [l,r,val]=grants[t];for(U\
    \ i=l;i<r;++i){\n                auto next=reach[i];for(auto x:reach[i])next.insert(x+val);reach[i].swap(next);\n\
    \            }\n        }\n        auto pref=indivisible_window_prefix(p,q,grants);assert((pref?int(*pref):-1)==prefix);checks+=3;\n\
    \    }\n    // Cross both 64-bit boundaries and ensure a grant is never used twice.\n\
    \    std::vector<IndivisibleWindowGrant> g{{0,1,63},{0,1,1},{0,1,65}};\n    assert(indivisible_window_prefix(V{0},V{129},g)==3);\n\
    \    assert(!indivisible_window_prefix(V{0},V{126},g));\n}\nstatic void moving(){\n\
    \    for(int n=0;n<=9;++n)for(int a=0;a<(1<<n);++a){\n        auto d=bfs(a,1<<n,[&](int\
    \ x,auto go){for(int i=0;i+2<n;++i)if(((x>>i)&7)==3)go(x^(5<<i));});\n       \
    \ for(int b=0;b<(1<<n);++b){auto p=dec(a,n,2),q=dec(b,n,2);\n            auto\
    \ ans=double_jump_binary_traffic(p,q);assert(bool(ans)==(d[b]>=0));\n        \
    \    if(ans){\n                int c=0;for(auto [rank,k]:*ans){\n            \
    \        U m=0,i=0;while(i<p.size()){if(!p[i] && m++==rank)break;++i;}\n     \
    \               for(U t=0;t<k;++t){assert(i>=2 && !p[i] && p[i-1] && p[i-2]);p[i]=1;p[i-2]=0;i-=2;++c;}\n\
    \                }\n                assert(p==q && c==d[b]);\n            }++checks;\n\
    \        }\n    }\n    const int len=9;\n    auto coords=[](int m){V v;for(int\
    \ i=0;i<len;++i)if(m>>i&1)v.push_back(i-4);return v;};\n    for(int a=0;a<(1<<len);++a){\n\
    \        auto d=bfs(a,1<<len,[&](int x,auto go){int last=-1;for(int i=0;i<len;++i)if(x>>i&1){\n\
    \            if(last>=0 && (i+last)%2==0){go(x|(1<<((i+last)/2)));}last=i;\n \
    \       }});\n        auto p=coords(a);\n        for(int b=0;b<(1<<len);++b){auto\
    \ q=coords(b);auto ans=ordered_midpoint_refinement(p,q);assert((ans?int(ans->size()):-1)==d[b]);\n\
    \            if(ans){std::set<int> live(p.begin(),p.end());for(auto [l,r,x]:*ans){\n\
    \                auto f=live.find(l);assert(f!=live.end() && std::next(f)!=live.end()\
    \ && *std::next(f)==r);\n                assert(2*x==l+r && live.insert(x).second);\n\
    \            }assert(V(live.begin(),live.end())==q);}++checks;\n        }\n  \
    \  }\n}\nstatic void paints(){\n    for(int n=0;n<=5;++n){\n        const int\
    \ states=power(4,n);V seen(states);std::function<void(V,int)> paint=[&](V a,int\
    \ used){\n            seen[enc(a,4)]=1;\n            for(int c=1;c<4;++c)if(!(used>>c&1)){\n\
    \                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){auto v=a;std::fill(v.begin()+l,v.begin()+r,c);paint(v,used|(1<<c));}\n\
    \            }\n        };\n        paint(V(n),0);\n        for(int b=0;b<states;++b){V\
    \ q=dec(b,n,4);auto ans=single_stroke_palette(q);assert(bool(ans)==bool(seen[b]));\n\
    \            if(ans){V v(n),used(4);for(auto [l,r,c]:*ans){assert(!used[c]++);std::fill(v.begin()+l,v.begin()+r,c);}assert(v==q);}++checks;\n\
    \        }\n        if(!n)continue;\n        const int total=power(3,n);\n   \
    \     for(int a=0;a<total;++a){\n            auto p=dec(a,n,3);V best(3,INT_MAX);\n\
    \            auto fillrun=[](V &v,int seed,int color){\n                int l=seed,r=seed;while(l\
    \ && v[l-1]==v[seed])--l;while(r+1<int(v.size()) && v[r+1]==v[seed])++r;\n   \
    \             std::fill(v.begin()+l,v.begin()+r+1,color);\n            };\n  \
    \          for(int seed=0;seed<n;++seed){\n                auto d=bfs(a,total,[&](int\
    \ x,auto go){auto u=dec(x,n,3);for(int c=0;c<3;++c){auto v=u;fillrun(v,seed,c);go(enc(v,3));}});\n\
    \                for(int c=0;c<3;++c)best[c]=std::min(best[c],d[enc(V(n,c),3)]);\n\
    \            }\n            for(int c=0;c<3;++c){auto x=growing_component_flood_paint(p,c);assert(int(x.colors.size())==best[c]);\n\
    \                auto v=p;for(int col:x.colors)fillrun(v,int(x.seed),col);assert(v==V(n,c));++checks;}\n\
    \        }\n    }\n}\nstatic void extremes_and_merges(){\n    for(int n=0;n<=6;++n)for(int\
    \ a=0;a<power(3,n);++a){\n        auto p=dec(a,n,3);std::map<V,int> dist;std::queue<V>\
    \ seen;dist[p]=0;seen.push(p);\n        while(!seen.empty()){\n            auto\
    \ u=seen.front();seen.pop();for(U k=2;k<=u.size();++k)for(bool pref:{false,true}){\n\
    \                auto v=u;auto l=pref?v.begin():v.end()-int(k);\n            \
    \    auto score=pref?*std::min_element(l,l+k):*std::max_element(l,l+k);\n    \
    \            auto it=v.erase(l,l+k);v.insert(it,score);if(!dist.contains(v)){dist[v]=dist[u]+1;seen.push(v);}\n\
    \            }\n        }\n        for(int t=0;t<3;++t){auto q=V{t};auto s=prefix_min_suffix_max_collapse(p,t);assert((s?int(s->size()):-1)==(dist.contains(q)?dist[q]:-1));\n\
    \            if(s){auto v=p;for(auto [pref,k]:*s){assert(k>1 && k<=v.size());auto\
    \ l=pref?v.begin():v.end()-int(k);\n                const int c=pref?*std::min_element(l,l+k):*std::max_element(l,l+k);\n\
    \                auto it=v.erase(l,l+k);v.insert(it,c);\n            }assert(v==q);}++checks;\n\
    \        }\n        for(auto &v:p)++v;\n        for(int k=2;k<=4;++k){\n     \
    \       std::map<V,int> opt;std::vector<std::set<V>> by_len(n+1);opt[p]=0;by_len[n].insert(p);\n\
    \            for(int len=n;len>=k;--len)for(const auto& u:by_len[len]){\n    \
    \            for(int i=0;i+k<=len;++i){\n                    auto v=u;int sum=std::accumulate(v.begin()+i,v.begin()+i+k,0);v.erase(v.begin()+i+1,v.begin()+i+k);v[i]=sum;\n\
    \                    auto c=opt.at(u)+sum;if(!opt.contains(v) || c<opt[v]){opt[v]=c;by_len[v.size()].insert(v);}\n\
    \                }\n            }\n            std::vector<V> goals;for(const\
    \ auto& [v,c]:opt){(void)c;goals.push_back(v);}goals.push_back({2});goals.push_back({3,1});\n\
    \            for(auto& q:goals){auto s=ordered_kary_pile_merges(p,q,U(k));assert((s?s->cost:-1)==(opt.contains(q)?opt[q]:-1));\n\
    \                if(s){\n                    std::map<U,std::pair<U,int>> live;for(U\
    \ i=0;i<p.size();++i)live[i]={i+1,p[i]};int cost=0;\n                    for(auto\
    \ [l,r]:s->merges){U end=l;int sum=0;for(int j=0;j<k;++j){\n                 \
    \       auto next=live.at(end);live.erase(end);end=next.first;sum+=next.second;\n\
    \                    }assert(end==r);cost+=sum;live[l]={end,sum};}\n         \
    \           V v;for(auto [l,cell]:live){(void)l;v.push_back(cell.second);}assert(q==v\
    \ && cost==s->cost);\n                }++checks;\n            }\n        }\n \
    \   }\n}\nstatic void path(){\n    for(int n=0;n<=4;++n)for(int m=2;m<=5;++m){\n\
    \        const auto s=power(m,n);auto valid=[](const V&a){return std::adjacent_find(a.begin(),a.end())==a.end();};\n\
    \        for(int a=0;a<s;++a){auto p=dec(a,n,m);if(!valid(p))continue;\n     \
    \       auto d=bfs(a,s,[&](int x,auto go){auto u=dec(x,n,m);for(int i=0;i<n;++i)for(int\
    \ j:{1,m-1}){\n                auto v=u;v[i]=(v[i]+j)%m;if(valid(v))go(enc(v,m));\n\
    \            }});\n            for(int b=0;b<s;++b){auto q=dec(b,n,m);if(!valid(q))continue;auto\
    \ res=proper_palette_path_distance(p,q,m);\n                assert((res?*res:-1)==d[b]);++checks;}\n\
    \        }\n    }\n}\nint main(){\n    coupons();moving();paints();extremes_and_merges();path();\n\
    \    assert(!proper_palette_path_distance(V{0,0},V{1,2},3));\n    assert(!single_stroke_palette(V{1,0,1}));\n\
    \    assert(!ordered_midpoint_refinement(V{1,1},V{1,1}));\n    assert(!indivisible_window_prefix(V{2},V{1},{}));\n\
    \    assert(!ordered_kary_pile_merges(V{3},V{3},1));\n    assert(!interval_ticket_allocation(V{0},V{1},std::vector<IntervalTicketStock>{{0,1,-1}}));\n\
    \    std::cout<<checks<<\" independent reference or witness checks passed\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/DoubleJumpBinaryTraffic.hpp
  - daily/algorithm/GrowingComponentFloodPaint.hpp
  - daily/algorithm/IndivisibleWindowPrefix.hpp
  - daily/algorithm/IntervalTicketAllocation.hpp
  - daily/algorithm/MinimumSubsetWindowCoupons.hpp
  - daily/algorithm/OrderedKaryPileMerges.hpp
  - daily/algorithm/OrderedMidpointRefinement.hpp
  - daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
  - daily/algorithm/ProperPalettePathDistance.hpp
  - daily/algorithm/SingleStrokePalette.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_04.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_04.cpp
- /library/tests/sequence_transforms/range_04.cpp.html
title: tests/sequence_transforms/range_04.cpp
---

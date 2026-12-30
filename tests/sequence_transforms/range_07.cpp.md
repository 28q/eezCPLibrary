---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AbsoluteDistanceSortingCenters.hpp
    title: "\u4E00\u3064\u306E\u4E2D\u5FC3\u304B\u3089\u306E\u7D76\u5BFE\u8DDD\u96E2\
      \u3092\u975E\u6E1B\u5C11\u9806\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BankComplementSorting.hpp
    title: "\u5404\u70B9\u3092\u5019\u88DC\u3068\u306E\u5DEE\u306B\u4E00\u5EA6\u3060\
      \u3051\u7F6E\u304D\u63DB\u3048\u3066\u6574\u5217\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BudgetRadiusPowerFloor.hpp
    title: "\u5730\u70B9\u5225\u4F7F\u7528\u56DE\u6570\u4E0A\u9650\u4ED8\u304D\u534A\
      \u5F84 R \u533A\u9593\u52A0\u7B97\u306B\u3088\u308B\u6700\u5C0F\u5024\u306E\u6700\
      \u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingReplacementPalette.hpp
    title: "\u5171\u901A\u306E\u7F6E\u63DB\u5019\u88DC\u3067\u72ED\u7FA9\u5897\u52A0\
      \u5217\u3078\u76F4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/LeftmostUphillIncrement.hpp
    title: "A[i]<A[i+1] \u306E\u6700\u5DE6\u6DFB\u5B57\u3078\u306E\u5358\u4F4D\u52A0\
      \u7B97\u306E K \u56DE\u76EE"
  - icon: ':warning:'
    path: daily/algorithm/MirroredDifferenceChanges.hpp
    title: "\u5BFE\u79F0\u306A\u8981\u7D20\u5BFE\u306E\u7D76\u5BFE\u5DEE\u3092\u3059\
      \u3079\u3066\u540C\u3058\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneRangeOffsetFrequency.hpp
    title: "\u4E00\u533A\u9593\u306B\u540C\u3058\u5024\u3092\u52A0\u3048\u3066\u76EE\
      \u6A19\u5024\u306E\u51FA\u73FE\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedPositiveSplitRepair.hpp
    title: "\u4E00\u70B9\u3092\u6B63\u306E\u4E8C\u6570\u306B\u5206\u5272\u3057\u3066\
      \u975E\u6E1B\u5C11\u5217\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OriginalStockHeapRetreat.hpp
    title: "\u5404 i \u306E\u521D\u671F\u91CF3\u3092 i\u22121 \u306B1\u3001i\u2212\
      2 \u306B2\u79FB\u3059\u64CD\u4F5C\u306B\u3088\u308B\u6700\u5C0F\u5024\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/ParallelDescentErosion.hpp
    title: "\u6B8B\u5B58\u5DE6\u96A3\u3088\u308A\u5C0F\u3055\u3044\u8981\u7D20\u3092\
      \u4E00\u6589\u524A\u9664\u3059\u308B\u5B89\u5B9A\u5316\u56DE\u6570\u3068\u5404\
      \u524A\u9664\u6642\u523B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OrderedPositiveSplitRepair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPositiveSplitRepair.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct OrderedSplitBlock{int lower,smaller,larger;};\n\
    struct OrderedSplitRepair{std::uint64_t moves;std::vector<OrderedSplitBlock> blocks;};\n\
    // Split x into two ordered positive summands. Make the full sequence nondecreasing.\n\
    // Each block expands into smaller copies of lower, then larger copies of lower+1.\n\
    inline std::optional<OrderedSplitRepair> ordered_positive_split_repair(std::span<const\
    \ int> p){\n    OrderedSplitRepair out{0,std::vector<OrderedSplitBlock>(p.size())};int\
    \ cap=std::numeric_limits<int>::max();\n    for(auto i=p.size();i>0;){\n     \
    \   --i;if(p[i]<=0)return std::nullopt;\n        const int k=1+(p[i]-1)/cap,r=p[i]%k;cap=p[i]/k;\n\
    \        if(out.moves>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(k-1))throw\
    \ std::overflow_error(\"split count\");\n        out.moves+=std::uint64_t(k-1);out.blocks[i]={cap,k-r,r};\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/IncreasingReplacementPalette.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingReplacementPalette.hpp.html\n\
    #line 10 \"daily/algorithm/IncreasingReplacementPalette.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct IncreasingPalettePlan{int moves;std::vector<int> result;};\n// Replace\
    \ individual elements with values from a common reusable bank.\ninline std::optional<IncreasingPalettePlan>\
    \ increasing_replacement_palette(\n        std::span<const int> p,std::span<const\
    \ int> bank,std::size_t budget=8'000'000){\n    if(p.empty())return IncreasingPalettePlan{0,{}};\n\
    \    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::vector<int> vals(p.begin(),p.end());vals.insert(vals.end(),bank.begin(),bank.end());\n\
    \    std::sort(vals.begin(),vals.end());vals.erase(std::unique(vals.begin(),vals.end()),vals.end());\n\
    \    if(vals.size()<p.size())return std::nullopt;\n    if(vals.size()>=std::size_t(std::numeric_limits<int>::max())\
    \ || vals.size()>budget/p.size())\n        throw std::length_error(\"palette DP\
    \ budget\");\n    const int w=int(vals.size()),inf=int(p.size())+1;\n    std::vector<char>\
    \ has(w);for(int x:bank)has[std::lower_bound(vals.begin(),vals.end(),x)-vals.begin()]=1;\n\
    \    std::vector<int> dp(w,inf),next(w),back(p.size()*vals.size());\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        int best=i?inf:0,who=-1;\n        for(int j=0;j<w;++j){\n\
    \            next[j]=inf;\n            if(best<inf && (vals[j]==p[i] || has[j])){\n\
    \                back[i*w+j]=who;next[j]=best+int(vals[j]!=p[i]);\n          \
    \  }\n            if(dp[j]<best){best=dp[j];who=j;}\n        }dp.swap(next);\n\
    \    }\n    const auto it=std::min_element(dp.begin(),dp.end());if(*it==inf)return\
    \ std::nullopt;\n    IncreasingPalettePlan out{*it,std::vector<int>(p.size())};int\
    \ v=int(it-dp.begin());\n    for(auto i=p.size();i>0;){--i;out.result[i]=vals[v];v=back[i*w+v];}\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/AbsoluteDistanceSortingCenters.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteDistanceSortingCenters.hpp.html\n\
    #line 8 \"daily/algorithm/AbsoluteDistanceSortingCenters.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\n// Choose one integer x in [lo,hi]; replace every p[i]\
    \ by its distance from x.\ninline std::optional<std::pair<std::int64_t,std::int64_t>>\
    \ absolute_distance_sorting_centers(\n        std::span<const int> p,std::int64_t\
    \ lo,std::int64_t hi){\n    for(std::size_t i=1;i<p.size();++i){\n        const\
    \ auto s=std::int64_t(p[i-1])+p[i];\n        if(p[i-1]<p[i])hi=std::min(hi,s/2-std::int64_t(s%2<0));\n\
    \        if(p[i-1]>p[i])lo=std::max(lo,s/2+std::int64_t(s%2>0));\n    }\n    if(lo>hi)return\
    \ std::nullopt;\n    return std::pair{lo,hi};\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/algorithm/OneRangeOffsetFrequency.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneRangeOffsetFrequency.hpp.html\n\
    #line 6 \"daily/algorithm/OneRangeOffsetFrequency.hpp\"\n#include <map>\n#line\
    \ 8 \"daily/algorithm/OneRangeOffsetFrequency.hpp\"\n\nnamespace eez::daily {\n\
    struct RangeOffsetFrequency{std::size_t frequency,left,right;std::int64_t offset;};\n\
    // Add one signed constant on one half-open interval, or skip it.\ninline RangeOffsetFrequency\
    \ one_range_offset_frequency(std::span<const int> p,int target){\n    struct State{std::size_t\
    \ gain=0,targets=0,left=0;};\n    std::map<int,State> state;std::size_t total=0,best=0;RangeOffsetFrequency\
    \ ans{};\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]==target){++total;continue;}\n\
    \        auto& s=state[p[i]];const auto lost=total-s.targets;\n        if(s.gain<=lost){s.gain=1;s.left=i;}else{s.gain=s.gain-lost+1;}s.targets=total;\n\
    \        if(s.gain>best){best=s.gain;ans.left=s.left;ans.right=i+1;ans.offset=std::int64_t(target)-p[i];}\n\
    \    }\n    ans.frequency=total+best;return ans;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/algorithm/LeftmostUphillIncrement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostUphillIncrement.hpp.html\n\
    #line 12 \"daily/algorithm/LeftmostUphillIncrement.hpp\"\n\nnamespace eez::daily\
    \ {\n// Repeatedly add 1 at the leftmost i with p[i]<p[i+1]. Locate one 1-based\
    \ step.\ninline std::optional<std::size_t> leftmost_uphill_increment(std::span<const\
    \ int> p,std::uint64_t step){\n    if(!step)return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::pair<int,std::size_t>>\
    \ runs;\n    for(std::size_t j=0;j<p.size();++j){\n        auto l=j;\n       \
    \ while(!runs.empty() && runs.back().first<p[j]){\n            const auto [v,start]=runs.back();runs.pop_back();l=start;\n\
    \            const int to=runs.empty()?p[j]:std::min(p[j],runs.back().first);\n\
    \            const std::size_t width=j-l;\n            const std::uint64_t delta=std::uint64_t(std::int64_t(to)-v)*width;\n\
    \            if(step<=delta)return j-1-std::size_t((step-1)%width);\n        \
    \    step-=delta;\n        }\n        if(runs.empty() || runs.back().first>p[j])runs.emplace_back(p[j],l);\n\
    \    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/BankComplementSorting.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BankComplementSorting.hpp.html\n\
    #line 10 \"daily/algorithm/BankComplementSorting.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BankComplementSort{std::vector<std::int64_t> values;};\n// Either\
    \ keep p[i], or replace it ONCE with b-p[i] using a reusable bank value b.\ninline\
    \ std::optional<BankComplementSort> bank_complement_sorting(\n        std::span<const\
    \ int> p,std::span<const int> bank){\n    std::vector<int> b(bank.begin(),bank.end());std::sort(b.begin(),b.end());\n\
    \    BankComplementSort out;out.values.reserve(p.size());\n    std::int64_t previous=std::numeric_limits<std::int64_t>::lowest();\n\
    \    for(int x:p){\n        auto v=std::numeric_limits<std::int64_t>::max();\n\
    \        if(x>=previous)v=x;\n        // The first lower bound is unbounded and\
    \ must not add to INT64_MIN.\n        const auto it=out.values.empty()?b.begin():std::lower_bound(b.begin(),b.end(),previous+x);\n\
    \        if(it!=b.end())v=std::min(v,std::int64_t(*it)-x);\n        if(v==std::numeric_limits<std::int64_t>::max())return\
    \ std::nullopt;\n        out.values.push_back(v);previous=v;\n    }\n    return\
    \ out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MirroredDifferenceChanges.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MirroredDifferenceChanges.hpp.html\n\
    #line 12 \"daily/algorithm/MirroredDifferenceChanges.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MirroredDifferencePlan{int moves,difference;std::vector<int> result;};\n\
    // Point edits in [0,k]. All mirror pairs must finish with one common absolute\
    \ difference.\ninline std::optional<MirroredDifferencePlan> mirrored_difference_changes(std::span<const\
    \ int> p,int k){\n    if(k<0)return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    for(int x:p)if(x<0 || x>k)return\
    \ std::nullopt;\n    const int pairs=int(p.size()/2);std::vector<int> upper;std::map<int,int>\
    \ same; same[0]=0;\n    for(int i=0;i<pairs;++i){\n        const auto [x,y]=std::minmax(p[i],p[p.size()-1-i]);\n\
    \        upper.push_back(std::max(y,k-x));++same[y-x];\n    }\n    std::sort(upper.begin(),upper.end());int\
    \ answer=2*pairs,d=0;\n    for(auto [t,count]:same){\n        const int need=pairs+int(std::lower_bound(upper.begin(),upper.end(),t)-upper.begin())-count;\n\
    \        if(need<answer){answer=need;d=t;}\n    }\n    MirroredDifferencePlan\
    \ out{answer,d,std::vector<int>(p.begin(),p.end())};\n    for(int i=0;i<pairs;++i){\n\
    \        int& x=out.result[i];int& y=out.result[p.size()-1-i];\n        if(std::max(x,y)-std::min(x,y)==d)continue;\n\
    \        if(y>=d)x=y-d;else if(y<=k-d)x=y+d;\n        else if(x>=d)y=x-d;else\
    \ if(x<=k-d)y=x+d;\n        else{x=0;y=d;}\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/BudgetRadiusPowerFloor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRadiusPowerFloor.hpp.html\n\
    #line 8 \"daily/algorithm/BudgetRadiusPowerFloor.hpp\"\n#include <set>\n#line\
    \ 12 \"daily/algorithm/BudgetRadiusPowerFloor.hpp\"\n\nnamespace eez::daily {\n\
    struct RadiusPowerPlan{std::int64_t floor;std::vector<int> additions;};\n// A\
    \ unit bought at t raises every original level p[i] with |i-t|<=radius.\ninline\
    \ std::optional<RadiusPowerPlan> budget_radius_power_floor(\n        std::span<const\
    \ int> p,int radius,std::span<const int> cap,int budget){\n    if(radius<0 ||\
    \ budget<0 || p.empty() || p.size()!=cap.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    for(int c:cap)if(c<0)return std::nullopt;\n\
    \    const int n=int(p.size());\n    auto check=[&](std::int64_t goal,std::vector<int>&\
    \ used){\n        std::set<int> available;used.assign(n,0);std::vector<int> expire(n);int\
    \ active=0,spent=0;\n        for(int t=0;t<n;++t)if(cap[t])available.insert(t);\n\
    \        for(int i=0;i<n;++i){\n            active-=expire[i];\n            const\
    \ int r=int(std::min<std::int64_t>(n-1,std::int64_t(i)+radius));\n           \
    \ while(std::int64_t(p[i])+active<goal){\n                auto it=available.upper_bound(r);if(it==available.begin())return\
    \ false;--it;\n                const int t=*it;if(t<i-radius || spent==budget)return\
    \ false;\n                const int take=int(std::min<std::int64_t>({goal-p[i]-active,budget-spent,cap[t]-used[t]}));\n\
    \                used[t]+=take;active+=take;spent+=take;\n                const\
    \ auto end=std::int64_t(t)+radius+1;if(end<n)expire[std::size_t(end)]+=take;\n\
    \                if(used[t]==cap[t])available.erase(it);\n            }\n    \
    \    }return true;\n    };\n    std::int64_t lo=*std::min_element(p.begin(),p.end()),hi=lo+budget;\n\
    \    std::vector<int> used;\n    while(lo<hi){const auto mid=lo+(hi-lo+1)/2;if(check(mid,used))lo=mid;else\
    \ hi=mid-1;}\n    check(lo,used);return RadiusPowerPlan{lo,used};\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/OriginalStockHeapRetreat.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OriginalStockHeapRetreat.hpp.html\n\
    #line 9 \"daily/algorithm/OriginalStockHeapRetreat.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct OriginalHeapRetreat{std::int64_t floor;std::vector<int> sends;};\n\
    // In ORIGINAL index order, give 3 stones for sending 1 one step left and 2 two\
    \ steps left.\n// Received stones cannot be re-sent: x[i] <= floor(p[i]/3).\n\
    inline std::optional<OriginalHeapRetreat> original_stock_heap_retreat(std::span<const\
    \ int> p){\n    if(p.empty())return std::nullopt;\n    for(int x:p)if(x<0)return\
    \ std::nullopt;\n    auto try_goal=[&](std::int64_t goal,std::vector<int>& send){\n\
    \        send.assign(p.size(),0);std::int64_t near=0,far=0;\n        for(auto\
    \ j=p.size();j>0;){\n            --j;const auto have=p[j]+near+2*far;if(have<goal)return\
    \ false;\n            const int c=j>=2?int(std::min<std::int64_t>(p[j]/3,(have-goal)/3)):0;\n\
    \            send[j]=c;far=near;near=c;\n        }return true;\n    };\n    std::int64_t\
    \ lo=0,hi=*std::max_element(p.begin(),p.end());std::vector<int> send;\n    while(lo<hi){const\
    \ auto mid=lo+(hi-lo+1)/2;if(try_goal(mid,send))lo=mid;else hi=mid-1;}\n    try_goal(lo,send);return\
    \ OriginalHeapRetreat{lo,send};\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/ParallelDescentErosion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDescentErosion.hpp.html\n\
    #line 7 \"daily/algorithm/ParallelDescentErosion.hpp\"\n\nnamespace eez::daily\
    \ {\n// In each synchronous round erase every non-first entry below its current\
    \ predecessor.\nstruct DescentErosion{std::size_t rounds;std::vector<std::size_t>\
    \ death;};\ninline DescentErosion parallel_descent_erosion(std::span<const int>\
    \ p){\n    DescentErosion out{0,std::vector<std::size_t>(p.size())};std::vector<std::size_t>\
    \ st;\n    for(std::size_t i=0;i<p.size();++i){\n        std::size_t wait=0;\n\
    \        while(!st.empty() && p[st.back()]<=p[i]){\n            wait=std::max(wait,out.death[st.back()]);st.pop_back();\n\
    \        }\n        if(!st.empty())out.death[i]=wait+1;\n        out.rounds=std::max(out.rounds,out.death[i]);st.push_back(i);\n\
    \    }return out;\n}\n}  // namespace eez::daily\n#line 11 \"tests/sequence_transforms/range_07.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <queue>\n\
    #line 16 \"tests/sequence_transforms/range_07.cpp\"\nusing V=std::vector<int>;\n\
    using namespace eez::daily;\nauto words(int n,int k){std::vector<V> a(1);for(int\
    \ i=0;i<n;++i){std::vector<V>b;\n    for(const auto& x:a){for(int y=0;y<k;++y){auto\
    \ z=x;z.push_back(y);b.push_back(z);}}a.swap(b);}return a;}\nint main(){int cases=0;\n\
    \    for(int n=0;n<=4;++n)for(auto p:words(n,3)){for(int&x:p)++x;\n        std::set<V>\
    \ seen{p};std::queue<V> todo;todo.push(p);int opt=-1;\n        while(!todo.empty()){auto\
    \ v=todo.front();todo.pop();if(std::is_sorted(v.begin(),v.end())){opt=int(v.size())-n;break;}\n\
    \            for(int i=0;i<int(v.size());++i)for(int x=1;x<v[i];++x){auto y=v;y[i]-=x;y.insert(y.begin()+i,x);\n\
    \                if(seen.insert(y).second)todo.push(y);}}\n        auto s=ordered_positive_split_repair(p);assert(s\
    \ && int(s->moves)==opt);V y;\n        for(int i=0;i<n;++i){const auto [x,a,b]=s->blocks[i];assert(a*x+b*(x+1)==p[i]);y.insert(y.end(),a,x);y.insert(y.end(),b,x+1);}\n\
    \        assert(std::is_sorted(y.begin(),y.end()));++cases;\n    }\n    for(int\
    \ n=0;n<=4;++n)for(const auto& p:words(n,4))for(int mask=0;mask<16;++mask){\n\
    \        V bank;for(int j=0;j<4;++j)if(mask>>j&1)bank.push_back(j);\n        int\
    \ best=n+1;V first;bool feasible=false;\n        auto enumerate=[&](auto&& self,int\
    \ i,V& y,int moves,bool mode)->void{\n            if(i==n){if(mode){if(!feasible\
    \ || y<first){feasible=true;first=y;}}else best=std::min(best,moves);return;}\n\
    \            V options=bank;if(mode)for(int& x:options)x-=p[i];options.push_back(p[i]);\n\
    \            for(int x:options)if(i==0 || (mode?y.back()<=x:y.back()<x)){\n  \
    \              y.push_back(x);self(self,i+1,y,moves+(x!=p[i]),mode);y.pop_back();}\n\
    \        };\n        V tmp;enumerate(enumerate,0,tmp,0,false);enumerate(enumerate,0,tmp,0,true);\n\
    \        auto a=increasing_replacement_palette(p,bank);assert((a?a->moves:n+1)==best);\n\
    \        if(a){int d=0;for(int i=0;i<n;++i){if(i)assert(a->result[i-1]<a->result[i]);if(p[i]!=a->result[i]){++d;\n\
    \            assert(std::find(bank.begin(),bank.end(),a->result[i])!=bank.end());}}assert(d==a->moves);}\n\
    \        auto b=bank_complement_sorting(p,bank);assert(bool(b)==feasible);if(b)assert(V(b->values.begin(),b->values.end())==first);cases+=2;\n\
    \    }\n    for(int n=0;n<=7;++n)for(auto p:words(n,3)){\n        for(int&x:p)--x;\n\
    \        const auto interval=absolute_distance_sorting_centers(p,-5,5);\n    \
    \    for(int c=-5;c<=5;++c){V y=p;for(int&x:y)x=std::abs(x-c);\n            assert((interval\
    \ && interval->first<=c && c<=interval->second)==std::is_sorted(y.begin(),y.end()));++cases;}\n\
    \        for(int t=-1;t<=1;++t){int mx=0;for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)for(int\
    \ h=-2;h<=2;++h){\n            int v=0;for(int i=0;i<n;++i)v+=p[i]+(l<=i && i<r?h:0)==t;mx=std::max(mx,v);}\n\
    \            auto s=one_range_offset_frequency(p,t);assert(int(s.frequency)==mx);V\
    \ y=p;for(auto i=s.left;i<s.right;++i)y[i]+=int(s.offset);\n            assert(std::count(y.begin(),y.end(),t)==mx);++cases;}\n\
    \        V u=p;int steps=0;for(;;){int i=0;while(i+1<n && u[i]>=u[i+1])++i;if(i+1>=n)break;\n\
    \            ++steps;assert(leftmost_uphill_increment(p,steps)==std::size_t(i));++u[i];++cases;}\n\
    \        assert(!leftmost_uphill_increment(p,steps+1));\n        V ids(n);std::iota(ids.begin(),ids.end(),0);V\
    \ death(n);int rounds=0;\n        for(;;){V keep;for(int j=0;j<int(ids.size());++j){auto\
    \ i=ids[j];\n            if(j && p[i]<p[ids[j-1]])death[i]=rounds+1;else keep.push_back(i);}\n\
    \            if(ids==keep){break;}++rounds;ids.swap(keep);}\n        auto a=parallel_descent_erosion(p);assert(a.rounds==std::size_t(rounds)\
    \ && V(a.death.begin(),a.death.end())==death);++cases;\n    }\n    for(int n=0;n<=5;++n){const\
    \ auto all=words(n,3);for(auto& p:all){\n        int opt=n;for(auto& q:all){int\
    \ d=n?std::abs(q.front()-q.back()):0,c=0;bool yes=true;\n            for(int i=0;i<n;++i){c+=p[i]!=q[i];if(i<n/2\
    \ && std::abs(q[i]-q[n-1-i])!=d)yes=false;}if(yes)opt=std::min(opt,c);}\n    \
    \    auto a=mirrored_difference_changes(p,2);assert(a && a->moves==opt);\n   \
    \     int c=0;for(int i=0;i<n;++i){assert(a->result[i]>=0 && a->result[i]<=2);c+=a->result[i]!=p[i];\n\
    \            if(i<n/2)assert(std::abs(a->result[i]-a->result[n-1-i])==a->difference);}assert(c==opt);++cases;\n\
    \    }}\n    for(int n=1;n<=4;++n)for(auto& p:words(n,2))for(auto& cap:words(n,2))for(int\
    \ r=0;r<n;++r)for(int b=0;b<=n;++b){\n        int best=-100;for(auto& x:words(n,2)){bool\
    \ ok=true;int sum=0;V y=p;for(int i=0;i<n;++i){\n            if(x[i]>cap[i]){ok=false;}sum+=x[i];for(int\
    \ j=0;j<n;++j)if(std::abs(i-j)<=r)y[j]+=x[i];}\n            if(ok && sum<=b)best=std::max(best,*std::min_element(y.begin(),y.end()));}\n\
    \        auto a=budget_radius_power_floor(p,r,cap,b);assert(a && a->floor==best);\n\
    \        int sum=0;V y=p;for(int i=0;i<n;++i){assert(a->additions[i]<=cap[i]);sum+=a->additions[i];\n\
    \           for(int j=0;j<n;++j)if(std::abs(i-j)<=r)y[j]+=a->additions[i];}\n\
    \        assert(sum<=b && *std::min_element(y.begin(),y.end())==best);++cases;\n\
    \    }\n    for(int n=1;n<=6;++n)for(auto p:words(n,4)){for(int& x:p)x*=2;\n \
    \       int best=-1;auto f=[&](auto&& self,int i,V& v)->void{\n            if(i>=n){best=std::max(best,*std::min_element(v.begin(),v.end()));return;}\n\
    \            for(int k=0;k<=p[i]/3;++k){v[i]-=3*k;v[i-1]+=k;v[i-2]+=2*k;self(self,i+1,v);v[i]+=3*k;v[i-1]-=k;v[i-2]-=2*k;}};\n\
    \        V y=p;f(f,2,y);auto a=original_stock_heap_retreat(p);assert(a && a->floor==best);\n\
    \        for(int i=2;i<n;++i){const auto k=a->sends[i];assert(k>=0 && 3*k<=p[i]);y[i]-=3*k;y[i-1]+=k;y[i-2]+=2*k;}\n\
    \        assert(*std::min_element(y.begin(),y.end())==best);++cases;\n    }\n\
    \    assert(absolute_distance_sorting_centers(V{INT32_MIN,INT32_MAX},INT64_MIN,INT64_MAX)->second==-1);\n\
    \    assert(!ordered_positive_split_repair(V{0}));assert(!budget_radius_power_floor(V{0},0,V{-1},1));\n\
    \    assert(!original_stock_heap_retreat(V{-1}));std::cout<<\"range 07: \"<<cases<<\"\
    \ independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/OrderedPositiveSplitRepair.hpp\"\n#include \"\
    daily/algorithm/IncreasingReplacementPalette.hpp\"\n#include \"daily/algorithm/AbsoluteDistanceSortingCenters.hpp\"\
    \n#include \"daily/algorithm/OneRangeOffsetFrequency.hpp\"\n#include \"daily/algorithm/LeftmostUphillIncrement.hpp\"\
    \n#include \"daily/algorithm/BankComplementSorting.hpp\"\n#include \"daily/algorithm/MirroredDifferenceChanges.hpp\"\
    \n#include \"daily/algorithm/BudgetRadiusPowerFloor.hpp\"\n#include \"daily/algorithm/OriginalStockHeapRetreat.hpp\"\
    \n#include \"daily/algorithm/ParallelDescentErosion.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <queue>\n#include <set>\nusing\
    \ V=std::vector<int>;\nusing namespace eez::daily;\nauto words(int n,int k){std::vector<V>\
    \ a(1);for(int i=0;i<n;++i){std::vector<V>b;\n    for(const auto& x:a){for(int\
    \ y=0;y<k;++y){auto z=x;z.push_back(y);b.push_back(z);}}a.swap(b);}return a;}\n\
    int main(){int cases=0;\n    for(int n=0;n<=4;++n)for(auto p:words(n,3)){for(int&x:p)++x;\n\
    \        std::set<V> seen{p};std::queue<V> todo;todo.push(p);int opt=-1;\n   \
    \     while(!todo.empty()){auto v=todo.front();todo.pop();if(std::is_sorted(v.begin(),v.end())){opt=int(v.size())-n;break;}\n\
    \            for(int i=0;i<int(v.size());++i)for(int x=1;x<v[i];++x){auto y=v;y[i]-=x;y.insert(y.begin()+i,x);\n\
    \                if(seen.insert(y).second)todo.push(y);}}\n        auto s=ordered_positive_split_repair(p);assert(s\
    \ && int(s->moves)==opt);V y;\n        for(int i=0;i<n;++i){const auto [x,a,b]=s->blocks[i];assert(a*x+b*(x+1)==p[i]);y.insert(y.end(),a,x);y.insert(y.end(),b,x+1);}\n\
    \        assert(std::is_sorted(y.begin(),y.end()));++cases;\n    }\n    for(int\
    \ n=0;n<=4;++n)for(const auto& p:words(n,4))for(int mask=0;mask<16;++mask){\n\
    \        V bank;for(int j=0;j<4;++j)if(mask>>j&1)bank.push_back(j);\n        int\
    \ best=n+1;V first;bool feasible=false;\n        auto enumerate=[&](auto&& self,int\
    \ i,V& y,int moves,bool mode)->void{\n            if(i==n){if(mode){if(!feasible\
    \ || y<first){feasible=true;first=y;}}else best=std::min(best,moves);return;}\n\
    \            V options=bank;if(mode)for(int& x:options)x-=p[i];options.push_back(p[i]);\n\
    \            for(int x:options)if(i==0 || (mode?y.back()<=x:y.back()<x)){\n  \
    \              y.push_back(x);self(self,i+1,y,moves+(x!=p[i]),mode);y.pop_back();}\n\
    \        };\n        V tmp;enumerate(enumerate,0,tmp,0,false);enumerate(enumerate,0,tmp,0,true);\n\
    \        auto a=increasing_replacement_palette(p,bank);assert((a?a->moves:n+1)==best);\n\
    \        if(a){int d=0;for(int i=0;i<n;++i){if(i)assert(a->result[i-1]<a->result[i]);if(p[i]!=a->result[i]){++d;\n\
    \            assert(std::find(bank.begin(),bank.end(),a->result[i])!=bank.end());}}assert(d==a->moves);}\n\
    \        auto b=bank_complement_sorting(p,bank);assert(bool(b)==feasible);if(b)assert(V(b->values.begin(),b->values.end())==first);cases+=2;\n\
    \    }\n    for(int n=0;n<=7;++n)for(auto p:words(n,3)){\n        for(int&x:p)--x;\n\
    \        const auto interval=absolute_distance_sorting_centers(p,-5,5);\n    \
    \    for(int c=-5;c<=5;++c){V y=p;for(int&x:y)x=std::abs(x-c);\n            assert((interval\
    \ && interval->first<=c && c<=interval->second)==std::is_sorted(y.begin(),y.end()));++cases;}\n\
    \        for(int t=-1;t<=1;++t){int mx=0;for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)for(int\
    \ h=-2;h<=2;++h){\n            int v=0;for(int i=0;i<n;++i)v+=p[i]+(l<=i && i<r?h:0)==t;mx=std::max(mx,v);}\n\
    \            auto s=one_range_offset_frequency(p,t);assert(int(s.frequency)==mx);V\
    \ y=p;for(auto i=s.left;i<s.right;++i)y[i]+=int(s.offset);\n            assert(std::count(y.begin(),y.end(),t)==mx);++cases;}\n\
    \        V u=p;int steps=0;for(;;){int i=0;while(i+1<n && u[i]>=u[i+1])++i;if(i+1>=n)break;\n\
    \            ++steps;assert(leftmost_uphill_increment(p,steps)==std::size_t(i));++u[i];++cases;}\n\
    \        assert(!leftmost_uphill_increment(p,steps+1));\n        V ids(n);std::iota(ids.begin(),ids.end(),0);V\
    \ death(n);int rounds=0;\n        for(;;){V keep;for(int j=0;j<int(ids.size());++j){auto\
    \ i=ids[j];\n            if(j && p[i]<p[ids[j-1]])death[i]=rounds+1;else keep.push_back(i);}\n\
    \            if(ids==keep){break;}++rounds;ids.swap(keep);}\n        auto a=parallel_descent_erosion(p);assert(a.rounds==std::size_t(rounds)\
    \ && V(a.death.begin(),a.death.end())==death);++cases;\n    }\n    for(int n=0;n<=5;++n){const\
    \ auto all=words(n,3);for(auto& p:all){\n        int opt=n;for(auto& q:all){int\
    \ d=n?std::abs(q.front()-q.back()):0,c=0;bool yes=true;\n            for(int i=0;i<n;++i){c+=p[i]!=q[i];if(i<n/2\
    \ && std::abs(q[i]-q[n-1-i])!=d)yes=false;}if(yes)opt=std::min(opt,c);}\n    \
    \    auto a=mirrored_difference_changes(p,2);assert(a && a->moves==opt);\n   \
    \     int c=0;for(int i=0;i<n;++i){assert(a->result[i]>=0 && a->result[i]<=2);c+=a->result[i]!=p[i];\n\
    \            if(i<n/2)assert(std::abs(a->result[i]-a->result[n-1-i])==a->difference);}assert(c==opt);++cases;\n\
    \    }}\n    for(int n=1;n<=4;++n)for(auto& p:words(n,2))for(auto& cap:words(n,2))for(int\
    \ r=0;r<n;++r)for(int b=0;b<=n;++b){\n        int best=-100;for(auto& x:words(n,2)){bool\
    \ ok=true;int sum=0;V y=p;for(int i=0;i<n;++i){\n            if(x[i]>cap[i]){ok=false;}sum+=x[i];for(int\
    \ j=0;j<n;++j)if(std::abs(i-j)<=r)y[j]+=x[i];}\n            if(ok && sum<=b)best=std::max(best,*std::min_element(y.begin(),y.end()));}\n\
    \        auto a=budget_radius_power_floor(p,r,cap,b);assert(a && a->floor==best);\n\
    \        int sum=0;V y=p;for(int i=0;i<n;++i){assert(a->additions[i]<=cap[i]);sum+=a->additions[i];\n\
    \           for(int j=0;j<n;++j)if(std::abs(i-j)<=r)y[j]+=a->additions[i];}\n\
    \        assert(sum<=b && *std::min_element(y.begin(),y.end())==best);++cases;\n\
    \    }\n    for(int n=1;n<=6;++n)for(auto p:words(n,4)){for(int& x:p)x*=2;\n \
    \       int best=-1;auto f=[&](auto&& self,int i,V& v)->void{\n            if(i>=n){best=std::max(best,*std::min_element(v.begin(),v.end()));return;}\n\
    \            for(int k=0;k<=p[i]/3;++k){v[i]-=3*k;v[i-1]+=k;v[i-2]+=2*k;self(self,i+1,v);v[i]+=3*k;v[i-1]-=k;v[i-2]-=2*k;}};\n\
    \        V y=p;f(f,2,y);auto a=original_stock_heap_retreat(p);assert(a && a->floor==best);\n\
    \        for(int i=2;i<n;++i){const auto k=a->sends[i];assert(k>=0 && 3*k<=p[i]);y[i]-=3*k;y[i-1]+=k;y[i-2]+=2*k;}\n\
    \        assert(*std::min_element(y.begin(),y.end())==best);++cases;\n    }\n\
    \    assert(absolute_distance_sorting_centers(V{INT32_MIN,INT32_MAX},INT64_MIN,INT64_MAX)->second==-1);\n\
    \    assert(!ordered_positive_split_repair(V{0}));assert(!budget_radius_power_floor(V{0},0,V{-1},1));\n\
    \    assert(!original_stock_heap_retreat(V{-1}));std::cout<<\"range 07: \"<<cases<<\"\
    \ independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/OrderedPositiveSplitRepair.hpp
  - daily/algorithm/IncreasingReplacementPalette.hpp
  - daily/algorithm/AbsoluteDistanceSortingCenters.hpp
  - daily/algorithm/OneRangeOffsetFrequency.hpp
  - daily/algorithm/LeftmostUphillIncrement.hpp
  - daily/algorithm/BankComplementSorting.hpp
  - daily/algorithm/MirroredDifferenceChanges.hpp
  - daily/algorithm/BudgetRadiusPowerFloor.hpp
  - daily/algorithm/OriginalStockHeapRetreat.hpp
  - daily/algorithm/ParallelDescentErosion.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_07.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:43:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_07.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_07.cpp
- /library/tests/sequence_transforms/range_07.cpp.html
title: tests/sequence_transforms/range_07.cpp
---

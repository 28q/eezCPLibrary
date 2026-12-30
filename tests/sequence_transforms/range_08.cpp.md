---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DequeInsertionInversionMinimum.hpp
    title: "\u9806\u756A\u306B\u8AAD\u3093\u3060\u6570\u3092\u524D\u5F8C\u306B\u7F6E\
      \u3044\u3066\u8EE2\u5012\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DiscreteWaterPour.hpp
    title: "\u6307\u5B9A\u59CB\u70B9\u304B\u3089\u306E\u5DE6\u512A\u5148\u975E\u5897\
      \u52A0\u7D4C\u8DEF\u4E0A\u306E\u6700\u5C0F\u5024\u3078\u306E\u5358\u4F4D\u52A0\
      \u7B97\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/MaximumZeroPrefixRepairs.hpp
    title: "\u6307\u5B9A\u70B9\u3092\u66F8\u304D\u63DB\u3048\u3066\u548C 0 \u306E\u63A5\
      \u982D\u8F9E\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumFrontQueueRemoval.hpp
    title: "\u5148\u982D\u6700\u5C0F\u5024\u306E\u524A\u9664\u3068\u305D\u306E\u4ED6\
      \u306E\u672B\u5C3E\u79FB\u52D5\u306B\u3088\u308B\u7A7A\u5217\u5316\u306E\u64CD\
      \u4F5C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MirrorCreaseFolding.hpp
    title: "\u7AEF\u533A\u9593\u306E\u9006\u9806\u304C\u96A3\u63A5\u533A\u9593\u306B\
      \u4E00\u81F4\u3059\u308B\u5834\u5408\u306E\u524A\u9664\u306B\u3088\u308B\u5217\
      \u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/NoncoprimeNeighborMerges.hpp
    title: "\u4E92\u3044\u306B\u7D20\u3067\u306A\u3044\u96A3\u63A5\u4E8C\u6570\u3092\
      \u6700\u5C0F\u516C\u500D\u6570\u306B\u7D50\u5408\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PairSumGapInsertion.hpp
    title: "\u4E8C\u5019\u88DC\u306E\u548C\u3092\u4E00\u70B9\u633F\u5165\u3057\u3066\
      \u6700\u5927\u9699\u9593\u3092\u7E2E\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PivotMinimumPrefixSignFlips.hpp
    title: "\u7B26\u53F7\u53CD\u8EE2\u3067\u6307\u5B9A\u63A5\u982D\u8F9E\u3092\u5168\
      \u63A5\u982D\u8F9E\u548C\u306E\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixMexAppendConstruction.hpp
    title: "\u5404\u8FFD\u52A0\u76F4\u5F8C\u306E MEX \u3092\u6307\u5B9A\u901A\u308A\
      \u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedZigzagDecrements.hpp
    title: "\u70B9\u3054\u3068\u306E\u5358\u4FA1\u3067\u5024\u3092\u6E1B\u3089\u3057\
      \u53B3\u5BC6\u306A\u30B8\u30B0\u30B6\u30B0\u306B\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/NoncoprimeNeighborMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncoprimeNeighborMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborLcmJoin{std::size_t left,middle,right;std::uint64_t\
    \ result;};\n// Adjacent positive numbers with gcd>1 may be replaced by their\
    \ least common multiple.\ninline std::optional<std::vector<NeighborLcmJoin>> noncoprime_neighbor_merges(\n\
    \        std::span<const std::uint64_t> p,std::span<const std::uint64_t> q,std::size_t\
    \ limit=240){\n    for(auto x:p)if(!x)return std::nullopt;\n    for(auto x:q)if(!x)return\
    \ std::nullopt;\n    if(q.size()>p.size())return std::nullopt;\n    if(p.size()>std::min<std::size_t>(limit,1000))throw\
    \ std::length_error(\"neighbor lcm DP limit\");\n    const auto n=p.size(),m=q.size(),none=n+1;\n\
    \    std::vector<std::vector<std::size_t>> cuts(m+1,std::vector<std::size_t>(n+1,none));cuts[0][0]=0;\n\
    \    struct Block{std::uint64_t value;std::size_t left;};\n    auto append=[](std::vector<Block>&\
    \ st,std::uint64_t v,std::size_t i,std::vector<NeighborLcmJoin>* emit){\n    \
    \    auto l=i;\n        while(!st.empty()){\n            const auto b=st.back();const\
    \ auto g=std::gcd(b.value,v);if(g==1)break;\n            v=(b.value/g)*v;if(emit)emit->push_back({b.left,l,i+1,v});\n\
    \            l=b.left;st.pop_back();\n        }st.push_back({v,l});\n    };\n\
    \    for(std::size_t t=0;t<m;++t)for(std::size_t l=0;l<n;++l)if(cuts[t][l]!=none){\n\
    \        std::vector<Block> st;\n        for(auto i=l;i<n && q[t]%p[i]==0;++i){\n\
    \            append(st,p[i],i,nullptr);\n            if(st.size()==1 && st[0].value==q[t])cuts[t+1][i+1]=l;\n\
    \        }\n    }\n    if(cuts[m][n]==none)return std::nullopt;\n    std::vector<NeighborLcmJoin>\
    \ ans;\n    for(auto t=m,r=n;t;--t){\n        const auto l=cuts[t][r];std::vector<Block>\
    \ st;\n        for(auto i=l;i<r;++i)append(st,p[i],i,&ans);\n        r=l;\n  \
    \  }return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/DiscreteWaterPour.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscreteWaterPour.hpp.html\n\
    #line 5 \"daily/algorithm/DiscreteWaterPour.hpp\"\n#include <limits>\n#line 7\
    \ \"daily/algorithm/DiscreteWaterPour.hpp\"\n#include <set>\n#include <iterator>\n\
    #line 12 \"daily/algorithm/DiscreteWaterPour.hpp\"\n\nnamespace eez::daily {\n\
    // A droplet seeks downhill first to the left, then right; among equal minima\
    \ it\n// stops at the nearest cell in the chosen direction, or the source if no\
    \ drop.\ninline std::optional<std::vector<std::int64_t>> discrete_water_pour(\n\
    \        std::span<const int> p,std::size_t source,std::size_t volume,std::size_t\
    \ budget=2'000'000){\n    if(source>=p.size())return std::nullopt;\n    if(volume>budget\
    \ || volume>std::size_t(std::numeric_limits<std::int64_t>::max()-std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"water event budget\");\n    std::vector<std::int64_t>\
    \ h(p.begin(),p.end());std::set<std::size_t> up,down;\n    auto update=[&](std::size_t\
    \ i){\n        if(i+1==h.size())return;\n        up.erase(i);down.erase(i);if(h[i]<h[i+1])up.insert(i);if(h[i]>h[i+1])down.insert(i);\n\
    \    };\n    for(std::size_t i=0;i<h.size();++i)update(i);\n    for(std::size_t\
    \ t=0;t<volume;++t){\n        auto a=down.lower_bound(source);const auto l=(a==down.begin()?0:*std::prev(a)+1);\n\
    \        auto x=up.lower_bound(l);auto place=source;\n        if(x!=up.end() &&\
    \ *x<source)place=*x;\n        else{\n            x=up.lower_bound(source);const\
    \ auto r=(x==up.end()?h.size()-1:*x);a=down.lower_bound(r);\n            if(a!=down.begin()\
    \ && *std::prev(a)>=source)place=*std::prev(a)+1;\n        }\n        ++h[place];if(place)update(place-1);update(place);\n\
    \    }return h;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/PrefixMexAppendConstruction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMexAppendConstruction.hpp.html\n\
    #line 10 \"daily/algorithm/PrefixMexAppendConstruction.hpp\"\n\nnamespace eez::daily\
    \ {\n// Append nonnegative integers so that the MEX after every append equals\
    \ the requested entry.\ninline std::optional<std::vector<int>> prefix_mex_append_construction(std::span<const\
    \ int> q){\n    if(q.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw\
    \ std::length_error(\"mex append length\");\n    const int n=int(q.size());std::vector<char>\
    \ reserved(n+2),seen(n+2);reserved[0]=1;\n    int prev=0;\n    for(int i=0;i<n;++i){if(q[i]<prev\
    \ || q[i]>i+1)return std::nullopt;reserved[q[i]]=1;prev=q[i];}\n    std::vector<int>\
    \ ans;ans.reserve(n);int mex=0,fresh=0;\n    for(int z:q){int x=mex;\n       \
    \ if(z==mex){while(fresh<=n && reserved[fresh])++fresh;x=fresh;if(fresh<=n)++fresh;}\n\
    \        seen[x]=1;while(seen[mex])++mex;if(z!=mex)return std::nullopt;ans.push_back(x);\n\
    \    }return ans;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MirrorCreaseFolding.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MirrorCreaseFolding.hpp.html\n\
    #line 6 \"daily/algorithm/MirrorCreaseFolding.hpp\"\n#include <queue>\n#line 9\
    \ \"daily/algorithm/MirrorCreaseFolding.hpp\"\n#include <utility>\n#line 11 \"\
    daily/algorithm/MirrorCreaseFolding.hpp\"\n\nnamespace eez::daily {\nstruct MirrorFlapFold{int\
    \ left,right;bool from_left;int width;};\n// Fold away a left or right flap no\
    \ longer than half. All superposed symbols must match.\ninline std::optional<std::vector<MirrorFlapFold>>\
    \ mirror_crease_folding(\n        std::span<const int> p,std::span<const int>\
    \ q,int limit=300){\n    if(q.size()>p.size() || (q.empty() && !p.empty()))return\
    \ std::nullopt;\n    if(limit<0 || p.size()>std::size_t(std::min(limit,1000)))throw\
    \ std::length_error(\"fold DP limit\");\n    const int n=int(p.size()),m=int(q.size()),w=n+1;std::vector<int>\
    \ rad(w);\n    for(int c=1;c<n;++c)while(c-rad[c]>0 && c+rad[c]<n && p[c-1-rad[c]]==p[c+rad[c]])++rad[c];\n\
    \    std::vector<int> parent(w*w,-1);std::queue<int> queue;parent[n]=n;queue.push(n);\n\
    \    while(!queue.empty()){\n        const auto v=queue.front();queue.pop();const\
    \ int l=v/w,r=v%w;\n        if(r-l==m && std::equal(q.begin(),q.end(),p.begin()+l)){\n\
    \            std::vector<MirrorFlapFold> out;int at=v;\n            while(parent[at]!=at){const\
    \ auto old=parent[at];const int a=old/w,b=old%w;\n                if(at/w!=a)out.push_back({a,b,true,at/w-a});\n\
    \                else out.push_back({a,b,false,b-at%w});\n                at=old;}\n\
    \            std::reverse(out.begin(),out.end());return out;\n        }\n    \
    \    for(int k=1;2*k<=r-l && r-l-k>=m;++k){\n            for(int dir=0;dir<2;++dir){\n\
    \                const int c=dir?r-k:l+k;if(rad[c]<k)continue;\n             \
    \   const int to=dir?l*w+c:c*w+r;if(parent[to]<0){parent[to]=v;queue.push(to);}\n\
    \            }\n        }\n    }return std::nullopt;\n}\n}  // namespace eez::daily\n\
    #line 2 \"daily/algorithm/WeightedZigzagDecrements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedZigzagDecrements.hpp.html\n\
    #line 12 \"daily/algorithm/WeightedZigzagDecrements.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedZigzagPlan{std::uint64_t cost;std::vector<std::int64_t> result;};\n\
    // One unit decrease at site i costs price[i]. Require alternating strict inequalities.\n\
    inline std::optional<WeightedZigzagPlan> weighted_zigzag_decrements(\n       \
    \ std::span<const int> p,std::span<const std::uint32_t> price){\n    if(p.size()!=price.size())return\
    \ std::nullopt;\n    std::optional<WeightedZigzagPlan> ans;\n    for(int parity=0;parity<2;++parity){\n\
    \        WeightedZigzagPlan trial{0,std::vector<std::int64_t>(p.begin(),p.end())};bool\
    \ overflow=false;\n        for(std::size_t i=std::size_t(parity);i<p.size();i+=2){\n\
    \            auto&v=trial.result[i];\n            if(i)v=std::min(v,std::int64_t(p[i-1])-1);\n\
    \            if(i+1<p.size())v=std::min(v,std::int64_t(p[i+1])-1);\n         \
    \   const auto c=std::uint64_t(std::int64_t(p[i])-v)*price[i];\n            if(trial.cost>std::numeric_limits<std::uint64_t>::max()-c){overflow=true;break;}\n\
    \            trial.cost+=c;\n        }\n        if(!overflow && (!ans || trial.cost<ans->cost))ans=std::move(trial);\n\
    \    }\n    if(!ans)throw std::overflow_error(\"zigzag price\");\n    return ans;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MaximumZeroPrefixRepairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZeroPrefixRepairs.hpp.html\n\
    #line 7 \"daily/algorithm/MaximumZeroPrefixRepairs.hpp\"\n#include <map>\n#line\
    \ 12 \"daily/algorithm/MaximumZeroPrefixRepairs.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ZeroPrefixRepair{std::size_t count;std::vector<std::int64_t> values;};\n\
    // At prescribed mutable positions, assign arbitrary signed integers.\ninline\
    \ std::optional<ZeroPrefixRepair> maximum_zero_prefix_repairs(std::span<const\
    \ int> p,std::span<const int> can){\n    if(p.size()!=can.size())return std::nullopt;\n\
    \    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    prefix length\");\n    for(int b:can)if(b!=0 && b!=1)return std::nullopt;\n  \
    \  ZeroPrefixRepair out{0,std::vector<std::int64_t>(p.begin(),p.end())};\n   \
    \ std::int64_t running=0;std::size_t i=0;\n    while(i<p.size() && !can[i]){running+=p[i++];out.count+=running==0;}\n\
    \    while(i<p.size()){\n        const auto l=i++;std::map<std::int64_t,std::size_t>\
    \ freq;freq[0]=1;\n        std::int64_t suffix=0,mode=0;std::size_t best=1;\n\
    \        while(i<p.size() && !can[i]){suffix+=p[i++];const auto f=++freq[suffix];if(f>best){best=f;mode=suffix;}}\n\
    \        out.values[l]=-mode-running;running=suffix-mode;out.count+=best;\n  \
    \  }return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/PivotMinimumPrefixSignFlips.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotMinimumPrefixSignFlips.hpp.html\n\
    #line 12 \"daily/algorithm/PivotMinimumPrefixSignFlips.hpp\"\n\nnamespace eez::daily\
    \ {\n// Flip signs at selected points so prefix length k has minimum sum among\
    \ prefix lengths 0..n.\ninline std::optional<std::vector<std::size_t>> pivot_minimum_prefix_sign_flips(std::span<const\
    \ int> p,std::size_t k){\n    if(k>p.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"prefix length\");\n    using Pair=std::pair<std::int64_t,std::size_t>;\n\
    \    std::priority_queue<Pair> heap;std::int64_t s=0;std::vector<std::size_t>\
    \ out;\n    for(auto j=k;j>0;){--j;s+=p[j];if(p[j]>0)heap.emplace(p[j],j);\n \
    \       if(s>0){const auto [v,i]=heap.top();heap.pop();s-=2*v;out.push_back(i);}}\n\
    \    heap={};s=0;\n    for(auto j=k;j<p.size();++j){s+=p[j];if(p[j]<0)heap.emplace(-std::int64_t(p[j]),j);\n\
    \        if(s<0){const auto [v,i]=heap.top();heap.pop();s+=2*v;out.push_back(i);}}\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/PairSumGapInsertion.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumGapInsertion.hpp.html\n\
    #line 10 \"daily/algorithm/PairSumGapInsertion.hpp\"\n\nnamespace eez::daily {\n\
    struct PairSumGapPlan{std::int64_t largest_gap;std::optional<std::int64_t> inserted;};\n\
    // Insert at most one d+f in the closed span of a sorted integer array.\ninline\
    \ std::optional<PairSumGapPlan> pair_sum_gap_insertion(\n        std::span<const\
    \ int> p,std::span<const int> d,std::span<const int> f){\n    if(!std::is_sorted(p.begin(),p.end()))return\
    \ std::nullopt;\n    std::int64_t g=0,second=0,a=0,b=0;\n    for(std::size_t i=1;i<p.size();++i){const\
    \ auto h=std::int64_t(p[i])-p[i-1];\n        if(h>g){second=g;g=h;a=p[i-1];b=p[i];}else\
    \ second=std::max(second,h);}\n    PairSumGapPlan out{g,std::nullopt};if(g==second)return\
    \ out;\n    std::vector<int> bank(f.begin(),f.end());std::sort(bank.begin(),bank.end());\n\
    \    for(int x:d){\n        const auto goal=a+(b-a)/2-x;auto it=std::lower_bound(bank.begin(),bank.end(),goal);\n\
    \        auto try_it=[&](int y){const auto t=x+std::int64_t(y);if(t<=a || t>=b)return;\n\
    \            const auto z=std::max({second,t-a,b-t});if(z<out.largest_gap){out={z,t};}};\n\
    \        if(it!=bank.end()){try_it(*it);if(it+1!=bank.end())try_it(it[1]);}\n\
    \        if(it!=bank.begin())try_it(*std::prev(it));\n    }return out;\n}\n} \
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/DequeInsertionInversionMinimum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DequeInsertionInversionMinimum.hpp.html\n\
    #line 6 \"daily/algorithm/DequeInsertionInversionMinimum.hpp\"\n#include <deque>\n\
    #line 11 \"daily/algorithm/DequeInsertionInversionMinimum.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct InversionDequePlan{std::uint64_t inversions;std::vector<std::size_t>\
    \ original_indices;};\n// Read numbers in fixed order, inserting each at either\
    \ end. Equal keys are not inversions.\ninline InversionDequePlan deque_insertion_inversion_minimum(std::span<const\
    \ int> p){\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"deque length\");\n    std::vector<int> keys(p.begin(),p.end());std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \    std::vector<int> bit(keys.size()+1);std::deque<std::size_t> ids;std::uint64_t\
    \ ans=0;\n    auto sum=[&](int x){int s=0;for(;x>0;x-=x&-x)s+=bit[x];return s;};\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        const int k=int(std::lower_bound(keys.begin(),keys.end(),p[i])-keys.begin())+1;\n\
    \        const int less=sum(k-1),greater=int(i)-sum(k);\n        if(less<greater){ans+=less;ids.push_front(i);}else{ans+=greater;ids.push_back(i);}\n\
    \        for(int j=k;j<int(bit.size());j+=j&-j)++bit[j];\n    }return {ans,{ids.begin(),ids.end()}};\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumFrontQueueRemoval.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrontQueueRemoval.hpp.html\n\
    #line 11 \"daily/algorithm/MinimumFrontQueueRemoval.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MinFrontQueueStep{int rotations,original_index;};\nstruct MinFrontQueuePlan{std::uint64_t\
    \ moves;std::vector<MinFrontQueueStep> removals;};\n// Pop if the front equals\
    \ the live minimum, otherwise rotate it to the back.\ninline MinFrontQueuePlan\
    \ minimum_front_queue_removal(std::span<const int> p){\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"queue length\");\n    const int n=int(p.size());std::map<int,std::vector<int>>\
    \ groups;std::vector<int> bit(n+1);\n    for(int i=0;i<n;++i){groups[p[i]].push_back(i);bit[i+1]=(i+1)&-(i+1);}\n\
    \    auto sum=[&](int x){int s=0;for(;x;x-=x&-x)s+=bit[x];return s;};\n    MinFrontQueuePlan\
    \ out{0,{}};int start=0;\n    for(auto& [value,ids]:groups){\n        (void)value;const\
    \ auto first=std::lower_bound(ids.begin(),ids.end(),start);\n        auto erase=[&](int\
    \ i){\n            int c=sum(i+1)-sum(start);if(i<start)c+=sum(n);\n         \
    \   out.moves+=std::uint64_t(c);out.removals.push_back({c-1,i});\n           \
    \ for(int j=i+1;j<=n;j+=j&-j)--bit[j];\n            start=i+1;if(start==n)start=0;\n\
    \        };\n        for(auto it=first;it!=ids.end();++it)erase(*it);\n      \
    \  for(auto it=ids.begin();it!=first;++it)erase(*it);\n    }return out;\n}\n}\
    \  // namespace eez::daily\n#line 11 \"tests/sequence_transforms/range_08.cpp\"\
    \n#include <bit>\n#include <array>\n#include <cassert>\n#include <iostream>\n\
    #line 17 \"tests/sequence_transforms/range_08.cpp\"\nusing V=std::vector<int>;\n\
    using namespace eez::daily;\nauto words(int n,int k){std::vector<V>a(1);for(int\
    \ i=0;i<n;++i){std::vector<V>b;\n    for(auto& x:a){for(int y=0;y<k;++y){auto\
    \ z=x;z.push_back(y);b.push_back(z);}}a.swap(b);}return a;}\ntemplate<class F>\
    \ auto bfs(const V& p,F moves){\n    std::map<V,int> d;std::queue<V> queue;d[p]=0;queue.push(p);\n\
    \    while(!queue.empty()){const auto v=queue.front();queue.pop();moves(v,[&](const\
    \ V& y){\n        if(d.try_emplace(y,d[v]+1).second)queue.push(y);\n    });}return\
    \ d;}\nauto mexes(const V& p){std::set<int>s;V q;int m=0;for(int v:p){s.insert(v);while(s.count(m))++m;q.push_back(m);}return\
    \ q;}\nint main(){int cases=0;\n    for(int n=0;n<=5;++n)for(auto p:words(n,3)){\n\
    \        for(int& x:p)x=std::array<int,3>{2,3,6}[x];\n        auto d=bfs(p,[](const\
    \ V& v,auto add){for(int i=1;i<int(v.size());++i)if(std::gcd(v[i-1],v[i])>1){\n\
    \            auto y=v;y[i-1]=std::lcm(v[i-1],v[i]);y.erase(y.begin()+i);add(y);}});\n\
    \        for(int m=0;m<=n;++m)for(auto q:words(m,3)){\n            for(int& x:q)x=std::array<int,3>{2,3,6}[x];\n\
    \            std::vector<std::uint64_t> a(p.begin(),p.end()),b(q.begin(),q.end());auto\
    \ ans=noncoprime_neighbor_merges(a,b);\n            assert(bool(ans)==d.contains(q));\n\
    \            if(ans){std::map<std::size_t,int> y;for(int i=0;i<n;++i)y[i]=p[i];y[n]=-1;\n\
    \                for(auto [l,mid,r,v]:*ans){auto it=y.find(l);assert(it!=y.end());auto\
    \ right=std::next(it);\n                    assert(right->first==mid && std::next(right)->first==r\
    \ && std::gcd(it->second,right->second)>1);\n                    it->second=std::lcm(it->second,right->second);assert(it->second==int(v));y.erase(right);}\n\
    \                V z;for(auto [i,v]:y)if(i!=std::size_t(n))z.push_back(v);assert(z==q);}\n\
    \            ++cases;\n        }\n    }\n    for(int n=1;n<=6;++n)for(auto& p:words(n,3))for(int\
    \ k=0;k<n;++k){\n        auto y=p;for(int volume=0;volume<9;++volume){auto w=discrete_water_pour(p,k,volume);\n\
    \            assert(w && V(w->begin(),w->end())==y);int x=k;\n            for(int\
    \ j=k-1;j>=0 && y[j]<=y[j+1];--j)if(y[j]<y[x])x=j;\n            if(x==k)for(int\
    \ j=k+1;j<n && y[j]<=y[j-1];++j)if(y[j]<y[x])x=j;\n            ++y[x];++cases;}\n\
    \    }\n    for(int n=0;n<=5;++n){std::set<V> valid;for(auto& a:words(n,n+2))valid.insert(mexes(a));\n\
    \        for(auto& q:words(n,n+1)){auto a=prefix_mex_append_construction(q);assert(bool(a)==valid.contains(q));if(a)assert(mexes(*a)==q);++cases;}}\n\
    \    for(int n=0;n<=7;++n)for(auto& p:words(n,2)){\n        auto d=bfs(p,[](const\
    \ V& v,auto add){const int n=int(v.size());for(int k=1;2*k<=n;++k){\n        \
    \    bool a=true,b=true;for(int j=0;j<k;++j){a=a && v[j]==v[2*k-1-j];b=b && v[n-1-j]==v[n-2*k+j];}\n\
    \            if(a){add(V(v.begin()+k,v.end()));}if(b)add(V(v.begin(),v.end()-k));}});\n\
    \        for(int m=0;m<=n;++m)for(auto& q:words(m,2)){auto a=mirror_crease_folding(p,q);assert(bool(a)==d.contains(q));\n\
    \            if(a){assert(int(a->size())==d[q]);int l=0,r=n;for(auto [x,y,left,w]:*a){\n\
    \                assert(x==l && y==r && 2*w<=r-l);if(left){for(int j=0;j<w;++j)assert(p[l+j]==p[l+2*w-1-j]);l+=w;}\n\
    \                else{for(int j=0;j<w;++j)assert(p[r-1-j]==p[r-2*w+j]);r-=w;}}assert(V(p.begin()+l,p.begin()+r)==q);}++cases;}\n\
    \    }\n    for(int n=0;n<=5;++n)for(auto& p:words(n,3)){\n        std::vector<std::uint32_t>\
    \ prices(n);for(int i=0;i<n;++i)prices[i]=(i+2)%4;\n        int opt=INT32_MAX;\n\
    \        auto rec=[&](auto&& self,V& y,int i,int v)->void{\n            if(i==n){bool\
    \ good=false;for(int b=0;b<2;++b){bool ok=true;for(int j=1;j<n;++j){\n       \
    \         if((b^((j-1)%2))?y[j-1]<=y[j]:y[j-1]>=y[j])ok=false;}good=good || ok;}if(good)opt=std::min(opt,v);return;}\n\
    \            for(int x=-1;x<=p[i];++x){y.push_back(x);self(self,y,i+1,v+(p[i]-x)*int(prices[i]));y.pop_back();}};\n\
    \        V q;rec(rec,q,0,0);auto z=weighted_zigzag_decrements(p,prices);assert(z\
    \ && int(z->cost)==opt);++cases;\n        for(int k=0;k<=n;++k){auto a=pivot_minimum_prefix_sign_flips(p,k);assert(a);int\
    \ best=n;\n            for(int mask=0;mask<(1<<n);++mask){int sum=0,low=0,pivot=0;for(int\
    \ i=0;i<n;++i){sum+=(mask>>i&1)?-p[i]:p[i];low=std::min(low,sum);if(i+1==k)pivot=sum;}\n\
    \                if(low==pivot)best=std::min(best,std::popcount(unsigned(mask)));}\n\
    \            assert(int(a->size())==best);++cases;}\n    }\n    for(int n=0;n<=5;++n)for(auto\
    \ p:words(n,3)){for(int&x:p)--x;\n        for(auto mask:words(n,2)){int best=-1;auto\
    \ rec=[&](auto&& self,int i,int sum,int score)->void{\n            if(i==n){best=std::max(best,score);return;}if(!mask[i]){sum+=p[i];self(self,i+1,sum,score+(sum==0));}\n\
    \            else for(int v=-n;v<=n;++v)self(self,i+1,sum+v,score+(sum+v==0));\n\
    \        };rec(rec,0,0,0);auto a=maximum_zero_prefix_repairs(p,mask);assert(a\
    \ && int(a->count)==best);\n        int sum=0,c=0;for(int i=0;i<n;++i){if(!mask[i])assert(a->values[i]==p[i]);sum+=int(a->values[i]);c+=sum==0;}assert(c==best);++cases;}\n\
    \    }\n    for(auto p:words(4,5)){std::sort(p.begin(),p.end());for(auto d:words(2,3))for(auto\
    \ f:words(2,3)){\n        auto gap=[](V y){std::sort(y.begin(),y.end());int g=0;for(std::size_t\
    \ i=1;i<y.size();++i)g=std::max(g,y[i]-y[i-1]);return g;};\n        int best=gap(p);for(int\
    \ v:d)for(int u:f)if(p.front()<=u+v && u+v<=p.back()){V y=p;y.push_back(v+u);best=std::min(best,gap(y));}\n\
    \        auto a=pair_sum_gap_insertion(p,d,f);assert(a && a->largest_gap==best);if(a->inserted){V\
    \ y=p;y.push_back(int(*a->inserted));assert(gap(y)==best);}++cases;\n    }}\n\
    \    for(int n=0;n<=8;++n)for(auto& p:words(n,3)){\n        auto inv=[](const\
    \ auto& y){int c=0;for(std::size_t i=0;i<y.size();++i)for(std::size_t j=0;j<i;++j)c+=y[j]>y[i];return\
    \ c;};\n        auto a=deque_insertion_inversion_minimum(p);int opt=n*n;for(int\
    \ m=0;m<(1<<n);++m){std::deque<int> y;\n            for(int i=0;i<n;++i){if(m>>i&1)y.push_front(p[i]);else\
    \ y.push_back(p[i]);}opt=std::min(opt,inv(y));}\n        V ys;for(auto i:a.original_indices)ys.push_back(p[i]);assert(int(a.inversions)==opt\
    \ && inv(ys)==opt);\n        auto b=minimum_front_queue_removal(p);std::deque<int>\
    \ ids(n);std::iota(ids.begin(),ids.end(),0);int moves=0;\n        for(auto [r,i]:b.removals){const\
    \ int low=p[*std::min_element(ids.begin(),ids.end(),[&](int x,int y){return p[x]<p[y];})];\n\
    \            for(int j=0;j<r;++j){assert(p[ids.front()]!=low);int x=ids.front();ids.pop_front();ids.push_back(x);}\n\
    \            assert(ids.front()==i && p[i]==low);ids.pop_front();moves+=r+1;}assert(ids.empty()\
    \ && moves==int(b.moves));cases+=2;\n    }\n    // With negative and positive\
    \ entries, both scans can require a sign flip.\n    for(int n=0;n<=6;++n)for(auto\
    \ p:words(n,3)){\n        for(int& x:p)x=(x-1)*2;\n        for(int k=0;k<=n;++k){\n\
    \            int best=n;\n            for(int mask=0;mask<(1<<n);++mask){\n  \
    \              int sum=0,low=0,pivot=0;\n                for(int i=0;i<n;++i){\n\
    \                    sum+=(mask>>i&1)?-p[i]:p[i];low=std::min(low,sum);\n    \
    \                if(i+1==k)pivot=sum;\n                }\n                if(low==pivot)best=std::min(best,std::popcount(unsigned(mask)));\n\
    \            }\n            auto s=pivot_minimum_prefix_sign_flips(p,k);assert(s\
    \ && int(s->size())==best);\n            auto y=p;for(auto i:*s)y[i]=-y[i];\n\
    \            int sum=0,low=0,pivot=0;\n            for(int i=0;i<n;++i){sum+=y[i];low=std::min(low,sum);if(i+1==k)pivot=sum;}\n\
    \            assert(low==pivot);++cases;\n        }\n    }\n    assert(!prefix_mex_append_construction(V{2}));assert(!pair_sum_gap_insertion(V{2,1},V{},V{}));\n\
    \    std::cout<<\"range 08: \"<<cases<<\" independent comparisons passed\\n\"\
    ;\n}\n"
  code: "#include \"daily/algorithm/NoncoprimeNeighborMerges.hpp\"\n#include \"daily/algorithm/DiscreteWaterPour.hpp\"\
    \n#include \"daily/algorithm/PrefixMexAppendConstruction.hpp\"\n#include \"daily/algorithm/MirrorCreaseFolding.hpp\"\
    \n#include \"daily/algorithm/WeightedZigzagDecrements.hpp\"\n#include \"daily/algorithm/MaximumZeroPrefixRepairs.hpp\"\
    \n#include \"daily/algorithm/PivotMinimumPrefixSignFlips.hpp\"\n#include \"daily/algorithm/PairSumGapInsertion.hpp\"\
    \n#include \"daily/algorithm/DequeInsertionInversionMinimum.hpp\"\n#include \"\
    daily/algorithm/MinimumFrontQueueRemoval.hpp\"\n#include <bit>\n#include <array>\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <set>\nusing\
    \ V=std::vector<int>;\nusing namespace eez::daily;\nauto words(int n,int k){std::vector<V>a(1);for(int\
    \ i=0;i<n;++i){std::vector<V>b;\n    for(auto& x:a){for(int y=0;y<k;++y){auto\
    \ z=x;z.push_back(y);b.push_back(z);}}a.swap(b);}return a;}\ntemplate<class F>\
    \ auto bfs(const V& p,F moves){\n    std::map<V,int> d;std::queue<V> queue;d[p]=0;queue.push(p);\n\
    \    while(!queue.empty()){const auto v=queue.front();queue.pop();moves(v,[&](const\
    \ V& y){\n        if(d.try_emplace(y,d[v]+1).second)queue.push(y);\n    });}return\
    \ d;}\nauto mexes(const V& p){std::set<int>s;V q;int m=0;for(int v:p){s.insert(v);while(s.count(m))++m;q.push_back(m);}return\
    \ q;}\nint main(){int cases=0;\n    for(int n=0;n<=5;++n)for(auto p:words(n,3)){\n\
    \        for(int& x:p)x=std::array<int,3>{2,3,6}[x];\n        auto d=bfs(p,[](const\
    \ V& v,auto add){for(int i=1;i<int(v.size());++i)if(std::gcd(v[i-1],v[i])>1){\n\
    \            auto y=v;y[i-1]=std::lcm(v[i-1],v[i]);y.erase(y.begin()+i);add(y);}});\n\
    \        for(int m=0;m<=n;++m)for(auto q:words(m,3)){\n            for(int& x:q)x=std::array<int,3>{2,3,6}[x];\n\
    \            std::vector<std::uint64_t> a(p.begin(),p.end()),b(q.begin(),q.end());auto\
    \ ans=noncoprime_neighbor_merges(a,b);\n            assert(bool(ans)==d.contains(q));\n\
    \            if(ans){std::map<std::size_t,int> y;for(int i=0;i<n;++i)y[i]=p[i];y[n]=-1;\n\
    \                for(auto [l,mid,r,v]:*ans){auto it=y.find(l);assert(it!=y.end());auto\
    \ right=std::next(it);\n                    assert(right->first==mid && std::next(right)->first==r\
    \ && std::gcd(it->second,right->second)>1);\n                    it->second=std::lcm(it->second,right->second);assert(it->second==int(v));y.erase(right);}\n\
    \                V z;for(auto [i,v]:y)if(i!=std::size_t(n))z.push_back(v);assert(z==q);}\n\
    \            ++cases;\n        }\n    }\n    for(int n=1;n<=6;++n)for(auto& p:words(n,3))for(int\
    \ k=0;k<n;++k){\n        auto y=p;for(int volume=0;volume<9;++volume){auto w=discrete_water_pour(p,k,volume);\n\
    \            assert(w && V(w->begin(),w->end())==y);int x=k;\n            for(int\
    \ j=k-1;j>=0 && y[j]<=y[j+1];--j)if(y[j]<y[x])x=j;\n            if(x==k)for(int\
    \ j=k+1;j<n && y[j]<=y[j-1];++j)if(y[j]<y[x])x=j;\n            ++y[x];++cases;}\n\
    \    }\n    for(int n=0;n<=5;++n){std::set<V> valid;for(auto& a:words(n,n+2))valid.insert(mexes(a));\n\
    \        for(auto& q:words(n,n+1)){auto a=prefix_mex_append_construction(q);assert(bool(a)==valid.contains(q));if(a)assert(mexes(*a)==q);++cases;}}\n\
    \    for(int n=0;n<=7;++n)for(auto& p:words(n,2)){\n        auto d=bfs(p,[](const\
    \ V& v,auto add){const int n=int(v.size());for(int k=1;2*k<=n;++k){\n        \
    \    bool a=true,b=true;for(int j=0;j<k;++j){a=a && v[j]==v[2*k-1-j];b=b && v[n-1-j]==v[n-2*k+j];}\n\
    \            if(a){add(V(v.begin()+k,v.end()));}if(b)add(V(v.begin(),v.end()-k));}});\n\
    \        for(int m=0;m<=n;++m)for(auto& q:words(m,2)){auto a=mirror_crease_folding(p,q);assert(bool(a)==d.contains(q));\n\
    \            if(a){assert(int(a->size())==d[q]);int l=0,r=n;for(auto [x,y,left,w]:*a){\n\
    \                assert(x==l && y==r && 2*w<=r-l);if(left){for(int j=0;j<w;++j)assert(p[l+j]==p[l+2*w-1-j]);l+=w;}\n\
    \                else{for(int j=0;j<w;++j)assert(p[r-1-j]==p[r-2*w+j]);r-=w;}}assert(V(p.begin()+l,p.begin()+r)==q);}++cases;}\n\
    \    }\n    for(int n=0;n<=5;++n)for(auto& p:words(n,3)){\n        std::vector<std::uint32_t>\
    \ prices(n);for(int i=0;i<n;++i)prices[i]=(i+2)%4;\n        int opt=INT32_MAX;\n\
    \        auto rec=[&](auto&& self,V& y,int i,int v)->void{\n            if(i==n){bool\
    \ good=false;for(int b=0;b<2;++b){bool ok=true;for(int j=1;j<n;++j){\n       \
    \         if((b^((j-1)%2))?y[j-1]<=y[j]:y[j-1]>=y[j])ok=false;}good=good || ok;}if(good)opt=std::min(opt,v);return;}\n\
    \            for(int x=-1;x<=p[i];++x){y.push_back(x);self(self,y,i+1,v+(p[i]-x)*int(prices[i]));y.pop_back();}};\n\
    \        V q;rec(rec,q,0,0);auto z=weighted_zigzag_decrements(p,prices);assert(z\
    \ && int(z->cost)==opt);++cases;\n        for(int k=0;k<=n;++k){auto a=pivot_minimum_prefix_sign_flips(p,k);assert(a);int\
    \ best=n;\n            for(int mask=0;mask<(1<<n);++mask){int sum=0,low=0,pivot=0;for(int\
    \ i=0;i<n;++i){sum+=(mask>>i&1)?-p[i]:p[i];low=std::min(low,sum);if(i+1==k)pivot=sum;}\n\
    \                if(low==pivot)best=std::min(best,std::popcount(unsigned(mask)));}\n\
    \            assert(int(a->size())==best);++cases;}\n    }\n    for(int n=0;n<=5;++n)for(auto\
    \ p:words(n,3)){for(int&x:p)--x;\n        for(auto mask:words(n,2)){int best=-1;auto\
    \ rec=[&](auto&& self,int i,int sum,int score)->void{\n            if(i==n){best=std::max(best,score);return;}if(!mask[i]){sum+=p[i];self(self,i+1,sum,score+(sum==0));}\n\
    \            else for(int v=-n;v<=n;++v)self(self,i+1,sum+v,score+(sum+v==0));\n\
    \        };rec(rec,0,0,0);auto a=maximum_zero_prefix_repairs(p,mask);assert(a\
    \ && int(a->count)==best);\n        int sum=0,c=0;for(int i=0;i<n;++i){if(!mask[i])assert(a->values[i]==p[i]);sum+=int(a->values[i]);c+=sum==0;}assert(c==best);++cases;}\n\
    \    }\n    for(auto p:words(4,5)){std::sort(p.begin(),p.end());for(auto d:words(2,3))for(auto\
    \ f:words(2,3)){\n        auto gap=[](V y){std::sort(y.begin(),y.end());int g=0;for(std::size_t\
    \ i=1;i<y.size();++i)g=std::max(g,y[i]-y[i-1]);return g;};\n        int best=gap(p);for(int\
    \ v:d)for(int u:f)if(p.front()<=u+v && u+v<=p.back()){V y=p;y.push_back(v+u);best=std::min(best,gap(y));}\n\
    \        auto a=pair_sum_gap_insertion(p,d,f);assert(a && a->largest_gap==best);if(a->inserted){V\
    \ y=p;y.push_back(int(*a->inserted));assert(gap(y)==best);}++cases;\n    }}\n\
    \    for(int n=0;n<=8;++n)for(auto& p:words(n,3)){\n        auto inv=[](const\
    \ auto& y){int c=0;for(std::size_t i=0;i<y.size();++i)for(std::size_t j=0;j<i;++j)c+=y[j]>y[i];return\
    \ c;};\n        auto a=deque_insertion_inversion_minimum(p);int opt=n*n;for(int\
    \ m=0;m<(1<<n);++m){std::deque<int> y;\n            for(int i=0;i<n;++i){if(m>>i&1)y.push_front(p[i]);else\
    \ y.push_back(p[i]);}opt=std::min(opt,inv(y));}\n        V ys;for(auto i:a.original_indices)ys.push_back(p[i]);assert(int(a.inversions)==opt\
    \ && inv(ys)==opt);\n        auto b=minimum_front_queue_removal(p);std::deque<int>\
    \ ids(n);std::iota(ids.begin(),ids.end(),0);int moves=0;\n        for(auto [r,i]:b.removals){const\
    \ int low=p[*std::min_element(ids.begin(),ids.end(),[&](int x,int y){return p[x]<p[y];})];\n\
    \            for(int j=0;j<r;++j){assert(p[ids.front()]!=low);int x=ids.front();ids.pop_front();ids.push_back(x);}\n\
    \            assert(ids.front()==i && p[i]==low);ids.pop_front();moves+=r+1;}assert(ids.empty()\
    \ && moves==int(b.moves));cases+=2;\n    }\n    // With negative and positive\
    \ entries, both scans can require a sign flip.\n    for(int n=0;n<=6;++n)for(auto\
    \ p:words(n,3)){\n        for(int& x:p)x=(x-1)*2;\n        for(int k=0;k<=n;++k){\n\
    \            int best=n;\n            for(int mask=0;mask<(1<<n);++mask){\n  \
    \              int sum=0,low=0,pivot=0;\n                for(int i=0;i<n;++i){\n\
    \                    sum+=(mask>>i&1)?-p[i]:p[i];low=std::min(low,sum);\n    \
    \                if(i+1==k)pivot=sum;\n                }\n                if(low==pivot)best=std::min(best,std::popcount(unsigned(mask)));\n\
    \            }\n            auto s=pivot_minimum_prefix_sign_flips(p,k);assert(s\
    \ && int(s->size())==best);\n            auto y=p;for(auto i:*s)y[i]=-y[i];\n\
    \            int sum=0,low=0,pivot=0;\n            for(int i=0;i<n;++i){sum+=y[i];low=std::min(low,sum);if(i+1==k)pivot=sum;}\n\
    \            assert(low==pivot);++cases;\n        }\n    }\n    assert(!prefix_mex_append_construction(V{2}));assert(!pair_sum_gap_insertion(V{2,1},V{},V{}));\n\
    \    std::cout<<\"range 08: \"<<cases<<\" independent comparisons passed\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/NoncoprimeNeighborMerges.hpp
  - daily/algorithm/DiscreteWaterPour.hpp
  - daily/algorithm/PrefixMexAppendConstruction.hpp
  - daily/algorithm/MirrorCreaseFolding.hpp
  - daily/algorithm/WeightedZigzagDecrements.hpp
  - daily/algorithm/MaximumZeroPrefixRepairs.hpp
  - daily/algorithm/PivotMinimumPrefixSignFlips.hpp
  - daily/algorithm/PairSumGapInsertion.hpp
  - daily/algorithm/DequeInsertionInversionMinimum.hpp
  - daily/algorithm/MinimumFrontQueueRemoval.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_08.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:43:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_08.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_08.cpp
- /library/tests/sequence_transforms/range_08.cpp.html
title: tests/sequence_transforms/range_08.cpp
---

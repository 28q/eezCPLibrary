---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationWeightedCounting.hpp
    title: "\u90E8\u5206\u7F6E\u63DB\u306E\u88DC\u5B8C\u30FB\u5B89\u5B9A\u30BD\u30FC\
      \u30C8\u64CD\u4F5C\u5217\u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdversarialPaths.hpp
    title: "\u6642\u7CFB\u5217\u7F6E\u63DB\u306E\u5831\u916C\u6700\u5927\u5316\u30FB\
      GCD\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FBLIS\u6700\u9069\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstrainedConstructs.hpp
    title: "\u6307\u5B9A\u6761\u4EF6\u304B\u3089\u306E\u7F6E\u63DB\u69CB\u6210\u30FB\
      \u5C40\u6240\u4EA4\u63DB\u8A08\u753B"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInversionProfiles.hpp
    title: "\u8EE2\u5012\u6570\u5206\u5E03\u30FB\u5236\u7D04\u4ED8\u304D\u6BD4\u8F03\
      \u4EA4\u63DB\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationOrbitCounting.hpp
    title: "\u5C40\u6240\u4EA4\u63DB\u306B\u3088\u308B\u5230\u9054\u7D50\u679C\u3068\
      \u9806\u5217\u7D71\u8A08\u306E\u500B\u6570"
  - icon: ':warning:'
    path: tests/sequence_perm2_05.cpp
    title: tests/sequence_perm2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_05_samples.cpp
    title: tests/sequence_perm2_05_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_06.cpp
    title: tests/sequence_perm2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_06_samples.cpp
    title: tests/sequence_perm2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdvancedProcessQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdvancedProcessQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationAdvancedProcessQueries.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdvancedProcessQueries.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdvancedProcessQueries.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n#include \"PermutationWeightedCounting.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <bit>\n#include <cmath>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <set>\n#include\
    \ <vector>\n\nnamespace eez::daily::arrangement {\n// Sort successive cyclic windows\
    \ of width m at starts 0,1,... modulo N.\ninline std::uint32_t count_cyclic_window_sort_preimages(std::vector<int>\
    \ goal,int m,\n        std::uint64_t steps,std::uint32_t mod=998244353) {\n  \
    \  using namespace counting_detail;require_mod(mod);detail::permutation(goal);int\
    \ n=int(goal.size());\n    if(m<=0||m>n)throw std::invalid_argument(\"cyclic sorting\
    \ window\");\n    if(!steps)return 1%mod;\n    std::rotate(goal.begin(),goal.begin()+std::ptrdiff_t(steps%n),goal.end());\n\
    \    int l=m-1,r=n-l;\n    if(!std::is_sorted(goal.begin(),goal.begin()+l))return\
    \ 0;\n    if(steps>std::uint64_t(r)) {\n        int extra=int((steps-r)%r);\n\
    \        if(extra)std::rotate(goal.begin()+l,goal.end()-extra,goal.end());\n \
    \   }\n    int used=int(std::min(steps,std::uint64_t(r))),start=n-used;\n    if(l&&*std::max_element(goal.begin()+start,goal.end())>goal.front())return\
    \ 0;\n    M count=1%mod;for(int i=1;i<=l;++i)count=mul(count,i,mod);\n    int\
    \ maximum=-1;\n    for(int i=start;i<n;++i)if(goal[i]>maximum){maximum=goal[i];count=mul(count,m,mod);}\n\
    \    return count;\n}\n\n// Count the permutations sorted by the comparator sequence\
    \ so far, including\n// all possible distinct initial orders. N<=15.\nclass ComparatorSortingInputCounter\
    \ {\n    int n_;unsigned states_;std::vector<unsigned> image_;\n    std::vector<std::vector<int>>\
    \ bad_;\n    std::vector<std::uint64_t> ways_;\n    std::uint64_t answer_=1;\n\
    \    bool sorted_bits(unsigned mask,unsigned image) const {\n        unsigned\
    \ ones=std::popcount(mask);return image==((states_-1)^((1U<<(n_-ones))-1));\n\
    \    }\n    static bool inversion(unsigned mask,int i,int j){return (mask>>i&1U)&&!(mask>>j&1U);}\n\
    public:\n    explicit ComparatorSortingInputCounter(int n):n_(n),states_(0){\n\
    \        if(n<0||n>15)throw std::invalid_argument(\"comparator count N must be\
    \ 0..15\");\n        states_=1U<<n;image_.resize(states_);std::iota(image_.begin(),image_.end(),0U);\n\
    \        bad_.assign(n,std::vector<int>(n,n>=2?(1<<(n-2)):0));ways_.resize(states_);\n\
    \    }\n    std::uint64_t count() const{return answer_;}\n    std::uint64_t compare_exchange(int\
    \ i,int j) {\n        if(i<0||i>=j||j>=n_)throw std::out_of_range(\"comparator\
    \ endpoints\");\n        if(!bad_[i][j])return answer_;\n        for(auto& x:image_)if(inversion(x,i,j)){\n\
    \            unsigned y=x^(1U<<i)^(1U<<j);\n            auto change=[&](int a,int\
    \ b){if(a>b)std::swap(a,b);bad_[a][b]+=int(inversion(y,a,b))-int(inversion(x,a,b));};\n\
    \            for(int k=0;k<n_;++k)if(k!=i&&k!=j){change(i,k);change(j,k);}\n \
    \           --bad_[i][j];x=y;\n        }\n        std::fill(ways_.begin(),ways_.end(),0);ways_[0]=1;\n\
    \        for(unsigned s=1;s<states_;++s)if(sorted_bits(s,image_[s]))\n       \
    \     for(unsigned rest=s;rest;rest&=rest-1)ways_[s]+=ways_[s^(rest&(-rest))];\n\
    \        answer_=ways_.back();return answer_;\n    }\n};\n\nstruct FixedGapSwapCosts\
    \ {std::uint64_t count,distance_cost;};\ninline FixedGapSwapCosts minimum_fixed_gap_swap_costs(const\
    \ std::vector<int>& p){\n    detail::permutation(p);int n=int(p.size());std::uint64_t\
    \ displacement=0,inversions=0;FenwickTree<int> bit(n);\n    for(int i=0;i<n;++i){displacement+=std::uint64_t(std::abs(i-p[i]));inversions+=std::uint64_t(i-bit.prefix_sum(p[i]+1));bit.add(p[i],1);}\n\
    \    return {displacement-inversions,displacement/2};\n}\n// The same witness\
    \ achieves both optima: swap a pair iff all strictly internal\n// positions are\
    \ fixed. Output limit does not affect the count-only API.\ninline std::vector<Swap>\
    \ minimum_fixed_gap_sort(std::vector<int> p,std::size_t move_limit=1000000){\n\
    \    auto costs=minimum_fixed_gap_swap_costs(p);if(costs.count>move_limit)throw\
    \ std::length_error(\"gap-swap output limit\");\n    int n=int(p.size());std::set<int>\
    \ misplaced,candidates;std::vector<Swap> out;\n    for(int i=0;i<n;++i)if(p[i]!=i)misplaced.insert(i);\n\
    \    auto refresh=[&](int i){\n        candidates.erase(i);auto it=misplaced.find(i);if(it==misplaced.end())return;\n\
    \        auto jt=std::next(it);if(jt!=misplaced.end()&&p[i]>i&&p[*jt]<*jt)candidates.insert(i);\n\
    \    };\n    for(int i:misplaced)refresh(i);\n    while(!misplaced.empty()){\n\
    \        if(candidates.empty())throw std::logic_error(\"no crossing gap\");\n\
    \        int i=*candidates.begin();auto it=misplaced.find(i);int j=*std::next(it);\n\
    \        auto prev=it==misplaced.begin()?std::optional<int>{}:std::optional<int>(*std::prev(it));\n\
    \        std::swap(p[i],p[j]);out.emplace_back(i,j);\n        if(p[i]==i)misplaced.erase(i);\n\
    \        if(p[j]==j)misplaced.erase(j);\n        refresh(i);refresh(j);if(prev)refresh(*prev);\n\
    \    }\n    return out;\n}\n\nstruct MinimaxBlockDivisionResult {std::vector<int>\
    \ block_starts,values;};\n// Choose K contiguous blocks, adversary reorders them\
    \ lexicographically maximally.\ninline MinimaxBlockDivisionResult minimum_worst_block_reorder(const\
    \ std::vector<int>& p,int k){\n    detail::permutation(p);int n=int(p.size());if(k<=0||k>n)throw\
    \ std::invalid_argument(\"block count\");\n    auto pos=move_detail::inverse(p);std::vector<int>\
    \ starts;\n    if(p[0]<k){for(int x=0;x<k;++x)starts.push_back(pos[x]);}\n   \
    \ else if(k==1)starts={0};\n    else {\n        using Pair=std::pair<int,int>;std::vector<Pair>\
    \ tree(std::size_t(n)*2,Pair{0,-1});\n        auto assign=[&](int index,Pair x){int\
    \ v=index+n;tree[v]=x;while(v>1){v/=2;tree[v]=std::max(tree[v*2],tree[v*2+1]);}};\n\
    \        auto query=[&](int l,int r){Pair best{0,-1};for(l+=n,r+=n;l<r;l/=2,r/=2){if(l&1)best=std::max(best,tree[l++]);if(r&1)best=std::max(best,tree[--r]);}return\
    \ best;};\n        std::vector<int> dp(n),parent(n,-1);dp[0]=1;assign(p[0],{1,0});int\
    \ complete=-1;\n        for(int i=1;i<n;++i){auto [len,prev]=query(p[i]+1,n);if(len){dp[i]=len+1;parent[i]=prev;assign(p[i],{dp[i],i});if(dp[i]>=k){complete=i;break;}}}\n\
    \        auto chain=[&](int i){std::vector<int> a;for(;i>=0;i=parent[i])a.push_back(i);std::reverse(a.begin(),a.end());return\
    \ a;};\n        if(complete>=0){starts=chain(complete);starts.resize(k);}\n  \
    \      else{\n            FenwickTree<int> bit(n);Pair best{-1,-1};int anchor=-1;\n\
    \            for(int x=0;x<n;++x){\n                int i=pos[x],need=k-dp[i];\n\
    \                if(dp[i]>0&&need<=x&&need>0){int at=int(bit.lower_bound(x-need+1));if(at>i&&Pair{at,dp[i]}>best){best={at,dp[i]};anchor=i;}}\n\
    \                bit.add(i,1);\n            }\n            if(anchor<0)throw std::logic_error(\"\
    block division anchor\");\n            starts=chain(anchor);for(int i=best.first;i<n;++i)if(p[i]<p[anchor])starts.push_back(i);\n\
    \        }\n    }\n    std::sort(starts.begin(),starts.end());if(int(starts.size())!=k||starts.front()!=0)throw\
    \ std::logic_error(\"division count\");\n    std::vector<Interval> blocks;for(int\
    \ i=0;i<k;++i)blocks.emplace_back(starts[i],i+1<k?starts[i+1]:n);\n    std::sort(blocks.begin(),blocks.end(),[&](Interval\
    \ a,Interval b){return p[a.first]>p[b.first];});\n    MinimaxBlockDivisionResult\
    \ out{starts,{}};out.values.reserve(n);\n    for(auto [l,r]:blocks)out.values.insert(out.values.end(),p.begin()+l,p.begin()+r);\n\
    \    return out;\n}\n\n// Exactly N-1 rounds: arbitrary reordering, then simultaneous\
    \ adjacent XOR.\ninline std::uint64_t maximum_rearranged_adjacent_xor_pyramid(const\
    \ std::vector<std::uint64_t>& a) {\n    using U=std::uint64_t;int n=detail::size(a.size());if(n<2)throw\
    \ std::invalid_argument(\"xor pyramid N>=2\");\n    auto solve=[&](int omit){\n\
    \        int anchor=omit==0?1:0;std::array<U,64> basis{};\n        for(int i=0;i<n;++i)if(i!=omit&&i!=anchor){U\
    \ x=a[i]^a[anchor];for(int b=63;b>=0;--b)if(x>>b&1U){if(!basis[b]){basis[b]=x;break;}x^=basis[b];}}\n\
    \        U ans=0;for(int b=63;b>=0;--b)ans=std::max(ans,ans^basis[b]);return ans;\n\
    \    };\n    if(n==2)return a[0]^a[1];\n    U best=solve(-1);if(n%4!=2)return\
    \ best;\n    // If all N labels are inadmissible, rank deficiency or a different\
    \ maximizer\n    // can still attain best. Explicitly exclude each label only\
    \ in this case.\n    U all=0;for(U x:a)all^=x;if(best!=all)return best;\n    best=0;for(int\
    \ i=0;i<n;++i)best=std::max(best,solve(i));return best;\n}\n\nstruct ArbitraryPairMaximumConstraint\
    \ {int i,j,maximum;};\nstruct PairMaximumPermutationResult {std::uint32_t count;std::vector<int>\
    \ permutation;};\ninline std::optional<PairMaximumPermutationResult> count_arbitrary_pair_maximum_permutations(int\
    \ n,\n        const std::vector<ArbitraryPairMaximumConstraint>& constraints,std::uint32_t\
    \ mod=998244353) {\n    using namespace counting_detail;require_mod(mod);\n  \
    \  if(n<0||n>100000000)throw std::invalid_argument(\"pair maxima size\");\n  \
    \  std::vector<int> upper(n,n-1),first(n,-1),second(n,-1);\n    std::vector<unsigned\
    \ char> forced(n),reserved(n);\n    for(auto [i,j,c]:constraints){\n        if(i<0||i>=n||j<0||j>=n||i==j||c<0||c>=n)throw\
    \ std::invalid_argument(\"pair maximum constraint\");\n        upper[i]=std::min(upper[i],c);upper[j]=std::min(upper[j],c);\n\
    \        if(!forced[c]){forced[c]=1;first[c]=i;second[c]=j;}\n        else{\n\
    \            if(first[c]!=i&&first[c]!=j)first[c]=-1;\n            if(second[c]!=i&&second[c]!=j)second[c]=-1;\n\
    \        }\n    }\n    PairMaximumPermutationResult out{1%mod,std::vector<int>(n,-1)};\n\
    \    for(int c=0;c<n;++c)if(forced[c]){\n        if(first[c]>=0&&upper[first[c]]!=c)first[c]=-1;\n\
    \        if(second[c]>=0&&upper[second[c]]!=c)second[c]=-1;\n        int choices=(first[c]>=0)+(second[c]>=0);if(!choices)return\
    \ std::nullopt;\n        int x=first[c]>=0?first[c]:second[c];out.permutation[x]=c;reserved[x]=1;\n\
    \        out.count=mul(out.count,choices,mod);\n    }\n    std::vector<std::vector<int>>\
    \ by(n);for(int i=0;i<n;++i)if(!reserved[i])by[upper[i]].push_back(i);\n    std::vector<int>\
    \ ready;\n    for(int x=n-1;x>=0;--x){\n        ready.insert(ready.end(),by[x].begin(),by[x].end());\n\
    \        if(!forced[x]){\n            if(ready.empty())return std::nullopt;\n\
    \            out.count=mul(out.count,ready.size(),mod);out.permutation[ready.back()]=x;ready.pop_back();\n\
    \        }\n    }\n    return out;\n}\n\nstruct RangeThresholdShuffleQuery {int\
    \ l,r,threshold;};\n// For each range, discard values >= threshold and count distinct\
    \ arrangements.\ninline std::vector<std::uint32_t> range_threshold_shuffle_counts(const\
    \ std::vector<int>& a,\n        const std::vector<RangeThresholdShuffleQuery>&\
    \ queries,int limit=250000) {\n    using namespace weighted_count_detail;int n=detail::size(a.size()),q=detail::size(queries.size());\n\
    \    if(n>limit||q>limit||n>=int(prime))throw std::length_error(\"range shuffle\
    \ query limit\");\n    if(!q)return {};\n    std::vector<int> values=a;std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    int m=int(values.size()),width=int(std::sqrt(double(std::max(1,m))))+1,blocks=(m+width-1)/width;\n\
    \    std::vector<int> ids(n);for(int i=0;i<n;++i)ids[i]=int(std::lower_bound(values.begin(),values.end(),a[i])-values.begin());\n\
    \    std::vector<int> order(q);std::iota(order.begin(),order.end(),0);int mo=std::max(1,int(n/std::sqrt(double(q))));\n\
    \    for(auto [l,r,x]:queries){(void)x;if(l<0||l>r||r>n)throw std::out_of_range(\"\
    shuffle query range\");}\n    std::sort(order.begin(),order.end(),[&](int i,int\
    \ j){\n        auto a=queries[i],b=queries[j];int x=a.l/mo,y=b.l/mo;return x!=y?x<y:((x&1)?a.r>b.r:a.r<b.r);\n\
    \    });\n    Binomial bin(n);std::vector<M> inverse(n+1,1),prod(blocks,1),ans(q);\n\
    \    for(int i=2;i<=n;++i)inverse[i]=sub(0,mul(prime/i,inverse[prime%i]));\n \
    \   std::vector<int> freq(m),total(blocks);\n    auto push=[&](int index){int\
    \ x=ids[index],b=x/width;++total[b];prod[b]=mul(prod[b],inverse[++freq[x]]);};\n\
    \    auto pop=[&](int index){int x=ids[index],b=x/width;--total[b];prod[b]=mul(prod[b],freq[x]--);};\n\
    \    int l=0,r=0;\n    for(int id:order){\n        auto qu=queries[id];while(l>qu.l)push(--l);while(r<qu.r)push(r++);while(l<qu.l)pop(l++);while(r>qu.r)pop(--r);\n\
    \        int end=int(std::lower_bound(values.begin(),values.end(),qu.threshold)-values.begin()),k=0;M\
    \ p=1;\n        for(int b=0;b<end/width;++b){k+=total[b];p=mul(p,prod[b]);}\n\
    \        for(int v=end/width*width;v<end;++v){k+=freq[v];p=mul(p,bin.ifac[freq[v]]);}\n\
    \        ans[id]=mul(bin.fac[k],p);\n    }\n    return ans;\n}\n\n// Return the\
    \ 1-based time of the K-th mismatch between two periodic sequences\n// with distinct\
    \ labels within each period. nullopt = no mismatches.\ninline std::optional<std::uint64_t>\
    \ kth_periodic_word_mismatch(const std::vector<int>& a,const std::vector<int>&\
    \ b,std::uint64_t k) {\n    using U=std::uint64_t;using I=std::int64_t;\n    int\
    \ n=detail::size(a.size()),m=detail::size(b.size());if(!n||!m||!k)throw std::invalid_argument(\"\
    periodic word bounds\");\n    int g=std::gcd(n,m),na=n/g,mb=m/g;I x=0,y=1,s=mb,t=na;\n\
    \    while(t){I q=s/t;s%=t;std::swap(s,t);x-=q*y;std::swap(x,y);}\n    I inv=(x%mb+mb)%mb;\n\
    \    std::map<int,int> pos;for(int i=0;i<n;++i)if(!pos.emplace(a[i],i).second)throw\
    \ std::invalid_argument(\"distinct first period\");\n    std::set<int> seen;std::vector<U>\
    \ same;\n    U period=U(n)*mb;\n    for(int j=0;j<m;++j){\n        if(!seen.insert(b[j]).second)throw\
    \ std::invalid_argument(\"distinct second period\");\n        auto it=pos.find(b[j]);if(it==pos.end())continue;I\
    \ d=I(j)-it->second;if(d%g)continue;\n        I shift=((d/g)*inv%mb+mb)%mb;same.push_back(U(it->second)+U(n)*U(shift));\n\
    \    }\n    std::sort(same.begin(),same.end());U miss=period-same.size();if(!miss)return\
    \ std::nullopt;\n    U cycles=(k-1)/miss,need=(k-1)%miss+1,lo=0,hi=period;\n \
    \   while(hi-lo>1){U midpoints=lo+(hi-lo)/2;U match=std::lower_bound(same.begin(),same.end(),midpoints)-same.begin();\n\
    \        if(midpoints-match>=need)hi=midpoints;else lo=midpoints;}\n    if(cycles>(std::numeric_limits<U>::max()-hi)/period)throw\
    \ std::overflow_error(\"periodic mismatch time\");\n    return cycles*period+hi;\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationAdvancedProcessQueries.hpp
  requiredBy:
  - daily/algorithm/PermutationOrbitCounting.hpp
  - daily/algorithm/PermutationAdversarialPaths.hpp
  - daily/algorithm/PermutationConstrainedConstructs.hpp
  - daily/algorithm/PermutationInversionProfiles.hpp
  - tests/sequence_perm2_05_samples.cpp
  - tests/sequence_perm2_05.cpp
  - tests/sequence_perm2_06.cpp
  - tests/sequence_perm2_06_samples.cpp
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationAdvancedProcessQueries.hpp
layout: document
title: "\u9806\u5217\u306E\u64CD\u4F5C\u9006\u50CF\u6570\u30FB\u533A\u9593\u4E26\u3079\
  \u66FF\u3048\u30FB\u6BD4\u8F03\u4EA4\u63DB\u6570\u3048\u4E0A\u3052"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdvancedProcessQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_cyclic_window_sort_preimages({0,1,2},3,1)==6);
    ComparatorSortingInputCounter counter(3);
    assert(counter.compare_exchange(0,1)==2);
    auto costs=minimum_fixed_gap_swap_costs({2,1,0});
    assert(costs.count==1 && costs.distance_cost==2);
}
~~~

<a id="count-cyclic-sliding-window-sort-preimages"></a>

## 円環上の固定長区間ソートを K 回行った結果の逆像数

長さ N の置換に対して、開始位置 0,1,… を円環上で進めながら幅 M の連続窓を昇順ソートする操作を K 回行う。到達先 Q を指定し、元の置換の個数を求める。

`count_cyclic_window_sort_preimages(goal,m,steps,mod=998244353)`：正の法 mod での個数。K は64ビット符号なし整数。

窓に残る大きい $M-1$ 個の値をヒープ、残りの $N-M+1$ 個を待ち行列とみなす。1操作は待ち行列の先頭を挿入し、ヒープの最小を待ち行列末尾へ送る。全項を一巡した後は残りの待ち行列が循環するだけなので、回転を戻せば高々 $N-M+1$ 段の逆問題になる。出力された値の記録最大が更新されるたび、逆向きの挿入に $M$ 通りあり、それ以外は1通り。最初のヒープの配置数 $(M-1)!$ を掛ける。整列条件・大小条件に違反すれば0。[ARC149 E](https://atcoder.jp/contests/arc149/tasks/arc149_e)。時間・空間 $O(N)$。

<a id="online-comparator-network-sorted-input-count"></a>

## 比較交換列で整列する入力順列数をオンラインに数える

小さい N に対して、相異なる2位置 i<j の値を大小順に並べ直す比較交換器が順次追加される。各時点で全比較交換を順に実行すると昇順になる置換の数を求める。

`ComparatorSortingInputCounter(n); count(); compare_exchange(i,j)`：N≤15。初期と各追加後の厳密な個数（64ビット）。

閾値ごとに入力を0/1集合に投影し、比較交換後の像を全 $2^N$ 個の集合について更新する。元置換は値の大きい順に追加したビット集合の極大鎖と一対一対応するため、整列する像だけを許す集合DPで個数を求められる。全像のある2位置に逆転が存在しなければその比較交換は省略できる。実際に状態を変えた比較器の個数を $U$ とすると時間 $O(Q+UN2^N)$、空間 $O(N^2+2^N)$。1有効更新ごとに各 N ビット列の反転数の総和が減る。[ARC160 F](https://atcoder.jp/contests/arc160/tasks/arc160_f)。

<a id="minimum-swaps-across-only-correct-positions"></a>

## 内側がすべて固定点である添字対の交換による最小整列費用

置換 P に対し、i<j の厳密な内側の全位置 k で P[k]=k が成立する場合だけ i,j を交換できる。昇順整列に要する最小手数、最小距離費用（各交換 j−i）、および両方を達成する交換列を求める。

`minimum_fixed_gap_swap_costs(p); minimum_fixed_gap_sort(p,move_limit=1000000)`：費用2種（64ビット）と交換列。列の出力上限は move_limit、費用だけのAPIは上限なし。

変位和 $D=\sum_i\lvert i-P_i\rvert$、転倒数 $I$ とすると必要最小手数は $D-I$、距離費用は $D/2$。変位和−転倒数は許可された1交換で高々1減少する。未整列位置を順序集合に保持し、右へ動くべき値と左へ動くべき値が連続している箇所を交換すれば、常に両者の下界を同時に達成する。[ARC225 D](https://atcoder.jp/contests/arc225/tasks/arc225_d)、[ARC225 E](https://atcoder.jp/contests/arc225/tasks/arc225_e)。費用 $O(N\log N)$、手順 $O((N+K)\log N)$、空間 $O(N+K)$（$K$ は最小手数）。

<a id="least-worst-permutation-block-division"></a>

## K 区間に分割した後のブロック順の辞書順最大値を最小化

置換 P を K 個の非空連続区間に分割する。相手は区間の順序を自由に変更して連結列を辞書順最大化する。その最悪結果を辞書順最小にする分割を求める。

`minimum_worst_block_reorder(p,k)`：分割の開始添字 K 個と、その分割での最悪連結列。

各区間の先頭値が相異なるため、相手は先頭値降順に並べる。開始値の最大が $K-1$ 以下にできるなら、必ず小さい $K$ 値の位置を区間始点にする。そうでなければ先頭から減少する始点列を最長にできる位置をセグメント木で追跡する。$K$ 個の減少始点が作れるなら分割前の列が最適。残りを小さい値の始点に割り当てる必要がある場合、BITのk番目取得で最初に辞書順が分岐する位置をできる限り後ろへ送る（同位置ならより多くの減少始点を選ぶ）。[ARC114 F](https://atcoder.jp/contests/arc114/tasks/arc114_f)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="maximum-rearranged-adjacent-xor-pyramid"></a>

## 任意並べ替えと隣接 XOR 縮約を交互に行う最終値最大化

非負64ビット列 A（N≥2）に対して、任意に並べ替えた後で隣接2項の XOR からなる長さ1短い列へ同時に置き換える。残り1項まで繰り返したときの最大値を求める。

`maximum_rearranged_adjacent_xor_pyramid(a)`：最後の1項の最大値。操作列は返さない。

各出力を初期入力の部分集合 XOR として逆向きに追う。長さ $m$ の段で選んだ係数列の境界数だけ、その前段の係数が1になる。自由配置により $N$ が偶数かつ $N\bmod4=2$（$N>2$）の場合の全集合を除き、空集合を含む偶数サイズの係数が最大値計算の候補となる。空集合の値0を含めても、非負最大値は変わらない。偶数部分集合の XOR は $A_i\oplus A_0$ の線形基底の最大値。全集合のみ禁止され、最大値が全集合 XOR と一致した場合は各添字を1つずつ除外して再計算する。[ARC173 E](https://atcoder.jp/contests/arc173/tasks/arc173_e)。ビット幅 $B$ に対して通常 $O(NB)$、最悪 $O(N^2B)$、追加空間 $O(B)$。

<a id="count-arbitrary-pair-maxima-constrained-permutations"></a>

## 任意添字対の最大値を指定した順列の個数

N 項の置換 P に対し、任意の添字対 i,j ごとに max(P[i],P[j])=C を指定する。全制約を満たす置換の個数を数える。

`count_arbitrary_pair_maximum_permutations(n,constraints,mod=998244353)`：可否、正の法 mod での個数と具体例。隣接しない任意の添字対、複数制約を扱う。

各位置の上限を隣接制約の指定最大値の最小で決める。値 $c$ を置ける強制候補は最大値 $c$ を指定する全辺に共通して接続し、上限も $c$ の位置だけで、高々2個。他の強制値の候補とは交わらない。候補数を掛け1例を確定した後、未使用値を降順に処理すると、未確定位置のうち現在値以上の上限があるもの全部が同等の選択肢になる。その数を掛ける。[ARC176 C](https://atcoder.jp/contests/arc176/tasks/arc176_c)。時間・空間 $O(N+M)$（制約数 $M$）。

<a id="range-threshold-shuffle-result-counts"></a>

## 区間内の閾値未満の値だけを並べ替える結果数

整数列 A に対し、各独立クエリ (l,r,x) で区間 [l,r) 内の A[i]<x の位置だけを自由に並べ替える。相異なる結果列の個数を求める。

`range_threshold_shuffle_counts(a,queries,limit=250000)`：各クエリの個数 mod 998244353。既定 N,Q≤250000。

該当個数を $K$、値 $v$ の頻度を $f_v$ とすれば答えは $K!\prod_v(f_v!)^{-1}$。Mo法で区間端を移動し、座標圧縮した値を平方分割して各値ブロックの頻度和と逆階乗の積を維持する。閾値クエリで完全ブロックをまとめて取得する。時間 $O((N+Q)\log(N+Q)+N\sqrt Q+Q\sqrt N)$、空間 $O(N+Q)$。同じ区間の並べ替えを累積する問題ではない。[ABC405 G](https://atcoder.jp/contests/abc405/tasks/abc405_g)。

<a id="kth-mismatch-of-two-periodic-distinct-words"></a>

## 2つの周期的な相異値列でK回目に不一致となる時刻

各周期内で値が相異なる2列 A,B を無限に周期反復する。1始まりの時刻に同じ位置の値を比較し、K 回目に異なる値が現れる時刻を求める。

`kth_periodic_word_mismatch(a,b,k)`：64ビット符号なしの時刻、または不一致なしの nullopt。時刻の型超過は overflow_error。

同じラベルの出現時刻には2つの合同条件が課され、中国剰余定理で最小公倍数 $L$ の周期中の一致時刻を高々1個得る。不一致個数は $L$ から一致数を引いたもの。完全周期を除いて、残りの不一致順位を一致時刻のソート列と二分探索で求める。長さを $N,M$ として時間 $O((N+M)\log(N+M)+\log L\log(N+M))$、空間 $O(N+M)$。[CF1500 B](https://codeforces.com/problemset/problem/1500/B)。

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalancedPrefixComplement.hpp
    title: "0 \u3068 1 \u304C\u540C\u6570\u306E\u63A5\u982D\u8F9E\u3060\u3051\u53CD\
      \u8EE2\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualLevelNeighborMerges.hpp
    title: "\u96A3\u63A5\u3059\u308B (x,x)\u2192x+1 \u306E\u7E2E\u7D04\u306B\u3088\
      \u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/ExactKPositionFlips.hpp
    title: "\u7570\u306A\u308B\u3061\u3087\u3046\u3069 K \u6DFB\u5B57\u306E\u540C\u6642\
      \u30D3\u30C3\u30C8\u53CD\u8EE2\u306B\u3088\u308B\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/GlobalDoublePointIncrements.hpp
    title: "\u5168\u5217\u3092\u500D\u306B\u3059\u308B\u64CD\u4F5C\u3068\u4E00\u70B9\
      \u52A0\u7B97\u3092\u7D44\u307F\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MexPointPermutationRepair.hpp
    title: "\u73FE\u5728\u306E MEX \u3092\u4E00\u70B9\u306B\u4EE3\u5165\u3057\u3066\
      \u9806\u5217\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NeighborGcdConsensus.hpp
    title: "\u96A3\u63A5\u4E8C\u6570\u306E\u7247\u65B9\u3092 GCD \u306B\u3057\u3066\
      \u4E00\u69D8\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RangeMinimumErasure.hpp
    title: "\u533A\u9593\u6700\u5C0F\u306E\u5168\u51FA\u73FE\u3060\u3051\u3092 0 \u306B\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScheduledMinorityRewrites.hpp
    title: "\u5168\u9805\u540C\u5024\u306E\u6307\u5B9A\u533A\u9593\u3067\u534A\u6570\
      \u672A\u6E80\u306E\u30D3\u30C3\u30C8\u3092\u53CD\u8EE2\u3059\u308B\u5217\u5909\
      \u63DB"
  - icon: ':warning:'
    path: daily/algorithm/SeparatedParallelIncrements.hpp
    title: "\u9078\u629E\u6DFB\u5B57\u9593\u306E\u8DDD\u96E2\u304C K \u4EE5\u4E0A\u306E\
      \u540C\u6642\u5358\u4F4D\u52A0\u7B97\u306E\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SignedLeftDonorPlan.hpp
    title: "\u5024\xB11\u306E\u5DE6\u8981\u7D20\u3092\u53F3\u5074\u306E\u8981\u7D20\
      \u306B\u52A0\u3048\u308B\u5217\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BalancedPrefixComplement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPrefixComplement.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <vector>\n\n\
    namespace eez::daily {\n// Complement a prefix only when it currently has equally\
    \ many zeroes and ones.\ninline std::optional<std::vector<std::size_t>> balanced_prefix_complement(\n\
    \        std::span<const int> p, std::span<const int> q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    std::size_t ones=0;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;\n\
    \        ones+=p[i];\n    }\n    int parity=0;std::vector<std::size_t> lengths;\n\
    \    for(std::size_t i=p.size();i--;){\n        if((p[i]^parity)!=q[i]){\n   \
    \         if(ones!=i+1-ones)return std::nullopt;\n            lengths.push_back(i+1);parity^=1;\n\
    \        }\n        ones-=p[i];\n    }\n    return lengths;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/EqualLevelNeighborMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLevelNeighborMerges.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/algorithm/EqualLevelNeighborMerges.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#line 9 \"daily/algorithm/EqualLevelNeighborMerges.hpp\"\
    \n#include <stdexcept>\n#line 11 \"daily/algorithm/EqualLevelNeighborMerges.hpp\"\
    \n\nnamespace eez::daily {\nstruct EqualLevelMerge {std::size_t left,split,right;int\
    \ result;};\n// Replace adjacent equal x,x by x+1. Return postorder merges in\
    \ original spans.\n// Explicit cell budget guards the exact algorithm; exceeding\
    \ it is not impossibility.\ninline std::optional<std::vector<EqualLevelMerge>>\
    \ equal_level_neighbor_merges(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t max_states=16'000'000){\n    const auto n=p.size();if(q.size()>n\
    \ || (q.empty() && n))return std::nullopt;\n    if(!n)return std::vector<EqualLevelMerge>{};\n\
    \    const int mx=*std::max_element(q.begin(),q.end());\n    if(*std::max_element(p.begin(),p.end())>mx)return\
    \ std::nullopt;\n    std::vector<std::vector<std::size_t>> end(n);std::size_t\
    \ used=0;\n    auto get=[&](std::size_t i,int h) {\n        if(i>=n || h<p[i])return\
    \ std::size_t(0);\n        const auto k=std::uint64_t(std::int64_t(h)-p[i]);\n\
    \        return k>=end[i].size()?std::size_t(0):end[i][std::size_t(k)];\n    };\n\
    \    for(std::size_t i=n;i--;){\n        std::size_t r=i+1;int h=p[i];\n     \
    \   for(;;){\n            if(used==max_states)throw std::length_error(\"equal-level\
    \ merge reach table budget\");\n            ++used;end[i].push_back(r);if(h==mx)break;\n\
    \            const auto s=get(r,h);if(!s)break;\n            ++h;r=s;\n      \
    \  }\n    }\n    struct Frame{std::size_t i;int h;bool finish;};\n    std::vector<Frame>\
    \ roots,stack;std::size_t i=0;\n    for(int h:q){\n        const auto r=get(i,h);if(!r)return\
    \ std::nullopt;\n        roots.push_back({i,h,false});i=r;\n    }\n    if(i!=n)return\
    \ std::nullopt;\n    std::vector<EqualLevelMerge> ans;\n    for(auto start:roots){\n\
    \        stack.push_back(start);\n        while(!stack.empty()){\n           \
    \ auto [l,h,finish]=stack.back();stack.pop_back();if(h==p[l])continue;\n     \
    \       const auto mid=get(l,h-1);\n            if(finish){ans.push_back({l,mid,get(l,h),h});continue;}\n\
    \            stack.push_back({l,h,true});stack.push_back({mid,h-1,false});stack.push_back({l,h-1,false});\n\
    \        }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n#line 2 \"\
    daily/algorithm/ExactKPositionFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactKPositionFlips.hpp.html\n\
    #line 10 \"daily/algorithm/ExactKPositionFlips.hpp\"\n\nnamespace eez::daily {\n\
    // One move complements exactly k distinct positions; no free permutation.\ninline\
    \ std::optional<std::int64_t> exact_k_position_flip_distance(\n        std::span<const\
    \ int> p,std::span<const int> q,std::size_t k) {\n    if(p.size()!=q.size() ||\
    \ k>p.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::int64_t d=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return\
    \ std::nullopt;\n        d+=p[i]!=q[i];\n    }\n    if(!d)return 0;\n    const\
    \ auto n=std::int64_t(p.size()),w=std::int64_t(k);\n    if(!w)return std::nullopt;\n\
    \    if(w==n)return d==n?std::optional<std::int64_t>{1}:std::nullopt;\n    std::optional<std::int64_t>\
    \ best;\n    for(int odd:{0,1}){\n        if(((odd*w-d)%2)!=0)continue;\n    \
    \    const auto h=odd?n-d:d;\n        auto m=std::max((d+w-1)/w,(h+n-w-1)/(n-w));\n\
    \        if(m%2!=odd)++m;\n        if(!best || m<*best)best=m;\n    }\n    return\
    \ best;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/GlobalDoublePointIncrements.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalDoublePointIncrements.hpp.html\n\
    #line 4 \"daily/algorithm/GlobalDoublePointIncrements.hpp\"\n#include <bit>\n\
    #line 12 \"daily/algorithm/GlobalDoublePointIncrements.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DoubleIncrementSchedule {\n    std::int64_t moves;\n    // At stage\
    \ s, add counts[s][i] units to each i, then double every entry\n    // unless\
    \ this was the final (last) stage.\n    std::vector<std::vector<std::uint32_t>>\
    \ counts;\n};\ninline std::optional<DoubleIncrementSchedule> global_double_point_increments(\n\
    \        std::span<const int> p,std::span<const int> q){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    unsigned mx=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        if(p[i]<0 || q[i]<p[i])return std::nullopt;\n\
    \        mx=std::max(mx,unsigned(q[i]));\n    }\n    std::int64_t best=std::numeric_limits<std::int64_t>::max();unsigned\
    \ depth=0;\n    // A useful double must leave some positive unit doubled; otherwise\
    \ skip it.\n    for(unsigned d=0;d<std::max(1u,unsigned(std::bit_width(mx)));++d){\n\
    \        std::int64_t c=d;const unsigned mask=(1u<<d)-1;\n        bool ok=true;\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            const unsigned x=unsigned(q[i])>>d;\n\
    \            if(x<unsigned(p[i])){ok=false;break;}\n            c+=x-unsigned(p[i]);c+=std::popcount(unsigned(q[i])&mask);\n\
    \        }\n        if(ok && c<best){best=c;depth=d;}\n    }\n    DoubleIncrementSchedule\
    \ out{best,std::vector<std::vector<std::uint32_t>>(depth+1,std::vector<std::uint32_t>(p.size()))};\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        out.counts[0][i]=(unsigned(q[i])>>depth)-unsigned(p[i]);\n\
    \        for(unsigned s=1;s<=depth;++s)out.counts[s][i]=(unsigned(q[i])>>(depth-s))&1u;\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/MexPointPermutationRepair.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MexPointPermutationRepair.hpp.html\n\
    #line 6 \"daily/algorithm/MexPointPermutationRepair.hpp\"\n#include <set>\n#line\
    \ 10 \"daily/algorithm/MexPointPermutationRepair.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MexPointWrite{std::size_t index;int value;};\n// Replace one entry\
    \ by the current least missing nonnegative integer.\n// P values lie in [0,N];\
    \ Q is an arbitrary requested permutation of [0,N).\ninline std::optional<std::vector<MexPointWrite>>\
    \ mex_point_permutation_repair(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n  \
    \  if(n>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::vector<int>a(p.begin(),p.end()),count(n+1),target(n,-1);\n\
    \    std::set<int> missing;std::set<std::size_t> wrong;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<0 || std::size_t(p[i])>n || q[i]<0 || std::size_t(q[i])>=n ||\
    \ target[q[i]]!=-1)return std::nullopt;\n        target[q[i]]=int(i);++count[p[i]];if(p[i]!=q[i])wrong.insert(i);\n\
    \    }\n    for(std::size_t i=0;i<=n;++i)if(!count[i])missing.insert(int(i));\n\
    \    std::vector<MexPointWrite> ans;\n    while(!wrong.empty()){\n        const\
    \ int x=*missing.begin();\n        const auto i=std::size_t(x)==n?*wrong.begin():std::size_t(target[x]);\n\
    \        if(--count[a[i]]==0)missing.insert(a[i]);\n        a[i]=x;++count[x];missing.erase(x);ans.push_back({i,x});\n\
    \        if(x==q[i])wrong.erase(i);\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/NeighborGcdConsensus.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborGcdConsensus.hpp.html\n\
    #line 6 \"daily/algorithm/NeighborGcdConsensus.hpp\"\n#include <numeric>\n#line\
    \ 9 \"daily/algorithm/NeighborGcdConsensus.hpp\"\n#include <utility>\n#line 11\
    \ \"daily/algorithm/NeighborGcdConsensus.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ GcdNeighborWrite {std::size_t dest,other;};\n// Replace one endpoint of an adjacent\
    \ pair by the gcd of both (positive values).\ninline std::optional<std::vector<GcdNeighborWrite>>\
    \ neighbor_gcd_consensus(\n        std::span<const int> p,int target){\n    if(target<=0)return\
    \ std::nullopt;\n    if(p.empty())return std::vector<GcdNeighborWrite>{};\n  \
    \  std::size_t first=p.size(),left=0,right=0,shortest=p.size()+1;int all=0;\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]<=0)return std::nullopt;\n\
    \        all=std::gcd(all,p[i]);if(first==p.size() && p[i]==target)first=i;\n\
    \    }\n    if(all!=target)return std::nullopt;\n    std::vector<int>a(p.begin(),p.end());std::vector<GcdNeighborWrite>\
    \ out;\n    if(first==a.size()){\n        std::vector<std::pair<int,std::size_t>>\
    \ prev,next;\n        for(std::size_t j=0;j<a.size();++j){\n            next.clear();next.emplace_back(a[j],j);\n\
    \            for(auto [g,l]:prev){\n                const auto h=std::gcd(g,a[j]);\n\
    \                if(next.back().first!=h)next.emplace_back(h,l);\n           \
    \ }\n            for(auto [g,l]:next)if(g==target && j-l+1<shortest){shortest=j-l+1;left=l;right=j;}\n\
    \            next.swap(prev);\n        }\n        for(std::size_t i=left;i<right;++i){\n\
    \            a[i+1]=std::gcd(a[i+1],a[i]);out.push_back({i+1,i});\n        }\n\
    \        first=right;\n    }\n    for(std::size_t i=first;i>0;--i)if(a[i-1]!=target){a[i-1]=target;out.push_back({i-1,i});}\n\
    \    for(std::size_t i=first+1;i<a.size();++i)if(a[i]!=target){a[i]=target;out.push_back({i,i-1});}\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/RangeMinimumErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeMinimumErasure.hpp.html\n\
    #line 8 \"daily/algorithm/RangeMinimumErasure.hpp\"\n\nnamespace eez::daily {\n\
    struct RangeMinimumErasureStep {std::size_t left,right;int value;};\n// Choose\
    \ a nonempty interval and set every occurrence of its CURRENT minimum\n// to zero;\
    \ zero is not ignored. Positions may remain positive in the target.\ninline std::optional<std::vector<RangeMinimumErasureStep>>\
    \ range_minimum_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    if(p.size()!=q.size())return std::nullopt;\n    std::vector<RangeMinimumErasureStep>\
    \ out;std::vector<std::size_t> stack;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const int h=p[i];\n        if(h<0 || (q[i]!=0 && q[i]!=h))return std::nullopt;\n\
    \        while(!stack.empty() && out[stack.back()].value>h)stack.pop_back();\n\
    \        const bool equal=!stack.empty() && out[stack.back()].value==h;\n    \
    \    if(q[i]==h){if(equal)stack.pop_back();continue;}\n        if(equal)out[stack.back()].right=i+1;\n\
    \        else{stack.push_back(out.size());out.push_back({i,i+1,h});}\n    }\n\
    \    std::sort(out.begin(),out.end(),[](const auto&a,const auto&b){\n        return\
    \ a.value==b.value?a.left<b.left:a.value<b.value;});\n    return out;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/ScheduledMinorityRewrites.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledMinorityRewrites.hpp.html\n\
    #line 11 \"daily/algorithm/ScheduledMinorityRewrites.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BinaryRewriteInterval {std::size_t left,right;}; // [left,right)\n\
    // In the prescribed order, each interval must be uniform beforehand. Flip any\n\
    // strictly smaller-than-half subset of its positions (possibly empty).\ninline\
    \ std::optional<std::vector<int>> scheduled_minority_rewrites(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const BinaryRewriteInterval> windows){\n\
    \    if(p.size()!=q.size())return std::nullopt;\n    const auto n=p.size();\n\
    \    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw std::length_error(\"\
    sequence too long\");\n    for(std::size_t i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1))return std::nullopt;\n    for(auto [l,r]:windows)if(l>=r || r>n)return\
    \ std::nullopt;\n    if(!n)return std::vector<int>{};\n    std::vector<int> sum(4*n),tag(4*n,-1);\n\
    \    auto build=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r)->void{\n\
    \        if(r-l==1){sum[v]=q[l];return;}\n        const auto m=(l+r)/2;self(self,2*v,l,m);self(self,2*v+1,m,r);sum[v]=sum[2*v]+sum[2*v+1];\n\
    \    };\n    auto apply=[&](std::size_t v,std::size_t len,int bit){tag[v]=bit;sum[v]=bit?int(len):0;};\n\
    \    // val==-1 reads the count, val>=0 also overwrites the requested interval.\n\
    \    auto visit=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,std::size_t\
    \ a,std::size_t b,int val)->int{\n        if(r<=a || b<=l)return 0;\n        if(a<=l\
    \ && r<=b){auto old=sum[v];if(val>=0)apply(v,r-l,val);return old;}\n        const\
    \ auto m=(l+r)/2;\n        if(tag[v]>=0){apply(2*v,m-l,tag[v]);apply(2*v+1,r-m,tag[v]);tag[v]=-1;}\n\
    \        const int x=self(self,2*v,l,m,a,b,val)+self(self,2*v+1,m,r,a,b,val);\n\
    \        sum[v]=sum[2*v]+sum[2*v+1];return x;\n    };\n    build(build,1,0,n);std::vector<int>\
    \ bits(windows.size());\n    for(std::size_t t=windows.size();t--;){\n       \
    \ const auto [l,r]=windows[t];const auto ones=std::size_t(visit(visit,1,0,n,l,r,-1));\n\
    \        if(ones==r-l-ones)return std::nullopt;\n        bits[t]=ones>r-l-ones;visit(visit,1,0,n,l,r,bits[t]);\n\
    \    }\n    auto matches=[&](auto&& self,std::size_t v,std::size_t l,std::size_t\
    \ r,int inherited)->bool{\n        const int bit=inherited!=-1?inherited:tag[v];\n\
    \        if(r-l==1)return (bit==-1?sum[v]:bit)==p[l];\n        const auto m=(l+r)/2;\n\
    \        return self(self,2*v,l,m,bit)&&self(self,2*v+1,m,r,bit);\n    };\n  \
    \  return matches(matches,1,0,n,-1)?std::optional{bits}:std::nullopt;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/SeparatedParallelIncrements.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedParallelIncrements.hpp.html\n\
    #line 11 \"daily/algorithm/SeparatedParallelIncrements.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SeparatedIncrementAnswer {\n    std::int64_t rounds;\n    // Position\
    \ i increments in 'length' consecutive round IDs modulo rounds.\n    struct Arc{std::int64_t\
    \ begin,length;};\n    std::vector<Arc> per_index;\n};\n// In a round, increment\
    \ a subset of indices by one, pairwise separation >= gap.\ninline std::optional<SeparatedIncrementAnswer>\
    \ separated_parallel_increments(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t gap){\n    if(p.size()!=q.size() || !gap)return std::nullopt;\n\
    \    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::int64_t active=0,m=0;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const auto d=std::int64_t(q[i])-p[i];if(d<0)return std::nullopt;\n  \
    \      if(i>=gap)active-=std::int64_t(q[i-gap])-p[i-gap];\n        active+=d;m=std::max(m,active);\n\
    \    }\n    SeparatedIncrementAnswer out{m,{}};std::int64_t start=0;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        const auto d=std::int64_t(q[i])-p[i];out.per_index.push_back({start,d});\n\
    \        if(m)start=d>=m-start?d-(m-start):start+d;\n    }\n    return out;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/algorithm/SignedLeftDonorPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedLeftDonorPlan.hpp.html\n\
    #line 9 \"daily/algorithm/SignedLeftDonorPlan.hpp\"\n\nnamespace eez::daily {\n\
    struct SignedLeftDonation {std::size_t from,to;int delta,times;};\n// Inputs must\
    \ be -1,0,+1. Choose donor i<j currently equal to s in {-1,+1},\n// then add s\
    \ to position j, leaving i unchanged.\ninline std::optional<std::vector<SignedLeftDonation>>\
    \ signed_left_donor_plan(\n        std::span<const int> p,std::span<const int>\
    \ q) {\n    if(p.size()!=q.size()) return std::nullopt;\n    const auto n=p.size();std::size_t\
    \ pos=n,neg=n;\n    std::vector<SignedLeftDonation> out;\n    for(std::size_t\
    \ i=0;i<n;++i){\n        if(p[i]<-1 || p[i]>1 || q[i]<-1 || q[i]>1)return std::nullopt;\n\
    \        const int d=q[i]-p[i];\n        if(d && (d>0?pos:neg)==n)return std::nullopt;\n\
    \        if(d)out.push_back({d>0?pos:neg,i,d>0?1:-1,d>0?d:-d});\n        if(p[i]==1)pos=i;\n\
    \        if(p[i]==-1)neg=i;\n    }\n    std::reverse(out.begin(),out.end());\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 12 \"tests/sequence_transforms/range_02.cpp\"\
    \n#include <cassert>\n#include <climits>\n#line 15 \"tests/sequence_transforms/range_02.cpp\"\
    \n#include <iostream>\n#include <map>\n#line 18 \"tests/sequence_transforms/range_02.cpp\"\
    \n#include <queue>\n#include <random>\n#line 21 \"tests/sequence_transforms/range_02.cpp\"\
    \nusing namespace eez::daily;\nusing V=std::vector<int>;\nusing U=std::size_t;\n\
    static long long checked;\nstatic int power(int b,int e){int x=1;while(e--)x*=b;return\
    \ x;}\nstatic V dec(int x,int n,int b=2){V v(n);for(int &a:v){a=x%b;x/=b;}return\
    \ v;}\nstatic int enc(const V&v,int b){int x=0;for(U i=v.size();i--;)x=x*b+v[i];return\
    \ x;}\ntemplate<class F>static V bfs(int a,int states,F f){\n    V dist(states,-1);std::queue<int>\
    \ q;dist[a]=0;q.push(a);\n    while(!q.empty()){auto x=q.front();q.pop();f(x,[&](int\
    \ y){if(dist[y]<0){dist[y]=dist[x]+1;q.push(y);}});}return dist;\n}\nstatic void\
    \ flips(){\n    for(int n=0;n<=9;++n)for(int k=0;k<=n;++k){\n        V choices;for(int\
    \ m=0;m<(1<<n);++m)if(std::popcount(unsigned(m))==k)choices.push_back(m);\n  \
    \      auto d=bfs(0,1<<n,[&](int x,auto go){for(int m:choices)go(x^m);});\n  \
    \      for(int b=0;b<(1<<n);++b){auto ans=exact_k_position_flip_distance(V(n),dec(b,n),U(k));assert((ans?*ans:-1)==d[b]);++checked;}\n\
    \    }\n    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){\n        auto d=bfs(a,1<<n,[&](int\
    \ x,auto go){for(int t=1;t<=n;++t){\n            const int m=(1<<t)-1;if(2*std::popcount(unsigned(x&m))==t)go(x^m);}});\n\
    \        for(int b=0;b<(1<<n);++b){\n            auto s=balanced_prefix_complement(dec(a,n),dec(b,n));assert((s?int(s->size()):-1)==d[b]);\n\
    \            if(s){int x=a;for(auto t:*s){const int m=(1<<t)-1;assert(U(2*std::popcount(unsigned(x&m)))==t);x^=m;}assert(x==b);}++checked;\n\
    \        }\n    }\n}\nstatic void minority(){\n    std::mt19937 rng(431);\n  \
    \  for(int it=0;it<6000;++it){\n        const int n=1+int(rng()%7),m=int(rng()%8),a=int(rng()%(1<<n));\n\
    \        std::vector<BinaryRewriteInterval>w;for(int j=0;j<m;++j){\n         \
    \   U l=rng()%n,r=l+1+rng()%(n-l);w.push_back({l,r});\n        }\n        std::set<int>\
    \ seen{a};\n        for(auto [l,r]:w){\n            std::set<int> next;const int\
    \ mask=((1<<(r-l))-1)<<l;\n            for(int x:seen){\n                if((x&mask)!=0\
    \ && (x&mask)!=mask)continue;\n                for(int s=mask;;s=(s-1)&mask){\n\
    \                    if(U(2*std::popcount(unsigned(s)))<r-l)next.insert(x^s);\n\
    \                    if(!s)break;\n                }\n            }\n        \
    \    next.swap(seen);\n        }\n        for(int b=0;b<(1<<n);++b){\n       \
    \     auto ans=scheduled_minority_rewrites(dec(a,n),dec(b,n),w);assert(bool(ans)==seen.contains(b));\n\
    \            if(ans){\n                int x=b;for(U t=w.size();t--;){\n     \
    \               auto [l,r]=w[t];const int mask=((1<<(r-l))-1)<<l;int old=ans->at(t)?mask:0;\n\
    \                    assert(U(2*std::popcount(unsigned((x^old)&mask)))<r-l);x=(x&~mask)|old;\n\
    \                }assert(x==a);\n            }\n            ++checked;\n     \
    \   }\n    }\n}\nstatic void donor(){\n    for(int n=0;n<=4;++n){\n        int\
    \ states=power(3,n);for(int a=0;a<states;++a){\n            auto src=dec(a,n,3);for(auto&\
    \ x:src)--x;\n            auto d=bfs(a,states,[&](int ix,auto go){\n         \
    \       auto u=dec(ix,n,3);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){\n     \
    \               int s=u[i]-1;if(!s || u[j]+s<0 || u[j]+s>2)continue;\n       \
    \             auto v=u;v[j]+=s;go(enc(v,3));\n                }\n            });\n\
    \            for(int b=0;b<states;++b){\n                auto dst=dec(b,n,3);for(auto&\
    \ x:dst)--x;\n                auto ans=signed_left_donor_plan(src,dst);assert(bool(ans)==(d[b]>=0));\n\
    \                if(ans){\n                    V u=src;int c=0;for(auto [i,j,s,t]:*ans){assert(i<j\
    \ && u[i]==s && t>0);u[j]+=s*t;c+=t;}\n                    assert(c==d[b] && u==dst);\n\
    \                }\n                ++checked;\n            }\n        }\n   \
    \ }\n}\nstatic void numeric(){\n    for(int n=0;n<=4;++n){\n        const int\
    \ states=power(3,n);\n        for(int k=1;k<=n+2;++k){\n            auto d=bfs(0,states,[&](int\
    \ x,auto go){\n                auto u=dec(x,n,3);for(int m=1;m<(1<<n);++m){\n\
    \                    auto v=u;int last=-k;bool ok=true;\n                    for(int\
    \ i=0;i<n;++i)if(m>>i&1){if(++v[i]>2 || i-last<k){ok=false;break;}last=i;}\n \
    \                   if(ok)go(enc(v,3));\n                }\n            });\n\
    \            for(int b=0;b<states;++b){\n                auto dst=dec(b,n,3);auto\
    \ ans=separated_parallel_increments(V(n),dst,k);\n                assert(ans &&\
    \ ans->rounds==d[b]);V u(n);\n                for(int r=0;r<ans->rounds;++r){\n\
    \                    int last=-k;for(int i=0;i<n;++i){\n                     \
    \   auto [s,len]=ans->per_index[i];\n                        if((r+ans->rounds-s)%ans->rounds<len){assert(i-last>=k);++u[i];last=i;}\n\
    \                    }\n                }\n                assert(u==dst);++checked;\n\
    \            }\n        }\n        for(int a=0;a<states;++a){\n            const\
    \ auto src=dec(a,n,3);\n            auto d=bfs(a,states,[&](int x,auto go){\n\
    \                auto u=dec(x,n,3),v=u;bool ok=true;\n                for(auto&\
    \ t:v){t*=2;if(t>2)ok=false;}if(ok)go(enc(v,3));\n                for(int i=0;i<n;++i)if(u[i]<2){v=u;++v[i];go(enc(v,3));}\n\
    \            });\n            for(int b=0;b<states;++b){\n                const\
    \ auto dst=dec(b,n,3);auto ans=global_double_point_increments(src,dst);\n    \
    \            assert((ans?ans->moves:-1)==d[b]);if(ans){\n                    V\
    \ u=src;std::int64_t ops=0;for(U s=0;s<ans->counts.size();++s){\n            \
    \            if(s){for(auto& t:u)t*=2;++ops;}\n                        for(int\
    \ i=0;i<n;++i){u[i]+=int(ans->counts[s][i]);ops+=ans->counts[s][i];}\n       \
    \             }assert(u==dst && ops==ans->moves);\n                }++checked;\n\
    \            }\n        }\n    }\n}\nstatic void erase(){\n    for(int n=0;n<=5;++n){\n\
    \        const int states=power(4,n);\n        for(int a=0;a<states;++a){\n  \
    \          auto p=dec(a,n,4);\n            auto d=bfs(a,states,[&](int x,auto\
    \ go){auto u=dec(x,n,4);\n                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){\n\
    \                    int m=*std::min_element(u.begin()+l,u.begin()+r);auto v=u;\n\
    \                    for(int i=l;i<r;++i)if(v[i]==m)v[i]=0;\n                \
    \    go(enc(v,4));\n                }\n            });\n            for(int mask=0;mask<(1<<n);++mask){\n\
    \                V q=p;for(int i=0;i<n;++i)if(mask>>i&1)q[i]=0;\n            \
    \    auto ans=range_minimum_erasure(p,q);assert((ans?int(ans->size()):-1)==d[enc(q,4)]);\n\
    \                if(ans){V v=p;for(auto [l,r,m]:*ans){\n                    assert(l<r\
    \ && r<=v.size() && *std::min_element(v.begin()+l,v.begin()+r)==m);\n        \
    \            for(U i=l;i<r;++i)if(v[i]==m)v[i]=0;\n                }assert(v==q);}++checked;\n\
    \            }\n        }\n    }\n}\nstatic void consensus(){\n    for(int n=1;n<=4;++n){\n\
    \        const int states=power(5,n);\n        for(int a=0;a<states;++a){\n  \
    \          V p=dec(a,n,5);for(auto& v:p)++v;\n            auto d=bfs(a,states,[&](int\
    \ x,auto go){auto u=dec(x,n,5);\n                for(int i=0;i+1<n;++i)for(int\
    \ j=i;j<=i+1;++j){\n                    auto v=u;v[j]=std::gcd(v[i]+1,v[i+1]+1)-1;go(enc(v,5));\n\
    \                }\n            });\n            for(int t=1;t<=5;++t){\n    \
    \            auto ans=neighbor_gcd_consensus(p,t);assert((ans?int(ans->size()):-1)==d[enc(V(n,t-1),5)]);\n\
    \                if(ans){V v=p;for(auto [i,j]:*ans){assert(i+1==j || j+1==i);v[i]=std::gcd(v[i],v[j]);}assert(v==V(n,t));}++checked;\n\
    \            }\n        }\n    }\n}\nstatic void merges(){\n    for(int n=0;n<=6;++n){\n\
    \        for(int a=0;a<power(3,n);++a){\n            const auto p=dec(a,n,3);std::set<V>\
    \ seen{p};std::queue<V> w;w.push(p);\n            while(!w.empty()){\n       \
    \         auto u=w.front();w.pop();for(U i=0;i+1<u.size();++i){\n            \
    \        if(u[i]!=u[i+1])continue;\n                    V v=u;++v[i];v.erase(v.begin()+int(i+1));if(seen.insert(v).second)w.push(v);\n\
    \                }\n            }\n            std::vector<V> targets(seen.begin(),seen.end());\n\
    \            for(int m=0;m<=std::min(n,3);++m)for(int b=0;b<power(5,m);++b)targets.push_back(dec(b,m,5));\n\
    \            for(auto& q:targets){\n                auto ans=equal_level_neighbor_merges(p,q);assert(bool(ans)==seen.contains(q));\n\
    \                if(ans){\n                    std::map<std::pair<U,U>,int> parts;for(U\
    \ i=0;i<p.size();++i)parts[{i,i+1}]=p[i];\n                    for(auto [l,m,r,h]:*ans){\n\
    \                        assert((parts.at({l,m})==h-1 && parts.at({m,r})==h-1));\n\
    \                        parts.erase({l,m});parts.erase({m,r});parts[{l,r}]=h;\n\
    \                    }\n                    V out;for(auto [interval,h]:parts){(void)interval;out.push_back(h);}assert(out==q);\n\
    \                }\n                ++checked;\n            }\n        }\n   \
    \ }\n}\nstatic void mex(){\n    for(int n=0;n<=4;++n)for(int a=0;a<power(n+1,n);++a){\n\
    \        V p=dec(a,n,n+1),q(n);std::iota(q.begin(),q.end(),0);\n        do{\n\
    \            auto ans=mex_point_permutation_repair(p,q);assert(ans && ans->size()<=2*p.size());\n\
    \            V v=p;for(auto [i,x]:*ans){\n                int m=0;while(std::find(v.begin(),v.end(),m)!=v.end())++m;\n\
    \                assert(m==x && i<v.size());v[i]=m;\n            }\n         \
    \   assert(v==q);++checked;\n        }while(std::next_permutation(q.begin(),q.end()));\n\
    \    }\n}\nint main(){\n    // Published LeetCode examples: 2654 and 3542.\n \
    \   assert(neighbor_gcd_consensus(V{2,6,3,4},1)->size()==4);\n    assert(!neighbor_gcd_consensus(V{2,10,6,14},1));\n\
    \    assert(range_minimum_erasure(V{3,1,2,1},V(4))->size()==3);\n    flips();minority();donor();numeric();erase();consensus();merges();mex();\n\
    \    assert(!balanced_prefix_complement(V{2},V{0}));\n    assert(!signed_left_donor_plan(V{2,0},V{1,1}));\n\
    \    assert(!exact_k_position_flip_distance(V{0},V{0},2));\n    assert(!separated_parallel_increments(V{0},V{0},0));\n\
    \    assert(global_double_point_increments(V{0},V{INT_MAX})->moves==61);\n   \
    \ assert(!range_minimum_erasure(V{4},V{3}));\n    assert(!neighbor_gcd_consensus(V{0},1));\n\
    \    assert(equal_level_neighbor_merges(V{INT_MIN,INT_MIN},V{INT_MIN+1})->size()==1);\n\
    \    assert(!equal_level_neighbor_merges(V{INT_MAX,INT_MAX},V{INT_MAX}));\n  \
    \  assert(!mex_point_permutation_repair(V{1,0},V{0,0}));\n    assert(!scheduled_minority_rewrites(V{0},V{0},std::vector<BinaryRewriteInterval>{{0,2}}));\n\
    \    bool threw=false;try{(void)equal_level_neighbor_merges(V{1,1},V{2},0);}catch(const\
    \ std::length_error&){threw=true;}assert(threw);\n    std::cout<<checked<<\" exact\
    \ oracle / constructive checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BalancedPrefixComplement.hpp\"\n#include \"daily/algorithm/EqualLevelNeighborMerges.hpp\"\
    \n#include \"daily/algorithm/ExactKPositionFlips.hpp\"\n#include \"daily/algorithm/GlobalDoublePointIncrements.hpp\"\
    \n#include \"daily/algorithm/MexPointPermutationRepair.hpp\"\n#include \"daily/algorithm/NeighborGcdConsensus.hpp\"\
    \n#include \"daily/algorithm/RangeMinimumErasure.hpp\"\n#include \"daily/algorithm/ScheduledMinorityRewrites.hpp\"\
    \n#include \"daily/algorithm/SeparatedParallelIncrements.hpp\"\n#include \"daily/algorithm/SignedLeftDonorPlan.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <climits>\n#include <cstdint>\n\
    #include <iostream>\n#include <map>\n#include <numeric>\n#include <queue>\n#include\
    \ <random>\n#include <set>\nusing namespace eez::daily;\nusing V=std::vector<int>;\n\
    using U=std::size_t;\nstatic long long checked;\nstatic int power(int b,int e){int\
    \ x=1;while(e--)x*=b;return x;}\nstatic V dec(int x,int n,int b=2){V v(n);for(int\
    \ &a:v){a=x%b;x/=b;}return v;}\nstatic int enc(const V&v,int b){int x=0;for(U\
    \ i=v.size();i--;)x=x*b+v[i];return x;}\ntemplate<class F>static V bfs(int a,int\
    \ states,F f){\n    V dist(states,-1);std::queue<int> q;dist[a]=0;q.push(a);\n\
    \    while(!q.empty()){auto x=q.front();q.pop();f(x,[&](int y){if(dist[y]<0){dist[y]=dist[x]+1;q.push(y);}});}return\
    \ dist;\n}\nstatic void flips(){\n    for(int n=0;n<=9;++n)for(int k=0;k<=n;++k){\n\
    \        V choices;for(int m=0;m<(1<<n);++m)if(std::popcount(unsigned(m))==k)choices.push_back(m);\n\
    \        auto d=bfs(0,1<<n,[&](int x,auto go){for(int m:choices)go(x^m);});\n\
    \        for(int b=0;b<(1<<n);++b){auto ans=exact_k_position_flip_distance(V(n),dec(b,n),U(k));assert((ans?*ans:-1)==d[b]);++checked;}\n\
    \    }\n    for(int n=0;n<=7;++n)for(int a=0;a<(1<<n);++a){\n        auto d=bfs(a,1<<n,[&](int\
    \ x,auto go){for(int t=1;t<=n;++t){\n            const int m=(1<<t)-1;if(2*std::popcount(unsigned(x&m))==t)go(x^m);}});\n\
    \        for(int b=0;b<(1<<n);++b){\n            auto s=balanced_prefix_complement(dec(a,n),dec(b,n));assert((s?int(s->size()):-1)==d[b]);\n\
    \            if(s){int x=a;for(auto t:*s){const int m=(1<<t)-1;assert(U(2*std::popcount(unsigned(x&m)))==t);x^=m;}assert(x==b);}++checked;\n\
    \        }\n    }\n}\nstatic void minority(){\n    std::mt19937 rng(431);\n  \
    \  for(int it=0;it<6000;++it){\n        const int n=1+int(rng()%7),m=int(rng()%8),a=int(rng()%(1<<n));\n\
    \        std::vector<BinaryRewriteInterval>w;for(int j=0;j<m;++j){\n         \
    \   U l=rng()%n,r=l+1+rng()%(n-l);w.push_back({l,r});\n        }\n        std::set<int>\
    \ seen{a};\n        for(auto [l,r]:w){\n            std::set<int> next;const int\
    \ mask=((1<<(r-l))-1)<<l;\n            for(int x:seen){\n                if((x&mask)!=0\
    \ && (x&mask)!=mask)continue;\n                for(int s=mask;;s=(s-1)&mask){\n\
    \                    if(U(2*std::popcount(unsigned(s)))<r-l)next.insert(x^s);\n\
    \                    if(!s)break;\n                }\n            }\n        \
    \    next.swap(seen);\n        }\n        for(int b=0;b<(1<<n);++b){\n       \
    \     auto ans=scheduled_minority_rewrites(dec(a,n),dec(b,n),w);assert(bool(ans)==seen.contains(b));\n\
    \            if(ans){\n                int x=b;for(U t=w.size();t--;){\n     \
    \               auto [l,r]=w[t];const int mask=((1<<(r-l))-1)<<l;int old=ans->at(t)?mask:0;\n\
    \                    assert(U(2*std::popcount(unsigned((x^old)&mask)))<r-l);x=(x&~mask)|old;\n\
    \                }assert(x==a);\n            }\n            ++checked;\n     \
    \   }\n    }\n}\nstatic void donor(){\n    for(int n=0;n<=4;++n){\n        int\
    \ states=power(3,n);for(int a=0;a<states;++a){\n            auto src=dec(a,n,3);for(auto&\
    \ x:src)--x;\n            auto d=bfs(a,states,[&](int ix,auto go){\n         \
    \       auto u=dec(ix,n,3);for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){\n     \
    \               int s=u[i]-1;if(!s || u[j]+s<0 || u[j]+s>2)continue;\n       \
    \             auto v=u;v[j]+=s;go(enc(v,3));\n                }\n            });\n\
    \            for(int b=0;b<states;++b){\n                auto dst=dec(b,n,3);for(auto&\
    \ x:dst)--x;\n                auto ans=signed_left_donor_plan(src,dst);assert(bool(ans)==(d[b]>=0));\n\
    \                if(ans){\n                    V u=src;int c=0;for(auto [i,j,s,t]:*ans){assert(i<j\
    \ && u[i]==s && t>0);u[j]+=s*t;c+=t;}\n                    assert(c==d[b] && u==dst);\n\
    \                }\n                ++checked;\n            }\n        }\n   \
    \ }\n}\nstatic void numeric(){\n    for(int n=0;n<=4;++n){\n        const int\
    \ states=power(3,n);\n        for(int k=1;k<=n+2;++k){\n            auto d=bfs(0,states,[&](int\
    \ x,auto go){\n                auto u=dec(x,n,3);for(int m=1;m<(1<<n);++m){\n\
    \                    auto v=u;int last=-k;bool ok=true;\n                    for(int\
    \ i=0;i<n;++i)if(m>>i&1){if(++v[i]>2 || i-last<k){ok=false;break;}last=i;}\n \
    \                   if(ok)go(enc(v,3));\n                }\n            });\n\
    \            for(int b=0;b<states;++b){\n                auto dst=dec(b,n,3);auto\
    \ ans=separated_parallel_increments(V(n),dst,k);\n                assert(ans &&\
    \ ans->rounds==d[b]);V u(n);\n                for(int r=0;r<ans->rounds;++r){\n\
    \                    int last=-k;for(int i=0;i<n;++i){\n                     \
    \   auto [s,len]=ans->per_index[i];\n                        if((r+ans->rounds-s)%ans->rounds<len){assert(i-last>=k);++u[i];last=i;}\n\
    \                    }\n                }\n                assert(u==dst);++checked;\n\
    \            }\n        }\n        for(int a=0;a<states;++a){\n            const\
    \ auto src=dec(a,n,3);\n            auto d=bfs(a,states,[&](int x,auto go){\n\
    \                auto u=dec(x,n,3),v=u;bool ok=true;\n                for(auto&\
    \ t:v){t*=2;if(t>2)ok=false;}if(ok)go(enc(v,3));\n                for(int i=0;i<n;++i)if(u[i]<2){v=u;++v[i];go(enc(v,3));}\n\
    \            });\n            for(int b=0;b<states;++b){\n                const\
    \ auto dst=dec(b,n,3);auto ans=global_double_point_increments(src,dst);\n    \
    \            assert((ans?ans->moves:-1)==d[b]);if(ans){\n                    V\
    \ u=src;std::int64_t ops=0;for(U s=0;s<ans->counts.size();++s){\n            \
    \            if(s){for(auto& t:u)t*=2;++ops;}\n                        for(int\
    \ i=0;i<n;++i){u[i]+=int(ans->counts[s][i]);ops+=ans->counts[s][i];}\n       \
    \             }assert(u==dst && ops==ans->moves);\n                }++checked;\n\
    \            }\n        }\n    }\n}\nstatic void erase(){\n    for(int n=0;n<=5;++n){\n\
    \        const int states=power(4,n);\n        for(int a=0;a<states;++a){\n  \
    \          auto p=dec(a,n,4);\n            auto d=bfs(a,states,[&](int x,auto\
    \ go){auto u=dec(x,n,4);\n                for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r){\n\
    \                    int m=*std::min_element(u.begin()+l,u.begin()+r);auto v=u;\n\
    \                    for(int i=l;i<r;++i)if(v[i]==m)v[i]=0;\n                \
    \    go(enc(v,4));\n                }\n            });\n            for(int mask=0;mask<(1<<n);++mask){\n\
    \                V q=p;for(int i=0;i<n;++i)if(mask>>i&1)q[i]=0;\n            \
    \    auto ans=range_minimum_erasure(p,q);assert((ans?int(ans->size()):-1)==d[enc(q,4)]);\n\
    \                if(ans){V v=p;for(auto [l,r,m]:*ans){\n                    assert(l<r\
    \ && r<=v.size() && *std::min_element(v.begin()+l,v.begin()+r)==m);\n        \
    \            for(U i=l;i<r;++i)if(v[i]==m)v[i]=0;\n                }assert(v==q);}++checked;\n\
    \            }\n        }\n    }\n}\nstatic void consensus(){\n    for(int n=1;n<=4;++n){\n\
    \        const int states=power(5,n);\n        for(int a=0;a<states;++a){\n  \
    \          V p=dec(a,n,5);for(auto& v:p)++v;\n            auto d=bfs(a,states,[&](int\
    \ x,auto go){auto u=dec(x,n,5);\n                for(int i=0;i+1<n;++i)for(int\
    \ j=i;j<=i+1;++j){\n                    auto v=u;v[j]=std::gcd(v[i]+1,v[i+1]+1)-1;go(enc(v,5));\n\
    \                }\n            });\n            for(int t=1;t<=5;++t){\n    \
    \            auto ans=neighbor_gcd_consensus(p,t);assert((ans?int(ans->size()):-1)==d[enc(V(n,t-1),5)]);\n\
    \                if(ans){V v=p;for(auto [i,j]:*ans){assert(i+1==j || j+1==i);v[i]=std::gcd(v[i],v[j]);}assert(v==V(n,t));}++checked;\n\
    \            }\n        }\n    }\n}\nstatic void merges(){\n    for(int n=0;n<=6;++n){\n\
    \        for(int a=0;a<power(3,n);++a){\n            const auto p=dec(a,n,3);std::set<V>\
    \ seen{p};std::queue<V> w;w.push(p);\n            while(!w.empty()){\n       \
    \         auto u=w.front();w.pop();for(U i=0;i+1<u.size();++i){\n            \
    \        if(u[i]!=u[i+1])continue;\n                    V v=u;++v[i];v.erase(v.begin()+int(i+1));if(seen.insert(v).second)w.push(v);\n\
    \                }\n            }\n            std::vector<V> targets(seen.begin(),seen.end());\n\
    \            for(int m=0;m<=std::min(n,3);++m)for(int b=0;b<power(5,m);++b)targets.push_back(dec(b,m,5));\n\
    \            for(auto& q:targets){\n                auto ans=equal_level_neighbor_merges(p,q);assert(bool(ans)==seen.contains(q));\n\
    \                if(ans){\n                    std::map<std::pair<U,U>,int> parts;for(U\
    \ i=0;i<p.size();++i)parts[{i,i+1}]=p[i];\n                    for(auto [l,m,r,h]:*ans){\n\
    \                        assert((parts.at({l,m})==h-1 && parts.at({m,r})==h-1));\n\
    \                        parts.erase({l,m});parts.erase({m,r});parts[{l,r}]=h;\n\
    \                    }\n                    V out;for(auto [interval,h]:parts){(void)interval;out.push_back(h);}assert(out==q);\n\
    \                }\n                ++checked;\n            }\n        }\n   \
    \ }\n}\nstatic void mex(){\n    for(int n=0;n<=4;++n)for(int a=0;a<power(n+1,n);++a){\n\
    \        V p=dec(a,n,n+1),q(n);std::iota(q.begin(),q.end(),0);\n        do{\n\
    \            auto ans=mex_point_permutation_repair(p,q);assert(ans && ans->size()<=2*p.size());\n\
    \            V v=p;for(auto [i,x]:*ans){\n                int m=0;while(std::find(v.begin(),v.end(),m)!=v.end())++m;\n\
    \                assert(m==x && i<v.size());v[i]=m;\n            }\n         \
    \   assert(v==q);++checked;\n        }while(std::next_permutation(q.begin(),q.end()));\n\
    \    }\n}\nint main(){\n    // Published LeetCode examples: 2654 and 3542.\n \
    \   assert(neighbor_gcd_consensus(V{2,6,3,4},1)->size()==4);\n    assert(!neighbor_gcd_consensus(V{2,10,6,14},1));\n\
    \    assert(range_minimum_erasure(V{3,1,2,1},V(4))->size()==3);\n    flips();minority();donor();numeric();erase();consensus();merges();mex();\n\
    \    assert(!balanced_prefix_complement(V{2},V{0}));\n    assert(!signed_left_donor_plan(V{2,0},V{1,1}));\n\
    \    assert(!exact_k_position_flip_distance(V{0},V{0},2));\n    assert(!separated_parallel_increments(V{0},V{0},0));\n\
    \    assert(global_double_point_increments(V{0},V{INT_MAX})->moves==61);\n   \
    \ assert(!range_minimum_erasure(V{4},V{3}));\n    assert(!neighbor_gcd_consensus(V{0},1));\n\
    \    assert(equal_level_neighbor_merges(V{INT_MIN,INT_MIN},V{INT_MIN+1})->size()==1);\n\
    \    assert(!equal_level_neighbor_merges(V{INT_MAX,INT_MAX},V{INT_MAX}));\n  \
    \  assert(!mex_point_permutation_repair(V{1,0},V{0,0}));\n    assert(!scheduled_minority_rewrites(V{0},V{0},std::vector<BinaryRewriteInterval>{{0,2}}));\n\
    \    bool threw=false;try{(void)equal_level_neighbor_merges(V{1,1},V{2},0);}catch(const\
    \ std::length_error&){threw=true;}assert(threw);\n    std::cout<<checked<<\" exact\
    \ oracle / constructive checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BalancedPrefixComplement.hpp
  - daily/algorithm/EqualLevelNeighborMerges.hpp
  - daily/algorithm/ExactKPositionFlips.hpp
  - daily/algorithm/GlobalDoublePointIncrements.hpp
  - daily/algorithm/MexPointPermutationRepair.hpp
  - daily/algorithm/NeighborGcdConsensus.hpp
  - daily/algorithm/RangeMinimumErasure.hpp
  - daily/algorithm/ScheduledMinorityRewrites.hpp
  - daily/algorithm/SeparatedParallelIncrements.hpp
  - daily/algorithm/SignedLeftDonorPlan.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_02.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_02.cpp
- /library/tests/sequence_transforms/range_02.cpp.html
title: tests/sequence_transforms/range_02.cpp
---

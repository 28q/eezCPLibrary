---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MinimumMonotoneChainCover.hpp
    title: "\u5217\u3092\u6700\u5C11\u672C\u6570\u306E\u5358\u8ABF\u90E8\u5206\u5217\
      \u306B\u5206\u5272"
  - icon: ':warning:'
    path: daily/dp/BitonicTour.hpp
    title: "2\u672C\u306E\u6607\u9806\u7D4C\u8DEF\u304B\u3089\u306A\u308B\u6700\u77ED\
      \u30D3\u30C8\u30CB\u30C3\u30AF\u5DE1\u56DE"
  - icon: ':warning:'
    path: daily/dp/KDisjointSubarrayPlan.hpp
    title: "\u9577\u3055\u3068\u9593\u9694\u306E\u5236\u7D04\u4ED8\u304DK\u500B\u306E\
      \u90E8\u5206\u914D\u5217\u306E\u6700\u5927\u548C"
  - icon: ':warning:'
    path: daily/dp/MultistageSwitchingPlan.hpp
    title: "\u5404\u6BB5\u968E\u306E\u72B6\u614B\u9078\u629E\u3068\u8DDD\u96E2\u6BD4\
      \u4F8B\u5207\u66FF\u8CBB\u7528\u306E\u6700\u5C0F\u5316 DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MinimumMonotoneChainCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumMonotoneChainCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct MonotoneChainCover {\n    std::vector<std::vector<std::size_t>>\
    \ chains;\n    std::vector<std::size_t> obstruction;\n};\n\ntemplate<class Sequence,class\
    \ Compare=std::less<>>\nMonotoneChainCover minimum_monotone_chain_cover(\n   \
    \ const Sequence& a,bool strict=false,Compare less={}) {\n    MonotoneChainCover\
    \ ans;\n    std::vector<std::size_t> tail,prev(a.size(),a.size());\n    const\
    \ auto reverse_value=[&](auto x,auto y){return less(a[y],a[x]);};\n    for(std::size_t\
    \ i=0;i<a.size();++i){\n        const auto at=strict?std::upper_bound(tail.begin(),tail.end(),i,reverse_value)\n\
    \                            :std::lower_bound(tail.begin(),tail.end(),i,reverse_value);\n\
    \        const auto p=std::size_t(at-tail.begin());\n        if(p)prev[i]=tail[p-1];\n\
    \        if(at==tail.end()){\n            tail.push_back(i);\n            ans.chains.push_back({i});\n\
    \        }else{\n            *at=i;ans.chains[p].push_back(i);\n        }\n  \
    \  }\n    if(!tail.empty())for(auto i=tail.back();i!=a.size();i=prev[i])ans.obstruction.push_back(i);\n\
    \    std::reverse(ans.obstruction.begin(),ans.obstruction.end());\n    return\
    \ ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/dp/BitonicTour.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/BitonicTour.hpp.html\n#include\
    \ <array>\n#line 5 \"daily/dp/BitonicTour.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#line 10 \"daily/dp/BitonicTour.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct BitonicTourResult {\n    std::uint64_t cost;\n\
    \    std::vector<std::size_t> cycle; // starts at 0; return to 0 is implicit\n\
    };\n\ntemplate<class Distance>\nBitonicTourResult bitonic_tour(std::size_t n,Distance\
    \ distance) {\n    using U=std::uint64_t;\n    if(!n)return {0,{}};\n    if(n==1)return\
    \ {0,{0}};\n    const auto add=[](std::optional<U> x,U y)->std::optional<U>{\n\
    \        if(!x || y>std::numeric_limits<U>::max()-*x)return std::nullopt;\n  \
    \      return *x+y;\n    };\n    const U first=distance(0,1);\n    if(n==2){\n\
    \        auto c=add(first,first);\n        if(!c)throw std::overflow_error(\"\
    bitonic tour cost\");\n        return {*c,{0,1}};\n    }\n    std::vector<std::optional<U>>\
    \ dp(n);\n    std::vector<std::size_t> pred(n);\n    dp[0]=first;\n    for(std::size_t\
    \ r=2;r<n;++r){\n        std::optional<U> best;\n        const U consecutive=distance(r-1,r);\n\
    \        for(std::size_t l=0;l+1<r;++l){\n            const auto c=add(dp[l],distance(l,r));\n\
    \            if(c && (!best || *c<*best)){best=c;pred[r]=l;}\n            dp[l]=add(dp[l],consecutive);\n\
    \        }\n        dp[r-1]=best;\n    }\n    const auto cost=add(dp[n-2],distance(n-2,n-1));\n\
    \    if(!cost)throw std::overflow_error(\"bitonic tour cost\");\n\n    std::vector<std::array<std::size_t,2>>\
    \ adj(n);\n    std::vector<unsigned> degree(n);\n    const auto connect=[&](std::size_t\
    \ i,std::size_t j){adj[i][degree[i]++]=j;adj[j][degree[j]++]=i;};\n    connect(n-2,n-1);\n\
    \    for(auto l=n-2,r=n-1;r>1;--r){\n        if(l<r-1)connect(r-1,r);\n      \
    \  else{l=pred[r];connect(l,r);}\n    }\n    connect(0,1);\n    BitonicTourResult\
    \ ans{*cost,{}};\n    for(std::size_t v=0,p=n;ans.cycle.size()<n;){\n        ans.cycle.push_back(v);\n\
    \        const auto after=adj[v][0]==p?adj[v][1]:adj[v][0];\n        p=v;v=after;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/dp/KDisjointSubarrayPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html\n\
    #line 6 \"daily/dp/KDisjointSubarrayPlan.hpp\"\n#include <deque>\n#line 9 \"daily/dp/KDisjointSubarrayPlan.hpp\"\
    \n#include <span>\n#line 11 \"daily/dp/KDisjointSubarrayPlan.hpp\"\n#include <utility>\n\
    #line 13 \"daily/dp/KDisjointSubarrayPlan.hpp\"\n\nnamespace eez::daily {\n\n\
    struct DisjointSubarrayPlan {\n    std::int64_t score;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ intervals;\n};\n\ninline std::optional<DisjointSubarrayPlan> k_disjoint_subarray_plan(\n\
    \    std::span<const std::int64_t> a,std::size_t count,std::size_t min_length=1,\n\
    \    std::size_t max_length=std::numeric_limits<std::size_t>::max(),std::size_t\
    \ gap=0) {\n    using I=std::int64_t;\n    const auto n=a.size();\n    if(!min_length\
    \ || min_length>max_length)throw std::invalid_argument(\"invalid subarray lengths\"\
    );\n    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"disjoint subarray size\");\n    if(!count)return DisjointSubarrayPlan{0,{}};\n\
    \    if(count>n/min_length || (count>1 && gap>(n-count*min_length)/(count-1)))\n\
    \        return std::nullopt;\n    std::vector<I> sum(n+1);\n    for(std::size_t\
    \ i=0;i<n;++i){\n        if(a[i]<-1'000'000'000 || a[i]>1'000'000'000)throw std::out_of_range(\"\
    disjoint subarray value\");\n        sum[i+1]=sum[i]+a[i];\n    }\n    const auto\
    \ before=[&](std::size_t left){return left>gap?left-gap:0;};\n    std::vector<std::optional<I>>\
    \ old(n+1,I{0}),next(n+1);\n    std::vector<std::vector<std::size_t>> take(count,std::vector<std::size_t>(n+1,n));\n\
    \    for(std::size_t t=0;t<count;++t){\n        std::deque<std::pair<std::size_t,I>>\
    \ q;\n        next[0]=std::nullopt;\n        for(std::size_t r=1;r<=n;++r){\n\
    \            next[r]=next[r-1];\n            if(r<min_length)continue;\n     \
    \       const auto l=r-min_length,lo=r>max_length?r-max_length:0;\n          \
    \  if(const auto base=old[before(l)]){\n                const auto x=*base-sum[l];\n\
    \                while(!q.empty()&&q.back().second<x)q.pop_back();\n         \
    \       q.emplace_back(l,x);\n            }\n            while(!q.empty()&&q.front().first<lo)q.pop_front();\n\
    \            if(!q.empty()){\n                const auto [j,x]=q.front();\n  \
    \              const auto value=x+sum[r];\n                if(!next[r]||value>*next[r]){\n\
    \                    next[r]=value;take[t][r]=j;\n                }\n        \
    \    }\n        }\n        old.swap(next);\n    }\n    if(!old[n])return std::nullopt;\n\
    \    DisjointSubarrayPlan out{*old[n],{}};\n    for(auto t=count,r=n;t--;){\n\
    \        while(take[t][r]==n)--r;\n        const auto l=take[t][r];\n        out.intervals.emplace_back(l,r);r=before(l);\n\
    \    }\n    std::reverse(out.intervals.begin(),out.intervals.end());\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/dp/MultistageSwitchingPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/MultistageSwitchingPlan.hpp.html\n\
    #line 12 \"daily/dp/MultistageSwitchingPlan.hpp\"\n\nnamespace eez::daily {\n\n\
    struct MultistageSwitchingPlan {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ states;\n};\n\ninline std::optional<MultistageSwitchingPlan> multistage_switching_plan(\n\
    \    std::span<const std::int64_t> positions,\n    const std::vector<std::vector<std::optional<std::int64_t>>>&\
    \ fees,\n    std::span<const std::uint64_t> rates) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    const auto k=positions.size(),t=fees.size();\n\
    \    if(rates.size()!=(t?t-1:0))throw std::invalid_argument(\"switching rate count\"\
    );\n    if(!std::is_sorted(positions.begin(),positions.end()))throw std::invalid_argument(\"\
    unsorted switching positions\");\n    for(const auto& row:fees)if(row.size()!=k)throw\
    \ std::invalid_argument(\"ragged switching fees\");\n    if(!t)return MultistageSwitchingPlan{0,{}};\n\
    \    if(!k)return std::nullopt;\n    const auto add=[](I a,I b){\n        if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))\n\
    \            throw std::overflow_error(\"switching total cost\");\n        return\
    \ a+b;\n    };\n    // Compute signed cost plus an unsigned move cost without\
    \ requiring\n    // the move cost itself to fit in a signed integer.\n    const\
    \ auto move=[&](I base,std::size_t i,std::size_t j,U rate)->I{\n        const\
    \ auto diff=U(positions[j])-U(positions[i]); // j >= i\n        constexpr auto\
    \ hi=std::numeric_limits<I>::max();\n        const U allowance=U(hi)-U(base);\n\
    \        if(diff&&rate>allowance/diff)throw std::overflow_error(\"switching move\
    \ cost\");\n        const U v=rate*diff;\n        if(v<=U(hi))return add(base,I(v));\n\
    \        // This can only fit if base is negative; remove its magnitude first.\n\
    \        return I(v-(U(0)-U(base)));\n    };\n    using Best=std::optional<std::pair<I,std::size_t>>;\n\
    \    std::vector<std::optional<I>> dp=fees.front();\n    std::vector<std::vector<std::size_t>>\
    \ pred(t,std::vector<std::size_t>(k));\n    std::vector<Best> left(k);\n    for(std::size_t\
    \ s=1;s<t;++s){\n        const auto rate=rates[s-1];\n        Best best;\n   \
    \     for(std::size_t i=0;i<k;++i){\n            if(best)best->first=move(best->first,i-1,i,rate);\n\
    \            if(dp[i]){\n                const auto now=std::pair{*dp[i],i};\n\
    \                if(!best||now<*best)best=now;\n            }\n            left[i]=best;\n\
    \        }\n        best=std::nullopt;\n        for(std::size_t i=k;i--;){\n \
    \           if(best)best->first=move(best->first,i,i+1,rate);\n            if(dp[i]){\n\
    \                const auto now=std::pair{*dp[i],i};\n                if(!best||now<*best)best=now;\n\
    \            }\n            const auto candidate=left[i]&&best?Best{std::min(*left[i],*best)}:left[i]?left[i]:best;\n\
    \            dp[i]=std::nullopt;\n            if(candidate&&fees[s][i]){\n   \
    \             dp[i]=add(candidate->first,*fees[s][i]);pred[s][i]=candidate->second;\n\
    \            }\n        }\n    }\n    Best best;\n    for(std::size_t i=0;i<k;++i)if(dp[i]){\n\
    \        const auto now=std::pair{*dp[i],i};\n        if(!best||now<*best)best=now;\n\
    \    }\n    if(!best)return std::nullopt;\n    MultistageSwitchingPlan res{best->first,std::vector<std::size_t>(t)};\n\
    \    for(auto i=best->second,s=t;s--;){res.states[s]=i;i=pred[s][i];}\n    return\
    \ res;\n}\n\n} // namespace eez::daily\n#line 6 \"tests/daily_chain_and_anchored_plans.cpp\"\
    \n#include <cassert>\n#line 8 \"tests/daily_chain_and_anchored_plans.cpp\"\n#include\
    \ <cstdlib>\n#line 12 \"tests/daily_chain_and_anchored_plans.cpp\"\n#include <random>\n\
    #line 14 \"tests/daily_chain_and_anchored_plans.cpp\"\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\n\nint main(){\n    std::mt19937\
    \ rng(1210822);\n    for(int z=0;z<1600;++z){\n        const unsigned n=rng()%12,k=rng()%7,a=1+rng()%6,b=a+rng()%8,g=rng()%5;\n\
    \        std::vector<I>x(n);\n        for(auto& v:x)v=I(rng()%29)-14;\n      \
    \  std::optional<I> best;\n        const auto rec=[&](auto&& self,unsigned l,unsigned\
    \ kleft,I total)->void{\n            if(!kleft){if(!best||total>*best)best=total;return;}\n\
    \            for(unsigned i=l;i<n;++i){\n                I v=0;\n            \
    \    for(unsigned j=i;j<n&&j-i<b;++j){\n                    v+=x[j];\n       \
    \             if(j-i+1>=a)self(self,j+1+g,kleft-1,total+v);\n                }\n\
    \            }\n        };\n        rec(rec,0,k,0);\n        const auto got=k_disjoint_subarray_plan(x,k,a,b,g);\n\
    \        assert(bool(got)==bool(best));\n        if(got){\n            assert(got->intervals.size()==k&&got->score==best);\n\
    \            std::size_t next=0;I score=0;\n            for(auto [l,r]:got->intervals){\n\
    \                assert(l>=next&&r<=n&&l<r&&a<=r-l&&r-l<=b);\n               \
    \ for(auto j=l;j<r;++j)score+=x[j];\n                next=r+g;\n            }\n\
    \            assert(score==best);\n        }\n    }\n    for(int z=0;z<1150;++z){\n\
    \        const unsigned n=rng()%13;\n        std::vector<int> a(n);\n        for(auto&\
    \ x:a)x=int(rng()%8)-4;\n        for(bool strict:{false,true}){\n            const\
    \ auto got=minimum_monotone_chain_cover(a,strict,std::greater<>());\n        \
    \    unsigned obstruction=0;\n            for(unsigned s=0;s<(1U<<n);++s){\n \
    \               bool ok=true;\n                int prev=0;\n                unsigned\
    \ len=0;\n                for(unsigned j=0;j<n;++j)if(s&(1U<<j)){\n          \
    \          if(len&&(prev>a[j]||(!strict&&prev==a[j])))ok=false;\n            \
    \        ++len;prev=a[j];\n                }\n                if(ok)obstruction=std::max(obstruction,len);\n\
    \            }\n            assert(got.chains.size()==obstruction&&got.obstruction.size()==obstruction);\n\
    \            std::vector<bool> used(n);\n            for(auto& q:got.chains)for(unsigned\
    \ j=0;j<q.size();++j){\n                auto p=q[j];\n                assert(p<n&&!used[p]);used[p]=true;\n\
    \                if(j)assert(q[j-1]<p&&a[q[j-1]]>=a[p]&&(!strict||a[q[j-1]]>a[p]));\n\
    \            }\n            for(bool u:used)assert(u);\n            for(unsigned\
    \ j=1;j<got.obstruction.size();++j){\n                auto l=got.obstruction[j-1],r=got.obstruction[j];\n\
    \                assert(l<r&&a[l]<=a[r]&&(strict||a[l]<a[r]));\n            }\n\
    \        }\n    }\n    for(int z=0;z<1100;++z){\n        const unsigned n=rng()%12;\n\
    \        std::vector<std::vector<U>> d(n,std::vector<U>(n));\n        for(unsigned\
    \ i=0;i<n;++i)for(unsigned j=0;j<i;++j)d[i][j]=d[j][i]=rng()%46;\n        U best=0;\n\
    \        if(n>1){\n            best=std::numeric_limits<U>::max();\n         \
    \   for(unsigned mask=0;mask<(1U<<(n-2));++mask){\n                U c=0;unsigned\
    \ a=0,b=0;\n                for(unsigned i=1;i+1<n;++i){\n                   \
    \ if(mask&(1U<<(i-1))){c+=d[a][i];a=i;}\n                    else{c+=d[b][i];b=i;}\n\
    \                }\n                c+=d[a][n-1]+d[b][n-1];\n                best=std::min(best,c);\n\
    \            }\n        }\n        const auto got=bitonic_tour(n,[&](auto i,auto\
    \ j){return d[i][j];});\n        assert(got.cost==best&&got.cycle.size()==n);\n\
    \        if(n){\n            std::vector<bool> used(n);\n            bool down=false;\n\
    \            U cost=0;\n            assert(got.cycle.front()==0);\n          \
    \  for(unsigned i=0;i<n;++i){\n                const auto a=got.cycle[i],b=got.cycle[(i+1)%n];\n\
    \                assert(a<n&&!used[a]);used[a]=true;\n                if(a>b)down=true;\n\
    \                if(down)assert(a>=b);\n                cost+=d[a][b];\n     \
    \       }\n            assert(cost==best);\n        }\n    }\n    for(int z=0;z<1400;++z){\n\
    \        const unsigned s=rng()%7,t=rng()%6;\n        std::vector<I> p(s);\n \
    \       std::vector<std::vector<std::optional<I>>> fee(t,std::vector<std::optional<I>>(s));\n\
    \        for(auto& x:p)x=I(rng()%27)-13;\n        std::sort(p.begin(),p.end());\n\
    \        std::vector<U> rate(t?t-1:0);\n        for(auto& x:rate)x=rng()%9;\n\
    \        for(auto& layer:fee)for(auto& x:layer)if(rng()%5)x=I(rng()%24)-12;\n\
    \        std::optional<I> best;\n        const auto rec=[&](auto&& self,unsigned\
    \ at,unsigned u,I score)->void{\n            if(at==t){if(!best||score<*best)best=score;return;}\n\
    \            for(unsigned j=0;j<s;++j)if(fee[at][j]){\n                const auto\
    \ move=at?I(rate[at-1])*std::llabs(p[u]-p[j]):I(0);\n                self(self,at+1,j,score+*fee[at][j]+move);\n\
    \            }\n        };\n        rec(rec,0,0,0);\n        const auto got=multistage_switching_plan(p,fee,rate);\n\
    \        assert(bool(got)==bool(best));\n        if(got){\n            assert(got->cost==best&&got->states.size()==t);\n\
    \            I sum=0;\n            for(unsigned i=0;i<t;++i){\n              \
    \  auto j=got->states[i];\n                assert(j<s&&fee[i][j]);sum+=*fee[i][j];\n\
    \                if(i)sum+=I(rate[i-1])*std::llabs(p[j]-p[got->states[i-1]]);\n\
    \            }\n            assert(sum==best);\n        }\n    }\n    constexpr\
    \ I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n    constexpr\
    \ U max=std::numeric_limits<U>::max();\n    const I p[]{lo,hi};\n    const U rates[]{1};\n\
    \    const std::vector<std::vector<std::optional<I>>> fee{{lo,std::nullopt},{std::nullopt,0}};\n\
    \    assert(multistage_switching_plan(p,fee,rates)->cost==hi);\n    const std::vector<I>\
    \ v(200000,-1'000'000'000);\n    const auto ans=k_disjoint_subarray_plan(v,10,50,100,100);\n\
    \    assert(ans&&ans->score==-500'000'000'000LL);\n    const auto wide=bitonic_tour(3,[&](auto\
    \ i,auto j)->U{return i==0&&j==1?max:0;});\n    assert(wide.cost==max);\n}\n"
  code: "#include \"../daily/algorithm/MinimumMonotoneChainCover.hpp\"\n#include \"\
    ../daily/dp/BitonicTour.hpp\"\n#include \"../daily/dp/KDisjointSubarrayPlan.hpp\"\
    \n#include \"../daily/dp/MultistageSwitchingPlan.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <cstdlib>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main(){\n    std::mt19937 rng(1210822);\n    for(int z=0;z<1600;++z){\n\
    \        const unsigned n=rng()%12,k=rng()%7,a=1+rng()%6,b=a+rng()%8,g=rng()%5;\n\
    \        std::vector<I>x(n);\n        for(auto& v:x)v=I(rng()%29)-14;\n      \
    \  std::optional<I> best;\n        const auto rec=[&](auto&& self,unsigned l,unsigned\
    \ kleft,I total)->void{\n            if(!kleft){if(!best||total>*best)best=total;return;}\n\
    \            for(unsigned i=l;i<n;++i){\n                I v=0;\n            \
    \    for(unsigned j=i;j<n&&j-i<b;++j){\n                    v+=x[j];\n       \
    \             if(j-i+1>=a)self(self,j+1+g,kleft-1,total+v);\n                }\n\
    \            }\n        };\n        rec(rec,0,k,0);\n        const auto got=k_disjoint_subarray_plan(x,k,a,b,g);\n\
    \        assert(bool(got)==bool(best));\n        if(got){\n            assert(got->intervals.size()==k&&got->score==best);\n\
    \            std::size_t next=0;I score=0;\n            for(auto [l,r]:got->intervals){\n\
    \                assert(l>=next&&r<=n&&l<r&&a<=r-l&&r-l<=b);\n               \
    \ for(auto j=l;j<r;++j)score+=x[j];\n                next=r+g;\n            }\n\
    \            assert(score==best);\n        }\n    }\n    for(int z=0;z<1150;++z){\n\
    \        const unsigned n=rng()%13;\n        std::vector<int> a(n);\n        for(auto&\
    \ x:a)x=int(rng()%8)-4;\n        for(bool strict:{false,true}){\n            const\
    \ auto got=minimum_monotone_chain_cover(a,strict,std::greater<>());\n        \
    \    unsigned obstruction=0;\n            for(unsigned s=0;s<(1U<<n);++s){\n \
    \               bool ok=true;\n                int prev=0;\n                unsigned\
    \ len=0;\n                for(unsigned j=0;j<n;++j)if(s&(1U<<j)){\n          \
    \          if(len&&(prev>a[j]||(!strict&&prev==a[j])))ok=false;\n            \
    \        ++len;prev=a[j];\n                }\n                if(ok)obstruction=std::max(obstruction,len);\n\
    \            }\n            assert(got.chains.size()==obstruction&&got.obstruction.size()==obstruction);\n\
    \            std::vector<bool> used(n);\n            for(auto& q:got.chains)for(unsigned\
    \ j=0;j<q.size();++j){\n                auto p=q[j];\n                assert(p<n&&!used[p]);used[p]=true;\n\
    \                if(j)assert(q[j-1]<p&&a[q[j-1]]>=a[p]&&(!strict||a[q[j-1]]>a[p]));\n\
    \            }\n            for(bool u:used)assert(u);\n            for(unsigned\
    \ j=1;j<got.obstruction.size();++j){\n                auto l=got.obstruction[j-1],r=got.obstruction[j];\n\
    \                assert(l<r&&a[l]<=a[r]&&(strict||a[l]<a[r]));\n            }\n\
    \        }\n    }\n    for(int z=0;z<1100;++z){\n        const unsigned n=rng()%12;\n\
    \        std::vector<std::vector<U>> d(n,std::vector<U>(n));\n        for(unsigned\
    \ i=0;i<n;++i)for(unsigned j=0;j<i;++j)d[i][j]=d[j][i]=rng()%46;\n        U best=0;\n\
    \        if(n>1){\n            best=std::numeric_limits<U>::max();\n         \
    \   for(unsigned mask=0;mask<(1U<<(n-2));++mask){\n                U c=0;unsigned\
    \ a=0,b=0;\n                for(unsigned i=1;i+1<n;++i){\n                   \
    \ if(mask&(1U<<(i-1))){c+=d[a][i];a=i;}\n                    else{c+=d[b][i];b=i;}\n\
    \                }\n                c+=d[a][n-1]+d[b][n-1];\n                best=std::min(best,c);\n\
    \            }\n        }\n        const auto got=bitonic_tour(n,[&](auto i,auto\
    \ j){return d[i][j];});\n        assert(got.cost==best&&got.cycle.size()==n);\n\
    \        if(n){\n            std::vector<bool> used(n);\n            bool down=false;\n\
    \            U cost=0;\n            assert(got.cycle.front()==0);\n          \
    \  for(unsigned i=0;i<n;++i){\n                const auto a=got.cycle[i],b=got.cycle[(i+1)%n];\n\
    \                assert(a<n&&!used[a]);used[a]=true;\n                if(a>b)down=true;\n\
    \                if(down)assert(a>=b);\n                cost+=d[a][b];\n     \
    \       }\n            assert(cost==best);\n        }\n    }\n    for(int z=0;z<1400;++z){\n\
    \        const unsigned s=rng()%7,t=rng()%6;\n        std::vector<I> p(s);\n \
    \       std::vector<std::vector<std::optional<I>>> fee(t,std::vector<std::optional<I>>(s));\n\
    \        for(auto& x:p)x=I(rng()%27)-13;\n        std::sort(p.begin(),p.end());\n\
    \        std::vector<U> rate(t?t-1:0);\n        for(auto& x:rate)x=rng()%9;\n\
    \        for(auto& layer:fee)for(auto& x:layer)if(rng()%5)x=I(rng()%24)-12;\n\
    \        std::optional<I> best;\n        const auto rec=[&](auto&& self,unsigned\
    \ at,unsigned u,I score)->void{\n            if(at==t){if(!best||score<*best)best=score;return;}\n\
    \            for(unsigned j=0;j<s;++j)if(fee[at][j]){\n                const auto\
    \ move=at?I(rate[at-1])*std::llabs(p[u]-p[j]):I(0);\n                self(self,at+1,j,score+*fee[at][j]+move);\n\
    \            }\n        };\n        rec(rec,0,0,0);\n        const auto got=multistage_switching_plan(p,fee,rate);\n\
    \        assert(bool(got)==bool(best));\n        if(got){\n            assert(got->cost==best&&got->states.size()==t);\n\
    \            I sum=0;\n            for(unsigned i=0;i<t;++i){\n              \
    \  auto j=got->states[i];\n                assert(j<s&&fee[i][j]);sum+=*fee[i][j];\n\
    \                if(i)sum+=I(rate[i-1])*std::llabs(p[j]-p[got->states[i-1]]);\n\
    \            }\n            assert(sum==best);\n        }\n    }\n    constexpr\
    \ I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n    constexpr\
    \ U max=std::numeric_limits<U>::max();\n    const I p[]{lo,hi};\n    const U rates[]{1};\n\
    \    const std::vector<std::vector<std::optional<I>>> fee{{lo,std::nullopt},{std::nullopt,0}};\n\
    \    assert(multistage_switching_plan(p,fee,rates)->cost==hi);\n    const std::vector<I>\
    \ v(200000,-1'000'000'000);\n    const auto ans=k_disjoint_subarray_plan(v,10,50,100,100);\n\
    \    assert(ans&&ans->score==-500'000'000'000LL);\n    const auto wide=bitonic_tour(3,[&](auto\
    \ i,auto j)->U{return i==0&&j==1?max:0;});\n    assert(wide.cost==max);\n}\n"
  dependsOn:
  - daily/algorithm/MinimumMonotoneChainCover.hpp
  - daily/dp/BitonicTour.hpp
  - daily/dp/KDisjointSubarrayPlan.hpp
  - daily/dp/MultistageSwitchingPlan.hpp
  isVerificationFile: false
  path: tests/daily_chain_and_anchored_plans.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_chain_and_anchored_plans.cpp
layout: document
redirect_from:
- /library/tests/daily_chain_and_anchored_plans.cpp
- /library/tests/daily_chain_and_anchored_plans.cpp.html
title: tests/daily_chain_and_anchored_plans.cpp
---

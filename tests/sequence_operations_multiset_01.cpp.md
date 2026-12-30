---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BagSplitCap.hpp
    title: "\u5206\u5272\u56DE\u6570\u3092\u5236\u9650\u3057\u305F\u6700\u5927\u8981\
      \u7D20\u306E\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/BasketMinimumExchange.hpp
    title: "\u4E8C\u591A\u91CD\u96C6\u5408\u9593\u306E\u8981\u7D20\u4EA4\u63DB\u306B\
      \u3088\u308B\u4E00\u81F4\u306E\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveHandErasure.hpp
    title: "\u516C\u5DEE\u56FA\u5B9A\u306E\u7B49\u5DEE\u6570\u5217\u3092 1 \u7D44\u305A\
      \u3064\u6D88\u3059"
  - icon: ':warning:'
    path: daily/algorithm/DistinctColorRoundErase.hpp
    title: "\u7570\u306A\u308B K \u8272\u3092\u540C\u6642\u306B\u53D6\u308A\u9664\u304F"
  - icon: ':warning:'
    path: daily/algorithm/EqualFrequencyPruning.hpp
    title: "\u524A\u9664\u5F8C\u306E\u6B63\u983B\u5EA6\u3092\u3059\u3079\u3066\u305D\
      \u308D\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingColorGroups.hpp
    title: "\u540C\u8272\u3092\u91CD\u306D\u305A\u5927\u304D\u3055\u304C\u5897\u3048\
      \u308B\u30B0\u30EB\u30FC\u30D7\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeBalancedPacking.hpp
    title: "\u540C\u8272\u3060\u3051\u3067\u3001\u5168\u888B\u306E\u500B\u6570\u5DEE\
      \u3092 1 \u4EE5\u4E0B\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RatioPairErasure.hpp
    title: "\u4E00\u5B9A\u500D\u7387\u306E\u7D44\u3092\u6D88\u3057\u3066\u7A7A\u306B\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RobinHoodMultisetDistance.hpp
    title: "\u5927\u304D\u3044\u8981\u7D20\u304B\u3089\u5C0F\u3055\u3044\u8981\u7D20\
      \u3078\u306E\u5358\u4F4D\u79FB\u9001\u306B\u3088\u308B\u591A\u91CD\u96C6\u5408\
      \u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/SameLevelCarryTransform.hpp
    title: "K \u500B\u306E\u540C\u5024\u8981\u7D20\u3092\u6B21\u306E\u5024\u3078\u7E70\
      \u308A\u4E0A\u3052\u308B\u591A\u91CD\u96C6\u5408\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/UniqueFrequencyPruning.hpp
    title: "\u524A\u9664\u5F8C\u306E\u6B63\u983B\u5EA6\u3092\u76F8\u7570\u306A\u3089\
      \u305B\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/sequence_operations_multiset_01.cpp\"\n// Independent\
    \ exhaustive small-state oracles for the multiset chooser, batch 1.\n#line 2 \"\
    daily/algorithm/BagSplitCap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BagSplitCap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_split_peak_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace minimum_split_peak_detail\n\ninline std::uint32_t minimum_split_peak(std::span<const\
    \ std::uint32_t> a, std::uint64_t budget) {\n    using namespace minimum_split_peak_detail;\n\
    \    check(a.size()); if(a.empty()) return 0;\n    U hi=*std::max_element(a.begin(),a.end()),lo=0;\n\
    \    while(lo+1<hi) {\n        U mid=(hi+lo)/2, need=0;\n        for(U x:a) if(x)\
    \ { need+=(x-1)/mid; if(need>budget) break; }\n        if(need<=budget) hi=mid;\
    \ else lo=mid;\n    }\n    return static_cast<std::uint32_t>(hi);\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/BasketMinimumExchange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BasketMinimumExchange.hpp.html\n\
    #line 7 \"daily/algorithm/BasketMinimumExchange.hpp\"\n#include <map>\n#include\
    \ <optional>\n#line 11 \"daily/algorithm/BasketMinimumExchange.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace minimum_basket_exchange_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace minimum_basket_exchange_cost_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_basket_exchange_cost(std::span<const std::uint32_t> a, std::span<const\
    \ std::uint32_t> b) {\n    using namespace minimum_basket_exchange_cost_detail;\n\
    \    check(a.size()); check(b.size()); if(a.size()!=b.size()) return std::nullopt;\n\
    \    if(a.empty()) return 0;\n    std::map<std::uint32_t,std::int64_t> net;\n\
    \    for(auto x:a) ++net[x];\n    for(auto x:b) --net[x];\n    U total=0,m=net.begin()->first;\n\
    \    for(auto [x,d]:net) {\n        (void)x; if(d%2) return std::nullopt; total+=U(d<0?-d:d)/2;\n\
    \    }\n    U left=total/2,cost=0;\n    for(auto [x,d]:net) {\n        U take=std::min(left,U(d<0?-d:d)/2);\n\
    \        cost+=take*std::min<U>(x,2*m); left-=take;\n        if(!left) break;\n\
    \    }\n    return cost;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ConsecutiveHandErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveHandErasure.hpp.html\n\
    #line 10 \"daily/algorithm/ConsecutiveHandErasure.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace consecutive_hand_erasable_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace consecutive_hand_erasable_detail\n\ninline bool consecutive_hand_erasable(std::span<const\
    \ std::uint32_t> a, std::uint32_t k, std::uint32_t d=1) {\n    using namespace\
    \ consecutive_hand_erasable_detail;\n    check(a.size()); if(!k || !d || a.size()%k)\
    \ return false;\n    std::map<U,U> f; for(U x:a) ++f[x];\n    while(!f.empty())\
    \ {\n        const auto x=f.begin()->first, n=f.begin()->second;\n        for(U\
    \ j=0;j<k;++j) {\n            const U key=x+j*d; auto it=f.find(key);\n      \
    \      if(it==f.end() || it->second<n) return false;\n            it->second-=n;\
    \ if(!it->second) f.erase(it);\n        }\n    }\n    return true;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DistinctColorRoundErase.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorRoundErase.hpp.html\n\
    #line 10 \"daily/algorithm/DistinctColorRoundErase.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace distinct_color_erase_rounds_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace distinct_color_erase_rounds_detail\n\ninline std::optional<std::uint64_t>\
    \ distinct_color_erase_rounds(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q, std::uint32_t k) {\n    using namespace distinct_color_erase_rounds_detail;\n\
    \    check(p.size()); check(q.size());\n    if (p.size()!=q.size() || !k) return\
    \ std::nullopt;\n    U sum=0, top=0;\n    for (std::size_t i=0;i<p.size();++i)\
    \ {\n        if (q[i]>p[i]) return std::nullopt;\n        U d=p[i]-q[i]; sum+=d;\
    \ top=std::max(top,d);\n    }\n    if (sum%k || top>sum/k) return std::nullopt;\n\
    \    return sum/k;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EqualFrequencyPruning.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualFrequencyPruning.hpp.html\n\
    #line 9 \"daily/algorithm/EqualFrequencyPruning.hpp\"\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace equal_frequency_pruning_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace equal_frequency_pruning_detail\n\nstruct EqualFrequencyPruningResult\
    \ { std::uint64_t removed; std::uint32_t frequency; };\ninline EqualFrequencyPruningResult\
    \ equal_frequency_pruning(std::span<const std::uint32_t> c) {\n    using namespace\
    \ equal_frequency_pruning_detail;\n    check(c.size()); std::vector<std::uint32_t>\
    \ a(c.begin(),c.end()); std::sort(a.begin(),a.end());\n    U sum=0, keep=0; std::uint32_t\
    \ f=0;\n    for (std::size_t i=0;i<a.size();++i) {\n        sum+=a[i]; U cur=U(a[i])*(a.size()-i);\n\
    \        if (cur>keep) { keep=cur; f=a[i]; }\n    }\n    return {sum-keep,f};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IncreasingColorGroups.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingColorGroups.hpp.html\n\
    #line 10 \"daily/algorithm/IncreasingColorGroups.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace maximum_increasing_color_groups_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace maximum_increasing_color_groups_detail\n\ninline std::uint64_t maximum_increasing_color_groups(std::span<const\
    \ std::uint32_t> c) {\n    using namespace maximum_increasing_color_groups_detail;\n\
    \    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.begin(),a.end());\n\
    \    auto ok=[&](U g) {\n        U small=0; std::size_t j=0;\n        for(U r=1;r<=g;++r)\
    \ {\n            while(j<a.size() && a[j]<r) small+=a[j++];\n            if(small+r*(a.size()-j)<r*(2*g-r+1)/2)\
    \ return false;\n        }\n        return true;\n    };\n    U lo=0,hi=a.size()+U{1};\n\
    \    while(lo+1<hi) { U mid=(lo+hi)/2; if(ok(mid)) lo=mid; else hi=mid; }\n  \
    \  return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonochromeBalancedPacking.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeBalancedPacking.hpp.html\n\
    #line 9 \"daily/algorithm/MonochromeBalancedPacking.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace balanced_monochrome_packs_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace balanced_monochrome_packs_detail\n\ninline std::uint64_t balanced_monochrome_packs(std::span<const\
    \ std::uint32_t> c) {\n    using namespace balanced_monochrome_packs_detail;\n\
    \    check(c.size()); U k=0;\n    for(U x:c) if (x && (!k || x<k)) k=x;\n    while(k)\
    \ {\n        U next=k,groups=0;\n        for(U x:c) if(x) {\n            U b=(x+k)/(k+1);\
    \ groups+=b;\n            next=std::min(next,x/b);\n        }\n        if(next==k)\
    \ return groups;\n        k=next;\n    }\n    return 0;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/RatioPairErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RatioPairErasure.hpp.html\n\
    #line 10 \"daily/algorithm/RatioPairErasure.hpp\"\n\nnamespace eez::daily {\n\
    namespace ratio_pair_erasable_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw\
    \ std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} // namespace\
    \ ratio_pair_erasable_detail\n\ninline bool ratio_pair_erasable(std::span<const\
    \ std::uint32_t> a, std::uint32_t r) {\n    using namespace ratio_pair_erasable_detail;\n\
    \    check(a.size()); if(r<2 || a.size()%2) return false;\n    std::map<U,U> f;\
    \ U zeros=0;\n    for(U x:a) { if(x) ++f[x]; else ++zeros; }\n    if(zeros%2)\
    \ return false;\n    while(!f.empty()) {\n        auto [x,n]=*f.begin(); f.erase(f.begin());\n\
    \        auto it=f.find(x*r); if(it==f.end() || it->second<n) return false;\n\
    \        it->second-=n; if(!it->second) f.erase(it);\n    }\n    return true;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RobinHoodMultisetDistance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RobinHoodMultisetDistance.hpp.html\n\
    #line 11 \"daily/algorithm/RobinHoodMultisetDistance.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace robin_hood_multiset_distance_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace robin_hood_multiset_distance_detail\n\ninline std::optional<std::uint64_t>\
    \ robin_hood_multiset_distance(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q) {\n    using namespace robin_hood_multiset_distance_detail;\n\
    \    check(p.size()); check(q.size()); if(p.size()!=q.size()) return std::nullopt;\n\
    \    std::vector<std::uint32_t>a(p.begin(),p.end()),b(q.begin(),q.end());\n  \
    \  std::sort(a.rbegin(),a.rend()); std::sort(b.rbegin(),b.rend());\n    U ps=0,qs=0,moves=0;\n\
    \    for(std::size_t i=0;i<a.size();++i) {\n        ps+=a[i]; qs+=b[i]; if(ps<qs)\
    \ return std::nullopt;\n        if(a[i]>b[i]) moves+=a[i]-b[i];\n    }\n    if(ps!=qs)\
    \ return std::nullopt;\n    return moves;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/SameLevelCarryTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLevelCarryTransform.hpp.html\n\
    #line 10 \"daily/algorithm/SameLevelCarryTransform.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace same_level_carry_moves_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace same_level_carry_moves_detail\n\ninline std::optional<std::uint64_t>\
    \ same_level_carry_moves(std::span<const std::uint32_t> p, std::span<const std::uint32_t>\
    \ q, std::uint32_t k) {\n    using namespace same_level_carry_moves_detail;\n\
    \    check(p.size()); check(q.size()); if(k<2) return std::nullopt;\n    U carry=0,moves=0;\n\
    \    for(std::size_t i=0;i<std::max(p.size(),q.size());++i) {\n        U x=carry+(i<p.size()?p[i]:0),y=i<q.size()?q[i]:0;\n\
    \        if(x<y || (x-y)%k) return std::nullopt;\n        carry=(x-y)/k; moves+=carry;\n\
    \    }\n    if(carry) return std::nullopt;\n    return moves;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/UniqueFrequencyPruning.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFrequencyPruning.hpp.html\n\
    #line 10 \"daily/algorithm/UniqueFrequencyPruning.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace distinct_frequency_deletions_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace distinct_frequency_deletions_detail\n\ninline std::uint64_t distinct_frequency_deletions(std::span<const\
    \ std::uint32_t> c) {\n    using namespace distinct_frequency_deletions_detail;\n\
    \    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.rbegin(),a.rend());\n\
    \    U removed=0,cap=std::numeric_limits<std::uint32_t>::max();\n    for (U x:a)\
    \ { U y=std::min(x,cap); removed+=x-y; cap=y? y-1:0; }\n    return removed;\n\
    }\n} // namespace eez::daily\n#line 13 \"tests/sequence_operations_multiset_01.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <functional>\n#include <iostream>\n\
    #include <queue>\n#include <set>\n#include <tuple>\nusing A=std::vector<std::uint32_t>;\n\
    using U=std::uint64_t;\nusing O=std::optional<U>;\nusing namespace eez::daily;\n\
    static unsigned long long checks=0;\nstatic void ck(bool b) {++checks;if(!b) throw\
    \ std::runtime_error(\"oracle disagreement at case \"+std::to_string(checks));}\n\
    template<class F> static void words(unsigned n,unsigned top,F f,bool sorted=false){\n\
    \    A a;auto rec=[&](auto&&self)->void{if(a.size()==n){f(a);return;}\n      \
    \  for(unsigned j=sorted&&!a.empty()?a.back():0;j<=top;++j){a.push_back(j);self(self);a.pop_back();}};\n\
    \    rec(rec);\n}\ntemplate<class F> static std::map<A,unsigned> bfs(A s,F next)\
    \ {\n    std::map<A,unsigned> dist;std::queue<A> q;dist.emplace(s,0);q.push(s);\n\
    \    while(!q.empty()){auto x=q.front();q.pop();auto k=dist.at(x);\n        next(x,[&](A\
    \ y){if(dist.emplace(y,k+1).second)q.push(y);});}\n    return dist;\n}\nstatic\
    \ void freqs(){\n    for(unsigned d=0;d<=5;++d) words(d,4,[&](A f){\n        unsigned\
    \ best_equal=100,best_distinct=100,best_packs=100,best_g=0;\n        A target(f.size());\n\
    \        auto choices=[&](auto&&self,unsigned j)->void{\n            if(j<d){for(target[j]=0;target[j]<=f[j];++target[j])self(self,j+1);return;}\n\
    \            std::set<unsigned> vals;unsigned del=0,alive=0;\n            for(unsigned\
    \ i=0;i<d;++i){del+=f[i]-target[i];if(target[i]){vals.insert(target[i]);++alive;}}\n\
    \            if(vals.size()<=1)best_equal=std::min(best_equal,del);\n        \
    \    if(vals.size()==alive)best_distinct=std::min(best_distinct,del);\n      \
    \  };choices(choices,0);\n        ck(equal_frequency_pruning(f).removed==best_equal);\n\
    \        ck(distinct_frequency_deletions(f)==best_distinct);\n        // Enumerate\
    \ the integer partitions of each color frequency, keeping only compatible bag\
    \ sizes.\n        auto pack=[&](auto&&self,unsigned color,unsigned left,unsigned\
    \ last,unsigned lo,unsigned hi,unsigned n)->void{\n            if(hi>lo+1||n>=best_packs)return;\n\
    \            if(!left){if(color+1==d){best_packs=n;return;}\n                self(self,color+1,f[color+1],1,lo,hi,n);return;}\n\
    \            for(unsigned x=last;x<=left;++x)self(self,color,left-x,x,std::min(lo,x),std::max(hi,x),n+1);\n\
    \        };\n        if(!d)best_packs=0;else pack(pack,0,f[0],1,50,0,0);\n   \
    \     ck(balanced_monochrome_packs(f)==best_packs);\n        std::set<std::pair<A,unsigned>>\
    \ explored;\n        auto groups=[&](auto&&self,A c,unsigned g)->void{\n     \
    \       best_g=std::max(best_g,g); if(!explored.emplace(c,g).second)return;\n\
    \            for(unsigned mask=1;mask<(1u<<d);++mask){\n                if(static_cast<unsigned>(std::popcount(mask))!=g+1)continue;\n\
    \                auto b=c;bool ok=true;\n                for(unsigned i=0;i<d;++i)if(mask>>i&1u){if(!b[i]){ok=false;break;}--b[i];}\n\
    \                if(ok)self(self,b,g+1);\n            }\n        };groups(groups,f,0);ck(maximum_increasing_color_groups(f)==best_g);\n\
    \    },true);\n    for(unsigned k=1;k<=5;++k)words(4,2,[&](const A&p){\n     \
    \   const auto dist=bfs(p,[&](A x,auto push){for(unsigned m=1;m<16;++m){\n   \
    \         if(static_cast<unsigned>(std::popcount(m))!=k)continue;\n          \
    \  auto y=x;bool ok=true;for(unsigned i=0;i<4;++i)if(m>>i&1u){if(!y[i]){ok=false;break;}--y[i];}\n\
    \            if(ok)push(y);\n        }});\n        words(4,2,[&](const A&q){ck(distinct_color_erase_rounds(p,q,k)==(dist.contains(q)?O(dist.at(q)):O{}));});\n\
    \    });\n}\nstatic void match(){\n    for(unsigned n=0;n<=8;++n) words(n,5,[&](const\
    \ A&a){\n        for(unsigned k=1;k<=5;++k)for(unsigned d=1;d<=3;++d) {\n    \
    \        unsigned full=(1u<<n)-1;std::vector<bool> ok(1u<<n);ok[0]=true;\n   \
    \         for(unsigned m=1;m<=full;++m)if(static_cast<unsigned>(std::popcount(m))==k){\n\
    \                A z;for(unsigned i=0;i<n;++i)if(m>>i&1)z.push_back(a[i]);\n \
    \               bool valid=true;for(unsigned j=1;j<k;++j)if(z[j]!=z[j-1]+d)valid=false;\n\
    \                if(valid)for(unsigned old=0;old<=full;++old)if(ok[old]&&!(old&m))ok[old|m]=true;\n\
    \            }\n            ck(consecutive_hand_erasable(a,k,d)==ok[full]);\n\
    \        }\n        for(unsigned r=2;r<=4;++r){\n            std::vector<bool>\
    \ ok(1u<<n);ok[0]=true;\n            for(unsigned m=0;m<ok.size();++m)if(ok[m])for(unsigned\
    \ i=0;i<n;++i)if(!(m>>i&1))\n                for(unsigned j=i+1;j<n;++j)if(!(m>>j&1)&&a[i]*r==a[j])ok[m|(1u<<i)|(1u<<j)]=true;\n\
    \            ck(ratio_pair_erasable(a,r)==ok.back());\n        }\n    },true);\n\
    }\nstatic void piles(){\n    for(unsigned n=0;n<=5;++n) words(n,5,[&](const A&p){\n\
    \        auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i<n;++i)for(unsigned\
    \ j=0;j<n;++j)\n            if(x[i]>=x[j]+2){auto y=x;--y[i];++y[j];std::sort(y.begin(),y.end());push(y);}});\n\
    \        words(n,5,[&](const A&q){ck(robin_hood_multiset_distance(p,q)==(dist.contains(q)?O(dist.at(q)):O{}));},true);\n\
    \    },true);\n    for(unsigned k=2;k<=4;++k)words(3,4,[&](const A&p){\n     \
    \   auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i+1<x.size();++i)if(x[i]>=k){\n\
    \            auto y=x;y[i]-=k;++y[i+1];push(y);}});\n        words(3,4,[&](const\
    \ A&q){ck(same_level_carry_moves(p,q,k)==(dist.contains(q)?O(dist.at(q)):O{}));});\n\
    \    });\n    for(unsigned n=0;n<=3;++n)words(n,6,[&](const A&p){\n        auto\
    \ dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i<x.size();++i)for(unsigned v=1;2*v<=x[i];++v){\n\
    \            auto y=x;y[i]-=v;y.push_back(v);std::sort(y.begin(),y.end());push(y);}});\n\
    \        for(unsigned b=0;b<=8;++b){\n            unsigned best=100;for(auto &[s,d]:dist)if(d<=b)best=std::min(best,s.empty()?0u:s.back());\n\
    \            ck(minimum_split_peak(p,b)==best);\n        }\n    },true);\n}\n\
    static void baskets(){\n    for(unsigned n=0;n<=4;++n) words(n,3,[&](const A&p){words(n,3,[&](const\
    \ A&q){\n        A universe=p;universe.insert(universe.end(),q.begin(),q.end());std::sort(universe.begin(),universe.end());\n\
    \        using S=std::pair<unsigned,A>; std::priority_queue<S,std::vector<S>,std::greater<S>>\
    \ pq;\n        std::map<A,unsigned> dist;dist[p]=0;pq.emplace(0,p);O ans;\n  \
    \      while(!pq.empty()){auto [du,a]=pq.top();pq.pop();if(du!=dist[a])continue;\n\
    \            A b;std::set_difference(universe.begin(),universe.end(),a.begin(),a.end(),std::back_inserter(b));\n\
    \            if(a==b){ans=du;break;}\n            for(unsigned i=0;i<n;++i)for(auto\
    \ x:b){auto v=a;v[i]=x;std::sort(v.begin(),v.end());\n                auto dv=du+std::min(a[i],x);if(!dist.contains(v)||dv<dist[v]){dist[v]=dv;pq.emplace(dv,v);}}\n\
    \        }ck(minimum_basket_exchange_cost(p,q)==ans);\n    },true);},true);\n\
    }\nint main(){\n    freqs();match();piles();baskets();\n    constexpr auto M=std::numeric_limits<std::uint32_t>::max();\n\
    \    ck(!distinct_color_erase_rounds(A{},A{},0));ck(!distinct_color_erase_rounds(A{0},A{},1));\n\
    \    ck(!consecutive_hand_erasable(A{M,M},2,M));ck(!ratio_pair_erasable(A{M,M},M));\n\
    \    ck(minimum_split_peak(A{M},M)==1);ck(minimum_split_peak(A{M},0)==M);\n  \
    \  ck(same_level_carry_moves(A{M,M},A{1,2,3221225470u},2)==5368709117ULL);\n \
    \   ck(!same_level_carry_moves(A{9},A{},1));ck(!minimum_basket_exchange_cost(A{},A{1}));\n\
    \    ck(minimum_basket_exchange_cost(A{M-2,M,M},A{M-2,M-1,M-1})==M-1);\n    ck(distinct_color_erase_rounds(A{M,M},A{0,0},2)==M);\n\
    \    ck(maximum_increasing_color_groups(A(200000,M))==200000);\n    ck(equal_frequency_pruning(A(200000,M)).removed==0);\n\
    \    ck(distinct_frequency_deletions(A(200000,M))==19999900000ULL);\n    ck(balanced_monochrome_packs(A{M-1,M})==2);\n\
    \    std::cout<<checks<<\" independent comparisons and boundaries passed\\n\"\
    ;\n}\n"
  code: "// Independent exhaustive small-state oracles for the multiset chooser, batch\
    \ 1.\n#include \"../daily/algorithm/BagSplitCap.hpp\"\n#include \"../daily/algorithm/BasketMinimumExchange.hpp\"\
    \n#include \"../daily/algorithm/ConsecutiveHandErasure.hpp\"\n#include \"../daily/algorithm/DistinctColorRoundErase.hpp\"\
    \n#include \"../daily/algorithm/EqualFrequencyPruning.hpp\"\n#include \"../daily/algorithm/IncreasingColorGroups.hpp\"\
    \n#include \"../daily/algorithm/MonochromeBalancedPacking.hpp\"\n#include \"../daily/algorithm/RatioPairErasure.hpp\"\
    \n#include \"../daily/algorithm/RobinHoodMultisetDistance.hpp\"\n#include \"../daily/algorithm/SameLevelCarryTransform.hpp\"\
    \n#include \"../daily/algorithm/UniqueFrequencyPruning.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <functional>\n#include <iostream>\n#include <queue>\n\
    #include <set>\n#include <tuple>\nusing A=std::vector<std::uint32_t>;\nusing U=std::uint64_t;\n\
    using O=std::optional<U>;\nusing namespace eez::daily;\nstatic unsigned long long\
    \ checks=0;\nstatic void ck(bool b) {++checks;if(!b) throw std::runtime_error(\"\
    oracle disagreement at case \"+std::to_string(checks));}\ntemplate<class F> static\
    \ void words(unsigned n,unsigned top,F f,bool sorted=false){\n    A a;auto rec=[&](auto&&self)->void{if(a.size()==n){f(a);return;}\n\
    \        for(unsigned j=sorted&&!a.empty()?a.back():0;j<=top;++j){a.push_back(j);self(self);a.pop_back();}};\n\
    \    rec(rec);\n}\ntemplate<class F> static std::map<A,unsigned> bfs(A s,F next)\
    \ {\n    std::map<A,unsigned> dist;std::queue<A> q;dist.emplace(s,0);q.push(s);\n\
    \    while(!q.empty()){auto x=q.front();q.pop();auto k=dist.at(x);\n        next(x,[&](A\
    \ y){if(dist.emplace(y,k+1).second)q.push(y);});}\n    return dist;\n}\nstatic\
    \ void freqs(){\n    for(unsigned d=0;d<=5;++d) words(d,4,[&](A f){\n        unsigned\
    \ best_equal=100,best_distinct=100,best_packs=100,best_g=0;\n        A target(f.size());\n\
    \        auto choices=[&](auto&&self,unsigned j)->void{\n            if(j<d){for(target[j]=0;target[j]<=f[j];++target[j])self(self,j+1);return;}\n\
    \            std::set<unsigned> vals;unsigned del=0,alive=0;\n            for(unsigned\
    \ i=0;i<d;++i){del+=f[i]-target[i];if(target[i]){vals.insert(target[i]);++alive;}}\n\
    \            if(vals.size()<=1)best_equal=std::min(best_equal,del);\n        \
    \    if(vals.size()==alive)best_distinct=std::min(best_distinct,del);\n      \
    \  };choices(choices,0);\n        ck(equal_frequency_pruning(f).removed==best_equal);\n\
    \        ck(distinct_frequency_deletions(f)==best_distinct);\n        // Enumerate\
    \ the integer partitions of each color frequency, keeping only compatible bag\
    \ sizes.\n        auto pack=[&](auto&&self,unsigned color,unsigned left,unsigned\
    \ last,unsigned lo,unsigned hi,unsigned n)->void{\n            if(hi>lo+1||n>=best_packs)return;\n\
    \            if(!left){if(color+1==d){best_packs=n;return;}\n                self(self,color+1,f[color+1],1,lo,hi,n);return;}\n\
    \            for(unsigned x=last;x<=left;++x)self(self,color,left-x,x,std::min(lo,x),std::max(hi,x),n+1);\n\
    \        };\n        if(!d)best_packs=0;else pack(pack,0,f[0],1,50,0,0);\n   \
    \     ck(balanced_monochrome_packs(f)==best_packs);\n        std::set<std::pair<A,unsigned>>\
    \ explored;\n        auto groups=[&](auto&&self,A c,unsigned g)->void{\n     \
    \       best_g=std::max(best_g,g); if(!explored.emplace(c,g).second)return;\n\
    \            for(unsigned mask=1;mask<(1u<<d);++mask){\n                if(static_cast<unsigned>(std::popcount(mask))!=g+1)continue;\n\
    \                auto b=c;bool ok=true;\n                for(unsigned i=0;i<d;++i)if(mask>>i&1u){if(!b[i]){ok=false;break;}--b[i];}\n\
    \                if(ok)self(self,b,g+1);\n            }\n        };groups(groups,f,0);ck(maximum_increasing_color_groups(f)==best_g);\n\
    \    },true);\n    for(unsigned k=1;k<=5;++k)words(4,2,[&](const A&p){\n     \
    \   const auto dist=bfs(p,[&](A x,auto push){for(unsigned m=1;m<16;++m){\n   \
    \         if(static_cast<unsigned>(std::popcount(m))!=k)continue;\n          \
    \  auto y=x;bool ok=true;for(unsigned i=0;i<4;++i)if(m>>i&1u){if(!y[i]){ok=false;break;}--y[i];}\n\
    \            if(ok)push(y);\n        }});\n        words(4,2,[&](const A&q){ck(distinct_color_erase_rounds(p,q,k)==(dist.contains(q)?O(dist.at(q)):O{}));});\n\
    \    });\n}\nstatic void match(){\n    for(unsigned n=0;n<=8;++n) words(n,5,[&](const\
    \ A&a){\n        for(unsigned k=1;k<=5;++k)for(unsigned d=1;d<=3;++d) {\n    \
    \        unsigned full=(1u<<n)-1;std::vector<bool> ok(1u<<n);ok[0]=true;\n   \
    \         for(unsigned m=1;m<=full;++m)if(static_cast<unsigned>(std::popcount(m))==k){\n\
    \                A z;for(unsigned i=0;i<n;++i)if(m>>i&1)z.push_back(a[i]);\n \
    \               bool valid=true;for(unsigned j=1;j<k;++j)if(z[j]!=z[j-1]+d)valid=false;\n\
    \                if(valid)for(unsigned old=0;old<=full;++old)if(ok[old]&&!(old&m))ok[old|m]=true;\n\
    \            }\n            ck(consecutive_hand_erasable(a,k,d)==ok[full]);\n\
    \        }\n        for(unsigned r=2;r<=4;++r){\n            std::vector<bool>\
    \ ok(1u<<n);ok[0]=true;\n            for(unsigned m=0;m<ok.size();++m)if(ok[m])for(unsigned\
    \ i=0;i<n;++i)if(!(m>>i&1))\n                for(unsigned j=i+1;j<n;++j)if(!(m>>j&1)&&a[i]*r==a[j])ok[m|(1u<<i)|(1u<<j)]=true;\n\
    \            ck(ratio_pair_erasable(a,r)==ok.back());\n        }\n    },true);\n\
    }\nstatic void piles(){\n    for(unsigned n=0;n<=5;++n) words(n,5,[&](const A&p){\n\
    \        auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i<n;++i)for(unsigned\
    \ j=0;j<n;++j)\n            if(x[i]>=x[j]+2){auto y=x;--y[i];++y[j];std::sort(y.begin(),y.end());push(y);}});\n\
    \        words(n,5,[&](const A&q){ck(robin_hood_multiset_distance(p,q)==(dist.contains(q)?O(dist.at(q)):O{}));},true);\n\
    \    },true);\n    for(unsigned k=2;k<=4;++k)words(3,4,[&](const A&p){\n     \
    \   auto dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i+1<x.size();++i)if(x[i]>=k){\n\
    \            auto y=x;y[i]-=k;++y[i+1];push(y);}});\n        words(3,4,[&](const\
    \ A&q){ck(same_level_carry_moves(p,q,k)==(dist.contains(q)?O(dist.at(q)):O{}));});\n\
    \    });\n    for(unsigned n=0;n<=3;++n)words(n,6,[&](const A&p){\n        auto\
    \ dist=bfs(p,[&](A x,auto push){for(unsigned i=0;i<x.size();++i)for(unsigned v=1;2*v<=x[i];++v){\n\
    \            auto y=x;y[i]-=v;y.push_back(v);std::sort(y.begin(),y.end());push(y);}});\n\
    \        for(unsigned b=0;b<=8;++b){\n            unsigned best=100;for(auto &[s,d]:dist)if(d<=b)best=std::min(best,s.empty()?0u:s.back());\n\
    \            ck(minimum_split_peak(p,b)==best);\n        }\n    },true);\n}\n\
    static void baskets(){\n    for(unsigned n=0;n<=4;++n) words(n,3,[&](const A&p){words(n,3,[&](const\
    \ A&q){\n        A universe=p;universe.insert(universe.end(),q.begin(),q.end());std::sort(universe.begin(),universe.end());\n\
    \        using S=std::pair<unsigned,A>; std::priority_queue<S,std::vector<S>,std::greater<S>>\
    \ pq;\n        std::map<A,unsigned> dist;dist[p]=0;pq.emplace(0,p);O ans;\n  \
    \      while(!pq.empty()){auto [du,a]=pq.top();pq.pop();if(du!=dist[a])continue;\n\
    \            A b;std::set_difference(universe.begin(),universe.end(),a.begin(),a.end(),std::back_inserter(b));\n\
    \            if(a==b){ans=du;break;}\n            for(unsigned i=0;i<n;++i)for(auto\
    \ x:b){auto v=a;v[i]=x;std::sort(v.begin(),v.end());\n                auto dv=du+std::min(a[i],x);if(!dist.contains(v)||dv<dist[v]){dist[v]=dv;pq.emplace(dv,v);}}\n\
    \        }ck(minimum_basket_exchange_cost(p,q)==ans);\n    },true);},true);\n\
    }\nint main(){\n    freqs();match();piles();baskets();\n    constexpr auto M=std::numeric_limits<std::uint32_t>::max();\n\
    \    ck(!distinct_color_erase_rounds(A{},A{},0));ck(!distinct_color_erase_rounds(A{0},A{},1));\n\
    \    ck(!consecutive_hand_erasable(A{M,M},2,M));ck(!ratio_pair_erasable(A{M,M},M));\n\
    \    ck(minimum_split_peak(A{M},M)==1);ck(minimum_split_peak(A{M},0)==M);\n  \
    \  ck(same_level_carry_moves(A{M,M},A{1,2,3221225470u},2)==5368709117ULL);\n \
    \   ck(!same_level_carry_moves(A{9},A{},1));ck(!minimum_basket_exchange_cost(A{},A{1}));\n\
    \    ck(minimum_basket_exchange_cost(A{M-2,M,M},A{M-2,M-1,M-1})==M-1);\n    ck(distinct_color_erase_rounds(A{M,M},A{0,0},2)==M);\n\
    \    ck(maximum_increasing_color_groups(A(200000,M))==200000);\n    ck(equal_frequency_pruning(A(200000,M)).removed==0);\n\
    \    ck(distinct_frequency_deletions(A(200000,M))==19999900000ULL);\n    ck(balanced_monochrome_packs(A{M-1,M})==2);\n\
    \    std::cout<<checks<<\" independent comparisons and boundaries passed\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/BagSplitCap.hpp
  - daily/algorithm/BasketMinimumExchange.hpp
  - daily/algorithm/ConsecutiveHandErasure.hpp
  - daily/algorithm/DistinctColorRoundErase.hpp
  - daily/algorithm/EqualFrequencyPruning.hpp
  - daily/algorithm/IncreasingColorGroups.hpp
  - daily/algorithm/MonochromeBalancedPacking.hpp
  - daily/algorithm/RatioPairErasure.hpp
  - daily/algorithm/RobinHoodMultisetDistance.hpp
  - daily/algorithm/SameLevelCarryTransform.hpp
  - daily/algorithm/UniqueFrequencyPruning.hpp
  isVerificationFile: false
  path: tests/sequence_operations_multiset_01.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_operations_multiset_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_operations_multiset_01.cpp
- /library/tests/sequence_operations_multiset_01.cpp.html
title: tests/sequence_operations_multiset_01.cpp
---

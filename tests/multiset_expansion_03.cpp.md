---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoostedWorkerMatches.hpp
    title: "P \u8981\u7D20\u307E\u3067\u80FD\u529B\u5024\u3092\u52A0\u7B97\u3067\u304D\
      \u308B\u4E8C\u90E8\u95BE\u5024\u30DE\u30C3\u30C1\u30F3\u30B0"
  - icon: ':warning:'
    path: daily/algorithm/CoordinateMaximumSelection.hpp
    title: "\u5EA7\u6A19\u6700\u5927\u3060\u3051\u3067\u76EE\u6A19\u30D9\u30AF\u30C8\
      \u30EB\u3092\u7D44\u307F\u7ACB\u3066\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctUnitPortions.hpp
    title: "\u5168\u91CF\u3092\u76F8\u7570\u306A\u308B\u5358\u4F4D\u500D\u6570\u306B\
      \u5206\u3051\u3066\u500B\u6570\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FundedProjectSelection.hpp
    title: "\u8CC7\u672C\u4E0B\u9650\u3068\u975E\u8CA0\u5897\u5206\u306E\u3042\u308B\
      \ K \u64CD\u4F5C\u4EE5\u4E0B\u306E\u6700\u5927\u5230\u9054\u5024"
  - icon: ':warning:'
    path: daily/algorithm/LargestStickPolygon.hpp
    title: "\u6B8B\u3059\u68D2\u3067\u975E\u9000\u5316\u591A\u89D2\u5F62\u306E\u5468\
      \u9577\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LossyLiquidLeveling.hpp
    title: "\u640D\u5931\u4ED8\u304D\u8981\u7D20\u9593\u79FB\u9001\u306B\u3088\u308B\
      \u6700\u5927\u5171\u901A\u5024\u306E\u53B3\u5BC6\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/MajoritySafeEvacuation.hpp
    title: "1\u30FB2 \u8981\u7D20\u305A\u3064\u524A\u9664\u3057\u904E\u534A\u6570\u306E\
      \u30E9\u30D9\u30EB\u3092\u4F5C\u3089\u306A\u3044\u64CD\u4F5C\u5217"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDualDiscounts.hpp
    title: "\u534A\u984D\u3068\u5B9A\u984D\u5F15\u304D\u3092\u54C1\u3054\u3068\u306B\
      \u9806\u5E8F\u3092\u9078\u3093\u3067\u9069\u7528\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PortionedPackageKits.hpp
    title: "\u5404\u7A2E\u985E\u304B\u3089\u4E00\u3064\u305A\u3064\u9078\u3076\u5171\
      \u901A\u6574\u6570\u533A\u9593\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\
      \uFF0890\u301C110%\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/RepresentativeValueRange.hpp
    title: "\u5404\u888B\u3092\u5C11\u306A\u304F\u3068\u3082\u4E00\u5EA6\u8986\u3046\
      \u6700\u77ED\u306E\u5024\u57DF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SignedProductSelection.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6574\u6570\u304B\u3089\u6307\u5B9A\u500B\u6570\
      \u3092\u9078\u3073\u7A4D\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SplittingWorkerBlocks.hpp
    title: "\u51E6\u7406\u5668\u3092\u4E8C\u5206\u3059\u308B\u64CD\u4F5C\u3092\u8A31\
      \u3059\u6700\u77ED\u4E26\u5217\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0"
  - icon: ':warning:'
    path: daily/algorithm/TwoLocationQuotaAssignment.hpp
    title: "\u4E8C\u30B0\u30EB\u30FC\u30D7\u306E\u6307\u5B9A\u30B5\u30A4\u30BA\u3092\
      \u6E80\u305F\u3059\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/WidelySpacedSelection.hpp
    title: "\u5019\u88DC\u5EA7\u6A19\u304B\u3089\u4E92\u3044\u306B\u96E2\u308C\u305F\
      \u3082\u306E\u3092\u9078\u3076"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BoostedWorkerMatches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedWorkerMatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::size_t\
    \ max_boosted_jobs(std::span<const std::uint32_t> tasks,std::span<const std::uint32_t>\
    \ workers,std::size_t pills,std::uint32_t boost){\n    std::vector<std::uint32_t>\
    \ t(tasks.begin(),tasks.end()),w(workers.begin(),workers.end());\n    std::sort(t.begin(),t.end());std::sort(w.begin(),w.end());\n\
    \    auto fits=[&](std::size_t k){\n        std::deque<std::uint32_t> available;std::size_t\
    \ j=0,left=pills;\n        for(auto it=w.end()-k;it!=w.end();++it){\n        \
    \    while(j<k && t[j]<=std::uint64_t(*it)+boost)available.push_back(t[j++]);\n\
    \            if(available.empty())return false;\n            if(available.front()<=*it)available.pop_front();\n\
    \            else{if(!left)return false;--left;available.pop_back();}\n      \
    \  }\n        return true;\n    };\n    std::size_t lo=0,hi=std::min(t.size(),w.size());\n\
    \    while(lo<hi){const auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else hi=m-1;}\n\
    \    return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RepresentativeValueRange.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepresentativeValueRange.hpp.html\n\
    #line 6 \"daily/algorithm/RepresentativeValueRange.hpp\"\n#include <optional>\n\
    #include <utility>\n#line 9 \"daily/algorithm/RepresentativeValueRange.hpp\"\n\
    \nnamespace eez::daily {\nstruct RepresentativeValueRange{std::int32_t low,high;std::vector<std::size_t>\
    \ index;};\ninline std::optional<RepresentativeValueRange> representative_range(const\
    \ std::vector<std::vector<std::int32_t>>& bags){\n    if(bags.empty())return std::nullopt;\n\
    \    using Item=std::pair<std::int32_t,std::size_t>;std::vector<Item> a;\n   \
    \ for(std::size_t i=0;i<bags.size();++i){if(bags[i].empty())return std::nullopt;for(auto\
    \ v:bags[i])a.emplace_back(v,i);}\n    std::sort(a.begin(),a.end());std::size_t\
    \ covered=0,l=0;std::vector<std::size_t> cnt(bags.size());\n    RepresentativeValueRange\
    \ best{a.front().first,a.back().first,{}};\n    for(const auto& [high,g]:a){\n\
    \        if(!cnt[g]++)++covered;\n        while(covered==bags.size()){\n     \
    \       auto [low,j]=a[l++];auto width=std::int64_t(high)-low;\n            if(width<std::int64_t(best.high)-best.low){best.low=low;best.high=high;}\n\
    \            if(!--cnt[j])--covered;\n        }\n    }\n    for(const auto& bag:bags){auto\
    \ it=std::find_if(bag.begin(),bag.end(),[&](auto v){return best.low<=v && v<=best.high;});best.index.push_back(it-bag.begin());}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FundedProjectSelection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FundedProjectSelection.hpp.html\n\
    #line 6 \"daily/algorithm/FundedProjectSelection.hpp\"\n#include <limits>\n#include\
    \ <numeric>\n#include <queue>\n#line 10 \"daily/algorithm/FundedProjectSelection.hpp\"\
    \n#include <stdexcept>\n#line 13 \"daily/algorithm/FundedProjectSelection.hpp\"\
    \n\nnamespace eez::daily {\nstruct FundedProjectPlan{std::uint64_t capital;std::vector<std::size_t>\
    \ order;};\ninline FundedProjectPlan select_funded_projects(std::span<const std::pair<std::uint64_t,std::uint64_t>>\
    \ projects,std::uint64_t capital,std::size_t k){\n    std::vector<std::size_t>\
    \ ids(projects.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n    std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return projects[i].first<projects[j].first;});\n    std::priority_queue<std::pair<std::uint64_t,std::size_t>>\
    \ pq;std::size_t i=0;FundedProjectPlan out{capital,{}};\n    while(k--){\n   \
    \     while(i<ids.size() && projects[ids[i]].first<=out.capital){pq.emplace(projects[ids[i]].second,ids[i]);++i;}\n\
    \        if(pq.empty()||!pq.top().first)break;\n        auto [gain,j]=pq.top();pq.pop();\n\
    \        if(gain>std::numeric_limits<std::uint64_t>::max()-out.capital)throw std::overflow_error(\"\
    project capital\");\n        out.capital+=gain;out.order.push_back(j);\n    }return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoLocationQuotaAssignment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLocationQuotaAssignment.hpp.html\n\
    #line 11 \"daily/algorithm/TwoLocationQuotaAssignment.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> first_site_assignment(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ costs,std::size_t k){\n    if(k>costs.size())throw std::invalid_argument(\"\
    site quota\");\n    std::vector<std::size_t> ids(costs.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto delta=[&](auto i){return std::int64_t(costs[i].first)-costs[i].second;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return delta(i)<delta(j);});ids.resize(k);return\
    \ ids;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SplittingWorkerBlocks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SplittingWorkerBlocks.hpp.html\n\
    #line 5 \"daily/algorithm/SplittingWorkerBlocks.hpp\"\n#include <functional>\n\
    #line 11 \"daily/algorithm/SplittingWorkerBlocks.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t split_worker_finish(std::span<const std::uint32_t> durations,std::uint32_t\
    \ split){\n    std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>>\
    \ q(durations.begin(),durations.end());\n    while(q.size()>1){q.pop();auto t=q.top();q.pop();if(t>std::numeric_limits<std::uint64_t>::max()-split)throw\
    \ std::overflow_error(\"build time\");q.push(t+split);}\n    return q.empty()?0:q.top();\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SignedProductSelection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedProductSelection.hpp.html\n\
    #line 12 \"daily/algorithm/SignedProductSelection.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> max_product_indices(std::span<const std::int32_t>\
    \ a,std::size_t k){\n    if(k>a.size())throw std::invalid_argument(\"selection\
    \ size\");\n    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto mag=[&](auto id)->std::uint64_t{auto x=std::int64_t(a[id]);return x<0?-x:x;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return mag(i)>mag(j);});\n\
    \    bool neg=false;std::optional<std::size_t> out[2],in[2],zero;\n    for(std::size_t\
    \ i=0;i<ids.size();++i){\n        const auto x=a[ids[i]];if(i<k){neg^=(x<0);out[x<0]=i;}\n\
    \        else if(!x)zero=i;else if(!in[x<0])in[x<0]=i;\n    }\n    if(k && a[ids[k-1]]!=0\
    \ && neg){\n        std::optional<std::pair<std::size_t,std::size_t>> best;\n\
    \        for(int s=0;s<2;++s)if(out[s] && in[1-s]){\n            auto i=*out[s],j=*in[1-s];\n\
    \            if(!best || mag(ids[j])*mag(ids[best->first])>mag(ids[best->second])*mag(ids[i]))best=std::pair{i,j};\n\
    \        }\n        if(best)std::swap(ids[best->first],ids[best->second]);\n \
    \       else if(zero)std::swap(ids[k-1],ids[*zero]);\n        else std::reverse(ids.begin(),ids.end());\n\
    \    }\n    ids.resize(k);return ids;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/DistinctUnitPortions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctUnitPortions.hpp.html\n\
    #line 8 \"daily/algorithm/DistinctUnitPortions.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::pair<std::uint64_t,std::uint64_t>> distinct_unit_portions(std::uint64_t\
    \ total,std::uint64_t unit){\n    if(!unit)throw std::invalid_argument(\"zero\
    \ unit\");\n    if(total%unit)return std::nullopt;\n    using U=std::uint64_t;const\
    \ U units=total/unit;\n    // sqrt(2*(2^64-1)) < 2^33.\n    U lo=0,hi=std::min<U>(units,U(1)<<33);\n\
    \    auto factors=[](U k){return k%2?std::pair{k,k/2+1}:std::pair{k/2,k+1};};\n\
    \    while(lo<hi){U m=lo+(hi-lo+1)/2;auto [a,b]=factors(m);if(a<=units/b)lo=m;else\
    \ hi=m-1;}\n    if(!lo)return std::pair<U,U>{0,0};\n    auto [a,b]=factors(lo-1);return\
    \ std::pair<U,U>{lo,(units-a*b)*unit};\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/MajoritySafeEvacuation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MajoritySafeEvacuation.hpp.html\n\
    #line 12 \"daily/algorithm/MajoritySafeEvacuation.hpp\"\n\nnamespace eez::daily\
    \ {\nusing EvacuationStep=std::pair<std::size_t,std::optional<std::size_t>>;\n\
    inline std::optional<std::vector<EvacuationStep>> majority_safe_evacuation(std::span<const\
    \ std::uint32_t> counts){\n    using U=std::uint64_t;using Node=std::pair<std::uint32_t,std::size_t>;\n\
    \    std::vector<Node> initial;U left=0;\n    for(std::size_t i=0;i<counts.size();++i)if(counts[i]){\n\
    \        if(counts[i]>std::numeric_limits<U>::max()-left)throw std::overflow_error(\"\
    evacuees\");\n        left+=counts[i];initial.emplace_back(counts[i],i);\n   \
    \ }\n    std::priority_queue<Node> q(std::less<Node>{},std::move(initial));std::vector<EvacuationStep>\
    \ plan;\n    auto take=[&](){auto [cnt,id]=q.top();q.pop();if(--cnt)q.emplace(cnt,id);--left;return\
    \ id;};\n    auto bad=[&](){return !q.empty() && q.top().first>left/2;};\n   \
    \ while(left){EvacuationStep s{take(),std::nullopt};if(bad())s.second=take();if(bad())return\
    \ std::nullopt;plan.push_back(s);}\n    return plan;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/PortionedPackageKits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PortionedPackageKits.hpp.html\n\
    #line 10 \"daily/algorithm/PortionedPackageKits.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::size_t portion_kits(std::span<const std::uint32_t> recipe,const\
    \ std::vector<std::vector<std::uint32_t>>& packages){\n    if(recipe.empty()||recipe.size()!=packages.size())throw\
    \ std::invalid_argument(\"ingredients\");\n    using U=std::uint64_t;using I=std::pair<U,U>;\n\
    \    std::vector<std::vector<I>> lists(recipe.size());std::vector<std::size_t>\
    \ pos(recipe.size());\n    for(std::size_t i=0;i<recipe.size();++i){\n       \
    \ const U r=recipe[i];if(!r)throw std::invalid_argument(\"empty portion\");\n\
    \        for(U v:packages[i]){\n            U lo=std::max<U>(1,(10*v+11*r-1)/(11*r)),hi=10*v/(9*r);if(lo<=hi)lists[i].emplace_back(lo,hi);\n\
    \        }\n        std::sort(lists[i].begin(),lists[i].end());\n    }\n    std::size_t\
    \ answer=0;\n    for(;;){\n        U bound=1;\n        for(std::size_t i=0;i<lists.size();++i){if(pos[i]==lists[i].size())return\
    \ answer;bound=std::max(bound,lists[i][pos[i]].first);}\n        bool discarded=false;\n\
    \        for(std::size_t i=0;i<lists.size();++i)if(lists[i][pos[i]].second<bound){++pos[i];discarded=true;}\n\
    \        if(!discarded){for(auto& j:pos)++j;++answer;}\n    }\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/LargestStickPolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestStickPolygon.hpp.html\n\
    #line 10 \"daily/algorithm/LargestStickPolygon.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> max_polygon_perimeter(std::span<const std::uint32_t>\
    \ sticks){\n    std::vector<std::uint32_t> a(sticks.begin(),sticks.end());std::sort(a.begin(),a.end());\n\
    \    std::uint64_t sum=0;for(auto v:a){if(!v)throw std::invalid_argument(\"zero\
    \ side\");if(v>std::numeric_limits<std::uint64_t>::max()-sum)throw std::overflow_error(\"\
    perimeter\");sum+=v;}\n    while(a.size()>=3){if(a.back()<sum-a.back())return\
    \ sum;sum-=a.back();a.pop_back();}\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/CoordinateMaximumSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateMaximumSelection.hpp.html\n\
    #line 10 \"daily/algorithm/CoordinateMaximumSelection.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::size_t>> coordinate_maximum_selection(const\
    \ std::vector<std::vector<std::int32_t>>& candidates,std::span<const std::int32_t>\
    \ target){\n    std::vector<std::size_t> out;std::vector<bool> done(target.size());std::size_t\
    \ missing=done.size();\n    for(std::size_t i=0;i<candidates.size();++i){\n  \
    \      const auto& v=candidates[i];if(v.size()!=target.size())throw std::invalid_argument(\"\
    coordinate dimension\");\n        bool ok=true;for(std::size_t j=0;j<v.size();++j)if(v[j]>target[j])ok=false;\n\
    \        if(!ok)continue;\n        bool used=false;for(std::size_t j=0;j<v.size();++j)if(!done[j]\
    \ && v[j]==target[j]){done[j]=true;--missing;used=true;}\n        if(used || (target.empty()\
    \ && out.empty()))out.push_back(i);\n    }\n    if(missing||out.empty())return\
    \ std::nullopt;\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedDualDiscounts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualDiscounts.hpp.html\n\
    #line 10 \"daily/algorithm/OrderedDualDiscounts.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t two_discount_minimum(std::span<const std::uint32_t>\
    \ prices,std::uint32_t k,std::size_t a,std::size_t b){\n    using U=std::uint64_t;constexpr\
    \ U inf=std::numeric_limits<U>::max();U sum=0;\n    for(U x:prices){if(x>=inf-sum)throw\
    \ std::overflow_error(\"sum\");sum+=x;}\n    a=std::min(a,prices.size());b=std::min(b,prices.size());\n\
    \    if(a==std::numeric_limits<std::size_t>::max()||b==std::numeric_limits<std::size_t>::max()||(a+1)>std::vector<U>().max_size()/(b+1))throw\
    \ std::length_error(\"discount states\");\n    const auto stride=b+1;std::vector<U>\
    \ dp((a+1)*stride,inf),next(dp);dp[0]=0;\n    for(U x:prices){\n        U half=(x+1)/2;\n\
    \        std::fill(next.begin(),next.end(),inf);\n        for(std::size_t i=0;i<=a;++i)for(std::size_t\
    \ j=0;j<=b;++j){\n            auto p=i*stride+j;const auto v=dp[p];if(v==inf)continue;\n\
    \            auto relax=[&](auto q,U w){next[q]=std::min(next[q],v+w);};\n   \
    \         relax(p,x);if(i<a)relax(p+stride,half);if(j<b && x>=k)relax(p+1,x-k);\n\
    \            if(i<a && j<b && x>=k){auto best=(x-k+1)/2;if(half>=k)best=std::min(best,half-k);relax(p+stride+1,best);}\n\
    \        }\n        dp.swap(next);\n    }\n    return *std::min_element(dp.begin(),dp.end());\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WidelySpacedSelection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WidelySpacedSelection.hpp.html\n\
    #line 11 \"daily/algorithm/WidelySpacedSelection.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint32_t,std::vector<std::size_t>> widely_spaced_selection(std::span<const\
    \ std::int32_t> coords,std::size_t k){\n    if(k<2||k>coords.size())throw std::invalid_argument(\"\
    selection size\");\n    std::vector<std::size_t> ids(coords.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return coords[i]<coords[j];});\n\
    \    auto fill=[&](std::uint64_t d,std::vector<std::size_t>* path){\n        std::int64_t\
    \ last=coords[ids[0]];std::size_t used=1;if(path)path->push_back(ids[0]);\n  \
    \      for(std::size_t i=1;i<ids.size() && used<k;++i)if(std::uint64_t(std::int64_t(coords[ids[i]])-last)>=d){\n\
    \            last=coords[ids[i]];++used;if(path)path->push_back(ids[i]);}\n  \
    \      return used==k;\n    };\n    std::uint64_t lo=0,hi=std::int64_t(coords[ids.back()])-coords[ids.front()];\n\
    \    while(lo<hi){auto mid=(lo+hi+1)/2;if(fill(mid,nullptr))lo=mid;else hi=mid-1;}\n\
    \    std::vector<std::size_t> out;fill(lo,&out);return {std::uint32_t(lo),std::move(out)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LossyLiquidLeveling.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LossyLiquidLeveling.hpp.html\n\
    #line 12 \"daily/algorithm/LossyLiquidLeveling.hpp\"\n\nnamespace eez::daily {\n\
    inline std::pair<std::uint64_t,std::uint64_t> max_equal_liquid(std::span<const\
    \ std::uint32_t> volumes,std::uint32_t retained_percent){\n    using U=std::uint64_t;constexpr\
    \ U lim=std::numeric_limits<U>::max()/100;\n    if(volumes.empty()||retained_percent>100)throw\
    \ std::invalid_argument(\"liquid inputs\");\n    if(!retained_percent)return {*std::min_element(volumes.begin(),volumes.end()),1};\n\
    \    if(volumes.size()>lim)throw std::length_error(\"container count\");\n   \
    \ U sum=0;for(auto v:volumes){if(v>lim-sum)throw std::overflow_error(\"liquid\
    \ total\");sum+=v;}\n    std::vector<std::uint32_t> a(volumes.begin(),volumes.end());std::sort(a.begin(),a.end());U\
    \ low=0;\n    for(std::size_t i=0;;++i){\n        U num=100*low+retained_percent*(sum-low),den=100*U(i)+U(retained_percent)*(a.size()-i),q=num/den,r=num%den;\n\
    \        if((i==0 || a[i-1]<=q) && (i==a.size() || q<a[i] || (q==a[i] && !r))){U\
    \ g=std::gcd(num,den);return {num/g,den/g};}\n        low+=a[i];\n    }\n}\n}\
    \ // namespace eez::daily\n#line 16 \"tests/multiset_expansion_03.cpp\"\n#include\
    \ <bit>\n#include <cassert>\n#line 19 \"tests/multiset_expansion_03.cpp\"\n#include\
    \ <iostream>\n#line 23 \"tests/multiset_expansion_03.cpp\"\n#include <random>\n\
    #include <set>\n#line 26 \"tests/multiset_expansion_03.cpp\"\nusing namespace\
    \ eez::daily;\nusing U=std::uint32_t;using L=std::uint64_t;using V=std::vector<U>;using\
    \ I=std::int32_t;\nint main(){\n    std::mt19937 g(31427);int checks=0;\n    auto\
    \ check=[&](bool c){assert(c);++checks;};\n    for(int rep=0;rep<550;++rep){\n\
    \        unsigned n=1+g()%7,m=1+g()%6,k=g()%(n+1);\n        V a(n),w(m);for(auto&v:a)v=g()%10;for(auto&v:w)v=g()%10;\n\
    \        unsigned p=g()%4,boost=g()%6;\n        auto assign=[&](auto& rec,unsigned\
    \ i,unsigned mask,unsigned left)->unsigned{\n            if(i==m)return 0;\n \
    \           unsigned best=rec(rec,i+1,mask,left);\n            for(unsigned j=0;j<n;++j)if(!(mask>>j&1)){\n\
    \                unsigned extra=w[i]<a[j];\n                if(extra<=left &&\
    \ a[j]<=w[i]+(extra?boost:0))best=std::max(best,1+rec(rec,i+1,mask|(1u<<j),left-extra));\n\
    \            }\n            return best;\n        };\n        check(max_boosted_jobs(a,w,p,boost)==assign(assign,0,0,p));\n\
    \        std::vector<std::vector<I>> bags(1+g()%4);\n        for(auto& b:bags){b.resize(1+g()%4);for(auto&v:b)v=I(g()%11)-5;}\n\
    \        auto best_range=std::pair<int,int>{999,999};\n        auto choose=[&](auto&\
    \ rec,unsigned i,int low,int high)->void{\n            if(i==bags.size()){best_range=std::min(best_range,std::pair{high-low,low});return;}\n\
    \            for(auto v:bags[i])rec(rec,i+1,std::min(low,int(v)),std::max(high,int(v)));\n\
    \        };choose(choose,0,99,-99);auto range=representative_range(bags);check(bool(range));\n\
    \        check(best_range==std::pair{int(range->high-range->low),int(range->low)});\n\
    \        for(unsigned i=0;i<bags.size();++i)check(range->low<=bags[i][range->index[i]]\
    \ && bags[i][range->index[i]]<=range->high);\n        std::vector<std::pair<L,L>>\
    \ projects(n);for(auto& [gate,gain]:projects){gate=g()%10;gain=g()%7;}\n     \
    \   L init=g()%6;auto recproj=[&](auto&rec,unsigned mask,L c)->L{\n          \
    \  L best=c;if(unsigned(std::popcount(mask))==k)return c;\n            for(unsigned\
    \ j=0;j<n;++j)if(!(mask>>j&1)&&projects[j].first<=c)best=std::max(best,rec(rec,mask|(1u<<j),c+projects[j].second));\n\
    \            return best;\n        };\n        auto proj=select_funded_projects(projects,init,k);check(proj.capital==recproj(recproj,0,init));L\
    \ cp=init;std::set<std::size_t> seen;\n        for(auto j:proj.order){check(seen.insert(j).second\
    \ && projects[j].first<=cp);cp+=projects[j].second;}\n        check(cp==proj.capital\
    \ && proj.order.size()<=k);\n        std::vector<std::pair<U,U>> costs(n);for(auto&[x,y]:costs){x=g()%21;y=g()%21;}\n\
    \        auto site=first_site_assignment(costs,k);unsigned best=~0u;unsigned smask=0;for(auto\
    \ i:site)smask|=1u<<i;\n        auto score=[&](unsigned mask){unsigned s=0;for(unsigned\
    \ j=0;j<n;++j)s+=(mask>>j&1)?costs[j].first:costs[j].second;return s;};\n    \
    \    for(unsigned mask=0;mask<(1u<<n);++mask)if(unsigned(std::popcount(mask))==k)best=std::min(best,score(mask));\n\
    \        check(score(smask)==best && unsigned(std::popcount(smask))==k);\n   \
    \     unsigned split=g()%8;std::vector<unsigned> dp(1u<<n);for(unsigned mask=1;mask<dp.size();++mask){\n\
    \            if(std::has_single_bit(mask)){dp[mask]=a[std::countr_zero(mask)];continue;}\n\
    \            dp[mask]=~0u;for(unsigned t=(mask-1)&mask;t;t=(t-1)&mask)dp[mask]=std::min(dp[mask],split+std::max(dp[t],dp[mask^t]));\n\
    \        }\n        check(split_worker_finish(a,split)==dp.back());\n        std::vector<I>\
    \ signed_a(n);for(auto& v:signed_a)v=I(g()%13)-6;\n        auto product=[&](unsigned\
    \ mask){std::int64_t s=1;for(unsigned i=0;i<n;++i)if(mask>>i&1)s*=signed_a[i];return\
    \ s;};\n        auto ids=max_product_indices(signed_a,k);unsigned mask=0;for(auto\
    \ i:ids)mask|=1u<<i;\n        auto value=std::numeric_limits<std::int64_t>::min();for(unsigned\
    \ t=0;t<(1u<<n);++t)if(unsigned(std::popcount(t))==k)value=std::max(value,product(t));\n\
    \        check(unsigned(std::popcount(mask))==k && value==product(mask));\n  \
    \      V positive=a;for(auto&v:positive)++v;\n        std::optional<L> polygon;\n\
    \        for(unsigned t=0;t<(1u<<n);++t)if(std::popcount(t)>=3){unsigned largest=0,sum=0;for(unsigned\
    \ i=0;i<n;++i)if(t>>i&1){largest=std::max(largest,positive[i]);sum+=positive[i];}if(2*largest<sum\
    \ && (!polygon||*polygon<sum))polygon=sum;}\n        check(polygon==max_polygon_perimeter(positive));\n\
    \        unsigned d=g()%5;std::vector<I> target(d);for(auto&v:target)v=I(g()%4);\n\
    \        std::vector<std::vector<I>> vectors(n,std::vector<I>(d));for(auto& v:vectors)for(auto&x:v)x=I(g()%4);\n\
    \        auto join=[&](unsigned t){std::vector<I> z(d,-1);for(unsigned i=0;i<n;++i)if(t>>i&1)for(unsigned\
    \ j=0;j<d;++j)z[j]=std::max(z[j],vectors[i][j]);return z;};\n        bool joinable=false;for(unsigned\
    \ t=1;t<(1u<<n);++t)joinable|=(join(t)==target);\n        auto joined=coordinate_maximum_selection(vectors,target);check(bool(joined)==joinable);\n\
    \        if(joined){unsigned t=0;for(auto i:*joined)t|=1u<<i;check(t && join(t)==target);}\n\
    \        unsigned cap1=g()%4,cap2=g()%4,off=g()%7;\n        auto price=[&](auto&rec,unsigned\
    \ j,unsigned half,unsigned disc)->unsigned{\n            if(j==n)return 0;\n \
    \           unsigned x=a[j];unsigned best=x+rec(rec,j+1,half,disc);\n        \
    \    auto try_op=[&](auto& ops,unsigned v,bool h,bool s)->void{\n            \
    \    if(h||s)best=std::min(best,v+rec(rec,j+1,half-h,disc-s));\n             \
    \   if(half && !h)ops(ops,(v+1)/2,true,s);\n                if(disc && !s && v>=off)ops(ops,v-off,h,true);\n\
    \            };try_op(try_op,x,false,false);return best;\n        };\n       \
    \ check(two_discount_minimum(a,off,cap1,cap2)==price(price,0,cap1,cap2));\n  \
    \      if(n>=2){unsigned cnt=2+g()%(n-1),gap=0;\n            auto spacing=[&](unsigned\
    \ mask){int dmin=999;for(unsigned i=0;i<n;++i)for(unsigned j=0;j<i;++j)if((mask>>i&1)&&(mask>>j&1))dmin=std::min(dmin,std::abs(signed_a[i]-signed_a[j]));return\
    \ unsigned(dmin);};\n            for(unsigned t=0;t<(1u<<n);++t)if(unsigned(std::popcount(t))==cnt)gap=std::max(gap,spacing(t));\n\
    \            auto [actual,selected]=widely_spaced_selection(signed_a,cnt);unsigned\
    \ t=0;for(auto j:selected)t|=1u<<j;\n            check(actual==gap && unsigned(std::popcount(t))==cnt\
    \ && spacing(t)==gap);\n        }\n        auto retained=g()%101;auto [num,den]=max_equal_liquid(a,retained);L\
    \ def=0,sur=0;\n        for(auto v:a){if(v*den>=num)sur+=v*den-num;else def+=num-v*den;}\n\
    \        check(den>0 && std::gcd(num,den)==1 && def*100==sur*retained);\n    \
    \    if(!retained)check(num==*std::min_element(a.begin(),a.end()) && den==1);\n\
    \    }\n    for(U unit=1;unit<=6;++unit)for(U total=0;total<=120;++total){\n \
    \       // Independent 0/1 exact knapsack over every distinct allowed portion.\n\
    \        std::vector<int> dp(total+1,-10000);dp[0]=0;\n        for(U x=unit;x<=total;x+=unit)for(int\
    \ s=int(total);s>=int(x);--s)dp[s]=std::max(dp[s],1+dp[s-x]);\n        auto plan=distinct_unit_portions(total,unit);check(bool(plan)==(dp[total]>=0));\n\
    \        if(plan){auto [count,last]=*plan;L sum=last;for(U j=1;j<count;++j)sum+=unit*j;check(count==U(dp[total])\
    \ && sum==total && (count==0||last>(count-1)*unit));}\n    }\n    for(unsigned\
    \ i=0;i<6;++i)for(unsigned j=0;j<6;++j)for(unsigned k=0;k<6;++k){\n        V v{i,j,k};auto\
    \ ok=[](const V& x){return 2*(*std::max_element(x.begin(),x.end()))<=std::accumulate(x.begin(),x.end(),0u);};\n\
    \        std::set<V> seen;auto search=[&](auto&rec,V state)->bool{\n         \
    \   if(state==V(3,0))return true;\n            if(!seen.insert(state).second)return\
    \ false;\n            for(unsigned s=0;s<3;++s)if(state[s]){--state[s];\n    \
    \            if(ok(state)&&rec(rec,state))return true;\n                for(unsigned\
    \ t=s;t<3;++t)if(state[t]){--state[t];if(ok(state)&&rec(rec,state))return true;++state[t];}\n\
    \                ++state[s];\n            }\n            return false;\n     \
    \   };\n        auto plan=majority_safe_evacuation(v);check(bool(plan)==search(search,v));if(plan){for(auto\
    \ [a,b]:*plan){check(v[a]-->0);if(b)check(v[*b]-->0);check(ok(v));}check(v==V(3,0));}\n\
    \    }\n    for(unsigned rep=0;rep<550;++rep){\n        unsigned n=1+g()%3,m=1+g()%3;V\
    \ r(n);std::vector<V> packs(n,V(m));for(unsigned i=0;i<n;++i){r[i]=1+g()%8;for(auto&\
    \ v:packs[i])v=1+g()%60;}\n        // Enumerate serving counts directly, then\
    \ all compatible tuples, then disjoint pack covers.\n        std::set<unsigned>\
    \ candidates;\n        for(U s=1;s<=70;++s){auto take=[&](auto&rec,unsigned i,unsigned\
    \ mask)->void{if(i==n){candidates.insert(mask);return;}for(unsigned j=0;j<m;++j)if(9*s*r[i]<=10*packs[i][j]\
    \ && 10*packs[i][j]<=11*s*r[i])rec(rec,i+1,mask|(1u<<(i*m+j)));};take(take,0,0);}\n\
    \        std::vector<unsigned> dp(1u<<(n*m));for(auto t:candidates)for(int s=int(dp.size())-1;s>=0;--s)if(!(unsigned(s)&t))dp[unsigned(s)|t]=std::max(dp[unsigned(s)|t],dp[s]+1);\n\
    \        check(portion_kits(r,packs)==*std::max_element(dp.begin(),dp.end()));\n\
    \    }\n    auto full=std::numeric_limits<L>::max();auto z=distinct_unit_portions(full,1);check(z\
    \ && z->first==6074000999ULL);\n    std::vector<I> ext{std::numeric_limits<I>::min(),std::numeric_limits<I>::max()};check(widely_spaced_selection(ext,2).first==std::numeric_limits<U>::max());\n\
    \    std::vector<I> neg{std::numeric_limits<I>::min(),-1,0};auto xp=max_product_indices(neg,2);check(xp.size()==2\
    \ && std::int64_t(neg[xp[0]])*neg[xp[1]]==2147483648LL);\n    V extreme{0,std::numeric_limits<U>::max()};auto\
    \ [num,den]=max_equal_liquid(extreme,100);check(num==std::numeric_limits<U>::max()\
    \ && den==2);\n    std::cout<<checks<<\" independent checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BoostedWorkerMatches.hpp\"\n#include \"daily/algorithm/RepresentativeValueRange.hpp\"\
    \n#include \"daily/algorithm/FundedProjectSelection.hpp\"\n#include \"daily/algorithm/TwoLocationQuotaAssignment.hpp\"\
    \n#include \"daily/algorithm/SplittingWorkerBlocks.hpp\"\n#include \"daily/algorithm/SignedProductSelection.hpp\"\
    \n#include \"daily/algorithm/DistinctUnitPortions.hpp\"\n#include \"daily/algorithm/MajoritySafeEvacuation.hpp\"\
    \n#include \"daily/algorithm/PortionedPackageKits.hpp\"\n#include \"daily/algorithm/LargestStickPolygon.hpp\"\
    \n#include \"daily/algorithm/CoordinateMaximumSelection.hpp\"\n#include \"daily/algorithm/OrderedDualDiscounts.hpp\"\
    \n#include \"daily/algorithm/WidelySpacedSelection.hpp\"\n#include \"daily/algorithm/LossyLiquidLeveling.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n\
    #include <iostream>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <random>\n#include <set>\n#include <vector>\nusing namespace eez::daily;\n\
    using U=std::uint32_t;using L=std::uint64_t;using V=std::vector<U>;using I=std::int32_t;\n\
    int main(){\n    std::mt19937 g(31427);int checks=0;\n    auto check=[&](bool\
    \ c){assert(c);++checks;};\n    for(int rep=0;rep<550;++rep){\n        unsigned\
    \ n=1+g()%7,m=1+g()%6,k=g()%(n+1);\n        V a(n),w(m);for(auto&v:a)v=g()%10;for(auto&v:w)v=g()%10;\n\
    \        unsigned p=g()%4,boost=g()%6;\n        auto assign=[&](auto& rec,unsigned\
    \ i,unsigned mask,unsigned left)->unsigned{\n            if(i==m)return 0;\n \
    \           unsigned best=rec(rec,i+1,mask,left);\n            for(unsigned j=0;j<n;++j)if(!(mask>>j&1)){\n\
    \                unsigned extra=w[i]<a[j];\n                if(extra<=left &&\
    \ a[j]<=w[i]+(extra?boost:0))best=std::max(best,1+rec(rec,i+1,mask|(1u<<j),left-extra));\n\
    \            }\n            return best;\n        };\n        check(max_boosted_jobs(a,w,p,boost)==assign(assign,0,0,p));\n\
    \        std::vector<std::vector<I>> bags(1+g()%4);\n        for(auto& b:bags){b.resize(1+g()%4);for(auto&v:b)v=I(g()%11)-5;}\n\
    \        auto best_range=std::pair<int,int>{999,999};\n        auto choose=[&](auto&\
    \ rec,unsigned i,int low,int high)->void{\n            if(i==bags.size()){best_range=std::min(best_range,std::pair{high-low,low});return;}\n\
    \            for(auto v:bags[i])rec(rec,i+1,std::min(low,int(v)),std::max(high,int(v)));\n\
    \        };choose(choose,0,99,-99);auto range=representative_range(bags);check(bool(range));\n\
    \        check(best_range==std::pair{int(range->high-range->low),int(range->low)});\n\
    \        for(unsigned i=0;i<bags.size();++i)check(range->low<=bags[i][range->index[i]]\
    \ && bags[i][range->index[i]]<=range->high);\n        std::vector<std::pair<L,L>>\
    \ projects(n);for(auto& [gate,gain]:projects){gate=g()%10;gain=g()%7;}\n     \
    \   L init=g()%6;auto recproj=[&](auto&rec,unsigned mask,L c)->L{\n          \
    \  L best=c;if(unsigned(std::popcount(mask))==k)return c;\n            for(unsigned\
    \ j=0;j<n;++j)if(!(mask>>j&1)&&projects[j].first<=c)best=std::max(best,rec(rec,mask|(1u<<j),c+projects[j].second));\n\
    \            return best;\n        };\n        auto proj=select_funded_projects(projects,init,k);check(proj.capital==recproj(recproj,0,init));L\
    \ cp=init;std::set<std::size_t> seen;\n        for(auto j:proj.order){check(seen.insert(j).second\
    \ && projects[j].first<=cp);cp+=projects[j].second;}\n        check(cp==proj.capital\
    \ && proj.order.size()<=k);\n        std::vector<std::pair<U,U>> costs(n);for(auto&[x,y]:costs){x=g()%21;y=g()%21;}\n\
    \        auto site=first_site_assignment(costs,k);unsigned best=~0u;unsigned smask=0;for(auto\
    \ i:site)smask|=1u<<i;\n        auto score=[&](unsigned mask){unsigned s=0;for(unsigned\
    \ j=0;j<n;++j)s+=(mask>>j&1)?costs[j].first:costs[j].second;return s;};\n    \
    \    for(unsigned mask=0;mask<(1u<<n);++mask)if(unsigned(std::popcount(mask))==k)best=std::min(best,score(mask));\n\
    \        check(score(smask)==best && unsigned(std::popcount(smask))==k);\n   \
    \     unsigned split=g()%8;std::vector<unsigned> dp(1u<<n);for(unsigned mask=1;mask<dp.size();++mask){\n\
    \            if(std::has_single_bit(mask)){dp[mask]=a[std::countr_zero(mask)];continue;}\n\
    \            dp[mask]=~0u;for(unsigned t=(mask-1)&mask;t;t=(t-1)&mask)dp[mask]=std::min(dp[mask],split+std::max(dp[t],dp[mask^t]));\n\
    \        }\n        check(split_worker_finish(a,split)==dp.back());\n        std::vector<I>\
    \ signed_a(n);for(auto& v:signed_a)v=I(g()%13)-6;\n        auto product=[&](unsigned\
    \ mask){std::int64_t s=1;for(unsigned i=0;i<n;++i)if(mask>>i&1)s*=signed_a[i];return\
    \ s;};\n        auto ids=max_product_indices(signed_a,k);unsigned mask=0;for(auto\
    \ i:ids)mask|=1u<<i;\n        auto value=std::numeric_limits<std::int64_t>::min();for(unsigned\
    \ t=0;t<(1u<<n);++t)if(unsigned(std::popcount(t))==k)value=std::max(value,product(t));\n\
    \        check(unsigned(std::popcount(mask))==k && value==product(mask));\n  \
    \      V positive=a;for(auto&v:positive)++v;\n        std::optional<L> polygon;\n\
    \        for(unsigned t=0;t<(1u<<n);++t)if(std::popcount(t)>=3){unsigned largest=0,sum=0;for(unsigned\
    \ i=0;i<n;++i)if(t>>i&1){largest=std::max(largest,positive[i]);sum+=positive[i];}if(2*largest<sum\
    \ && (!polygon||*polygon<sum))polygon=sum;}\n        check(polygon==max_polygon_perimeter(positive));\n\
    \        unsigned d=g()%5;std::vector<I> target(d);for(auto&v:target)v=I(g()%4);\n\
    \        std::vector<std::vector<I>> vectors(n,std::vector<I>(d));for(auto& v:vectors)for(auto&x:v)x=I(g()%4);\n\
    \        auto join=[&](unsigned t){std::vector<I> z(d,-1);for(unsigned i=0;i<n;++i)if(t>>i&1)for(unsigned\
    \ j=0;j<d;++j)z[j]=std::max(z[j],vectors[i][j]);return z;};\n        bool joinable=false;for(unsigned\
    \ t=1;t<(1u<<n);++t)joinable|=(join(t)==target);\n        auto joined=coordinate_maximum_selection(vectors,target);check(bool(joined)==joinable);\n\
    \        if(joined){unsigned t=0;for(auto i:*joined)t|=1u<<i;check(t && join(t)==target);}\n\
    \        unsigned cap1=g()%4,cap2=g()%4,off=g()%7;\n        auto price=[&](auto&rec,unsigned\
    \ j,unsigned half,unsigned disc)->unsigned{\n            if(j==n)return 0;\n \
    \           unsigned x=a[j];unsigned best=x+rec(rec,j+1,half,disc);\n        \
    \    auto try_op=[&](auto& ops,unsigned v,bool h,bool s)->void{\n            \
    \    if(h||s)best=std::min(best,v+rec(rec,j+1,half-h,disc-s));\n             \
    \   if(half && !h)ops(ops,(v+1)/2,true,s);\n                if(disc && !s && v>=off)ops(ops,v-off,h,true);\n\
    \            };try_op(try_op,x,false,false);return best;\n        };\n       \
    \ check(two_discount_minimum(a,off,cap1,cap2)==price(price,0,cap1,cap2));\n  \
    \      if(n>=2){unsigned cnt=2+g()%(n-1),gap=0;\n            auto spacing=[&](unsigned\
    \ mask){int dmin=999;for(unsigned i=0;i<n;++i)for(unsigned j=0;j<i;++j)if((mask>>i&1)&&(mask>>j&1))dmin=std::min(dmin,std::abs(signed_a[i]-signed_a[j]));return\
    \ unsigned(dmin);};\n            for(unsigned t=0;t<(1u<<n);++t)if(unsigned(std::popcount(t))==cnt)gap=std::max(gap,spacing(t));\n\
    \            auto [actual,selected]=widely_spaced_selection(signed_a,cnt);unsigned\
    \ t=0;for(auto j:selected)t|=1u<<j;\n            check(actual==gap && unsigned(std::popcount(t))==cnt\
    \ && spacing(t)==gap);\n        }\n        auto retained=g()%101;auto [num,den]=max_equal_liquid(a,retained);L\
    \ def=0,sur=0;\n        for(auto v:a){if(v*den>=num)sur+=v*den-num;else def+=num-v*den;}\n\
    \        check(den>0 && std::gcd(num,den)==1 && def*100==sur*retained);\n    \
    \    if(!retained)check(num==*std::min_element(a.begin(),a.end()) && den==1);\n\
    \    }\n    for(U unit=1;unit<=6;++unit)for(U total=0;total<=120;++total){\n \
    \       // Independent 0/1 exact knapsack over every distinct allowed portion.\n\
    \        std::vector<int> dp(total+1,-10000);dp[0]=0;\n        for(U x=unit;x<=total;x+=unit)for(int\
    \ s=int(total);s>=int(x);--s)dp[s]=std::max(dp[s],1+dp[s-x]);\n        auto plan=distinct_unit_portions(total,unit);check(bool(plan)==(dp[total]>=0));\n\
    \        if(plan){auto [count,last]=*plan;L sum=last;for(U j=1;j<count;++j)sum+=unit*j;check(count==U(dp[total])\
    \ && sum==total && (count==0||last>(count-1)*unit));}\n    }\n    for(unsigned\
    \ i=0;i<6;++i)for(unsigned j=0;j<6;++j)for(unsigned k=0;k<6;++k){\n        V v{i,j,k};auto\
    \ ok=[](const V& x){return 2*(*std::max_element(x.begin(),x.end()))<=std::accumulate(x.begin(),x.end(),0u);};\n\
    \        std::set<V> seen;auto search=[&](auto&rec,V state)->bool{\n         \
    \   if(state==V(3,0))return true;\n            if(!seen.insert(state).second)return\
    \ false;\n            for(unsigned s=0;s<3;++s)if(state[s]){--state[s];\n    \
    \            if(ok(state)&&rec(rec,state))return true;\n                for(unsigned\
    \ t=s;t<3;++t)if(state[t]){--state[t];if(ok(state)&&rec(rec,state))return true;++state[t];}\n\
    \                ++state[s];\n            }\n            return false;\n     \
    \   };\n        auto plan=majority_safe_evacuation(v);check(bool(plan)==search(search,v));if(plan){for(auto\
    \ [a,b]:*plan){check(v[a]-->0);if(b)check(v[*b]-->0);check(ok(v));}check(v==V(3,0));}\n\
    \    }\n    for(unsigned rep=0;rep<550;++rep){\n        unsigned n=1+g()%3,m=1+g()%3;V\
    \ r(n);std::vector<V> packs(n,V(m));for(unsigned i=0;i<n;++i){r[i]=1+g()%8;for(auto&\
    \ v:packs[i])v=1+g()%60;}\n        // Enumerate serving counts directly, then\
    \ all compatible tuples, then disjoint pack covers.\n        std::set<unsigned>\
    \ candidates;\n        for(U s=1;s<=70;++s){auto take=[&](auto&rec,unsigned i,unsigned\
    \ mask)->void{if(i==n){candidates.insert(mask);return;}for(unsigned j=0;j<m;++j)if(9*s*r[i]<=10*packs[i][j]\
    \ && 10*packs[i][j]<=11*s*r[i])rec(rec,i+1,mask|(1u<<(i*m+j)));};take(take,0,0);}\n\
    \        std::vector<unsigned> dp(1u<<(n*m));for(auto t:candidates)for(int s=int(dp.size())-1;s>=0;--s)if(!(unsigned(s)&t))dp[unsigned(s)|t]=std::max(dp[unsigned(s)|t],dp[s]+1);\n\
    \        check(portion_kits(r,packs)==*std::max_element(dp.begin(),dp.end()));\n\
    \    }\n    auto full=std::numeric_limits<L>::max();auto z=distinct_unit_portions(full,1);check(z\
    \ && z->first==6074000999ULL);\n    std::vector<I> ext{std::numeric_limits<I>::min(),std::numeric_limits<I>::max()};check(widely_spaced_selection(ext,2).first==std::numeric_limits<U>::max());\n\
    \    std::vector<I> neg{std::numeric_limits<I>::min(),-1,0};auto xp=max_product_indices(neg,2);check(xp.size()==2\
    \ && std::int64_t(neg[xp[0]])*neg[xp[1]]==2147483648LL);\n    V extreme{0,std::numeric_limits<U>::max()};auto\
    \ [num,den]=max_equal_liquid(extreme,100);check(num==std::numeric_limits<U>::max()\
    \ && den==2);\n    std::cout<<checks<<\" independent checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BoostedWorkerMatches.hpp
  - daily/algorithm/RepresentativeValueRange.hpp
  - daily/algorithm/FundedProjectSelection.hpp
  - daily/algorithm/TwoLocationQuotaAssignment.hpp
  - daily/algorithm/SplittingWorkerBlocks.hpp
  - daily/algorithm/SignedProductSelection.hpp
  - daily/algorithm/DistinctUnitPortions.hpp
  - daily/algorithm/MajoritySafeEvacuation.hpp
  - daily/algorithm/PortionedPackageKits.hpp
  - daily/algorithm/LargestStickPolygon.hpp
  - daily/algorithm/CoordinateMaximumSelection.hpp
  - daily/algorithm/OrderedDualDiscounts.hpp
  - daily/algorithm/WidelySpacedSelection.hpp
  - daily/algorithm/LossyLiquidLeveling.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_03.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_03.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_03.cpp
- /library/tests/multiset_expansion_03.cpp.html
title: tests/multiset_expansion_03.cpp
---

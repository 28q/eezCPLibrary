---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdversarialCountdownRemovals.hpp
    title: "\u964D\u9806\u306E\u95BE\u5024\u4EE5\u4E0B\u306E\u524A\u9664\u3068\u6575\
      \u5BFE\u7684\u306A\u70B9\u52A0\u7B97\u306E\u6700\u5927\u53CD\u5FA9\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DecimalGrowthPopulation.hpp
    title: "\u6570\u5B57 0\u301C8 \u3092 +1\u30019 \u3092 1,0 \u306B\u7F6E\u63DB\u3059\
      \u308B\u53CD\u5FA9\u5F8C\u306E\u7DCF\u6841\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DisplayGiftOrCash.hpp
    title: "\u5404\u8981\u7D20\u306E\u6DFB\u5B57\u4E0A\u9650\u4ED8\u304D\u4E00\u5BFE\
      \u4E00\u5272\u5F53\u3068\u500B\u5225\u306E\u4EE3\u66FF\u8CBB\u7528\u306E\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ExactFixedSizeMixture.hpp
    title: "K \u8981\u7D20\u306E\u9078\u629E\u306B\u3088\u308B\u91CD\u307F\u4ED8\u304D\
      \u5E73\u5747\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/FirstRepeatFlowerValue.hpp
    title: "\u5404\u7A2E\u985E\u3067\u521D\u56DE\u3068\u4E8C\u56DE\u76EE\u4EE5\u964D\
      \u306E\u5229\u5F97\u304C\u7570\u306A\u308B K \u56DE\u9078\u629E"
  - icon: ':warning:'
    path: daily/algorithm/FirstSpecialPricePurchases.hpp
    title: "\u5404\u8981\u7D20\u306E\u521D\u56DE\u9078\u629E\u8CBB\u7528\u3068\u901A\
      \u5E38\u8CBB\u7528\u304C\u7570\u306A\u308B\u4E88\u7B97\u5185\u6700\u5927\u9078\
      \u629E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/HighRewardRestDays.hpp
    title: "\u95BE\u5024\u8D85\u904E\u30BF\u30B9\u30AF\u306E\u76F4\u5F8C\u306B d \u65E5\
      \u306E\u7A7A\u767D\u3092\u7F6E\u304F\u5831\u916C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LimitedGrowthMultipliers.hpp
    title: "\u73FE\u5728\u5024\u672A\u6E80\u306E\u8981\u7D20\u306E\u5438\u53CE\u3068\
      \u56DE\u6570\u5236\u9650\u4ED8\u304D\u500D\u5897\u306B\u3088\u308B\u6700\u5927\
      \u9078\u629E\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MajorityDominantRunner.hpp
    title: "\u5168\u30D9\u30AF\u30C8\u30EB\u306B\u6210\u5206\u306E\u904E\u534A\u6570\
      \u3067\u53B3\u5BC6\u306B\u5C0F\u3055\u3044\u30D9\u30AF\u30C8\u30EB\u3092\u63A2\
      \u3059"
  - icon: ':warning:'
    path: daily/algorithm/RewardQuestCooldown.hpp
    title: "\u76EE\u6A19\u5831\u916C\u3092\u9054\u6210\u3067\u304D\u308B\u6700\u9577\
      \u306E\u518D\u4F7F\u7528\u5F85\u3061\u65E5\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareRectangleStickStock.hpp
    title: "\u68D2\u3092\u8FFD\u52A0\u30FB\u56DE\u53CE\u3057\u306A\u304C\u3089\u6B63\
      \u65B9\u5F62\u3068\u9577\u65B9\u5F62\u3092\u540C\u6642\u306B\u4F5C\u308C\u308B\
      \u304B\u5224\u5B9A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrictWinningAssignments.hpp
    title: "\u5168\u6DFB\u5B57\u3067 A[p_i] > B_i \u3092\u6E80\u305F\u3059\u5168\u5358\
      \u5C04\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StrictWinningAssignments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictWinningAssignments.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::uint32_t strict_winning_assignments(std::span<const\
    \ std::int32_t> own,std::span<const std::int32_t> opponent,std::uint32_t mod=1000000007){\n\
    \    if(!mod)throw std::invalid_argument(\"positive modulus\");\n    if(own.size()!=opponent.size())return\
    \ 0;\n    if(own.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    deck size\");\n    std::vector<std::int32_t> a(own.begin(),own.end()),b(opponent.begin(),opponent.end());std::sort(a.rbegin(),a.rend());std::sort(b.rbegin(),b.rend());\n\
    \    std::uint64_t ways=1%mod;std::size_t strong=0;for(std::size_t used=0;used<b.size();++used){\n\
    \        while(strong<a.size() && a[strong]>b[used])++strong;\n        if(strong<=used)return\
    \ 0;\n        ways=ways*(strong-used)%mod;\n    }\n    return std::uint32_t(ways);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HighRewardRestDays.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HighRewardRestDays.hpp.html\n\
    #line 10 \"daily/algorithm/HighRewardRestDays.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint64_t max_rest_day_rewards(std::span<const std::uint32_t> rewards,std::uint32_t\
    \ days,std::uint32_t limit,std::uint32_t rest){\n    using U=std::uint64_t;if(rewards.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many rewards\");\n    std::vector<std::uint32_t> high,low;for(auto\
    \ v:rewards)(v>limit?high:low).push_back(v);std::sort(high.rbegin(),high.rend());std::sort(low.rbegin(),low.rend());\n\
    \    std::vector<U> prefix(low.size()+1);for(std::size_t i=0;i<low.size();++i)prefix[i+1]=prefix[i]+low[i];\n\
    \    U sum=0,best=prefix[std::min<std::size_t>(low.size(),days)];\n    for(U h=1;h<=high.size();++h){U\
    \ needed=h+(h-1)*rest;if(needed>days)break;sum+=high[h-1];best=std::max(best,sum+prefix[std::min<U>(low.size(),days-needed)]);}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FirstRepeatFlowerValue.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRepeatFlowerValue.hpp.html\n\
    #line 8 \"daily/algorithm/FirstRepeatFlowerValue.hpp\"\n#include <numeric>\n#include\
    \ <optional>\n#line 12 \"daily/algorithm/FirstRepeatFlowerValue.hpp\"\n#include\
    \ <utility>\n#line 14 \"daily/algorithm/FirstRepeatFlowerValue.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct FlowerMultibuy{std::uint64_t value;std::vector<std::uint32_t>\
    \ counts;};\ninline std::optional<FlowerMultibuy> best_flower_multibuy(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> types,std::uint32_t k){\n    using U=std::uint64_t;auto\
    \ n=types.size();if(n>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    flower types\");\n    FlowerMultibuy out{0,std::vector<std::uint32_t>(n)};if(!k)return\
    \ out;if(!n)return std::nullopt;\n    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return types[i].first>types[j].first;});\n    std::vector<std::uint32_t>\
    \ first(n);std::vector<U> sum(n+1);for(std::size_t i=0;i<n;++i){rank[ids[i]]=i;first[i]=types[ids[i]].first;sum[i+1]=sum[i]+first[i];}\n\
    \    std::size_t best=0,others=0;\n    for(std::size_t t=0;t<n;++t){auto [a,b]=types[t];auto\
    \ higher=std::size_t(std::lower_bound(first.begin(),first.end(),b,std::greater<>{})-first.begin());\n\
    \        auto take=std::min<std::size_t>(k-1,higher-(rank[t]<higher));U distinct=rank[t]<take?sum[take+1]-a:sum[take];\n\
    \        U value=distinct+a+U(k-1-take)*b;if(t==0||value>out.value){out.value=value;best=t;others=take;}}\n\
    \    out.counts[best]=k-std::uint32_t(others);for(auto i:ids)if(i!=best && others){out.counts[i]=1;--others;}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SquareRectangleStickStock.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRectangleStickStock.hpp.html\n\
    #line 5 \"daily/algorithm/SquareRectangleStickStock.hpp\"\n#include <map>\n#line\
    \ 7 \"daily/algorithm/SquareRectangleStickStock.hpp\"\n\nnamespace eez::daily\
    \ {\nclass ShapeStickStock{\n    using U=std::uint64_t;std::map<std::uint32_t,U>\
    \ counts_;U total_=0,pairs_=0,quads_=0;\npublic:\n    void add(std::uint32_t len,U\
    \ n=1){if(!len)throw std::invalid_argument(\"positive stick length\");if(!n)return;\n\
    \        if(n>std::numeric_limits<U>::max()-total_)throw std::overflow_error(\"\
    stick stock\");\n        auto& c=counts_[len];auto old=c;c+=n;total_+=n;pairs_+=c/2-old/2;quads_+=c/4-old/4;}\n\
    \    bool remove(std::uint32_t len,U n=1){if(!len)throw std::invalid_argument(\"\
    positive stick length\");if(!n)return true;\n        auto it=counts_.find(len);if(it==counts_.end()||it->second<n)return\
    \ false;\n        auto old=it->second,c=old-n;total_-=n;pairs_-=old/2-c/2;quads_-=old/4-c/4;if(c)it->second=c;else\
    \ counts_.erase(it);return true;}\n    bool can_make(U squares,U rectangles)const{return\
    \ squares<=quads_ && squares<=pairs_/2 && rectangles<=pairs_/2-squares;}\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/DisplayGiftOrCash.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisplayGiftOrCash.hpp.html\n\
    #line 12 \"daily/algorithm/DisplayGiftOrCash.hpp\"\n\nnamespace eez::daily {\n\
    struct GiftCashPlan{std::uint64_t cost;std::vector<std::optional<std::size_t>>\
    \ gift;};\ninline GiftCashPlan gift_or_cash(std::span<const std::uint32_t> prices,std::span<const\
    \ std::size_t> requests){\n    if(!std::is_sorted(prices.begin(),prices.end()))throw\
    \ std::invalid_argument(\"sorted gift prices required\");\n    for(auto k:requests)if(k>=prices.size())throw\
    \ std::out_of_range(\"gift index\");\n    std::vector<std::size_t> ids(requests.size());std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return requests[i]>requests[j];});\n    GiftCashPlan out{0,std::vector<std::optional<std::size_t>>(ids.size())};std::size_t\
    \ j=0;\n    for(auto i:ids){auto k=requests[i];auto cost=prices[k];if(j<=k &&\
    \ prices[j]<cost){cost=prices[j];out.gift[i]=j++;}\n        if(cost>std::numeric_limits<std::uint64_t>::max()-out.cost)throw\
    \ std::overflow_error(\"gift costs\");\n        out.cost+=cost;}\n    return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DecimalGrowthPopulation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DecimalGrowthPopulation.hpp.html\n\
    #line 8 \"daily/algorithm/DecimalGrowthPopulation.hpp\"\n\nnamespace eez::daily\
    \ {\nclass DecimalGrowthPopulation{\n    std::vector<std::uint32_t> f_;std::uint32_t\
    \ mod_;\npublic:\n    explicit DecimalGrowthPopulation(std::size_t max_steps,std::uint32_t\
    \ mod=1000000007):mod_(mod){\n        if(!mod)throw std::invalid_argument(\"positive\
    \ modulus\");\n        if(max_steps>f_.max_size()-10)throw std::length_error(\"\
    growth table\");\n        f_.assign(max_steps+10,1%mod);for(std::size_t t=10;t<f_.size();++t)f_[t]=std::uint32_t((std::uint64_t(f_[t-9])+f_[t-10])%mod);\n\
    \    }\n    std::uint32_t total(std::span<const std::uint8_t> digits,std::size_t\
    \ steps)const{\n        if(steps>f_.size()-10)throw std::out_of_range(\"generation\"\
    );\n        std::uint64_t count=0;for(auto d:digits){if(d>9)throw std::invalid_argument(\"\
    decimal digit\");count=(count+f_[steps+d])%mod_;}return std::uint32_t(count);\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MajorityDominantRunner.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDominantRunner.hpp.html\n\
    #line 8 \"daily/algorithm/MajorityDominantRunner.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::size_t> majority_dominant_runner(const std::vector<std::vector<std::int32_t>>&\
    \ rows){\n    if(rows.empty())return std::nullopt;\n    const auto d=rows.front().size();if(!d)throw\
    \ std::invalid_argument(\"no events\");\n    for(const auto& row:rows)if(row.size()!=d)throw\
    \ std::invalid_argument(\"ranking dimensions\");\n    auto beats=[&](auto i,auto\
    \ j){std::size_t votes=0;for(std::size_t t=0;t<d;++t)votes+=rows[i][t]<rows[j][t];return\
    \ votes>d/2;};\n    std::size_t candidate=0;for(std::size_t i=1;i<rows.size();++i)if(beats(i,candidate))candidate=i;\n\
    \    for(std::size_t i=0;i<rows.size();++i)if(i!=candidate && !beats(candidate,i))return\
    \ std::nullopt;\n    return candidate;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/AdversarialCountdownRemovals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCountdownRemovals.hpp.html\n\
    #line 5 \"daily/algorithm/AdversarialCountdownRemovals.hpp\"\n#include <set>\n\
    #line 7 \"daily/algorithm/AdversarialCountdownRemovals.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::size_t max_guaranteed_countdown(std::span<const std::uint32_t>\
    \ values){\n    auto fits=[&](std::size_t k){\n        std::multiset<std::uint32_t,std::less<>>\
    \ a(values.begin(),values.end());\n        for(auto t=k;t;--t){auto it=a.upper_bound(t);if(it==a.begin())return\
    \ false;a.erase(--it);if(!a.empty())a.erase(a.begin());}\n        return true;\n\
    \    };\n    std::size_t lo=0,hi=values.size();while(lo<hi){auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else\
    \ hi=m-1;}return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LimitedGrowthMultipliers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedGrowthMultipliers.hpp.html\n\
    #line 4 \"daily/algorithm/LimitedGrowthMultipliers.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/algorithm/LimitedGrowthMultipliers.hpp\"\n\nnamespace eez::daily {\n\
    inline std::size_t max_three_boost_absorptions(std::uint32_t initial,std::span<const\
    \ std::uint32_t> masses){\n    std::vector<std::uint32_t> a(masses.begin(),masses.end());std::sort(a.begin(),a.end());if(a.empty())return\
    \ 0;\n    using U=std::uint64_t;const U cap=U(a.back())+1;std::size_t best=0;\n\
    \    for(unsigned triple=0;triple<3;++triple){U strength=initial;std::size_t i=0;unsigned\
    \ used=0;\n        while(i<a.size()){if(strength>a[i]){strength=std::min(cap,strength+a[i]/2);++i;}\n\
    \            else if(used<3){strength=std::min(cap,strength*(used==triple?3:2));++used;}else\
    \ break;}\n        best=std::max(best,i);}\n    return best;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/RewardQuestCooldown.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RewardQuestCooldown.hpp.html\n\
    #line 8 \"daily/algorithm/RewardQuestCooldown.hpp\"\n\nnamespace eez::daily {\n\
    struct QuestCooldown{enum class Kind{impossible,finite,unlimited};Kind kind;std::uint32_t\
    \ days;};\ninline QuestCooldown longest_reward_cooldown(std::span<const std::uint32_t>\
    \ rewards,std::uint32_t days,std::uint64_t target){\n    using Kind=QuestCooldown::Kind;using\
    \ U=std::uint64_t;if(!target)return {Kind::unlimited,0};\n    if(!days||rewards.empty())return\
    \ {Kind::impossible,0};\n    std::vector<std::uint32_t> a(rewards.begin(),rewards.end());std::sort(a.rbegin(),a.rend());a.resize(std::min<std::size_t>(a.size(),days));\n\
    \    std::vector<U> sum(a.size()+1);for(std::size_t i=0;i<a.size();++i)sum[i+1]=sum[i]+a[i];\n\
    \    if(sum.back()>=target)return {Kind::unlimited,0};\n    if(U(a.front())*days<target)return\
    \ {Kind::impossible,0};\n    auto enough=[&](U k){U cycle=k+1;return (days/cycle)*sum[std::min<U>(a.size(),cycle)]+sum[std::min<U>(a.size(),days%cycle)]>=target;};\n\
    \    U lo=0,hi=days-1;while(lo<hi){auto mid=(lo+hi+1)/2;if(enough(mid))lo=mid;else\
    \ hi=mid-1;}\n    return {Kind::finite,std::uint32_t(lo)};\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/FirstSpecialPricePurchases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstSpecialPricePurchases.hpp.html\n\
    #line 12 \"daily/algorithm/FirstSpecialPricePurchases.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> special_first_purchases(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ costs,std::uint64_t budget){\n    using U=std::uint64_t;const auto n=costs.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"purchase count\");\n    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return costs[i].second<costs[j].second;});\n    std::vector<U> sum(n+1);for(std::size_t\
    \ i=0;i<n;++i){sum[i+1]=sum[i]+costs[ids[i]].second;rank[ids[i]]=i;}\n    std::size_t\
    \ best=0,first=0;for(std::size_t i=0;i<n;++i)if(costs[i].first<=budget){\n   \
    \     U left=budget-costs[i].first;std::size_t lo=0,hi=n-1;\n        while(lo<hi){auto\
    \ k=lo+(hi-lo+1)/2;auto spend=rank[i]<k?sum[k+1]-costs[i].second:sum[k];if(spend<=left)lo=k;else\
    \ hi=k-1;}\n        if(1+lo>best){best=1+lo;first=i;}}\n    std::vector<std::size_t>\
    \ order;if(best)order.push_back(first);for(auto i:ids)if(order.size()<best &&\
    \ i!=first)order.push_back(i);return order;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ExactFixedSizeMixture.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactFixedSizeMixture.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #line 5 \"daily/math/RationalCompare.hpp\"\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 13 \"\
    daily/algorithm/ExactFixedSizeMixture.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ ExactMixture{std::uint64_t numerator,denominator;std::vector<std::size_t> indices;};\n\
    inline ExactMixture best_fixed_size_mixture(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ items,std::size_t k){\n    using I=std::int64_t;constexpr I limit=std::numeric_limits<I>::max()/100;if(!k||k>items.size())throw\
    \ std::invalid_argument(\"mixture count\");\n    I total=0;for(auto [w,p]:items){if(!w||p>100)throw\
    \ std::invalid_argument(\"weight or percent\");if(w>limit-total)throw std::overflow_error(\"\
    mixture total mass\");total+=w;}\n    std::vector<std::size_t> ids(items.size());std::iota(ids.begin(),ids.end(),std::size_t{0});I\
    \ num=0,den=1;\n    for(;;){\n        auto score=[&](auto i,auto j){auto [wi,pi]=items[i];auto\
    \ [wj,pj]=items[j];I dw=I(wi)-wj,dv=I(wi)*pi-I(wj)*pj;\n            int sign=dw==0?(dv>0)-(dv<0):rational_compare(dv,dw,num,den)*(dw>0?1:-1);\n\
    \            return sign==0?i<j:sign>0;};\n        std::sort(ids.begin(),ids.end(),score);I\
    \ a=0,b=0;for(std::size_t h=0;h<k;++h){auto [w,p]=items[ids[h]];a+=I(w)*p;b+=w;}\n\
    \        auto g=std::gcd(a,b);a/=g;b/=g;\n        if(a==num && b==den){ids.resize(k);return\
    \ {std::uint64_t(a),std::uint64_t(b),std::move(ids)};}\n        num=a;den=b;\n\
    \    }\n}\n} // namespace eez::daily\n#line 15 \"tests/multiset_expansion_07.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#line 20 \"tests/multiset_expansion_07.cpp\"\
    \n#include <random>\n#include <tuple>\n#line 23 \"tests/multiset_expansion_07.cpp\"\
    \nusing namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using V=std::vector<U>;\nint main(){\n    unsigned checks=0;auto\
    \ ck=[&](bool v){assert(v);++checks;};std::mt19937 gen(72302);auto rnd=[&](U lim){return\
    \ U(gen()%lim);};\n    for(U it=0;it<420;++it){\n        U n=1+rnd(6),d=rnd(8),mod=1+rnd(100);std::vector<I>\
    \ left(n),right(n);for(auto&x:left)x=int(rnd(6))-3;for(auto&x:right)x=int(rnd(6))-3;\n\
    \        V ord(n);std::iota(ord.begin(),ord.end(),0u);U match=0;\n        do{bool\
    \ ok=true;for(U i=0;i<n;++i)ok&=left[ord[i]]>right[i];match+=ok;}while(std::next_permutation(ord.begin(),ord.end()));\n\
    \        ck(strict_winning_assignments(left,right,mod)==match%mod);\n        V\
    \ rewards(n);for(auto&x:rewards)x=rnd(9);U rest=rnd(4),limit=rnd(8);\n       \
    \ auto chat=[&](auto&rec,U day,U unused)->U{\n            if(day>=d||!unused)return\
    \ 0;\n            U best=rec(rec,day+1,unused);\n            for(U i=0;i<n;++i)if(unused>>i&1)best=std::max(best,rewards[i]+rec(rec,day+1+(rewards[i]>limit?rest:0),unused^(1u<<i)));\n\
    \            return best;\n        };\n        ck(max_rest_day_rewards(rewards,d,limit,rest)==chat(chat,0,(1u<<n)-1));\n\
    \        std::vector<std::pair<U,U>> flowers(n);for(auto&[x,y]:flowers){x=rnd(8);y=rnd(8);}\n\
    \        auto flower=[&](auto&rec,U i,U need)->U{\n            if(i==n)return\
    \ need?0:0;\n            U best=0;for(U k=0;k<=need;++k)if(i+1<n || k==need)best=std::max(best,(k?flowers[i].first+(k-1)*flowers[i].second:0)+rec(rec,i+1,need-k));\n\
    \            return best;\n        };\n        auto f=best_flower_multibuy(flowers,d);ck(f\
    \ && f->value==flower(flower,0,d) && std::accumulate(f->counts.begin(),f->counts.end(),0u)==d);\n\
    \        U val=0;for(U i=0;i<n;++i)if(f->counts[i])val+=flowers[i].first+(f->counts[i]-1)*flowers[i].second;ck(val==f->value);\n\
    \        ShapeStickStock stock;V mult(4);\n        for(U t=0;t<20;++t){U j=rnd(4),delta=rnd(5);if(rnd(2)){mult[j]+=delta;stock.add(j+1,delta);}else{bool\
    \ can=delta<=mult[j];ck(stock.remove(j+1,delta)==can);if(can)mult[j]-=delta;}\n\
    \            U sq=rnd(4),rect=rnd(4);auto build=[&](auto&rec,U a,U b)->bool{\n\
    \                if(!a && !b)return true;\n                if(a){for(auto& c:mult)if(c>=4){c-=4;bool\
    \ ok=rec(rec,a-1,b);c+=4;if(ok)return true;}return false;}\n                for(U\
    \ i=0;i<mult.size();++i)if(mult[i]>=2){mult[i]-=2;\n                    for(U\
    \ j=i;j<mult.size();++j)if(mult[j]>=2){mult[j]-=2;bool ok=rec(rec,0,b-1);mult[j]+=2;if(ok){mult[i]+=2;return\
    \ true;}}\n                    mult[i]+=2;}\n                return false;\n \
    \           };\n            ck(stock.can_make(sq,rect)==build(build,sq,rect));\n\
    \        }\n        auto price=rewards;std::sort(price.begin(),price.end());std::vector<std::size_t>\
    \ asks(1+rnd(5));for(auto&x:asks)x=rnd(n);\n        auto present=[&](auto&rec,U\
    \ p,U used)->U{if(p==asks.size())return 0;U best=price[asks[p]]+rec(rec,p+1,used);\n\
    \            for(U j=0;j<=asks[p];++j)if(!(used>>j&1))best=std::min(best,price[j]+rec(rec,p+1,used|(1u<<j)));\n\
    \            return best;\n        };\n        auto plan=gift_or_cash(price,asks);ck(plan.cost==present(present,0,0));U\
    \ cost=0,used=0;\n        for(U i=0;i<asks.size();++i){if(plan.gift[i]){auto j=*plan.gift[i];ck(j<=asks[i]\
    \ && !(used>>j&1));used|=1u<<j;cost+=price[j];}else cost+=price[asks[i]];}\n \
    \       ck(cost==plan.cost);\n        std::vector<std::uint8_t> digits(n);for(auto&x:digits)x=rnd(10);U\
    \ steps=rnd(35);DecimalGrowthPopulation growth(steps,mod);\n        auto evolved=digits;for(U\
    \ step=0;step<steps;++step){std::vector<std::uint8_t> next;for(auto x:evolved)if(x==9){next.push_back(1);next.push_back(0);}else\
    \ next.push_back(x+1);evolved.swap(next);}\n        ck(growth.total(digits,steps)==evolved.size()%mod);\n\
    \        U dimensions=1+rnd(7);std::vector<std::vector<I>> rows(n,std::vector<I>(dimensions));for(auto&\
    \ row:rows)for(auto&v:row)v=rnd(5);\n        std::optional<std::size_t> dominant;\n\
    \        for(U i=0;i<n;++i){bool ok=true;for(U j=0;j<n;++j)if(i!=j){U yes=0;for(U\
    \ k=0;k<dimensions;++k)yes+=rows[i][k]<rows[j][k];ok&=2*yes>dimensions;}if(ok)dominant=i;}\n\
    \        ck(majority_dominant_runner(rows)==dominant);\n        V masses(n);for(auto&\
    \ x:masses)x=rnd(10);auto game=[&](auto&rec,V a,U t)->bool{\n            if(!t)return\
    \ true;\n            for(U i=0;i<a.size();++i)if(a[i]<=t){auto next=a;next.erase(next.begin()+i);if(next.empty()){if(t==1)return\
    \ true;continue;}\n                bool all=true;for(auto& x:next){x+=t;bool ok=rec(rec,next,t-1);x-=t;if(!ok){all=false;break;}}if(all)return\
    \ true;}\n            return false;\n        };\n        U kg=0;for(U k=1;k<=n;++k)if(game(game,masses,k))kg=k;ck(max_guaranteed_countdown(masses)==kg);\n\
    \        U init=rnd(6);std::map<std::tuple<U,U,U,U>,U> cache;\n        auto grow=[&](auto&rec,U\
    \ unused,U str,U two,U three)->U{\n            str=std::min(str,10u);auto key=std::tuple{unused,str,two,three};if(auto\
    \ it=cache.find(key);it!=cache.end())return it->second;\n            U best=0;for(U\
    \ i=0;i<n;++i)if((unused>>i&1) && masses[i]<str)best=std::max(best,1+rec(rec,unused^(1u<<i),str+masses[i]/2,two,three));\n\
    \            if(two)best=std::max(best,rec(rec,unused,2*str,two-1,three));\n \
    \           if(three)best=std::max(best,rec(rec,unused,3*str,two,three-1));\n\
    \            return cache[key]=best;\n        };\n        ck(max_three_boost_absorptions(init,masses)==grow(grow,(1u<<n)-1,init,2,1));\n\
    \        U target=rnd(26);auto actual=longest_reward_cooldown(rewards,d,target);using\
    \ Kind=QuestCooldown::Kind;\n        if(it<210){std::vector<int> last(n,-100);int\
    \ good=-1;\n            for(U k=0;k<=d;++k){auto reward=[&](auto&rec,U day)->U{if(day==d)return\
    \ 0;U best=rec(rec,day+1);\n                for(U i=0;i<n;++i)if(int(day)-last[i]>int(k)){auto\
    \ save=last[i];last[i]=int(day);best=std::max(best,rewards[i]+rec(rec,day+1));last[i]=save;}\n\
    \                return best;\n            };\n            if(reward(reward,0)>=target)good=int(k);}\n\
    \            ck((good<0&&actual.kind==Kind::impossible)||(good==int(d)&&actual.kind==Kind::unlimited)||(good>=0&&good<int(d)&&actual.kind==Kind::finite&&actual.days==U(good)));\n\
    \        }\n        std::vector<std::pair<U,U>> shop(n);for(auto&[x,y]:shop){x=rnd(11);y=rnd(11);}U\
    \ budget=rnd(24),cnt=0;\n        for(U m=1;m<(1u<<n);++m)for(U i=0;i<n;++i)if(m>>i&1){U\
    \ cost=shop[i].first;for(U j=0;j<n;++j)if(j!=i && (m>>j&1))cost+=shop[j].second;if(cost<=budget)cnt=std::max(cnt,U(std::popcount(m)));}\n\
    \        auto bought=special_first_purchases(shop,budget);U spend=0,mask=0;for(auto\
    \ i:bought){ck(i<n && !(mask>>i&1));spend+=mask?shop[i].second:shop[i].first;mask|=1u<<i;}ck(cnt==bought.size()\
    \ && spend<=budget);\n        std::vector<std::pair<U,U>> mixture(n);for(auto&[w,p]:mixture){w=1+rnd(200);p=rnd(101);}U\
    \ k=1+rnd(n);L a=0,b=1;\n        for(U m=0;m<(1u<<n);++m)if(U(std::popcount(m))==k){L\
    \ x=0,y=0;for(U j=0;j<n;++j)if(m>>j&1){x+=mixture[j].first*mixture[j].second;y+=mixture[j].first;}\n\
    \            if(x*b>a*y){a=x;b=y;}}\n        auto exact=best_fixed_size_mixture(mixture,k);ck(exact.numerator*b==a*exact.denominator\
    \ && std::gcd(exact.numerator,exact.denominator)==1 && exact.indices.size()==k);\n\
    \        L x=0,y=0;mask=0;for(auto j:exact.indices){ck(!(mask>>j&1));mask|=1u<<j;x+=mixture[j].first*mixture[j].second;y+=mixture[j].first;}ck(x*exact.denominator==y*exact.numerator);\n\
    \    }\n    ShapeStickStock huge;huge.add(1,UINT64_MAX);ck(huge.can_make(UINT64_MAX/4,0)\
    \ && !huge.can_make(UINT64_MAX,UINT64_MAX));\n    std::vector<std::pair<U,U>>\
    \ mix{ {UINT32_MAX,99},{UINT32_MAX-1,100},{UINT32_MAX-2,100} };auto z=best_fixed_size_mixture(mix,2);ck(z.numerator==100\
    \ && z.denominator==1);\n    std::cout<<checks<<\" independent and boundary checks\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/StrictWinningAssignments.hpp\"\n#include \"daily/algorithm/HighRewardRestDays.hpp\"\
    \n#include \"daily/algorithm/FirstRepeatFlowerValue.hpp\"\n#include \"daily/algorithm/SquareRectangleStickStock.hpp\"\
    \n#include \"daily/algorithm/DisplayGiftOrCash.hpp\"\n#include \"daily/algorithm/DecimalGrowthPopulation.hpp\"\
    \n#include \"daily/algorithm/MajorityDominantRunner.hpp\"\n#include \"daily/algorithm/AdversarialCountdownRemovals.hpp\"\
    \n#include \"daily/algorithm/LimitedGrowthMultipliers.hpp\"\n#include \"daily/algorithm/RewardQuestCooldown.hpp\"\
    \n#include \"daily/algorithm/FirstSpecialPricePurchases.hpp\"\n#include \"daily/algorithm/ExactFixedSizeMixture.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <numeric>\n#include <random>\n#include\
    \ <tuple>\n#include <vector>\nusing namespace eez::daily;using U=std::uint32_t;using\
    \ L=std::uint64_t;using I=std::int32_t;using V=std::vector<U>;\nint main(){\n\
    \    unsigned checks=0;auto ck=[&](bool v){assert(v);++checks;};std::mt19937 gen(72302);auto\
    \ rnd=[&](U lim){return U(gen()%lim);};\n    for(U it=0;it<420;++it){\n      \
    \  U n=1+rnd(6),d=rnd(8),mod=1+rnd(100);std::vector<I> left(n),right(n);for(auto&x:left)x=int(rnd(6))-3;for(auto&x:right)x=int(rnd(6))-3;\n\
    \        V ord(n);std::iota(ord.begin(),ord.end(),0u);U match=0;\n        do{bool\
    \ ok=true;for(U i=0;i<n;++i)ok&=left[ord[i]]>right[i];match+=ok;}while(std::next_permutation(ord.begin(),ord.end()));\n\
    \        ck(strict_winning_assignments(left,right,mod)==match%mod);\n        V\
    \ rewards(n);for(auto&x:rewards)x=rnd(9);U rest=rnd(4),limit=rnd(8);\n       \
    \ auto chat=[&](auto&rec,U day,U unused)->U{\n            if(day>=d||!unused)return\
    \ 0;\n            U best=rec(rec,day+1,unused);\n            for(U i=0;i<n;++i)if(unused>>i&1)best=std::max(best,rewards[i]+rec(rec,day+1+(rewards[i]>limit?rest:0),unused^(1u<<i)));\n\
    \            return best;\n        };\n        ck(max_rest_day_rewards(rewards,d,limit,rest)==chat(chat,0,(1u<<n)-1));\n\
    \        std::vector<std::pair<U,U>> flowers(n);for(auto&[x,y]:flowers){x=rnd(8);y=rnd(8);}\n\
    \        auto flower=[&](auto&rec,U i,U need)->U{\n            if(i==n)return\
    \ need?0:0;\n            U best=0;for(U k=0;k<=need;++k)if(i+1<n || k==need)best=std::max(best,(k?flowers[i].first+(k-1)*flowers[i].second:0)+rec(rec,i+1,need-k));\n\
    \            return best;\n        };\n        auto f=best_flower_multibuy(flowers,d);ck(f\
    \ && f->value==flower(flower,0,d) && std::accumulate(f->counts.begin(),f->counts.end(),0u)==d);\n\
    \        U val=0;for(U i=0;i<n;++i)if(f->counts[i])val+=flowers[i].first+(f->counts[i]-1)*flowers[i].second;ck(val==f->value);\n\
    \        ShapeStickStock stock;V mult(4);\n        for(U t=0;t<20;++t){U j=rnd(4),delta=rnd(5);if(rnd(2)){mult[j]+=delta;stock.add(j+1,delta);}else{bool\
    \ can=delta<=mult[j];ck(stock.remove(j+1,delta)==can);if(can)mult[j]-=delta;}\n\
    \            U sq=rnd(4),rect=rnd(4);auto build=[&](auto&rec,U a,U b)->bool{\n\
    \                if(!a && !b)return true;\n                if(a){for(auto& c:mult)if(c>=4){c-=4;bool\
    \ ok=rec(rec,a-1,b);c+=4;if(ok)return true;}return false;}\n                for(U\
    \ i=0;i<mult.size();++i)if(mult[i]>=2){mult[i]-=2;\n                    for(U\
    \ j=i;j<mult.size();++j)if(mult[j]>=2){mult[j]-=2;bool ok=rec(rec,0,b-1);mult[j]+=2;if(ok){mult[i]+=2;return\
    \ true;}}\n                    mult[i]+=2;}\n                return false;\n \
    \           };\n            ck(stock.can_make(sq,rect)==build(build,sq,rect));\n\
    \        }\n        auto price=rewards;std::sort(price.begin(),price.end());std::vector<std::size_t>\
    \ asks(1+rnd(5));for(auto&x:asks)x=rnd(n);\n        auto present=[&](auto&rec,U\
    \ p,U used)->U{if(p==asks.size())return 0;U best=price[asks[p]]+rec(rec,p+1,used);\n\
    \            for(U j=0;j<=asks[p];++j)if(!(used>>j&1))best=std::min(best,price[j]+rec(rec,p+1,used|(1u<<j)));\n\
    \            return best;\n        };\n        auto plan=gift_or_cash(price,asks);ck(plan.cost==present(present,0,0));U\
    \ cost=0,used=0;\n        for(U i=0;i<asks.size();++i){if(plan.gift[i]){auto j=*plan.gift[i];ck(j<=asks[i]\
    \ && !(used>>j&1));used|=1u<<j;cost+=price[j];}else cost+=price[asks[i]];}\n \
    \       ck(cost==plan.cost);\n        std::vector<std::uint8_t> digits(n);for(auto&x:digits)x=rnd(10);U\
    \ steps=rnd(35);DecimalGrowthPopulation growth(steps,mod);\n        auto evolved=digits;for(U\
    \ step=0;step<steps;++step){std::vector<std::uint8_t> next;for(auto x:evolved)if(x==9){next.push_back(1);next.push_back(0);}else\
    \ next.push_back(x+1);evolved.swap(next);}\n        ck(growth.total(digits,steps)==evolved.size()%mod);\n\
    \        U dimensions=1+rnd(7);std::vector<std::vector<I>> rows(n,std::vector<I>(dimensions));for(auto&\
    \ row:rows)for(auto&v:row)v=rnd(5);\n        std::optional<std::size_t> dominant;\n\
    \        for(U i=0;i<n;++i){bool ok=true;for(U j=0;j<n;++j)if(i!=j){U yes=0;for(U\
    \ k=0;k<dimensions;++k)yes+=rows[i][k]<rows[j][k];ok&=2*yes>dimensions;}if(ok)dominant=i;}\n\
    \        ck(majority_dominant_runner(rows)==dominant);\n        V masses(n);for(auto&\
    \ x:masses)x=rnd(10);auto game=[&](auto&rec,V a,U t)->bool{\n            if(!t)return\
    \ true;\n            for(U i=0;i<a.size();++i)if(a[i]<=t){auto next=a;next.erase(next.begin()+i);if(next.empty()){if(t==1)return\
    \ true;continue;}\n                bool all=true;for(auto& x:next){x+=t;bool ok=rec(rec,next,t-1);x-=t;if(!ok){all=false;break;}}if(all)return\
    \ true;}\n            return false;\n        };\n        U kg=0;for(U k=1;k<=n;++k)if(game(game,masses,k))kg=k;ck(max_guaranteed_countdown(masses)==kg);\n\
    \        U init=rnd(6);std::map<std::tuple<U,U,U,U>,U> cache;\n        auto grow=[&](auto&rec,U\
    \ unused,U str,U two,U three)->U{\n            str=std::min(str,10u);auto key=std::tuple{unused,str,two,three};if(auto\
    \ it=cache.find(key);it!=cache.end())return it->second;\n            U best=0;for(U\
    \ i=0;i<n;++i)if((unused>>i&1) && masses[i]<str)best=std::max(best,1+rec(rec,unused^(1u<<i),str+masses[i]/2,two,three));\n\
    \            if(two)best=std::max(best,rec(rec,unused,2*str,two-1,three));\n \
    \           if(three)best=std::max(best,rec(rec,unused,3*str,two,three-1));\n\
    \            return cache[key]=best;\n        };\n        ck(max_three_boost_absorptions(init,masses)==grow(grow,(1u<<n)-1,init,2,1));\n\
    \        U target=rnd(26);auto actual=longest_reward_cooldown(rewards,d,target);using\
    \ Kind=QuestCooldown::Kind;\n        if(it<210){std::vector<int> last(n,-100);int\
    \ good=-1;\n            for(U k=0;k<=d;++k){auto reward=[&](auto&rec,U day)->U{if(day==d)return\
    \ 0;U best=rec(rec,day+1);\n                for(U i=0;i<n;++i)if(int(day)-last[i]>int(k)){auto\
    \ save=last[i];last[i]=int(day);best=std::max(best,rewards[i]+rec(rec,day+1));last[i]=save;}\n\
    \                return best;\n            };\n            if(reward(reward,0)>=target)good=int(k);}\n\
    \            ck((good<0&&actual.kind==Kind::impossible)||(good==int(d)&&actual.kind==Kind::unlimited)||(good>=0&&good<int(d)&&actual.kind==Kind::finite&&actual.days==U(good)));\n\
    \        }\n        std::vector<std::pair<U,U>> shop(n);for(auto&[x,y]:shop){x=rnd(11);y=rnd(11);}U\
    \ budget=rnd(24),cnt=0;\n        for(U m=1;m<(1u<<n);++m)for(U i=0;i<n;++i)if(m>>i&1){U\
    \ cost=shop[i].first;for(U j=0;j<n;++j)if(j!=i && (m>>j&1))cost+=shop[j].second;if(cost<=budget)cnt=std::max(cnt,U(std::popcount(m)));}\n\
    \        auto bought=special_first_purchases(shop,budget);U spend=0,mask=0;for(auto\
    \ i:bought){ck(i<n && !(mask>>i&1));spend+=mask?shop[i].second:shop[i].first;mask|=1u<<i;}ck(cnt==bought.size()\
    \ && spend<=budget);\n        std::vector<std::pair<U,U>> mixture(n);for(auto&[w,p]:mixture){w=1+rnd(200);p=rnd(101);}U\
    \ k=1+rnd(n);L a=0,b=1;\n        for(U m=0;m<(1u<<n);++m)if(U(std::popcount(m))==k){L\
    \ x=0,y=0;for(U j=0;j<n;++j)if(m>>j&1){x+=mixture[j].first*mixture[j].second;y+=mixture[j].first;}\n\
    \            if(x*b>a*y){a=x;b=y;}}\n        auto exact=best_fixed_size_mixture(mixture,k);ck(exact.numerator*b==a*exact.denominator\
    \ && std::gcd(exact.numerator,exact.denominator)==1 && exact.indices.size()==k);\n\
    \        L x=0,y=0;mask=0;for(auto j:exact.indices){ck(!(mask>>j&1));mask|=1u<<j;x+=mixture[j].first*mixture[j].second;y+=mixture[j].first;}ck(x*exact.denominator==y*exact.numerator);\n\
    \    }\n    ShapeStickStock huge;huge.add(1,UINT64_MAX);ck(huge.can_make(UINT64_MAX/4,0)\
    \ && !huge.can_make(UINT64_MAX,UINT64_MAX));\n    std::vector<std::pair<U,U>>\
    \ mix{ {UINT32_MAX,99},{UINT32_MAX-1,100},{UINT32_MAX-2,100} };auto z=best_fixed_size_mixture(mix,2);ck(z.numerator==100\
    \ && z.denominator==1);\n    std::cout<<checks<<\" independent and boundary checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StrictWinningAssignments.hpp
  - daily/algorithm/HighRewardRestDays.hpp
  - daily/algorithm/FirstRepeatFlowerValue.hpp
  - daily/algorithm/SquareRectangleStickStock.hpp
  - daily/algorithm/DisplayGiftOrCash.hpp
  - daily/algorithm/DecimalGrowthPopulation.hpp
  - daily/algorithm/MajorityDominantRunner.hpp
  - daily/algorithm/AdversarialCountdownRemovals.hpp
  - daily/algorithm/LimitedGrowthMultipliers.hpp
  - daily/algorithm/RewardQuestCooldown.hpp
  - daily/algorithm/FirstSpecialPricePurchases.hpp
  - daily/algorithm/ExactFixedSizeMixture.hpp
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_07.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_07.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_07.cpp
- /library/tests/multiset_expansion_07.cpp.html
title: tests/multiset_expansion_07.cpp
---

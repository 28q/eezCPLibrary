---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AnchorDistanceAllocation.hpp
    title: "\u8DDD\u96E2\u4E0A\u9650\u5217\u3068\u306E\u5168\u70B9\u30DE\u30C3\u30C1\
      \u30F3\u30B0\u3092\u53EF\u80FD\u306B\u3059\u308B\u6574\u6570\u5EA7\u6A19\u306E\
      \u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/DiminishingItemKnapsack.hpp
    title: "\u4FA1\u5024 k v_i\u2212k\xB2 \u306E\u7121\u5236\u9650\u30CA\u30C3\u30D7\
      \u30B5\u30C3\u30AF"
  - icon: ':warning:'
    path: daily/algorithm/ExactHalfSumCuts.hpp
    title: "\u8981\u7D20\u306E\u534A\u6E1B\u64CD\u4F5C\u3067\u7DCF\u548C\u3092\u521D\
      \u671F\u5024\u306E\u534A\u5206\u4EE5\u4E0B\u306B\u3059\u308B\u6700\u5C0F\u56DE\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/FloorInstallmentRepayment.hpp
    title: "\u6574\u6570\u5546\u306B\u3088\u308B\u6E1B\u5C11\u6F38\u5316\u5F0F\u306E\
      \u5230\u9054\u671F\u9650\u4ED8\u304D\u6700\u5927\u9664\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FullPartialGardenScore.hpp
    title: "\u5358\u4F4D\u52A0\u7B97\u4E88\u7B97\u5185\u306E\u95BE\u5024\u9054\u6210\
      \u6570\u3068\u672A\u9054\u8981\u7D20\u6700\u5C0F\u5024\u306E\u91CD\u307F\u4ED8\
      \u304D\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LiveLimitOrderBook.hpp
    title: "\u6307\u5024\u3068\u6570\u91CF\u306E\u5236\u7D04\u4ED8\u304D\u52D5\u7684\
      \u6CE8\u6587\u30DE\u30C3\u30C1\u30F3\u30B0"
  - icon: ':warning:'
    path: daily/algorithm/MatchingFacePairGame.hpp
    title: "\u4E8C\u6210\u5206\u306E\u3044\u305A\u308C\u304B\u304C\u7B49\u3057\u3044\
      \u6574\u6570\u5BFE\u3092\u524A\u9664\u3059\u308B\u30B2\u30FC\u30E0"
  - icon: ':warning:'
    path: daily/algorithm/OrderedBagProductTriples.hpp
    title: "\u7A4D a_i a_j = a_k \u3092\u6E80\u305F\u3059\u9806\u5E8F\u4ED8\u304D\u6DFB\
      \u5B57\u4E09\u3064\u7D44\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PivotalVotingCoalitions.hpp
    title: "\u6307\u5B9A\u8981\u7D20\u306E\u8FFD\u52A0\u3067\u90E8\u5206\u96C6\u5408\
      \u548C\u304C\u95BE\u5024\u3092\u521D\u3081\u3066\u8D85\u3048\u308B\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RecentFrequencyPops.hpp
    title: "\u6700\u591A\u983B\u5EA6\u306E\u4E2D\u3067\u6700\u3082\u65B0\u3057\u304F\
      \u7A4D\u3093\u3060\u5024\u3092\u53D6\u308A\u51FA\u3059"
  - icon: ':warning:'
    path: daily/algorithm/ThreeNutrientFloor.hpp
    title: "\u4E88\u7B97\u5185\u306E\u9078\u629E\u3067\u4E09\u7A2E\u985E\u306E\u5C5E\
      \u6027\u5225\u7DCF\u548C\u306E\u6700\u5C0F\u5024\u3092\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdTopBenefits.hpp
    title: "\u5404\u8981\u7D20\u3088\u308A\u6761\u4EF6\u5024\u304C\u5C0F\u3055\u3044\
      \u5019\u88DC\u304B\u3089\u9AD8\u3005 K \u500B\u306E\u6700\u5927\u5229\u5F97\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/LiveLimitOrderBook.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LiveLimitOrderBook.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <iterator>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass LiveLimitOrderBook{\n    using W=std::uint32_t;using\
    \ U=std::uint64_t;std::map<W,U> buys_,sells_;U total_=0;\npublic:\n    enum class\
    \ Side{buy,sell};\n    U outstanding()const{return total_;}\n    std::optional<W>\
    \ best_bid()const{if(buys_.empty())return std::nullopt;return buys_.rbegin()->first;}\n\
    \    std::optional<W> best_ask()const{if(sells_.empty())return std::nullopt;return\
    \ sells_.begin()->first;}\n    U submit(Side side,W price,U amount){\n       \
    \ if(amount>std::numeric_limits<U>::max()-total_)throw std::overflow_error(\"\
    order volume\");\n        U left=amount;\n        auto consume=[&](auto&book,auto\
    \ it){auto k=std::min(left,it->second);left-=k;total_-=k;it->second-=k;if(!it->second)book.erase(it);};\n\
    \        if(side==Side::buy){while(left&&!sells_.empty()&&sells_.begin()->first<=price)consume(sells_,sells_.begin());if(left)buys_[price]+=left;}\n\
    \        else{while(left&&!buys_.empty()&&buys_.rbegin()->first>=price)consume(buys_,std::prev(buys_.end()));if(left)sells_[price]+=left;}total_+=left;return\
    \ amount-left;\n    }\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RecentFrequencyPops.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RecentFrequencyPops.hpp.html\n\
    #line 15 \"daily/algorithm/RecentFrequencyPops.hpp\"\n\nnamespace eez::daily {\n\
    class RecentFrequencyPops{\n    using V=std::int32_t;std::map<V,std::size_t> f_;std::vector<std::vector<V>>\
    \ layer_;std::size_t n_=0;\npublic:\n    std::size_t size()const{return n_;}\n\
    \    std::size_t peak_frequency()const{return layer_.size();}\n    void push(V\
    \ x){auto k=++f_[x];if(k>layer_.size())layer_.emplace_back();layer_[k-1].push_back(x);++n_;}\n\
    \    std::optional<V> pop(){if(layer_.empty())return std::nullopt;auto x=layer_.back().back();layer_.back().pop_back();if(layer_.back().empty())layer_.pop_back();\n\
    \        auto i=f_.find(x);if(!--i->second)f_.erase(i);--n_;return x;}\n};\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/ExactHalfSumCuts.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactHalfSumCuts.hpp.html\n\
    #line 13 \"daily/algorithm/ExactHalfSumCuts.hpp\"\n#include <tuple>\n#line 16\
    \ \"daily/algorithm/ExactHalfSumCuts.hpp\"\n\nnamespace eez::daily {\nstruct ExactHalfSumPlan{std::size_t\
    \ moves=0;std::vector<std::uint8_t> per_item;};\ninline ExactHalfSumPlan exact_half_sum_cuts(std::span<const\
    \ std::uint32_t> input){\n    using U=std::uint64_t;using V=std::pair<U,U>;constexpr\
    \ U base=U(1)<<33;\n    if(input.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag size\");\n    U sum=0;std::priority_queue<std::tuple<U,U,std::size_t>>\
    \ heap;for(std::size_t i=0;i<input.size();++i){sum+=input[i];if(input[i])heap.emplace(input[i],0,i);}\n\
    \    ExactHalfSumPlan plan{0,std::vector<std::uint8_t>(input.size())};V removed{},target{sum/2,(sum%2)*(base/2)};\n\
    \    while(removed<target){auto [w,f,i]=heap.top();heap.pop();auto a=w/2,b=(w%2)*(base/2)+f/2;removed.first+=a;removed.second+=b;\n\
    \        if(removed.second>=base){removed.second-=base;++removed.first;}heap.emplace(a,b,i);++plan.moves;++plan.per_item[i];}\n\
    \    return plan;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeNutrientFloor.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNutrientFloor.hpp.html\n\
    #line 4 \"daily/algorithm/ThreeNutrientFloor.hpp\"\n#include <array>\n#line 16\
    \ \"daily/algorithm/ThreeNutrientFloor.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ NutrientFood{std::uint8_t kind;std::uint32_t cost,amount;};\ninline std::uint64_t\
    \ three_nutrient_floor(std::span<const NutrientFood> foods,std::uint32_t budget){\n\
    \    using U=std::uint64_t;if(foods.size()>std::numeric_limits<std::uint32_t>::max()||U(budget)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"food table\");\n    std::array<std::vector<U>,3> table;for(auto&v:table)v.assign(std::size_t(budget)+1,0);\n\
    \    for(auto f:foods){if(f.kind>=3)throw std::out_of_range(\"nutrition kind\"\
    );auto&v=table[f.kind];if(f.cost>budget)continue;\n        for(std::size_t j=v.size();j-->f.cost;)v[j]=std::max(v[j],v[j-f.cost]+f.amount);}\n\
    \    U hi=std::min({table[0].back(),table[1].back(),table[2].back()}),lo=0;\n\
    \    while(lo<hi){U diff=hi-lo,v=lo+diff/2+diff%2,cost=0;for(auto const&t:table)cost+=U(std::lower_bound(t.begin(),t.end(),v)-t.begin());if(cost<=budget)lo=v;else\
    \ hi=v-1;}\n    return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MatchingFacePairGame.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingFacePairGame.hpp.html\n\
    #line 4 \"daily/algorithm/MatchingFacePairGame.hpp\"\n#include <bit>\n#line 16\
    \ \"daily/algorithm/MatchingFacePairGame.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ MatchingFaceGame{bool first_wins;std::optional<std::pair<std::size_t,std::size_t>>\
    \ opening;};\ninline MatchingFaceGame matching_face_pair_game(std::span<const\
    \ std::pair<std::int32_t,std::int32_t>> cards){\n    if(cards.size()>22)throw\
    \ std::length_error(\"at most 22 cards\");\n    using M=std::uint32_t;M n=M(cards.size()),end=M(1)<<n;std::vector<M>\
    \ partner(n);for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)if(cards[i].first==cards[j].first||cards[i].second==cards[j].second)partner[i]|=M(1)<<j;\n\
    \    std::vector<std::uint8_t> win(end);std::optional<std::pair<std::size_t,std::size_t>>\
    \ opening;\n    for(M mask=1;mask<end;++mask){for(M x=mask;x&&!win[mask];x&=x-1){M\
    \ i=M(std::countr_zero(x));\n        for(M y=mask&partner[i];y;y&=y-1){M j=M(std::countr_zero(y));if(!win[mask^(M(1)<<i)^(M(1)<<j)]){win[mask]=1;if(mask==end-1)opening=std::pair<std::size_t,std::size_t>{i,j};break;}}}}\n\
    \    return {win.back()!=0,opening};\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/ThresholdTopBenefits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTopBenefits.hpp.html\n\
    #line 6 \"daily/algorithm/ThresholdTopBenefits.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/ThresholdTopBenefits.hpp\"\n#include <numeric>\n#line\
    \ 17 \"daily/algorithm/ThresholdTopBenefits.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> threshold_top_benefits(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ items,std::size_t k){\n    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"number of items\");std::vector<std::size_t> ids(items.size());\n\
    \    std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return items[i].first<items[j].first;});\n    std::vector<U> ans(items.size());std::priority_queue<std::int32_t,std::vector<std::int32_t>,std::greater<>>\
    \ top;U total=0;\n    for(std::size_t l=0;l<ids.size();){std::size_t r=l;while(r<ids.size()&&items[ids[l]].first==items[ids[r]].first)ans[ids[r++]]=total;\n\
    \        for(auto i=l;i<r;++i){auto x=items[ids[i]].second;if(x<=0)continue;top.push(x);total+=U(x);if(top.size()>k){total-=U(top.top());top.pop();}}l=r;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedBagProductTriples.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBagProductTriples.hpp.html\n\
    #line 15 \"daily/algorithm/OrderedBagProductTriples.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t ordered_bag_product_triples(std::span<const std::uint32_t>\
    \ a,std::uint32_t dense_limit=2000000){\n    using U=std::uint64_t;if(a.empty())return\
    \ 0;if(a.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    item count\");\n    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"dense value limit\");\n    std::vector<std::uint32_t> f(std::size_t(mx)+1);for(auto\
    \ x:a){if(x==0)throw std::invalid_argument(\"positive values\");++f[x];}\n   \
    \ U out=0;for(U u=1;u<=mx;++u)if(f[u])for(U v=1;v<=mx/u;++v){U prod=U(f[u])*f[v],z=f[u*v];if(z&&prod>(std::numeric_limits<U>::max()-out)/z)throw\
    \ std::overflow_error(\"triple count\");\n        out+=prod*z;}\n    return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AnchorDistanceAllocation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchorDistanceAllocation.hpp.html\n\
    #line 16 \"daily/algorithm/AnchorDistanceAllocation.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct AnchorAllocations{std::uint64_t count=0;std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ intervals;};\ninline AnchorAllocations anchor_distance_allocation(std::span<const\
    \ std::int64_t> points,std::span<const std::int64_t> limits){\n    using W=std::int64_t;constexpr\
    \ W bound=1000000000000000000LL;std::size_t n=points.size();if(!n||limits.size()!=n)throw\
    \ std::invalid_argument(\"nonempty equal lengths\");\n    std::vector<W> ls(limits.begin(),limits.end());for(auto\
    \ x:ls)if(x<0||x>bound)throw std::out_of_range(\"distance limit\");std::sort(ls.begin(),ls.end());\n\
    \    std::vector<std::tuple<W,std::size_t,bool>> event;for(auto x:points){if(x<\
    \ -bound||x>bound)throw std::out_of_range(\"point\");\n        for(std::size_t\
    \ j=0;j<n;++j){event.emplace_back(x-ls[j],j,true);event.emplace_back(x+ls[j]+1,j,false);}}\n\
    \    std::sort(event.begin(),event.end());std::vector<std::size_t> inside(n);std::size_t\
    \ bad=n;AnchorAllocations out;\n    for(std::size_t i=0;i<event.size();){auto\
    \ x=std::get<0>(event[i]);while(i<event.size()&&std::get<0>(event[i])==x){auto\
    \ [pos,j,add]=event[i++];(void)pos;\n            if(add){if(inside[j]++==j)--bad;}else{if(--inside[j]==j)++bad;}}\n\
    \        if(!bad && i<event.size()){auto end=std::get<0>(event[i])-1;out.count+=std::uint64_t(end-x+1);if(!out.intervals.empty()&&out.intervals.back().second+1==x)out.intervals.back().second=end;else\
    \ out.intervals.emplace_back(x,end);}}\n    return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/FullPartialGardenScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FullPartialGardenScore.hpp.html\n\
    #line 15 \"daily/algorithm/FullPartialGardenScore.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t full_partial_garden_score(std::span<const std::uint32_t>\
    \ gardens,std::uint64_t extra,std::uint32_t target,std::uint32_t full,std::uint32_t\
    \ partial){\n    using U=std::uint64_t;if(!target)throw std::invalid_argument(\"\
    positive target\");if(gardens.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"garden count\");\n    std::vector<std::uint32_t> a;for(auto\
    \ v:gardens)if(v<target)a.push_back(v);std::sort(a.begin(),a.end());std::vector<U>\
    \ pref(a.size()+1);for(std::size_t i=0;i<a.size();++i)pref[i+1]=pref[i]+a[i];\n\
    \    U best=0;for(std::size_t keep=a.size();;--keep){U complete=U(gardens.size()-keep)*full,v=0;if(keep){U\
    \ hi=target-1;\n            while(v<hi){auto dif=hi-v,mid=v+dif/2+dif%2;auto count=std::size_t(std::lower_bound(a.begin(),a.begin()+std::ptrdiff_t(keep),mid)-a.begin());if(mid*count-pref[count]<=extra)v=mid;else\
    \ hi=mid-1;}}\n        U rest=v*partial;if(rest>std::numeric_limits<U>::max()-complete)throw\
    \ std::overflow_error(\"garden score\");best=std::max(best,complete+rest);if(!keep)break;U\
    \ cost=target-a[keep-1];if(cost>extra)break;extra-=cost;}\n    return best;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DiminishingItemKnapsack.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingItemKnapsack.hpp.html\n\
    #line 15 \"daily/algorithm/DiminishingItemKnapsack.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t diminishing_item_knapsack(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ types,std::uint32_t capacity){\n    using U=std::uint64_t;if(U(capacity)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"capacity table\");\n    std::map<std::uint32_t,std::priority_queue<std::uint32_t>>\
    \ groups;for(auto [w,v]:types){if(!w)throw std::invalid_argument(\"positive item\
    \ weight\");if(w<=capacity&&v>1)groups[w].push(v-1);}\n    std::vector<U> dp(std::size_t(capacity)+1);for(auto&[w,heap]:groups){std::vector<U>\
    \ gain(1);while(!heap.empty()&&gain.size()<=capacity/w){auto x=heap.top();heap.pop();gain.push_back(gain.back()+x);if(x>2)heap.push(x-2);}\n\
    \        for(std::size_t cap=dp.size();cap-->w;)for(std::size_t k=1;k<gain.size()&&k<=cap/w;++k)dp[cap]=std::max(dp[cap],dp[cap-k*w]+gain[k]);}\n\
    \    return dp.back();\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PivotalVotingCoalitions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotalVotingCoalitions.hpp.html\n\
    #line 15 \"daily/algorithm/PivotalVotingCoalitions.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> pivotal_voting_coalitions(std::span<const\
    \ std::uint32_t> weights,std::uint32_t quota){\n    using U=std::uint64_t;if(weights.size()>60)throw\
    \ std::length_error(\"at most 60 blocs\");std::vector<U> out(weights.size());U\
    \ sum=0;for(auto x:weights)sum+=x;\n    if(!quota||sum<quota)return out;\n   \
    \ std::vector<U> all(quota);all[0]=1;for(auto x:weights){for(std::size_t s=all.size();s-->x;)all[s]+=all[s-x];}\n\
    \    std::vector<U> without(quota);for(std::size_t i=0;i<weights.size();++i){auto\
    \ w=weights[i];if(!w)continue;for(std::size_t s=0;s<quota;++s){without[s]=all[s]-(s>=w?without[s-w]:0);if(U(s)+w>=quota)out[i]+=without[s];}}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FloorInstallmentRepayment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FloorInstallmentRepayment.hpp.html\n\
    #line 15 \"daily/algorithm/FloorInstallmentRepayment.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct InstallmentLimit{enum class Kind{impossible,finite,unlimited};Kind\
    \ kind;std::uint64_t divisor;};\ninline InstallmentLimit floor_installment_repayment(std::uint64_t\
    \ principal,std::uint64_t days,std::uint64_t minimum){\n    using U=std::uint64_t;using\
    \ K=InstallmentLimit::Kind;if(!principal)return {K::unlimited,0};if(!days)return\
    \ {K::impossible,0};\n    if(minimum && (principal-1)/minimum<days)return {K::unlimited,0};\n\
    \    auto possible=[&](U x){U r=principal,left=days;\n        while(r&&left){U\
    \ y=r/x;if(y<=minimum)return minimum&&(r-1)/minimum<left;\n            U chunk=std::min(left,(r-x*y)/y+1);r-=chunk*y;left-=chunk;}return\
    \ r==0;};\n    U lo=1,hi=principal;while(lo<hi){U d=hi-lo,m=lo+d/2+d%2;if(possible(m))lo=m;else\
    \ hi=m-1;}return {K::finite,lo};\n}\n} // namespace eez::daily\n#line 14 \"tests/multiset_expansion_09.cpp\"\
    \n#include <iostream>\n#line 16 \"tests/multiset_expansion_09.cpp\"\n#include\
    \ <random>\nusing namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using W=std::int64_t;using B=std::uint8_t;\nstatic L checks=0;void\
    \ ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"packet 09 case \"+std::to_string(checks));}\n\
    int main(){\n    std::mt19937 rng(959573);auto rd=[&](U n)->U{return rng()%n;};\n\
    \    for(int z=0;z<800;++z){\n        using S=LiveLimitOrderBook::Side;LiveLimitOrderBook\
    \ book;std::vector<U> buy,sell;RecentFrequencyPops stack;std::vector<I> tape;\n\
    \        for(int step=0;step<32;++step){bool b=bool(rd(2));U price=rd(9),amount=rd(6),filled=0;\n\
    \            for(U j=0;j<amount;++j){auto&other=b?sell:buy;auto it=b?std::min_element(other.begin(),other.end()):std::max_element(other.begin(),other.end());\n\
    \                if(it!=other.end()&&(b?*it<=price:*it>=price)){other.erase(it);++filled;}else(b?buy:sell).push_back(price);}\n\
    \            ck(book.submit(b?S::buy:S::sell,price,amount)==filled);ck(book.outstanding()==buy.size()+sell.size());std::optional<U>\
    \ bid,ask;if(!buy.empty())bid=*std::max_element(buy.begin(),buy.end());if(!sell.empty())ask=*std::min_element(sell.begin(),sell.end());\n\
    \            ck(bid==book.best_bid()&&ask==book.best_ask());\n            if(rd(3)){I\
    \ v=I(rd(7))-4;tape.push_back(v);stack.push(v);}else if(tape.empty())ck(!stack.pop());else{\n\
    \                std::map<I,U> f;for(auto x:tape)++f[x];std::size_t best=0;for(std::size_t\
    \ i=0;i<tape.size();++i)if(f[tape[i]]>=f[tape[best]])best=i;\n               \
    \ ck(stack.pop()==tape[best]);tape.erase(tape.begin()+std::ptrdiff_t(best));}\n\
    \            ck(stack.size()==tape.size());std::size_t maxf=0;for(auto x:tape)maxf=std::max(maxf,std::size_t(std::count(tape.begin(),tape.end(),x)));ck(stack.peak_frequency()==maxf);}\n\
    \        std::vector<U>a(rd(6));for(auto&x:a)x=rd(11);auto half=exact_half_sum_cuts(a);U\
    \ n=U(a.size()),factor=1U<<n;L original=std::accumulate(a.begin(),a.end(),L(0))*factor,res=0;\n\
    \        for(U i=0;i<n;++i){ck(half.per_item[i]<=n);res+=(L(a[i])*factor)>>half.per_item[i];}ck(2*res<=original);ck(std::accumulate(half.per_item.begin(),half.per_item.end(),std::size_t(0))==half.moves);\n\
    \        auto ok=[&](auto&&self,U i,U left,L total)->bool{if(i==n)return 2*total<=original;for(U\
    \ k=0;k<=left;++k)if(self(self,i+1,left-k,total+((L(a[i])*factor)>>k)))return\
    \ true;return false;};U moves=0;while(!ok(ok,0,moves,0))++moves;ck(half.moves==moves);\n\
    \        std::vector<NutrientFood> foods(rd(10));U budget=rd(14);for(auto&f:foods)f={B(rd(3)),rd(8),rd(12)};L\
    \ optimum=0;\n        for(U mask=0;mask<(1U<<foods.size());++mask){U cost=0;std::array<L,3>v{};for(U\
    \ i=0;i<foods.size();++i)if(mask>>i&1){cost+=foods[i].cost;v[foods[i].kind]+=foods[i].amount;}if(cost<=budget)optimum=std::max(optimum,*std::min_element(v.begin(),v.end()));}\n\
    \        ck(three_nutrient_floor(foods,budget)==optimum);\n        std::vector<std::pair<I,I>>\
    \ cards(rd(9));for(auto&[x,y]:cards){x=I(rd(5));y=I(rd(5));}\n        auto play=[&](auto&&self,auto\
    \ const& a)->bool{for(U i=0;i<a.size();++i)for(U j=i+1;j<a.size();++j)if(a[i].first==a[j].first||a[i].second==a[j].second){\n\
    \            auto b=a;b.erase(b.begin()+j);b.erase(b.begin()+i);if(!self(self,b))return\
    \ true;}\n            return false;};auto game=matching_face_pair_game(cards);ck(game.first_wins==play(play,cards));ck(bool(game.opening)==game.first_wins);\n\
    \        if(game.opening){auto [i,j]=*game.opening;ck(i<j&&j<cards.size()&&(cards[i].first==cards[j].first||cards[i].second==cards[j].second));cards.erase(cards.begin()+std::ptrdiff_t(j));cards.erase(cards.begin()+std::ptrdiff_t(i));ck(!play(play,cards));}\n\
    \        std::vector<std::pair<I,I>> items(rd(11));for(auto&[x,y]:items){x=I(rd(13))-6;y=I(rd(16))-6;}U\
    \ k=rd(10);auto top=threshold_top_benefits(items,k);\n        for(U i=0;i<items.size();++i){std::vector<I>\
    \ v;for(auto [x,y]:items)if(x<items[i].first&&y>0)v.push_back(y);std::sort(v.rbegin(),v.rend());v.resize(std::min<std::size_t>(v.size(),k));ck(top[i]==std::accumulate(v.begin(),v.end(),L(0)));}\n\
    \        a.resize(rd(15));for(auto&x:a)x=1+rd(13);L triples=0;for(auto x:a)for(auto\
    \ y:a)for(auto v:a)triples+=L(x)*y==v;ck(ordered_bag_product_triples(a)==triples);\n\
    \        n=1+rd(6);std::vector<W> p(n),limits(n);for(auto&x:p)x=I(rd(11))-5;for(auto&x:limits)x=rd(6);auto\
    \ anchor=anchor_distance_allocation(p,limits);\n        std::vector<W> expected,actual;for(W\
    \ x=-11;x<=11;++x){std::sort(limits.begin(),limits.end());do{bool fits=true;for(U\
    \ i=0;i<n;++i)fits&=std::abs(p[i]-x)<=limits[i];if(fits){expected.push_back(x);break;}}while(std::next_permutation(limits.begin(),limits.end()));}\n\
    \        W last=-100;for(auto [lo,hi]:anchor.intervals){ck(lo<=hi&&lo>last+1);last=hi;for(W\
    \ x=lo;x<=hi;++x)actual.push_back(x);}ck(actual==expected && anchor.count==expected.size());\n\
    \        std::vector<U> garden(rd(6));for(auto&x:garden)x=rd(7);U target=1+rd(6),extra=rd(9),full=rd(7),partial=rd(7);\n\
    \        auto score=[&](auto&&self,U i,U remaining,U count,U low)->L{if(i==garden.size())return\
    \ L(count)*full+(low==target?0:low*partial);\n            L best=0;for(U a=0;a<=remaining;++a){U\
    \ v=garden[i]+a;best=std::max(best,self(self,i+1,remaining-a,count+(v>=target),v<target?std::min(low,v):low));}return\
    \ best;};\n        ck(full_partial_garden_score(garden,extra,target,full,partial)==score(score,0,extra,0,target));\n\
    \        std::vector<std::pair<U,U>> types(rd(6));for(auto&[w,v]:types){w=1+rd(5);v=rd(12);}U\
    \ cap=rd(14);\n        auto pack=[&](auto&&self,U i,U left)->W{if(i==types.size())return\
    \ 0;auto [w,v]=types[i];W best=0;for(U cnt=0;cnt<=left/w;++cnt)best=std::max(best,W(cnt)*v-W(cnt)*cnt+self(self,i+1,left-cnt*w));return\
    \ best;};\n        ck(diminishing_item_knapsack(types,cap)==L(pack(pack,0,cap)));\n\
    \        std::vector<U>weights(rd(10));for(auto&w:weights)w=rd(6);U q=rd(24);auto\
    \ indices=pivotal_voting_coalitions(weights,q);for(U i=0;i<weights.size();++i){L\
    \ swings=0;\n            for(U s=0;s<(1U<<weights.size());++s)if(!(s>>i&1)){U\
    \ h=0;for(U j=0;j<weights.size();++j)if(s>>j&1)h+=weights[j];swings+=(h<q&&h+weights[i]>=q);}\n\
    \            ck(indices[i]==swings);}\n    }\n    for(U principal=0;principal<66;++principal)for(U\
    \ days=0;days<11;++days)for(U m=0;m<=7;++m){L best=0;for(U x=1;x<=principal+1;++x){U\
    \ r=principal;for(U i=0;i<days;++i)r-=std::min(r,std::max(r/x,m));if(!r)best=x;}\n\
    \        using K=InstallmentLimit::Kind;auto v=floor_installment_repayment(principal,days,m);ck(best==principal+1?v.kind==K::unlimited:best==0?v.kind==K::impossible:(v.kind==K::finite&&v.divisor==best));}\n\
    \    auto loan=floor_installment_repayment(UINT64_MAX,1,UINT64_MAX-1);ck(loan.kind==InstallmentLimit::Kind::finite&&loan.divisor==1);\n\
    \    std::vector<U>large{UINT32_MAX,UINT32_MAX-1,UINT32_MAX};ck(exact_half_sum_cuts(large).moves==3);\n\
    \    std::vector<U> zeros(60);zeros[59]=1;ck(pivotal_voting_coalitions(zeros,1)[59]==(L(1)<<59));\n\
    \    std::vector<W>pt{1000000000000000000LL},len{1000000000000000000LL};auto span=anchor_distance_allocation(pt,len);ck(span.count==2000000000000000001ULL\
    \ && span.intervals.front().first==0);\n    bool threw=false;try{std::vector<U>huge(2642246,1);(void)ordered_bag_product_triples(huge);}catch(std::overflow_error\
    \ const&){threw=true;}ck(threw);\n    std::cout<<checks<<\" independent and boundary\
    \ checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/LiveLimitOrderBook.hpp\"\n#include \"daily/algorithm/RecentFrequencyPops.hpp\"\
    \n#include \"daily/algorithm/ExactHalfSumCuts.hpp\"\n#include \"daily/algorithm/ThreeNutrientFloor.hpp\"\
    \n#include \"daily/algorithm/MatchingFacePairGame.hpp\"\n#include \"daily/algorithm/ThresholdTopBenefits.hpp\"\
    \n#include \"daily/algorithm/OrderedBagProductTriples.hpp\"\n#include \"daily/algorithm/AnchorDistanceAllocation.hpp\"\
    \n#include \"daily/algorithm/FullPartialGardenScore.hpp\"\n#include \"daily/algorithm/DiminishingItemKnapsack.hpp\"\
    \n#include \"daily/algorithm/PivotalVotingCoalitions.hpp\"\n#include \"daily/algorithm/FloorInstallmentRepayment.hpp\"\
    \n#include <algorithm>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    using namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using\
    \ W=std::int64_t;using B=std::uint8_t;\nstatic L checks=0;void ck(bool ok){++checks;if(!ok)throw\
    \ std::runtime_error(\"packet 09 case \"+std::to_string(checks));}\nint main(){\n\
    \    std::mt19937 rng(959573);auto rd=[&](U n)->U{return rng()%n;};\n    for(int\
    \ z=0;z<800;++z){\n        using S=LiveLimitOrderBook::Side;LiveLimitOrderBook\
    \ book;std::vector<U> buy,sell;RecentFrequencyPops stack;std::vector<I> tape;\n\
    \        for(int step=0;step<32;++step){bool b=bool(rd(2));U price=rd(9),amount=rd(6),filled=0;\n\
    \            for(U j=0;j<amount;++j){auto&other=b?sell:buy;auto it=b?std::min_element(other.begin(),other.end()):std::max_element(other.begin(),other.end());\n\
    \                if(it!=other.end()&&(b?*it<=price:*it>=price)){other.erase(it);++filled;}else(b?buy:sell).push_back(price);}\n\
    \            ck(book.submit(b?S::buy:S::sell,price,amount)==filled);ck(book.outstanding()==buy.size()+sell.size());std::optional<U>\
    \ bid,ask;if(!buy.empty())bid=*std::max_element(buy.begin(),buy.end());if(!sell.empty())ask=*std::min_element(sell.begin(),sell.end());\n\
    \            ck(bid==book.best_bid()&&ask==book.best_ask());\n            if(rd(3)){I\
    \ v=I(rd(7))-4;tape.push_back(v);stack.push(v);}else if(tape.empty())ck(!stack.pop());else{\n\
    \                std::map<I,U> f;for(auto x:tape)++f[x];std::size_t best=0;for(std::size_t\
    \ i=0;i<tape.size();++i)if(f[tape[i]]>=f[tape[best]])best=i;\n               \
    \ ck(stack.pop()==tape[best]);tape.erase(tape.begin()+std::ptrdiff_t(best));}\n\
    \            ck(stack.size()==tape.size());std::size_t maxf=0;for(auto x:tape)maxf=std::max(maxf,std::size_t(std::count(tape.begin(),tape.end(),x)));ck(stack.peak_frequency()==maxf);}\n\
    \        std::vector<U>a(rd(6));for(auto&x:a)x=rd(11);auto half=exact_half_sum_cuts(a);U\
    \ n=U(a.size()),factor=1U<<n;L original=std::accumulate(a.begin(),a.end(),L(0))*factor,res=0;\n\
    \        for(U i=0;i<n;++i){ck(half.per_item[i]<=n);res+=(L(a[i])*factor)>>half.per_item[i];}ck(2*res<=original);ck(std::accumulate(half.per_item.begin(),half.per_item.end(),std::size_t(0))==half.moves);\n\
    \        auto ok=[&](auto&&self,U i,U left,L total)->bool{if(i==n)return 2*total<=original;for(U\
    \ k=0;k<=left;++k)if(self(self,i+1,left-k,total+((L(a[i])*factor)>>k)))return\
    \ true;return false;};U moves=0;while(!ok(ok,0,moves,0))++moves;ck(half.moves==moves);\n\
    \        std::vector<NutrientFood> foods(rd(10));U budget=rd(14);for(auto&f:foods)f={B(rd(3)),rd(8),rd(12)};L\
    \ optimum=0;\n        for(U mask=0;mask<(1U<<foods.size());++mask){U cost=0;std::array<L,3>v{};for(U\
    \ i=0;i<foods.size();++i)if(mask>>i&1){cost+=foods[i].cost;v[foods[i].kind]+=foods[i].amount;}if(cost<=budget)optimum=std::max(optimum,*std::min_element(v.begin(),v.end()));}\n\
    \        ck(three_nutrient_floor(foods,budget)==optimum);\n        std::vector<std::pair<I,I>>\
    \ cards(rd(9));for(auto&[x,y]:cards){x=I(rd(5));y=I(rd(5));}\n        auto play=[&](auto&&self,auto\
    \ const& a)->bool{for(U i=0;i<a.size();++i)for(U j=i+1;j<a.size();++j)if(a[i].first==a[j].first||a[i].second==a[j].second){\n\
    \            auto b=a;b.erase(b.begin()+j);b.erase(b.begin()+i);if(!self(self,b))return\
    \ true;}\n            return false;};auto game=matching_face_pair_game(cards);ck(game.first_wins==play(play,cards));ck(bool(game.opening)==game.first_wins);\n\
    \        if(game.opening){auto [i,j]=*game.opening;ck(i<j&&j<cards.size()&&(cards[i].first==cards[j].first||cards[i].second==cards[j].second));cards.erase(cards.begin()+std::ptrdiff_t(j));cards.erase(cards.begin()+std::ptrdiff_t(i));ck(!play(play,cards));}\n\
    \        std::vector<std::pair<I,I>> items(rd(11));for(auto&[x,y]:items){x=I(rd(13))-6;y=I(rd(16))-6;}U\
    \ k=rd(10);auto top=threshold_top_benefits(items,k);\n        for(U i=0;i<items.size();++i){std::vector<I>\
    \ v;for(auto [x,y]:items)if(x<items[i].first&&y>0)v.push_back(y);std::sort(v.rbegin(),v.rend());v.resize(std::min<std::size_t>(v.size(),k));ck(top[i]==std::accumulate(v.begin(),v.end(),L(0)));}\n\
    \        a.resize(rd(15));for(auto&x:a)x=1+rd(13);L triples=0;for(auto x:a)for(auto\
    \ y:a)for(auto v:a)triples+=L(x)*y==v;ck(ordered_bag_product_triples(a)==triples);\n\
    \        n=1+rd(6);std::vector<W> p(n),limits(n);for(auto&x:p)x=I(rd(11))-5;for(auto&x:limits)x=rd(6);auto\
    \ anchor=anchor_distance_allocation(p,limits);\n        std::vector<W> expected,actual;for(W\
    \ x=-11;x<=11;++x){std::sort(limits.begin(),limits.end());do{bool fits=true;for(U\
    \ i=0;i<n;++i)fits&=std::abs(p[i]-x)<=limits[i];if(fits){expected.push_back(x);break;}}while(std::next_permutation(limits.begin(),limits.end()));}\n\
    \        W last=-100;for(auto [lo,hi]:anchor.intervals){ck(lo<=hi&&lo>last+1);last=hi;for(W\
    \ x=lo;x<=hi;++x)actual.push_back(x);}ck(actual==expected && anchor.count==expected.size());\n\
    \        std::vector<U> garden(rd(6));for(auto&x:garden)x=rd(7);U target=1+rd(6),extra=rd(9),full=rd(7),partial=rd(7);\n\
    \        auto score=[&](auto&&self,U i,U remaining,U count,U low)->L{if(i==garden.size())return\
    \ L(count)*full+(low==target?0:low*partial);\n            L best=0;for(U a=0;a<=remaining;++a){U\
    \ v=garden[i]+a;best=std::max(best,self(self,i+1,remaining-a,count+(v>=target),v<target?std::min(low,v):low));}return\
    \ best;};\n        ck(full_partial_garden_score(garden,extra,target,full,partial)==score(score,0,extra,0,target));\n\
    \        std::vector<std::pair<U,U>> types(rd(6));for(auto&[w,v]:types){w=1+rd(5);v=rd(12);}U\
    \ cap=rd(14);\n        auto pack=[&](auto&&self,U i,U left)->W{if(i==types.size())return\
    \ 0;auto [w,v]=types[i];W best=0;for(U cnt=0;cnt<=left/w;++cnt)best=std::max(best,W(cnt)*v-W(cnt)*cnt+self(self,i+1,left-cnt*w));return\
    \ best;};\n        ck(diminishing_item_knapsack(types,cap)==L(pack(pack,0,cap)));\n\
    \        std::vector<U>weights(rd(10));for(auto&w:weights)w=rd(6);U q=rd(24);auto\
    \ indices=pivotal_voting_coalitions(weights,q);for(U i=0;i<weights.size();++i){L\
    \ swings=0;\n            for(U s=0;s<(1U<<weights.size());++s)if(!(s>>i&1)){U\
    \ h=0;for(U j=0;j<weights.size();++j)if(s>>j&1)h+=weights[j];swings+=(h<q&&h+weights[i]>=q);}\n\
    \            ck(indices[i]==swings);}\n    }\n    for(U principal=0;principal<66;++principal)for(U\
    \ days=0;days<11;++days)for(U m=0;m<=7;++m){L best=0;for(U x=1;x<=principal+1;++x){U\
    \ r=principal;for(U i=0;i<days;++i)r-=std::min(r,std::max(r/x,m));if(!r)best=x;}\n\
    \        using K=InstallmentLimit::Kind;auto v=floor_installment_repayment(principal,days,m);ck(best==principal+1?v.kind==K::unlimited:best==0?v.kind==K::impossible:(v.kind==K::finite&&v.divisor==best));}\n\
    \    auto loan=floor_installment_repayment(UINT64_MAX,1,UINT64_MAX-1);ck(loan.kind==InstallmentLimit::Kind::finite&&loan.divisor==1);\n\
    \    std::vector<U>large{UINT32_MAX,UINT32_MAX-1,UINT32_MAX};ck(exact_half_sum_cuts(large).moves==3);\n\
    \    std::vector<U> zeros(60);zeros[59]=1;ck(pivotal_voting_coalitions(zeros,1)[59]==(L(1)<<59));\n\
    \    std::vector<W>pt{1000000000000000000LL},len{1000000000000000000LL};auto span=anchor_distance_allocation(pt,len);ck(span.count==2000000000000000001ULL\
    \ && span.intervals.front().first==0);\n    bool threw=false;try{std::vector<U>huge(2642246,1);(void)ordered_bag_product_triples(huge);}catch(std::overflow_error\
    \ const&){threw=true;}ck(threw);\n    std::cout<<checks<<\" independent and boundary\
    \ checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LiveLimitOrderBook.hpp
  - daily/algorithm/RecentFrequencyPops.hpp
  - daily/algorithm/ExactHalfSumCuts.hpp
  - daily/algorithm/ThreeNutrientFloor.hpp
  - daily/algorithm/MatchingFacePairGame.hpp
  - daily/algorithm/ThresholdTopBenefits.hpp
  - daily/algorithm/OrderedBagProductTriples.hpp
  - daily/algorithm/AnchorDistanceAllocation.hpp
  - daily/algorithm/FullPartialGardenScore.hpp
  - daily/algorithm/DiminishingItemKnapsack.hpp
  - daily/algorithm/PivotalVotingCoalitions.hpp
  - daily/algorithm/FloorInstallmentRepayment.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_09.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_09.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_09.cpp
- /library/tests/multiset_expansion_09.cpp.html
title: tests/multiset_expansion_09.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BaseDoubleToppingCost.hpp
    title: "\u4E00\u3064\u306E\u30D9\u30FC\u30B9\u3068\u5404\u4E8C\u53E3\u307E\u3067\
      \u306E\u30C8\u30C3\u30D4\u30F3\u30B0\u3067\u76EE\u6A19\u4FA1\u683C\u306B\u8FD1\
      \u3065\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CappedCheckoutLanes.hpp
    title: "\u9078\u3079\u308B\u30EC\u30B8\u6570\u3092\u5236\u9650\u3057\u3066\u6307\
      \u5B9A\u500B\u6570\u306E\u7CBE\u7B97\u304C\u7D42\u308F\u308B\u6700\u521D\u306E\
      \u6642\u523B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CompleteTwoDistanceMarks.hpp
    title: "\u5B9A\u898F\u306B\u4E8C\u7A2E\u985E\u306E\u6E2C\u308C\u308B\u8DDD\u96E2\
      \u3092\u6700\u5C11\u306E\u5370\u3067\u8FFD\u52A0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExercisePlateStackMoves.hpp
    title: "\u9806\u306B\u6307\u5B9A\u3055\u308C\u308B\u30D7\u30EC\u30FC\u30C8\u306E\
      \u591A\u91CD\u96C6\u5408\u3092\u6700\u5C11\u306E\u7A4D\u307F\u964D\u308D\u3057\
      \u3067\u7528\u610F\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FreshBatchServiceOrders.hpp
    title: "\u30B0\u30EB\u30FC\u30D7\u306E\u6700\u521D\u306E\u5BA2\u306B\u65B0\u54C1\
      \u306E\u7BB1\u3092\u6E21\u305B\u308B\u56DE\u6570\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NearestSpareIntegerSeats.hpp
    title: "\u5404\u5E0C\u671B\u756A\u53F7\u306B\u6700\u3082\u8FD1\u3044\u672A\u5272\
      \u5F53\u306E\u6574\u6570\u67A0\u3092\u53D6\u308A\u51FA\u3059"
  - icon: ':warning:'
    path: daily/algorithm/NthPeriodicServiceStart.hpp
    title: "\u540C\u6642\u306B\u958B\u3044\u305F\u5468\u671F\u7A93\u53E3\u3067\u6307\
      \u5B9A\u756A\u306E\u5BA2\u304C\u547C\u3070\u308C\u308B\u6642\u523B\u3068\u62C5\
      \u5F53\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PositionalBallotRankings.hpp
    title: "\u5404\u9806\u4F4D\u306E\u5F97\u7968\u6570\u3092\u4E0A\u4F4D\u304B\u3089\
      \u6BD4\u3079\u3066\u5168\u5019\u88DC\u3092\u9806\u4F4D\u4ED8\u3051\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RankedTeamBuildingCount.hpp
    title: "\u5F37\u3055\u9806\u306B\u4E00\u5BFE\u4E00\u3067\u5168\u54E1\u52DD\u3064\
      \u4E8C\u30C1\u30FC\u30E0\u306E\u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ShoppingOfferBaskets.hpp
    title: "\u8907\u6570\u306E\u5546\u54C1\u306E\u6570\u91CF\u6307\u5B9A\u3092\u8A70\
      \u3081\u5408\u308F\u305B\u5272\u5F15\u3067\u6700\u5B89\u8CFC\u5165\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TeachOneSharedLanguage.hpp
    title: "\u4EA4\u6D41\u3067\u304D\u306A\u3044\u53CB\u4EBA\u5BFE\u306B\u5171\u901A\
      \u8A9E\u3092\u4E00\u3064\u6559\u3048\u3066\u5168\u5BFE\u3092\u3064\u306A\u3050"
  - icon: ':warning:'
    path: daily/algorithm/WeightQuotaTalentRatio.hpp
    title: "\u6700\u4F4E\u7DCF\u91CD\u91CF\u3092\u6E80\u305F\u3057\u306A\u304C\u3089\
      \u5358\u4F4D\u91CD\u91CF\u3042\u305F\u308A\u306E\u80FD\u529B\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CappedCheckoutLanes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedCheckoutLanes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CheckoutLane{std::uint32_t capacity,per_item,setup;};\n\
    inline std::optional<std::uint64_t> earliest_capped_checkout(std::span<const CheckoutLane>\
    \ lanes,std::size_t r,std::uint64_t goal){\n    using U=std::uint64_t;U hi=0;for(auto\
    \ x:lanes){if(!x.per_item)throw std::invalid_argument(\"positive processing time\"\
    );hi=std::max(hi,U(x.setup)+U(x.capacity)*x.per_item);}if(!goal)return 0;\n  \
    \  r=std::min(r,lanes.size());auto enough=[&](U time){std::vector<U> capacity;capacity.reserve(lanes.size());for(auto\
    \ x:lanes)capacity.push_back(time<x.setup?0:std::min<U>(x.capacity,(time-x.setup)/x.per_item));\n\
    \        std::sort(capacity.rbegin(),capacity.rend());U need=goal;for(std::size_t\
    \ i=0;i<r;++i){if(capacity[i]>=need)return true;need-=capacity[i];}return false;};\n\
    \    if(!enough(hi))return std::nullopt;\n    U lo=0;while(lo<hi){U m=lo+(hi-lo)/2;if(enough(m))hi=m;else\
    \ lo=m+1;}return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExercisePlateStackMoves.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExercisePlateStackMoves.hpp.html\n\
    #line 16 \"daily/algorithm/ExercisePlateStackMoves.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t exercise_plate_stack_moves(std::span<const std::vector<std::uint32_t>>\
    \ counts){\n    using U=std::uint64_t;auto n=counts.size();if(!n)return 0;auto\
    \ w=counts[0].size();U all=0;for(auto const& row:counts){if(row.size()!=w)throw\
    \ std::invalid_argument(\"equal row widths\");for(auto x:row){if(x>std::numeric_limits<U>::max()/2-all)throw\
    \ std::overflow_error(\"total repetitions\");all+=x;}}\n    std::vector<std::vector<U>>\
    \ common(n,std::vector<U>(n)),dp=common;for(std::size_t i=0;i<n;++i){auto mn=counts[i];for(std::size_t\
    \ j=i;j<n;++j){U sum=0;for(std::size_t k=0;k<w;++k){mn[k]=std::min(mn[k],counts[j][k]);sum+=mn[k];}common[i][j]=sum;}}\n\
    \    for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){auto\
    \ r=l+len-1;if(l==r){dp[l][r]=2*common[l][r];continue;}U best=std::numeric_limits<U>::max();\n\
    \        for(auto k=l;k<r;++k)best=std::min(best,dp[l][k]+dp[k+1][r]-2*common[l][r]);\n\
    \        dp[l][r]=best;}\n    return dp[0][n-1];\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/FreshBatchServiceOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FreshBatchServiceOrders.hpp.html\n\
    #line 16 \"daily/algorithm/FreshBatchServiceOrders.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct FreshBatchOrder{std::size_t happy=0;std::vector<std::size_t> order;};\n\
    inline FreshBatchOrder fresh_batch_service_orders(std::span<const std::uint32_t>\
    \ sizes,std::uint32_t b,std::size_t state_limit=2000000){\n    if(!b||b>64||!state_limit)throw\
    \ std::invalid_argument(\"box size or state limit\");\n    if(sizes.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"group count\");\n    std::vector<std::vector<std::size_t>>\
    \ ids(b);for(std::size_t i=0;i<sizes.size();++i){if(!sizes[i])throw std::invalid_argument(\"\
    positive group\");ids[sizes[i]%b].push_back(i);}\n    std::vector<std::size_t>\
    \ stride(b);std::size_t states=1;for(std::size_t r=1;r<b;++r){auto radix=ids[r].size()+1;if(!radix||states>state_limit/radix)throw\
    \ std::length_error(\"count-state limit\");stride[r]=states;states*=radix;}\n\
    \    std::vector<std::uint32_t> dp(states);std::vector<std::uint8_t> from(states);for(std::size_t\
    \ s=0;s<states;++s){std::uint64_t sum=0;for(std::size_t r=1;r<b;++r)sum+=(s/stride[r]%(ids[r].size()+1))*r;\n\
    \        for(std::size_t r=1;r<b;++r)if(s/stride[r]%(ids[r].size()+1)<ids[r].size()){auto\
    \ next=s+stride[r];auto v=dp[s]+(sum%b==0);if(!from[next]||v>dp[next]){dp[next]=v;from[next]=std::uint8_t(r);}}}\n\
    \    FreshBatchOrder out{ids[0].size()+dp.back(),ids[0]};std::vector<std::size_t>\
    \ rev;for(std::size_t s=states-1;s;){auto r=from[s];rev.push_back(ids[r].back());ids[r].pop_back();s-=stride[r];}out.order.insert(out.order.end(),rev.rbegin(),rev.rend());return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TeachOneSharedLanguage.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TeachOneSharedLanguage.hpp.html\n\
    #line 16 \"daily/algorithm/TeachOneSharedLanguage.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SharedLanguagePlan{std::optional<std::size_t> language;std::vector<std::size_t>\
    \ teach;};\ninline std::optional<SharedLanguagePlan> teach_one_shared_language(std::size_t\
    \ languages,std::span<const std::vector<std::size_t>> known,std::span<const std::pair<std::size_t,std::size_t>>\
    \ friends_){\n    std::vector<std::vector<std::size_t>> a(known.begin(),known.end());for(auto&v:a){for(auto\
    \ x:v)if(x>=languages)throw std::out_of_range(\"language\");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());}\n\
    \    std::vector<bool> need(a.size());for(auto [u,v]:friends_){if(u>=a.size()||v>=a.size())throw\
    \ std::out_of_range(\"friend\");\n        std::size_t i=0,j=0;while(i<a[u].size()&&j<a[v].size()&&a[u][i]!=a[v][j]){if(a[u][i]<a[v][j])++i;else\
    \ ++j;}if(i==a[u].size()||j==a[v].size()){need[u]=true;need[v]=true;}}\n    if(std::none_of(need.begin(),need.end(),[](bool\
    \ x){return x;}))return SharedLanguagePlan{};\n    if(!languages)return std::nullopt;\n\
    \    std::vector<std::size_t> count(languages);for(std::size_t i=0;i<a.size();++i)if(need[i])for(auto\
    \ x:a[i])++count[x];\n    auto lang=std::size_t(std::max_element(count.begin(),count.end())-count.begin());SharedLanguagePlan\
    \ out{lang,{}};for(std::size_t i=0;i<a.size();++i)if(need[i]&&!std::binary_search(a[i].begin(),a[i].end(),lang))out.teach.push_back(i);return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BaseDoubleToppingCost.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BaseDoubleToppingCost.hpp.html\n\
    #line 16 \"daily/algorithm/BaseDoubleToppingCost.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DessertSelection{std::uint64_t cost;std::size_t base;std::vector<std::uint8_t>\
    \ copies;};\ninline std::optional<DessertSelection> base_double_topping_cost(std::span<const\
    \ std::uint32_t> bases,std::span<const std::uint32_t> extras,std::uint64_t target){\n\
    \    using U=std::uint64_t;if(extras.size()>22)throw std::length_error(\"at most\
    \ 22 toppings\");if(bases.empty())return std::nullopt;\n    auto enumerate=[&](std::size_t\
    \ l,std::size_t h){std::vector<std::pair<U,std::uint32_t>> s{{0,0}};std::uint32_t\
    \ stride=1;for(auto i=l;i<h;++i){auto n=s.size();s.reserve(n*3);for(std::size_t\
    \ j=0;j<n;++j){auto [v,c]=s[j];s.emplace_back(v+extras[i],c+stride);s.emplace_back(v+2*U(extras[i]),c+2*stride);}stride*=3;}return\
    \ s;};\n    auto mid=extras.size()/2;auto left=enumerate(0,mid),right=enumerate(mid,extras.size());std::sort(right.begin(),right.end());std::uint32_t\
    \ lc=0,rc=0;DessertSelection out{bases[0],0,std::vector<std::uint8_t>(extras.size())};\n\
    \    auto diff=[&](U x){return x<=target?target-x:x-target;};for(std::size_t i=0;i<bases.size();++i)for(auto\
    \ [ls,lcode]:left){U fixed=ls+bases[i],goal=target>fixed?target-fixed:0;\n   \
    \     auto it=std::lower_bound(right.begin(),right.end(),std::pair<U,std::uint32_t>{goal,0});auto\
    \ try_it=[&](auto q){U sum=fixed+q->first;if(diff(sum)<diff(out.cost)||(diff(sum)==diff(out.cost)&&sum<out.cost)){out.cost=sum;out.base=i;lc=lcode;rc=q->second;}};\n\
    \        if(it!=right.end())try_it(it);\n        if(it!=right.begin())try_it(--it);}\n\
    \    for(std::size_t i=0;i<extras.size();++i){auto&code=i<mid?lc:rc;out.copies[i]=std::uint8_t(code%3);code/=3;}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ShoppingOfferBaskets.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ShoppingOfferBaskets.hpp.html\n\
    #line 16 \"daily/algorithm/ShoppingOfferBaskets.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BasketOffer{std::vector<std::uint32_t> quantities;std::uint32_t price;};\n\
    inline std::uint64_t shopping_offer_baskets(std::span<const std::uint32_t> unit,std::span<const\
    \ std::uint32_t> needs,std::span<const BasketOffer> offers,std::size_t state_limit=2000000){\n\
    \    using U=std::uint64_t;if(unit.size()!=needs.size())throw std::invalid_argument(\"\
    price and need dimensions\");if(!state_limit)throw std::length_error(\"state limit\"\
    );\n    auto n=needs.size();std::vector<std::size_t> stride(n);U states=1;for(std::size_t\
    \ i=0;i<n;++i){stride[i]=std::size_t(states);U radix=U(needs[i])+1;if(radix>std::min<U>(state_limit,std::numeric_limits<std::uint32_t>::max())/states)throw\
    \ std::length_error(\"purchase states\");states*=radix;}\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ valid;for(std::size_t o=0;o<offers.size();++o){auto const& v=offers[o].quantities;if(v.size()!=n)throw\
    \ std::invalid_argument(\"offer dimensions\");bool ok=true;std::size_t offset=0;\n\
    \        for(std::size_t i=0;i<n;++i){if(v[i]>needs[i]){ok=false;break;}offset+=stride[i]*v[i];}if(ok&&offset)valid.emplace_back(o,offset);}\n\
    \    std::vector<U> dp(states);std::vector<std::uint32_t> q(n);for(std::size_t\
    \ s=1;s<states;++s){U price=0;for(std::size_t i=0;i<n;++i){q[i]=std::uint32_t(s/stride[i]%(U(needs[i])+1));price+=U(q[i])*unit[i];}\n\
    \        for(auto [j,offset]:valid){bool fits=true;for(std::size_t i=0;i<n;++i)if(q[i]<offers[j].quantities[i]){fits=false;break;}if(fits)price=std::min(price,dp[s-offset]+offers[j].price);}dp[s]=price;}\n\
    \    return dp.back();\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PositionalBallotRankings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PositionalBallotRankings.hpp.html\n\
    #line 16 \"daily/algorithm/PositionalBallotRankings.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PositionalRanking{std::vector<std::size_t> order;std::vector<std::vector<std::size_t>>\
    \ frequency;};\ninline PositionalRanking positional_ballot_rankings(std::size_t\
    \ n,std::span<const std::vector<std::size_t>> ballots){\n    PositionalRanking\
    \ out{std::vector<std::size_t>(n),std::vector<std::vector<std::size_t>>(n,std::vector<std::size_t>(n))};std::iota(out.order.begin(),out.order.end(),std::size_t(0));\n\
    \    for(auto const& b:ballots){if(b.size()!=n)throw std::invalid_argument(\"\
    complete ballot\");std::vector<bool> seen(n);for(std::size_t i=0;i<n;++i){auto\
    \ v=b[i];if(v>=n||seen[v])throw std::invalid_argument(\"ballot permutation\");seen[v]=true;++out.frequency[v][i];}}\n\
    \    std::sort(out.order.begin(),out.order.end(),[&](auto i,auto j){return out.frequency[i]!=out.frequency[j]?out.frequency[i]>out.frequency[j]:i<j;});return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightQuotaTalentRatio.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightQuotaTalentRatio.hpp.html\n\
    #line 16 \"daily/algorithm/WeightQuotaTalentRatio.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> weight_quota_talent_ratio(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> items,std::uint32_t w,std::uint32_t\
    \ scale=1000,std::size_t state_limit=2000000){\n    using U=std::uint64_t;using\
    \ W=std::int64_t;if(!w||!scale)throw std::invalid_argument(\"positive capacity\
    \ and scale\");if(U(w)+1>state_limit)throw std::length_error(\"weight quota table\"\
    );\n    U sw=0,sv=0,hi=0;constexpr U lim=std::numeric_limits<W>::max();for(auto\
    \ [weight,v]:items){if(!weight)throw std::invalid_argument(\"positive weight\"\
    );U points=U(scale)*v;\n        if(weight>lim-sw||points>lim-sv)throw std::overflow_error(\"\
    ratio arithmetic\");\n        sw+=weight;sv+=points;hi=std::max(hi,points/weight);}\n\
    \    if(sw<w)return std::nullopt;\n    if(hi>lim/sw)throw std::overflow_error(\"\
    ratio comparison sum\");\n    auto can=[&](U r){constexpr auto low=std::numeric_limits<W>::min();std::vector<W>\
    \ dp(std::size_t(w)+1,low);dp[0]=0;\n        for(auto [weight,v]:items){W value=W(U(v)*scale)-W(r*weight);for(std::size_t\
    \ j=dp.size();j--;)if(dp[j]!=low){auto to=std::min<U>(w,U(j)+weight);dp[to]=std::max(dp[to],dp[j]+value);}}return\
    \ dp[w]>=0;};\n    U lo=0;while(lo<hi){U diff=hi-lo,mid=lo+diff/2+diff%2;if(can(mid))lo=mid;else\
    \ hi=mid-1;}return lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RankedTeamBuildingCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedTeamBuildingCount.hpp.html\n\
    #line 16 \"daily/algorithm/RankedTeamBuildingCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t ranked_team_building_count(std::span<const std::int32_t>\
    \ own,std::span<const std::int32_t> rival,std::size_t k,std::uint32_t mod=1000000009){\n\
    \    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );if(!k)return 1%mod;\n    auto n=own.size(),m=rival.size();if(k>std::min(n,m))return\
    \ 0;if(n==std::numeric_limits<std::size_t>::max()||m==std::numeric_limits<std::size_t>::max()||n+1>std::numeric_limits<std::size_t>::max()/(m+1))throw\
    \ std::length_error(\"selection table\");\n    std::vector<std::int32_t>a(own.begin(),own.end()),b(rival.begin(),rival.end());std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());\n\
    \    auto w=m+1;std::vector<std::uint32_t> previous((n+1)*w,1%mod),next(previous.size());\n\
    \    for(std::size_t t=1;t<=k;++t){std::fill(next.begin(),next.end(),0);for(std::size_t\
    \ i=t;i<=n;++i)for(std::size_t j=t;j<=m;++j){auto id=i*w+j;\n            U v=U(next[id-w])+next[id-1]+mod-next[id-w-1];if(a[i-1]>b[j-1])v+=previous[id-w-1];next[id]=std::uint32_t(v%mod);}\n\
    \        previous.swap(next);}\n    return previous.back();\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/NearestSpareIntegerSeats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestSpareIntegerSeats.hpp.html\n\
    #line 7 \"daily/algorithm/NearestSpareIntegerSeats.hpp\"\n#include <iterator>\n\
    #line 17 \"daily/algorithm/NearestSpareIntegerSeats.hpp\"\n\nnamespace eez::daily\
    \ {\nclass NearestSpareIntegerSeats{\n    using W=std::int64_t;using U=std::uint64_t;std::map<W,W>\
    \ free_;\npublic:\n    explicit NearestSpareIntegerSeats(std::span<const std::pair<W,W>>\
    \ intervals){std::vector<std::pair<W,W>> v(intervals.begin(),intervals.end());std::sort(v.begin(),v.end());\n\
    \        for(auto [l,r]:v){if(l>r)throw std::invalid_argument(\"invalid closed\
    \ interval\");if(!free_.empty()){auto& last=free_.rbegin()->second;if(l<=last||(last!=std::numeric_limits<W>::max()&&l==last+1)){last=std::max(last,r);continue;}}free_.emplace(l,r);}}\n\
    \    std::optional<W> take(W x){if(free_.empty())return std::nullopt;auto after=free_.upper_bound(x),it=after;W\
    \ chosen;\n        if(after==free_.begin())chosen=after->first;else{auto before=std::prev(after);if(x<=before->second){it=before;chosen=x;}\n\
    \            else if(after==free_.end()||U(x)-U(before->second)<=U(after->first)-U(x)){it=before;chosen=before->second;}else\
    \ chosen=after->first;}\n        auto [l,r]=*it;free_.erase(it);if(l<chosen)free_.emplace(l,chosen-1);if(chosen<r)free_.emplace(chosen+1,r);return\
    \ chosen;}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NthPeriodicServiceStart.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NthPeriodicServiceStart.hpp.html\n\
    #line 16 \"daily/algorithm/NthPeriodicServiceStart.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct PeriodicServiceStart{std::uint64_t time;std::size_t server;};\ninline\
    \ std::optional<PeriodicServiceStart> nth_periodic_service_start(std::span<const\
    \ std::uint64_t> periods,std::uint64_t ordinal){\n    using U=std::uint64_t;if(!ordinal)throw\
    \ std::invalid_argument(\"positive ordinal\");for(auto p:periods)if(!p)throw std::invalid_argument(\"\
    positive period\");if(periods.empty())return std::nullopt;\n    auto reached=[&](U\
    \ t){U left=ordinal;for(auto p:periods){U q=t/p;if(q>=left-1)return true;left-=q+1;}return\
    \ false;};\n    U lo=0,hi=std::numeric_limits<U>::max();if(!reached(hi))throw\
    \ std::overflow_error(\"service time\");while(lo<hi){U mid=lo+(hi-lo)/2;if(reached(mid))hi=mid;else\
    \ lo=mid+1;}\n    U rank=ordinal;if(lo)for(auto p:periods)rank-=1+(lo-1)/p;\n\
    \    for(std::size_t i=0;i<periods.size();++i)if(lo%periods[i]==0&&!--rank)return\
    \ PeriodicServiceStart{lo,i};\n    throw std::logic_error(\"periodic rank lost\"\
    );\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CompleteTwoDistanceMarks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTwoDistanceMarks.hpp.html\n\
    #line 16 \"daily/algorithm/CompleteTwoDistanceMarks.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint32_t> complete_two_distance_marks(std::span<const\
    \ std::uint32_t> marks,std::uint32_t l,std::uint32_t dx,std::uint32_t dy){\n \
    \   using U=std::uint64_t;if(!dx||!dy||dx>l||dy>l)throw std::invalid_argument(\"\
    distances in 1..length\");std::set<std::uint32_t> old(marks.begin(),marks.end());\n\
    \    if(!old.contains(0)||!old.contains(l)||*old.rbegin()>l)throw std::invalid_argument(\"\
    both endpoints in bounded marks\");\n    auto partner=[&](std::uint32_t p,std::uint32_t\
    \ d){return (p>=d&&old.contains(p-d))||(U(p)+d<=l&&old.contains(p+d));};bool x=false,y=false;for(auto\
    \ p:old){x|=partner(p,dx);y|=partner(p,dy);}\n    if(x&&y)return {};\n    if(!x&&y)return\
    \ {dx};\n    if(x&&!y)return {dy};\n    for(auto p:old){if(p>=dx&&partner(p-dx,dy))return\
    \ {p-dx};if(U(p)+dx<=l&&partner(p+dx,dy))return {p+dx};}\n    return {dx,dy};\n\
    }\n} // namespace eez::daily\n#line 13 \"tests/multiset_expansion_12_samples.cpp\"\
    \n#include <iostream>\n#include <string>\n#include <string_view>\nusing namespace\
    \ eez::daily;using U=std::uint32_t;using L=std::uint64_t;using W=std::int64_t;using\
    \ I=std::int32_t;\nint main(int argc,char**argv){if(argc!=2)return 1;std::string_view\
    \ id=argv[1];U n;std::cin>>n;\n    if(id==\"bit_party\"||id==\"weightlifting\"\
    ||id==\"fresh_chocolate\"||id==\"final_exam\"||id==\"haircut\"){\n        for(U\
    \ tc=1;tc<=n;++tc){std::cout<<\"Case #\"<<tc<<\": \";if(id==\"bit_party\"){U r,b,c;std::cin>>r>>b>>c;std::vector<CheckoutLane>a(c);for(auto&v:a)std::cin>>v.capacity>>v.per_item>>v.setup;std::cout<<earliest_capped_checkout(a,r,b).value();}\n\
    \            else if(id==\"weightlifting\"){U n,w;std::cin>>n>>w;std::vector<std::vector<U>>v(n,std::vector<U>(w));for(auto&row:v)for(auto&x:row)std::cin>>x;std::cout<<exercise_plate_stack_moves(v);}\n\
    \            else if(id==\"fresh_chocolate\"){U n,p;std::cin>>n>>p;std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<fresh_batch_service_orders(a,p).happy;}\n\
    \            else if(id==\"final_exam\"){U n,m;std::cin>>n>>m;std::vector<std::pair<W,W>>\
    \ z(n);for(auto&[a,b]:z)std::cin>>a>>b;NearestSpareIntegerSeats seats(z);for(U\
    \ i=0;i<m;++i){W x;std::cin>>x;std::cout<<seats.take(x).value()<<' ';}}\n    \
    \        else{U b;L n;std::cin>>b>>n;std::vector<L>p(b);for(auto&x:p)std::cin>>x;std::cout<<nth_periodic_service_start(p,n).value().server+1;}std::cout<<'\\\
    n';}return 0;}\n    if(id==\"cf479d\"){U l,x,y;std::cin>>l>>x>>y;std::vector<U>\
    \ marks(n);for(auto&v:marks)std::cin>>v;auto add=complete_two_distance_marks(marks,l,x,y);std::set<U>\
    \ all(marks.begin(),marks.end());for(auto v:add)if(v>l||!all.insert(v).second)return\
    \ 2;for(auto d:{x,y}){bool ok=false;for(auto p:all)if(p>=d&&all.contains(p-d))ok=true;if(!ok)return\
    \ 2;}std::cout<<add.size();}\n    else if(id==\"usaco_talent\"){U quota;std::cin>>quota;std::vector<std::pair<U,U>>\
    \ a(n);for(auto&[w,v]:a)std::cin>>w>>v;std::cout<<weight_quota_talent_ratio(a,quota).value();}\n\
    \    else if(id==\"usaco_team\"){U m,k;std::cin>>m>>k;std::vector<I>a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<ranked_team_building_count(a,b,k);}\n\
    \    else if(id==\"lc1733\"){U people,f;std::cin>>people>>f;std::vector<std::vector<std::size_t>>\
    \ known(people);std::vector<std::pair<std::size_t,std::size_t>> pair(f);for(auto&row:known){U\
    \ len;std::cin>>len;row.resize(len);for(auto&v:row){std::cin>>v;--v;}}for(auto&[i,j]:pair){std::cin>>i>>j;--i;--j;}std::cout<<teach_one_shared_language(n,known,pair).value().teach.size();}\n\
    \    else if(id==\"lc1774\"){U m,target;std::cin>>m>>target;std::vector<U>a(n),b(m);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<base_double_topping_cost(a,b,target).value().cost;}\n\
    \    else if(id==\"lc638\"){U f;std::cin>>f;std::vector<U>unit(n),need(n);for(auto&x:unit)std::cin>>x;for(auto&x:need)std::cin>>x;std::vector<BasketOffer>offers(f);for(auto&o:offers){o.quantities.resize(n);for(auto&v:o.quantities)std::cin>>v;std::cin>>o.price;}std::cout<<shopping_offer_baskets(unit,need,offers);}\n\
    \    else if(id==\"lc1366\"){std::vector<std::string> votes(n);for(auto&s:votes)std::cin>>s;auto\
    \ names=votes.at(0);std::sort(names.begin(),names.end());std::vector<std::vector<std::size_t>>\
    \ ranked(n);for(U i=0;i<n;++i)for(char c:votes[i])ranked[i].push_back(names.find(c));for(auto\
    \ i:positional_ballot_rankings(names.size(),ranked).order)std::cout<<names[i];}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  code: "#include \"daily/algorithm/CappedCheckoutLanes.hpp\"\n#include \"daily/algorithm/ExercisePlateStackMoves.hpp\"\
    \n#include \"daily/algorithm/FreshBatchServiceOrders.hpp\"\n#include \"daily/algorithm/TeachOneSharedLanguage.hpp\"\
    \n#include \"daily/algorithm/BaseDoubleToppingCost.hpp\"\n#include \"daily/algorithm/ShoppingOfferBaskets.hpp\"\
    \n#include \"daily/algorithm/PositionalBallotRankings.hpp\"\n#include \"daily/algorithm/WeightQuotaTalentRatio.hpp\"\
    \n#include \"daily/algorithm/RankedTeamBuildingCount.hpp\"\n#include \"daily/algorithm/NearestSpareIntegerSeats.hpp\"\
    \n#include \"daily/algorithm/NthPeriodicServiceStart.hpp\"\n#include \"daily/algorithm/CompleteTwoDistanceMarks.hpp\"\
    \n#include <iostream>\n#include <string>\n#include <string_view>\nusing namespace\
    \ eez::daily;using U=std::uint32_t;using L=std::uint64_t;using W=std::int64_t;using\
    \ I=std::int32_t;\nint main(int argc,char**argv){if(argc!=2)return 1;std::string_view\
    \ id=argv[1];U n;std::cin>>n;\n    if(id==\"bit_party\"||id==\"weightlifting\"\
    ||id==\"fresh_chocolate\"||id==\"final_exam\"||id==\"haircut\"){\n        for(U\
    \ tc=1;tc<=n;++tc){std::cout<<\"Case #\"<<tc<<\": \";if(id==\"bit_party\"){U r,b,c;std::cin>>r>>b>>c;std::vector<CheckoutLane>a(c);for(auto&v:a)std::cin>>v.capacity>>v.per_item>>v.setup;std::cout<<earliest_capped_checkout(a,r,b).value();}\n\
    \            else if(id==\"weightlifting\"){U n,w;std::cin>>n>>w;std::vector<std::vector<U>>v(n,std::vector<U>(w));for(auto&row:v)for(auto&x:row)std::cin>>x;std::cout<<exercise_plate_stack_moves(v);}\n\
    \            else if(id==\"fresh_chocolate\"){U n,p;std::cin>>n>>p;std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<fresh_batch_service_orders(a,p).happy;}\n\
    \            else if(id==\"final_exam\"){U n,m;std::cin>>n>>m;std::vector<std::pair<W,W>>\
    \ z(n);for(auto&[a,b]:z)std::cin>>a>>b;NearestSpareIntegerSeats seats(z);for(U\
    \ i=0;i<m;++i){W x;std::cin>>x;std::cout<<seats.take(x).value()<<' ';}}\n    \
    \        else{U b;L n;std::cin>>b>>n;std::vector<L>p(b);for(auto&x:p)std::cin>>x;std::cout<<nth_periodic_service_start(p,n).value().server+1;}std::cout<<'\\\
    n';}return 0;}\n    if(id==\"cf479d\"){U l,x,y;std::cin>>l>>x>>y;std::vector<U>\
    \ marks(n);for(auto&v:marks)std::cin>>v;auto add=complete_two_distance_marks(marks,l,x,y);std::set<U>\
    \ all(marks.begin(),marks.end());for(auto v:add)if(v>l||!all.insert(v).second)return\
    \ 2;for(auto d:{x,y}){bool ok=false;for(auto p:all)if(p>=d&&all.contains(p-d))ok=true;if(!ok)return\
    \ 2;}std::cout<<add.size();}\n    else if(id==\"usaco_talent\"){U quota;std::cin>>quota;std::vector<std::pair<U,U>>\
    \ a(n);for(auto&[w,v]:a)std::cin>>w>>v;std::cout<<weight_quota_talent_ratio(a,quota).value();}\n\
    \    else if(id==\"usaco_team\"){U m,k;std::cin>>m>>k;std::vector<I>a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<ranked_team_building_count(a,b,k);}\n\
    \    else if(id==\"lc1733\"){U people,f;std::cin>>people>>f;std::vector<std::vector<std::size_t>>\
    \ known(people);std::vector<std::pair<std::size_t,std::size_t>> pair(f);for(auto&row:known){U\
    \ len;std::cin>>len;row.resize(len);for(auto&v:row){std::cin>>v;--v;}}for(auto&[i,j]:pair){std::cin>>i>>j;--i;--j;}std::cout<<teach_one_shared_language(n,known,pair).value().teach.size();}\n\
    \    else if(id==\"lc1774\"){U m,target;std::cin>>m>>target;std::vector<U>a(n),b(m);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<base_double_topping_cost(a,b,target).value().cost;}\n\
    \    else if(id==\"lc638\"){U f;std::cin>>f;std::vector<U>unit(n),need(n);for(auto&x:unit)std::cin>>x;for(auto&x:need)std::cin>>x;std::vector<BasketOffer>offers(f);for(auto&o:offers){o.quantities.resize(n);for(auto&v:o.quantities)std::cin>>v;std::cin>>o.price;}std::cout<<shopping_offer_baskets(unit,need,offers);}\n\
    \    else if(id==\"lc1366\"){std::vector<std::string> votes(n);for(auto&s:votes)std::cin>>s;auto\
    \ names=votes.at(0);std::sort(names.begin(),names.end());std::vector<std::vector<std::size_t>>\
    \ ranked(n);for(U i=0;i<n;++i)for(char c:votes[i])ranked[i].push_back(names.find(c));for(auto\
    \ i:positional_ballot_rankings(names.size(),ranked).order)std::cout<<names[i];}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/CappedCheckoutLanes.hpp
  - daily/algorithm/ExercisePlateStackMoves.hpp
  - daily/algorithm/FreshBatchServiceOrders.hpp
  - daily/algorithm/TeachOneSharedLanguage.hpp
  - daily/algorithm/BaseDoubleToppingCost.hpp
  - daily/algorithm/ShoppingOfferBaskets.hpp
  - daily/algorithm/PositionalBallotRankings.hpp
  - daily/algorithm/WeightQuotaTalentRatio.hpp
  - daily/algorithm/RankedTeamBuildingCount.hpp
  - daily/algorithm/NearestSpareIntegerSeats.hpp
  - daily/algorithm/NthPeriodicServiceStart.hpp
  - daily/algorithm/CompleteTwoDistanceMarks.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_12_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_12_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_12_samples.cpp
- /library/tests/multiset_expansion_12_samples.cpp.html
title: tests/multiset_expansion_12_samples.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DisjointPreferencePairCount.hpp
    title: "\u5171\u901A\u306E\u597D\u7269\u304C\u4E00\u3064\u3082\u306A\u3044\u4E8C\
      \u4EBA\u306E\u7D44\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GreedyCoinVariety.hpp
    title: "\u8CAA\u6B32\u306A\u6255\u3044\u51FA\u3057\u3067\u6700\u591A\u7A2E\u985E\
      \u306E\u984D\u9762\u3092\u5F97\u308B\u91D1\u984D\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingMultibagSelections.hpp
    title: "\u5404\u888B\u304B\u3089\u4E00\u54C1\u305A\u3064\u53B3\u5BC6\u306A\u6607\
      \u9806\u306B\u9078\u3076\u65B9\u6CD5\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LargestRemainderSeats.hpp
    title: "\u4EBA\u6570\u6BD4\u306B\u5F93\u3044\u4F59\u308A\u9806\u3067\u6574\u6570\
      \u306E\u67A0\u6570\u3092\u914D\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MarketClearingPrice.hpp
    title: "\u4F9B\u7D66\u304C\u9700\u8981\u306B\u8FFD\u3044\u3064\u304F\u6700\u5C0F\
      \u306E\u6574\u6570\u4FA1\u683C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneDrinkFruitFeast.hpp
    title: "\u4E00\u5EA6\u3060\u3051\u6E80\u8179\u5EA6\u3092\u534A\u5206\u306B\u3057\
      \u4E8C\u7A2E\u985E\u306E\u679C\u7269\u3092\u98DF\u3079\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReferenceCopyErrorReduction.hpp
    title: "\u5171\u901A\u306E\u53C2\u7167\u5024\u304B\u3089\u8907\u88FD\u3057\u3066\
      \u7D76\u5BFE\u8AA4\u5DEE\u306E\u7DCF\u548C\u3092\u4E0B\u3052\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TopPairSumReceipts.hpp
    title: "\u7570\u306A\u308B\u5DE6\u53F3\u306E\u7D44\u304B\u3089\u4E0A\u4F4D K \u4EF6\
      \u306E\u548C\u306E\u7DCF\u984D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TopTradingHouseCycles.hpp
    title: "\u5404\u4EBA\u304C\u73FE\u5728\u306E\u7B2C\u4E00\u5E0C\u671B\u3092\u6307\
      \u3057\u3066\u4F4F\u5B85\u3092\u30B5\u30A4\u30AF\u30EB\u4EA4\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TransferableRunoffBallots.hpp
    title: "\u9806\u4F4D\u7968\u3092\u79FB\u8B72\u3057\u6700\u4E0B\u4F4D\u3092\u540C\
      \u6642\u9664\u5916\u3059\u308B\u9078\u6319\u3092\u96C6\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRuleCardDuel.hpp
    title: "\u5927\u5C0F\u4E8C\u7A2E\u985E\u306E\u52DD\u5229\u6761\u4EF6\u306B\u624B\
      \u672D\u3092\u632F\u308A\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WalletAndTillExchange.hpp
    title: "\u6709\u9650\u306E\u8CA1\u5E03\u304B\u3089\u652F\u6255\u3044\u3001\u91E3\
      \u92AD\u3082\u542B\u3081\u305F\u53D7\u6E21\u679A\u6570\u3092\u6700\u5C0F\u5316\
      \u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ReferenceCopyErrorReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReferenceCopyErrorReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ReferenceCopyPlan{std::uint64_t\
    \ error;std::vector<std::pair<std::size_t,std::int32_t>> copies;};\ninline ReferenceCopyPlan\
    \ reduce_by_reference_copy(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ pairs,std::span<const std::int32_t> references,std::size_t k){\n    using I=std::int32_t;using\
    \ U=std::uint64_t;std::vector<I> catalog(references.begin(),references.end());std::sort(catalog.begin(),catalog.end());\n\
    \    std::vector<std::tuple<U,std::size_t,I>> gains;ReferenceCopyPlan plan{0,{}};\n\
    \    auto distance=[](I x,I y)->U{auto s=std::int64_t(x)-y;return s<0?-s:s;};\n\
    \    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];U loss=distance(a,b);\n\
    \        if(loss>std::numeric_limits<U>::max()-plan.error)throw std::overflow_error(\"\
    initial error\");\n        plan.error+=loss;I best=a;auto it=std::lower_bound(catalog.begin(),catalog.end(),b);\n\
    \        if(it!=catalog.end() && distance(*it,b)<distance(best,b))best=*it;\n\
    \        if(it!=catalog.begin() && distance(*(it-1),b)<distance(best,b))best=*(it-1);\n\
    \        U gain=loss-distance(best,b);if(gain)gains.emplace_back(gain,i,best);\n\
    \    }\n    std::sort(gains.rbegin(),gains.rend());\n    for(std::size_t j=0;j<std::min(k,gains.size());++j){auto\
    \ [gain,i,v]=gains[j];plan.error-=gain;plan.copies.emplace_back(i,v);}\n    return\
    \ plan;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WalletAndTillExchange.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WalletAndTillExchange.hpp.html\n\
    #line 7 \"daily/algorithm/WalletAndTillExchange.hpp\"\n#include <optional>\n#line\
    \ 12 \"daily/algorithm/WalletAndTillExchange.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::pair<std::uint64_t,std::uint32_t>> wallet_till_exchange(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> wallet,std::span<const std::uint32_t>\
    \ till,std::uint32_t price,std::uint32_t budget=2000000){\n    using L=std::uint64_t;using\
    \ U=std::uint32_t;L sum=0;for(auto [v,c]:wallet){if(!v)throw std::invalid_argument(\"\
    wallet denomination\");auto value=L(v)*c;if(value>budget-sum)throw std::length_error(\"\
    wallet DP budget\");sum+=value;}\n    for(auto v:till)if(!v)throw std::invalid_argument(\"\
    till denomination\");\n    if(price>sum)return std::nullopt;\n    constexpr L\
    \ inf=std::numeric_limits<L>::max()/4;\n    if(sum>=std::vector<L>().max_size())throw\
    \ std::length_error(\"wallet array\");\n    std::vector<L> paid(std::size_t(sum)+1,inf),back(std::size_t(sum-price)+1,inf);paid[0]=0;back[0]=0;\n\
    \    for(auto [v,c]:wallet)for(L size=1;c;size*=2){\n        auto batch=std::min<L>(size,c);c-=U(batch);L\
    \ delta=batch*v;\n        for(L x=sum;x>=delta;--x)paid[x]=std::min(paid[x],paid[x-delta]+batch);\n\
    \    }\n    for(auto v:till)for(L x=v;x<back.size();++x)back[x]=std::min(back[x],back[x-v]+1);\n\
    \    std::optional<std::pair<L,U>> best;\n    for(L x=price;x<=sum;++x)if(paid[x]<inf\
    \ && back[x-price]<inf){auto p=std::pair{paid[x]+back[x-price],U(x)};if(!best||p<*best)best=p;}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GreedyCoinVariety.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCoinVariety.hpp.html\n\
    #line 9 \"daily/algorithm/GreedyCoinVariety.hpp\"\n\nnamespace eez::daily {\n\
    inline std::pair<std::uint64_t,std::vector<std::uint32_t>> greedy_coin_variety(std::span<const\
    \ std::uint32_t> coins){\n    std::vector<std::uint32_t> a(coins.begin(),coins.end()),keep;std::sort(a.begin(),a.end());\n\
    \    if(a.empty() || a.front()!=1 || std::adjacent_find(a.begin(),a.end())!=a.end())throw\
    \ std::invalid_argument(\"distinct denominations including one required\");\n\
    \    std::uint64_t sum=0;for(std::size_t i=0;i<a.size();++i)if(i+1==a.size() ||\
    \ sum+a[i]<a[i+1]){sum+=a[i];keep.push_back(a[i]);}\n    return {sum,std::move(keep)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TopTradingHouseCycles.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TopTradingHouseCycles.hpp.html\n\
    #line 5 \"daily/algorithm/TopTradingHouseCycles.hpp\"\n#include <queue>\n#line\
    \ 8 \"daily/algorithm/TopTradingHouseCycles.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::size_t> top_trading_houses(const std::vector<std::vector<std::size_t>>&\
    \ preferences){\n    const auto n=preferences.size();std::vector<std::size_t>\
    \ stamp(n,n),pointer(n),assigned(n,n),to(n),degree(n);\n    for(std::size_t i=0;i<n;++i){if(preferences[i].size()!=n)throw\
    \ std::invalid_argument(\"complete ranking required\");\n        for(auto h:preferences[i]){if(h>=n||stamp[h]==i)throw\
    \ std::invalid_argument(\"bad house preference\");stamp[h]=i;}}\n    std::size_t\
    \ left=n;\n    while(left){\n        std::fill(degree.begin(),degree.end(),0);\n\
    \        for(std::size_t i=0;i<n;++i)if(assigned[i]==n){auto& p=pointer[i];while(assigned[preferences[i][p]]!=n)++p;to[i]=preferences[i][p];++degree[to[i]];}\n\
    \        std::queue<std::size_t> q;for(std::size_t i=0;i<n;++i)if(assigned[i]==n\
    \ && !degree[i])q.push(i);\n        while(!q.empty()){auto j=to[q.front()];q.pop();if(!--degree[j])q.push(j);}\n\
    \        for(std::size_t i=0;i<n;++i)if(assigned[i]==n && degree[i]){assigned[i]=to[i];--left;}\n\
    \    }return assigned;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LargestRemainderSeats.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRemainderSeats.hpp.html\n\
    #line 7 \"daily/algorithm/LargestRemainderSeats.hpp\"\n#include <numeric>\n#line\
    \ 11 \"daily/algorithm/LargestRemainderSeats.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint32_t> largest_remainder_seats(std::span<const std::uint32_t>\
    \ weights,std::uint32_t h){\n    using U=std::uint64_t;std::vector<std::uint32_t>\
    \ seats(weights.size());if(!h)return seats;U total=0;\n    for(auto w:weights){if(w>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"population\");total+=w;}\n    if(!total)throw std::invalid_argument(\"\
    no population\");\n    std::vector<U> r(weights.size());std::vector<std::size_t>\
    \ order(weights.size());std::iota(order.begin(),order.end(),std::size_t{0});auto\
    \ left=h;\n    for(std::size_t i=0;i<weights.size();++i){U product=U(weights[i])*h;seats[i]=std::uint32_t(product/total);r[i]=product%total;left-=seats[i];}\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return r[i]!=r[j]?r[i]>r[j]:i<j;});\n\
    \    for(std::size_t i=0;i<left;++i)++seats[order[i]];\n    return seats;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/TransferableRunoffBallots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TransferableRunoffBallots.hpp.html\n\
    #line 8 \"daily/algorithm/TransferableRunoffBallots.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RunoffResult{std::vector<std::size_t> winners;std::vector<std::vector<std::size_t>>\
    \ eliminated;};\ninline RunoffResult transferable_runoff(std::size_t candidates,const\
    \ std::vector<std::vector<std::size_t>>& ballots){\n    const auto n=candidates,b=ballots.size();std::vector<std::size_t>\
    \ mark(n,b),cursor(b);std::vector<bool> alive(n,true);\n    std::vector<std::vector<std::size_t>>\
    \ voters(n);RunoffResult out;\n    for(std::size_t j=0;j<b;++j){const auto& row=ballots[j];if(row.size()!=n)throw\
    \ std::invalid_argument(\"full ballot required\");\n        for(auto v:row){if(v>=n||mark[v]==j)throw\
    \ std::invalid_argument(\"ballot must be a permutation\");mark[v]=j;}if(n)voters[row[0]].push_back(j);}\n\
    \    while(n){\n        std::size_t low=std::numeric_limits<std::size_t>::max(),high=0;\n\
    \        for(std::size_t i=0;i<n;++i)if(alive[i]){low=std::min(low,voters[i].size());high=std::max(high,voters[i].size());}\n\
    \        if(low==high || high>b/2){for(std::size_t i=0;i<n;++i)if(alive[i]&&voters[i].size()==high)out.winners.push_back(i);break;}\n\
    \        auto& gone=out.eliminated.emplace_back();\n        for(std::size_t i=0;i<n;++i)if(alive[i]\
    \ && voters[i].size()==low){alive[i]=false;gone.push_back(i);}\n        for(auto\
    \ i:gone){for(auto j:voters[i]){auto& p=cursor[j];while(!alive[ballots[j][p]])++p;voters[ballots[j][p]].push_back(j);}\n\
    \            std::vector<std::size_t>().swap(voters[i]);}\n    }return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OneDrinkFruitFeast.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDrinkFruitFeast.hpp.html\n\
    #line 8 \"daily/algorithm/OneDrinkFruitFeast.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint32_t one_drink_feast(std::uint32_t cap,std::uint32_t a,std::uint32_t\
    \ b){\n    if(!a||!b)throw std::invalid_argument(\"positive fruit needed\");\n\
    \    if(std::uint64_t(cap)+1>std::vector<bool>().max_size())throw std::length_error(\"\
    fullness table\");\n    std::vector<bool> before(std::size_t(cap)+1),after(before);before[0]=true;\n\
    \    auto closure=[&](std::vector<bool>& state){for(std::uint64_t x=0;x<=cap;++x)if(state[x]){if(a<=cap-x)state[x+a]=true;if(b<=cap-x)state[x+b]=true;}};\n\
    \    closure(before);for(std::uint64_t x=0;x<=cap;++x)if(before[x])after[x/2]=true;\n\
    \    closure(after);for(std::uint32_t x=cap;;--x)if(before[x]||after[x])return\
    \ x;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPreferencePairCount.hpp.html\n\
    #line 4 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\n#include <array>\n\
    #line 8 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\n#include <map>\n\
    #line 12 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t disjoint_five_preference_pairs(std::span<const std::array<std::uint32_t,5>>\
    \ lists){\n    if(lists.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many participants\");\n    using A=std::array<std::uint32_t,5>;std::map<std::pair<unsigned,A>,std::uint32_t>\
    \ counts;std::uint64_t answer=0;\n    for(std::size_t i=0;i<lists.size();++i){auto\
    \ v=lists[i];std::sort(v.begin(),v.end());\n        if(std::adjacent_find(v.begin(),v.end())!=v.end())throw\
    \ std::invalid_argument(\"five distinct labels required\");\n        std::int64_t\
    \ compatible=0;\n        for(unsigned mask=1;mask<32;++mask){A key{};unsigned\
    \ k=0;for(unsigned j=0;j<5;++j)if(mask>>j&1U)key[k++]=v[j];\n            auto&\
    \ c=counts[{k,key}];compatible+=k%2?std::int64_t(c):-std::int64_t(c);++c;}\n \
    \       answer+=i-static_cast<std::size_t>(compatible);\n    }return answer;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IncreasingMultibagSelections.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingMultibagSelections.hpp.html\n\
    #line 8 \"daily/algorithm/IncreasingMultibagSelections.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t increasing_multibag_count(const std::vector<std::vector<std::int32_t>>&\
    \ bags,std::uint64_t mod){\n    if(!mod)throw std::invalid_argument(\"positive\
    \ modulus\");\n    if(bags.empty())return 1%mod;\n    auto plus=[&](std::uint64_t\
    \ a,std::uint64_t b){return a>=mod-b?a-(mod-b):a+b;};\n    std::vector<std::int32_t>\
    \ prev;std::vector<std::uint64_t> dp;\n    for(std::size_t stage=0;stage<bags.size();++stage){\n\
    \        auto current=bags[stage];if(current.empty())return 0;std::sort(current.begin(),current.end());\n\
    \        std::vector<std::uint64_t> next(current.size(),1%mod);\n        if(stage){std::uint64_t\
    \ sum=0;std::size_t p=0;\n            for(std::size_t j=0;j<current.size();++j){while(p<prev.size()\
    \ && prev[p]<current[j]){sum=plus(sum,dp[p]);++p;}next[j]=sum;}}\n        prev.swap(current);dp.swap(next);\n\
    \    }std::uint64_t total=0;for(auto x:dp)total=plus(total,x);return total;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TopPairSumReceipts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TopPairSumReceipts.hpp.html\n\
    #line 11 \"daily/algorithm/TopPairSumReceipts.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> top_pair_sum_total(std::span<const std::uint32_t>\
    \ left,std::span<const std::uint32_t> right,std::uint64_t k){\n    using U=std::uint64_t;constexpr\
    \ U limit=std::numeric_limits<U>::max(),maxn=std::numeric_limits<std::uint32_t>::max();\n\
    \    if(left.size()>maxn || right.size()>maxn)throw std::length_error(\"pair bag\"\
    );\n    if(k>U(left.size())*right.size())return std::nullopt;\n    if(!k)return\
    \ 0;\n    std::vector<std::uint32_t> b(right.begin(),right.end());std::sort(b.begin(),b.end());\n\
    \    auto first=[&](U x,U t){return std::size_t(std::lower_bound(b.begin(),b.end(),t>x?t-x:0)-b.begin());};\n\
    \    auto at_least=[&](U t){U cnt=0;for(auto x:left){cnt+=b.size()-first(x,t);if(cnt>=k)return\
    \ true;}return false;};\n    U lo=0,hi=U(*std::max_element(left.begin(),left.end()))+b.back();\n\
    \    while(lo<hi){U t=lo+(hi-lo+1)/2;if(at_least(t))lo=t;else hi=t-1;}\n    std::vector<U>\
    \ sums(b.size()+1);for(std::size_t i=0;i<b.size();++i)sums[i+1]=sums[i]+b[i];\n\
    \    U used=0,total=0;auto add=[&](U amount){if(amount>limit-total)throw std::overflow_error(\"\
    pair total\");total+=amount;};\n    for(U x:left){auto p=first(x,lo+1);U count=b.size()-p;used+=count;add(count*x);add(sums.back()-sums[p]);}\n\
    \    if(k>used && lo>(limit-total)/(k-used))throw std::overflow_error(\"pair total\"\
    );\n    return total+(k-used)*lo;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoRuleCardDuel.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRuleCardDuel.hpp.html\n\
    #line 10 \"daily/algorithm/TwoRuleCardDuel.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ SignedDuelPlan{std::size_t wins;std::vector<std::size_t> cards;};\ninline SignedDuelPlan\
    \ high_low_card_duels(std::span<const std::int32_t> high,std::span<const std::int32_t>\
    \ low,std::span<const std::int32_t> hand){\n    const auto n=hand.size();if(high.size()>n\
    \ || low.size()!=n-high.size())throw std::invalid_argument(\"round count\");\n\
    \    std::vector<std::size_t> ids(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return hand[i]<hand[j];});SignedDuelPlan p{0,std::vector<std::size_t>(n,n)};\n\
    \    auto phase=[&](auto foes,std::vector<std::size_t> deck,std::size_t off,bool\
    \ higher){\n        std::vector<std::size_t> ord(foes.size());std::iota(ord.begin(),ord.end(),std::size_t{0});\n\
    \        std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return higher?foes[i]<foes[j]:foes[i]>foes[j];});if(!higher)std::reverse(deck.begin(),deck.end());\n\
    \        std::size_t next=0;std::vector<std::size_t> spare;\n        for(auto\
    \ i:ord){while(next<deck.size() && !(higher?hand[deck[next]]>foes[i]:hand[deck[next]]<foes[i]))spare.push_back(deck[next++]);\n\
    \            if(next<deck.size()){p.cards[off+i]=deck[next++];++p.wins;}}\n  \
    \      for(auto i:ord)if(p.cards[off+i]==n){p.cards[off+i]=spare.back();spare.pop_back();}\n\
    \    };\n    phase(high,std::vector<std::size_t>(ids.begin()+low.size(),ids.end()),0,true);\n\
    \    phase(low,std::vector<std::size_t>(ids.begin(),ids.begin()+low.size()),high.size(),false);\n\
    \    return p;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MarketClearingPrice.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MarketClearingPrice.hpp.html\n\
    #line 8 \"daily/algorithm/MarketClearingPrice.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint64_t smallest_clearing_price(std::span<const std::uint32_t> asks,std::span<const\
    \ std::uint32_t> bids){\n    if(bids.empty())return 0;\n    std::vector<std::uint64_t>\
    \ points;for(auto s:asks)points.push_back(s);for(auto b:bids)points.push_back(std::uint64_t(b)+1);\n\
    \    std::sort(points.begin(),points.end());return points[bids.size()-1];\n}\n\
    } // namespace eez::daily\n#line 15 \"tests/multiset_expansion_05.cpp\"\n#include\
    \ <bit>\n#include <cassert>\n#line 18 \"tests/multiset_expansion_05.cpp\"\n#include\
    \ <iostream>\n#line 21 \"tests/multiset_expansion_05.cpp\"\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;\nusing U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using V=std::vector<U>;\nint main(){\n    unsigned count=0;auto\
    \ check=[&](bool v){assert(v);++count;};std::mt19937 mt(53009);\n    auto next=[&](U\
    \ k){return U(mt()%k);};\n    for(unsigned rep=0;rep<550;++rep){\n        unsigned\
    \ n=1+next(6),m=next(5),k=next(n+1);\n        std::vector<std::pair<I,I>> ab(n);for(auto&[a,b]:ab){a=int(next(12))-6;b=int(next(12))-6;}\n\
    \        std::vector<I> ref(m);for(auto&v:ref)v=int(next(12))-6;\n        auto\
    \ cost=[&](auto& rec,U i,U left)->U{if(i==n)return 0;const auto [a,b]=ab[i];\n\
    \            U best=U(std::abs(a-b))+rec(rec,i+1,left);if(left)for(auto v:ref)best=std::min(best,U(std::abs(v-b))+rec(rec,i+1,left-1));\n\
    \            return best;\n        };\n        auto copy=reduce_by_reference_copy(ab,ref,k);check(copy.error==cost(cost,0,k)\
    \ && copy.copies.size()<=k);\n        std::set<std::size_t> changed;for(auto [i,v]:copy.copies){check(changed.insert(i).second\
    \ && std::find(ref.begin(),ref.end(),v)!=ref.end());ab[i].first=v;}\n        L\
    \ err=0;for(auto [a,b]:ab)err+=std::abs(a-b);check(err==copy.error);\n       \
    \ std::vector<std::pair<U,U>> wallet;V till,coins;U sum=0;for(U j=0;j<next(4)+1;++j){U\
    \ d=1+next(6),c=next(3);wallet.emplace_back(d,c);for(U z=0;z<c;++z)coins.push_back(d);sum+=d*c;}\n\
    \        for(U j=0;j<m;++j)till.push_back(1+next(6));\n        U price=next(22);std::vector<int>\
    \ back(sum+1,-1);std::queue<U> queue;back[0]=0;queue.push(0);\n        while(!queue.empty()){auto\
    \ x=queue.front();queue.pop();for(auto v:till)if(x+v<=sum && back[x+v]<0){back[x+v]=back[x]+1;queue.push(x+v);}}\n\
    \        std::optional<std::pair<L,U>> bestpay;\n        for(unsigned mask=0;mask<(1u<<coins.size());++mask){U\
    \ paid=0;for(U j=0;j<coins.size();++j)if(mask>>j&1)paid+=coins[j];if(paid<price\
    \ || back[paid-price]<0)continue;\n            auto trial=std::pair{L(std::popcount(mask)+back[paid-price]),paid};if(!bestpay\
    \ || trial<*bestpay)bestpay=trial;}\n        check(wallet_till_exchange(wallet,till,price)==bestpay);\n\
    \        std::set<U> cd{1};for(U j=0;j<n;++j)cd.insert(2+next(25));coins.assign(cd.begin(),cd.end());auto\
    \ [amount,chosen]=greedy_coin_variety(coins);\n        auto greedy=[&](L x){V\
    \ v;for(auto it=coins.rbegin();it!=coins.rend();++it){if(x>=*it)v.push_back(*it);x%=*it;}std::reverse(v.begin(),v.end());return\
    \ v;};\n        std::size_t optimum=0;for(U x=0;x<4*coins.back();++x)optimum=std::max(optimum,greedy(x).size());\n\
    \        check(greedy(amount)==chosen && chosen.size()==optimum);\n        std::vector<std::vector<std::size_t>>\
    \ prefs(n,std::vector<std::size_t>(n)),rank=prefs;\n        for(U i=0;i<n;++i){std::iota(prefs[i].begin(),prefs[i].end(),std::size_t{0});std::shuffle(prefs[i].begin(),prefs[i].end(),mt);for(U\
    \ j=0;j<n;++j)rank[i][prefs[i][j]]=j;}\n        auto assignment=top_trading_houses(prefs);check(std::set<std::size_t>(assignment.begin(),assignment.end()).size()==n);\n\
    \        for(unsigned mask=1;mask<(1u<<n);++mask){V members;for(U i=0;i<n;++i)if(mask>>i&1)members.push_back(i);auto\
    \ houses=members;bool block=false;\n            do{bool weak=true,strict=false;for(U\
    \ j=0;j<houses.size();++j){auto i=members[j];auto newrank=rank[i][houses[j]],oldrank=rank[i][assignment[i]];weak&=newrank<=oldrank;strict|=newrank<oldrank;}block|=weak&&strict;}while(std::next_permutation(houses.begin(),houses.end()));check(!block);}\n\
    \        V weights(n);int total=0;for(auto&v:weights){v=next(6);total+=int(v);}if(!total){weights[0]=1;++total;}U\
    \ seats=next(7);\n        auto seats_actual=largest_remainder_seats(weights,seats);int\
    \ bestscore=INT32_MAX;V bestseats,picked(n);\n        auto allocate=[&](auto&\
    \ rec,U i,U left)->void{\n            if(i==n){if(left)return;int score=0;for(U\
    \ j=0;j<n;++j){int z=int(picked[j])*total-int(weights[j]*seats);score+=z*z;}\n\
    \                if(score<bestscore || (score==bestscore && picked>bestseats)){bestscore=score;bestseats=picked;}return;}\n\
    \            for(U s=0;s<=left;++s){picked[i]=s;rec(rec,i+1,left-s);}\n      \
    \  };allocate(allocate,0,seats);check(bestseats==seats_actual);\n        std::vector<std::vector<std::size_t>>\
    \ ballots;for(U j=0,b=next(10);j<b;++j)ballots.push_back(prefs[next(n)]);\n  \
    \      auto runoff=transferable_runoff(n,ballots);\n        std::vector<bool>\
    \ alive(n,true);std::vector<std::vector<std::size_t>> rounds;std::vector<std::size_t>\
    \ winners;\n        for(;;){V votes(n);for(auto& r:ballots)for(auto i:r)if(alive[i]){++votes[i];break;}\n\
    \            U lo=10000,hi=0;for(U i=0;i<n;++i)if(alive[i]){lo=std::min(lo,votes[i]);hi=std::max(hi,votes[i]);}\n\
    \            if(lo==hi || hi>ballots.size()/2){for(U i=0;i<n;++i)if(alive[i] &&\
    \ votes[i]==hi)winners.push_back(i);break;}\n            std::vector<std::size_t>\
    \ gone;for(U i=0;i<n;++i)if(alive[i] && votes[i]==lo){gone.push_back(i);alive[i]=false;}rounds.push_back(gone);\n\
    \        }\n        check(runoff.winners==winners && runoff.eliminated==rounds);\n\
    \        U t=next(50),a=1+next(12),b=1+next(12),feast=0;std::set<std::pair<U,bool>>\
    \ seen;std::queue<std::pair<U,bool>> q;q.emplace(0,false);\n        while(!q.empty()){auto\
    \ [s,drank]=q.front();q.pop();if(!seen.emplace(s,drank).second)continue;feast=std::max(feast,s);\n\
    \            if(s+a<=t)q.emplace(s+a,drank);\n            if(s+b<=t)q.emplace(s+b,drank);\n\
    \            if(!drank)q.emplace(s/2,true);}\n        check(one_drink_feast(t,a,b)==feast);\n\
    \        std::vector<std::array<U,5>> favorites(n);for(auto& row:favorites){std::set<U>\
    \ s;while(s.size()<5)s.insert(next(14));std::copy(s.begin(),s.end(),row.begin());std::shuffle(row.begin(),row.end(),mt);}\n\
    \        U disjoint=0;for(U i=0;i<n;++i)for(U j=0;j<i;++j){U common=0;for(auto\
    \ v:favorites[i])common+=(std::find(favorites[j].begin(),favorites[j].end(),v)!=favorites[j].end());disjoint+=!common;}\n\
    \        check(disjoint_five_preference_pairs(favorites)==disjoint);\n       \
    \ std::vector<std::vector<I>> bags(next(6));for(auto& row:bags){row.resize(next(5));for(auto&v:row)v=int(next(12))-6;}U\
    \ mod=1+next(18);\n        auto layered=[&](auto&rec,U i,int last)->U{if(i==bags.size())return\
    \ 1;U s=0;for(auto v:bags[i])if(v>last)s+=rec(rec,i+1,v);return s;};\n       \
    \ check(increasing_multibag_count(bags,mod)==layered(layered,0,-100)%mod);\n \
    \       V x(n),y(m);for(auto&v:x)v=next(12);for(auto&v:y)v=next(12);V all;for(auto\
    \ u:x)for(auto v:y)all.push_back(u+v);std::sort(all.rbegin(),all.rend());\n  \
    \      k=next(all.size()+3);auto ps=top_pair_sum_total(x,y,k);check(bool(ps)==(k<=all.size()));if(ps)check(*ps==std::accumulate(all.begin(),all.begin()+k,L{0}));\n\
    \        U clear=0;while(std::count_if(x.begin(),x.end(),[&](U v){return v<=clear;})<std::count_if(y.begin(),y.end(),[&](U\
    \ v){return v>=clear;}))++clear;\n        check(smallest_clearing_price(x,y)==clear);\n\
    \        std::vector<I> h(n),foes(n);for(auto&v:h)v=int(next(12))-6;for(auto&v:foes)v=int(next(12))-6;U\
    \ split=next(n+1);std::span<const I> f=foes;\n        auto duel=high_low_card_duels(f.first(split),f.subspan(split),h);auto\
    \ win=[&](const auto& permutation){U score=0;for(U j=0;j<n;++j)score+=j<split?h[permutation[j]]>foes[j]:h[permutation[j]]<foes[j];return\
    \ score;};\n        V ord(n);std::iota(ord.begin(),ord.end(),0u);U maxwins=0;do{maxwins=std::max(maxwins,win(ord));}while(std::next_permutation(ord.begin(),ord.end()));\n\
    \        check(duel.wins==maxwins && win(duel.cards)==maxwins && std::set<std::size_t>(duel.cards.begin(),duel.cards.end()).size()==n);\n\
    \    }\n    std::vector<std::vector<I>> large(40);for(U i=0;i<40;++i)large[i].assign(4,i);check(increasing_multibag_count(large,UINT64_MAX)==65536);\n\
    \    V no,bid{UINT32_MAX};check(smallest_clearing_price(no,bid)==L(UINT32_MAX)+1);\n\
    \    std::cout<<count<<\" independent and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ReferenceCopyErrorReduction.hpp\"\n#include \"\
    daily/algorithm/WalletAndTillExchange.hpp\"\n#include \"daily/algorithm/GreedyCoinVariety.hpp\"\
    \n#include \"daily/algorithm/TopTradingHouseCycles.hpp\"\n#include \"daily/algorithm/LargestRemainderSeats.hpp\"\
    \n#include \"daily/algorithm/TransferableRunoffBallots.hpp\"\n#include \"daily/algorithm/OneDrinkFruitFeast.hpp\"\
    \n#include \"daily/algorithm/DisjointPreferencePairCount.hpp\"\n#include \"daily/algorithm/IncreasingMultibagSelections.hpp\"\
    \n#include \"daily/algorithm/TopPairSumReceipts.hpp\"\n#include \"daily/algorithm/TwoRuleCardDuel.hpp\"\
    \n#include \"daily/algorithm/MarketClearingPrice.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <iostream>\n#include <numeric>\n#include <queue>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;\nusing U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using V=std::vector<U>;\nint main(){\n    unsigned count=0;auto\
    \ check=[&](bool v){assert(v);++count;};std::mt19937 mt(53009);\n    auto next=[&](U\
    \ k){return U(mt()%k);};\n    for(unsigned rep=0;rep<550;++rep){\n        unsigned\
    \ n=1+next(6),m=next(5),k=next(n+1);\n        std::vector<std::pair<I,I>> ab(n);for(auto&[a,b]:ab){a=int(next(12))-6;b=int(next(12))-6;}\n\
    \        std::vector<I> ref(m);for(auto&v:ref)v=int(next(12))-6;\n        auto\
    \ cost=[&](auto& rec,U i,U left)->U{if(i==n)return 0;const auto [a,b]=ab[i];\n\
    \            U best=U(std::abs(a-b))+rec(rec,i+1,left);if(left)for(auto v:ref)best=std::min(best,U(std::abs(v-b))+rec(rec,i+1,left-1));\n\
    \            return best;\n        };\n        auto copy=reduce_by_reference_copy(ab,ref,k);check(copy.error==cost(cost,0,k)\
    \ && copy.copies.size()<=k);\n        std::set<std::size_t> changed;for(auto [i,v]:copy.copies){check(changed.insert(i).second\
    \ && std::find(ref.begin(),ref.end(),v)!=ref.end());ab[i].first=v;}\n        L\
    \ err=0;for(auto [a,b]:ab)err+=std::abs(a-b);check(err==copy.error);\n       \
    \ std::vector<std::pair<U,U>> wallet;V till,coins;U sum=0;for(U j=0;j<next(4)+1;++j){U\
    \ d=1+next(6),c=next(3);wallet.emplace_back(d,c);for(U z=0;z<c;++z)coins.push_back(d);sum+=d*c;}\n\
    \        for(U j=0;j<m;++j)till.push_back(1+next(6));\n        U price=next(22);std::vector<int>\
    \ back(sum+1,-1);std::queue<U> queue;back[0]=0;queue.push(0);\n        while(!queue.empty()){auto\
    \ x=queue.front();queue.pop();for(auto v:till)if(x+v<=sum && back[x+v]<0){back[x+v]=back[x]+1;queue.push(x+v);}}\n\
    \        std::optional<std::pair<L,U>> bestpay;\n        for(unsigned mask=0;mask<(1u<<coins.size());++mask){U\
    \ paid=0;for(U j=0;j<coins.size();++j)if(mask>>j&1)paid+=coins[j];if(paid<price\
    \ || back[paid-price]<0)continue;\n            auto trial=std::pair{L(std::popcount(mask)+back[paid-price]),paid};if(!bestpay\
    \ || trial<*bestpay)bestpay=trial;}\n        check(wallet_till_exchange(wallet,till,price)==bestpay);\n\
    \        std::set<U> cd{1};for(U j=0;j<n;++j)cd.insert(2+next(25));coins.assign(cd.begin(),cd.end());auto\
    \ [amount,chosen]=greedy_coin_variety(coins);\n        auto greedy=[&](L x){V\
    \ v;for(auto it=coins.rbegin();it!=coins.rend();++it){if(x>=*it)v.push_back(*it);x%=*it;}std::reverse(v.begin(),v.end());return\
    \ v;};\n        std::size_t optimum=0;for(U x=0;x<4*coins.back();++x)optimum=std::max(optimum,greedy(x).size());\n\
    \        check(greedy(amount)==chosen && chosen.size()==optimum);\n        std::vector<std::vector<std::size_t>>\
    \ prefs(n,std::vector<std::size_t>(n)),rank=prefs;\n        for(U i=0;i<n;++i){std::iota(prefs[i].begin(),prefs[i].end(),std::size_t{0});std::shuffle(prefs[i].begin(),prefs[i].end(),mt);for(U\
    \ j=0;j<n;++j)rank[i][prefs[i][j]]=j;}\n        auto assignment=top_trading_houses(prefs);check(std::set<std::size_t>(assignment.begin(),assignment.end()).size()==n);\n\
    \        for(unsigned mask=1;mask<(1u<<n);++mask){V members;for(U i=0;i<n;++i)if(mask>>i&1)members.push_back(i);auto\
    \ houses=members;bool block=false;\n            do{bool weak=true,strict=false;for(U\
    \ j=0;j<houses.size();++j){auto i=members[j];auto newrank=rank[i][houses[j]],oldrank=rank[i][assignment[i]];weak&=newrank<=oldrank;strict|=newrank<oldrank;}block|=weak&&strict;}while(std::next_permutation(houses.begin(),houses.end()));check(!block);}\n\
    \        V weights(n);int total=0;for(auto&v:weights){v=next(6);total+=int(v);}if(!total){weights[0]=1;++total;}U\
    \ seats=next(7);\n        auto seats_actual=largest_remainder_seats(weights,seats);int\
    \ bestscore=INT32_MAX;V bestseats,picked(n);\n        auto allocate=[&](auto&\
    \ rec,U i,U left)->void{\n            if(i==n){if(left)return;int score=0;for(U\
    \ j=0;j<n;++j){int z=int(picked[j])*total-int(weights[j]*seats);score+=z*z;}\n\
    \                if(score<bestscore || (score==bestscore && picked>bestseats)){bestscore=score;bestseats=picked;}return;}\n\
    \            for(U s=0;s<=left;++s){picked[i]=s;rec(rec,i+1,left-s);}\n      \
    \  };allocate(allocate,0,seats);check(bestseats==seats_actual);\n        std::vector<std::vector<std::size_t>>\
    \ ballots;for(U j=0,b=next(10);j<b;++j)ballots.push_back(prefs[next(n)]);\n  \
    \      auto runoff=transferable_runoff(n,ballots);\n        std::vector<bool>\
    \ alive(n,true);std::vector<std::vector<std::size_t>> rounds;std::vector<std::size_t>\
    \ winners;\n        for(;;){V votes(n);for(auto& r:ballots)for(auto i:r)if(alive[i]){++votes[i];break;}\n\
    \            U lo=10000,hi=0;for(U i=0;i<n;++i)if(alive[i]){lo=std::min(lo,votes[i]);hi=std::max(hi,votes[i]);}\n\
    \            if(lo==hi || hi>ballots.size()/2){for(U i=0;i<n;++i)if(alive[i] &&\
    \ votes[i]==hi)winners.push_back(i);break;}\n            std::vector<std::size_t>\
    \ gone;for(U i=0;i<n;++i)if(alive[i] && votes[i]==lo){gone.push_back(i);alive[i]=false;}rounds.push_back(gone);\n\
    \        }\n        check(runoff.winners==winners && runoff.eliminated==rounds);\n\
    \        U t=next(50),a=1+next(12),b=1+next(12),feast=0;std::set<std::pair<U,bool>>\
    \ seen;std::queue<std::pair<U,bool>> q;q.emplace(0,false);\n        while(!q.empty()){auto\
    \ [s,drank]=q.front();q.pop();if(!seen.emplace(s,drank).second)continue;feast=std::max(feast,s);\n\
    \            if(s+a<=t)q.emplace(s+a,drank);\n            if(s+b<=t)q.emplace(s+b,drank);\n\
    \            if(!drank)q.emplace(s/2,true);}\n        check(one_drink_feast(t,a,b)==feast);\n\
    \        std::vector<std::array<U,5>> favorites(n);for(auto& row:favorites){std::set<U>\
    \ s;while(s.size()<5)s.insert(next(14));std::copy(s.begin(),s.end(),row.begin());std::shuffle(row.begin(),row.end(),mt);}\n\
    \        U disjoint=0;for(U i=0;i<n;++i)for(U j=0;j<i;++j){U common=0;for(auto\
    \ v:favorites[i])common+=(std::find(favorites[j].begin(),favorites[j].end(),v)!=favorites[j].end());disjoint+=!common;}\n\
    \        check(disjoint_five_preference_pairs(favorites)==disjoint);\n       \
    \ std::vector<std::vector<I>> bags(next(6));for(auto& row:bags){row.resize(next(5));for(auto&v:row)v=int(next(12))-6;}U\
    \ mod=1+next(18);\n        auto layered=[&](auto&rec,U i,int last)->U{if(i==bags.size())return\
    \ 1;U s=0;for(auto v:bags[i])if(v>last)s+=rec(rec,i+1,v);return s;};\n       \
    \ check(increasing_multibag_count(bags,mod)==layered(layered,0,-100)%mod);\n \
    \       V x(n),y(m);for(auto&v:x)v=next(12);for(auto&v:y)v=next(12);V all;for(auto\
    \ u:x)for(auto v:y)all.push_back(u+v);std::sort(all.rbegin(),all.rend());\n  \
    \      k=next(all.size()+3);auto ps=top_pair_sum_total(x,y,k);check(bool(ps)==(k<=all.size()));if(ps)check(*ps==std::accumulate(all.begin(),all.begin()+k,L{0}));\n\
    \        U clear=0;while(std::count_if(x.begin(),x.end(),[&](U v){return v<=clear;})<std::count_if(y.begin(),y.end(),[&](U\
    \ v){return v>=clear;}))++clear;\n        check(smallest_clearing_price(x,y)==clear);\n\
    \        std::vector<I> h(n),foes(n);for(auto&v:h)v=int(next(12))-6;for(auto&v:foes)v=int(next(12))-6;U\
    \ split=next(n+1);std::span<const I> f=foes;\n        auto duel=high_low_card_duels(f.first(split),f.subspan(split),h);auto\
    \ win=[&](const auto& permutation){U score=0;for(U j=0;j<n;++j)score+=j<split?h[permutation[j]]>foes[j]:h[permutation[j]]<foes[j];return\
    \ score;};\n        V ord(n);std::iota(ord.begin(),ord.end(),0u);U maxwins=0;do{maxwins=std::max(maxwins,win(ord));}while(std::next_permutation(ord.begin(),ord.end()));\n\
    \        check(duel.wins==maxwins && win(duel.cards)==maxwins && std::set<std::size_t>(duel.cards.begin(),duel.cards.end()).size()==n);\n\
    \    }\n    std::vector<std::vector<I>> large(40);for(U i=0;i<40;++i)large[i].assign(4,i);check(increasing_multibag_count(large,UINT64_MAX)==65536);\n\
    \    V no,bid{UINT32_MAX};check(smallest_clearing_price(no,bid)==L(UINT32_MAX)+1);\n\
    \    std::cout<<count<<\" independent and boundary checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ReferenceCopyErrorReduction.hpp
  - daily/algorithm/WalletAndTillExchange.hpp
  - daily/algorithm/GreedyCoinVariety.hpp
  - daily/algorithm/TopTradingHouseCycles.hpp
  - daily/algorithm/LargestRemainderSeats.hpp
  - daily/algorithm/TransferableRunoffBallots.hpp
  - daily/algorithm/OneDrinkFruitFeast.hpp
  - daily/algorithm/DisjointPreferencePairCount.hpp
  - daily/algorithm/IncreasingMultibagSelections.hpp
  - daily/algorithm/TopPairSumReceipts.hpp
  - daily/algorithm/TwoRuleCardDuel.hpp
  - daily/algorithm/MarketClearingPrice.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_05.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_05.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_05.cpp
- /library/tests/multiset_expansion_05.cpp.html
title: tests/multiset_expansion_05.cpp
---

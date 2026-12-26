---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DisjointPreferencePairCount.hpp
    title: "\u5171\u901A\u306E\u597D\u7269\u304C\u4E00\u3064\u3082\u306A\u3044\u4E8C\
      \u4EBA\u306E\u7D44\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingMultibagSelections.hpp
    title: "\u5404\u888B\u304B\u3089\u4E00\u54C1\u305A\u3064\u53B3\u5BC6\u306A\u6607\
      \u9806\u306B\u9078\u3076\u65B9\u6CD5\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MarketClearingPrice.hpp
    title: "\u4F9B\u7D66\u304C\u9700\u8981\u306B\u8FFD\u3044\u3064\u304F\u6700\u5C0F\
      \u306E\u6574\u6570\u4FA1\u683C\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneDrinkFruitFeast.hpp
    title: "\u4E00\u5EA6\u3060\u3051\u6E80\u8179\u5EA6\u3092\u534A\u5206\u306B\u3057\
      \u4E8C\u7A2E\u985E\u306E\u679C\u7269\u3092\u98DF\u3079\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TopPairSumReceipts.hpp
    title: "\u7570\u306A\u308B\u5DE6\u53F3\u306E\u7D44\u304B\u3089\u4E0A\u4F4D K \u4EF6\
      \u306E\u548C\u306E\u7DCF\u984D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRuleCardDuel.hpp
    title: "\u5927\u5C0F\u4E8C\u7A2E\u985E\u306E\u52DD\u5229\u6761\u4EF6\u306B\u624B\
      \u672D\u3092\u632F\u308A\u5206\u3051\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OneDrinkFruitFeast.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDrinkFruitFeast.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t one_drink_feast(std::uint32_t\
    \ cap,std::uint32_t a,std::uint32_t b){\n    if(!a||!b)throw std::invalid_argument(\"\
    positive fruit needed\");\n    if(std::uint64_t(cap)+1>std::vector<bool>().max_size())throw\
    \ std::length_error(\"fullness table\");\n    std::vector<bool> before(std::size_t(cap)+1),after(before);before[0]=true;\n\
    \    auto closure=[&](std::vector<bool>& state){for(std::uint64_t x=0;x<=cap;++x)if(state[x]){if(a<=cap-x)state[x+a]=true;if(b<=cap-x)state[x+b]=true;}};\n\
    \    closure(before);for(std::uint64_t x=0;x<=cap;++x)if(before[x])after[x/2]=true;\n\
    \    closure(after);for(std::uint32_t x=cap;;--x)if(before[x]||after[x])return\
    \ x;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPreferencePairCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#line 7 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\
    \n#include <limits>\n#include <map>\n#line 11 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t disjoint_five_preference_pairs(std::span<const\
    \ std::array<std::uint32_t,5>> lists){\n    if(lists.size()>std::numeric_limits<std::uint32_t>::max())throw\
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
    #line 7 \"daily/algorithm/TopPairSumReceipts.hpp\"\n#include <optional>\n#line\
    \ 11 \"daily/algorithm/TopPairSumReceipts.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::optional<std::uint64_t> top_pair_sum_total(std::span<const std::uint32_t>\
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
    #line 6 \"daily/algorithm/TwoRuleCardDuel.hpp\"\n#include <numeric>\n#line 10\
    \ \"daily/algorithm/TwoRuleCardDuel.hpp\"\n\nnamespace eez::daily {\nstruct SignedDuelPlan{std::size_t\
    \ wins;std::vector<std::size_t> cards;};\ninline SignedDuelPlan high_low_card_duels(std::span<const\
    \ std::int32_t> high,std::span<const std::int32_t> low,std::span<const std::int32_t>\
    \ hand){\n    const auto n=hand.size();if(high.size()>n || low.size()!=n-high.size())throw\
    \ std::invalid_argument(\"round count\");\n    std::vector<std::size_t> ids(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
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
    } // namespace eez::daily\n#line 7 \"tests/multiset_expansion_05_samples.cpp\"\
    \n#include <iostream>\n#include <string_view>\nint main(int argc,char**argv){\n\
    \    using namespace eez::daily;if(argc!=2)return 1;\n    std::string_view id=argv[1];std::uint32_t\
    \ n;std::cin>>n;\n    if(id==\"feast\"){std::uint32_t a,b;std::cin>>a>>b;std::cout<<one_drink_feast(n,a,b);}\n\
    \    else if(id==\"cowpatibility\"){std::vector<std::array<std::uint32_t,5>> a(n);for(auto&\
    \ row:a)for(auto&x:row)std::cin>>x;std::cout<<disjoint_five_preference_pairs(a);}\n\
    \    else if(id==\"cardgame\"){std::vector<std::int32_t> a(n),b;std::vector<bool>\
    \ used(2*n+1);for(auto&x:a){std::cin>>x;used[x]=true;}\n        for(std::uint32_t\
    \ i=1;i<=2*n;++i)if(!used[i])b.push_back(i);\n        auto s=std::span<const std::int32_t>(a);std::cout<<high_low_card_duels(s.first(n/2),s.subspan(n/2),b).wins;\n\
    \    }else if(id==\"arc084_a\"){std::vector<std::vector<std::int32_t>> b(3,std::vector<std::int32_t>(n));for(auto&\
    \ row:b)for(auto&x:row)std::cin>>x;std::cout<<increasing_multibag_count(b,UINT64_MAX);}\n\
    \    else if(id==\"abc149_e\"){std::uint64_t k;std::cin>>k;std::vector<std::uint32_t>a(n);for(auto&x:a)std::cin>>x;std::cout<<top_pair_sum_total(a,a,k).value();}\n\
    \    else if(id==\"abc312_c\"){std::size_t m;std::cin>>m;std::vector<std::uint32_t>\
    \ a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<smallest_clearing_price(a,b);}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  code: "#include \"daily/algorithm/OneDrinkFruitFeast.hpp\"\n#include \"daily/algorithm/DisjointPreferencePairCount.hpp\"\
    \n#include \"daily/algorithm/IncreasingMultibagSelections.hpp\"\n#include \"daily/algorithm/TopPairSumReceipts.hpp\"\
    \n#include \"daily/algorithm/TwoRuleCardDuel.hpp\"\n#include \"daily/algorithm/MarketClearingPrice.hpp\"\
    \n#include <iostream>\n#include <string_view>\nint main(int argc,char**argv){\n\
    \    using namespace eez::daily;if(argc!=2)return 1;\n    std::string_view id=argv[1];std::uint32_t\
    \ n;std::cin>>n;\n    if(id==\"feast\"){std::uint32_t a,b;std::cin>>a>>b;std::cout<<one_drink_feast(n,a,b);}\n\
    \    else if(id==\"cowpatibility\"){std::vector<std::array<std::uint32_t,5>> a(n);for(auto&\
    \ row:a)for(auto&x:row)std::cin>>x;std::cout<<disjoint_five_preference_pairs(a);}\n\
    \    else if(id==\"cardgame\"){std::vector<std::int32_t> a(n),b;std::vector<bool>\
    \ used(2*n+1);for(auto&x:a){std::cin>>x;used[x]=true;}\n        for(std::uint32_t\
    \ i=1;i<=2*n;++i)if(!used[i])b.push_back(i);\n        auto s=std::span<const std::int32_t>(a);std::cout<<high_low_card_duels(s.first(n/2),s.subspan(n/2),b).wins;\n\
    \    }else if(id==\"arc084_a\"){std::vector<std::vector<std::int32_t>> b(3,std::vector<std::int32_t>(n));for(auto&\
    \ row:b)for(auto&x:row)std::cin>>x;std::cout<<increasing_multibag_count(b,UINT64_MAX);}\n\
    \    else if(id==\"abc149_e\"){std::uint64_t k;std::cin>>k;std::vector<std::uint32_t>a(n);for(auto&x:a)std::cin>>x;std::cout<<top_pair_sum_total(a,a,k).value();}\n\
    \    else if(id==\"abc312_c\"){std::size_t m;std::cin>>m;std::vector<std::uint32_t>\
    \ a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<smallest_clearing_price(a,b);}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/OneDrinkFruitFeast.hpp
  - daily/algorithm/DisjointPreferencePairCount.hpp
  - daily/algorithm/IncreasingMultibagSelections.hpp
  - daily/algorithm/TopPairSumReceipts.hpp
  - daily/algorithm/TwoRuleCardDuel.hpp
  - daily/algorithm/MarketClearingPrice.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_05_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_05_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_05_samples.cpp
- /library/tests/multiset_expansion_05_samples.cpp.html
title: tests/multiset_expansion_05_samples.cpp
---

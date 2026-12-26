---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ChangingOutputLeaders.hpp
    title: "\u4E00\u4EBA\u306E\u5B9F\u7E3E\u304C\u5909\u308F\u3063\u305F\u3042\u3068\
      \u9996\u4F4D\u306E\u9854\u3076\u308C\u304C\u5909\u308F\u3063\u305F\u304B\u8ABF\
      \u3079\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CompleteSeriesBonuses.hpp
    title: "\u5404\u7D44\u3092\u5B8C\u7B54\u3057\u305F\u6642\u3060\u3051\u306E\u30DC\
      \u30FC\u30CA\u30B9\u3092\u542B\u3081\u3066\u76EE\u6A19\u70B9\u306B\u5C4A\u304F"
  - icon: ':warning:'
    path: daily/algorithm/ExactTwoComponentPurchase.hpp
    title: "\u4E8C\u8272\u306E\u6210\u5206\u6BD4\u3092\u53B3\u5BC6\u306B\u5408\u308F\
      \u305B\u3066\u8CFC\u5165\u8CBB\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExtremeOneOrTwoDisposals.hpp
    title: "\u6700\u5C0F\u4E8C\u54C1\u304B\u6700\u5927\u4E00\u54C1\u3092\u6368\u3066\
      \u3066\u6B8B\u4FA1\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PriorityQuantumCompletions.hpp
    title: "\u6700\u5927\u6B8B\u91CF\u512A\u5148\u3067\u5B9A\u91CF\u51E6\u7406\u3059\
      \u308B\u5B8C\u4E86\u9806\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RankedQuartersPursuit.hpp
    title: "\u4E0B\u4F4D\u56DB\u5206\u306E\u4E00\u3092\u9664\u304F\u63A1\u70B9\u3067\
      \u76F8\u624B\u306B\u8FFD\u3044\u3064\u304F\u8FFD\u52A0\u8A66\u5408\u6570\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RisingDailyStorePrices.hpp
    title: "\u6BCE\u65E5\u5024\u4E0A\u304C\u308A\u3059\u308B\u5E97\u3067\u5168\u671F\
      \u9593\u306E\u8CFC\u5165\u500B\u6570\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RoundWeightedPairScores.hpp
    title: "\u30E9\u30A6\u30F3\u30C9\u304C\u9032\u3080\u307B\u3069\u91CD\u304F\u306A\
      \u308B\u6700\u5927\u516C\u7D04\u6570\u30DA\u30A2\u5F97\u70B9\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StableGapBridges.hpp
    title: "\u88DC\u52A9\u306E\u6570\u3092\u633F\u5165\u3057\u5024\u304C\u9023\u306A\
      \u308B\u73ED\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StickTriangleProfiles.hpp
    title: "\u8FBA\u9577\u3092\u4E09\u672C\u9078\u3093\u3067\u3067\u304D\u308B\u4E09\
      \u89D2\u5F62\u3092\u89D2\u5EA6\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoChoicePrioritySuffix.hpp
    title: "\u7B2C\u4E00\u5019\u88DC\u304C\u306A\u3051\u308C\u3070\u7B2C\u4E8C\u5019\
      \u88DC\u3092\u53D7\u3051\u53D6\u308B\u914D\u5E03\u3092\u5168\u63A5\u5C3E\u8F9E\
      \u3067\u8A55\u4FA1\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedCompletionDishes.hpp
    title: "\u6599\u7406\u306E\u63A1\u7528\u3068\u8ABF\u7406\u9806\u3092\u9078\u3073\
      \u65E5\u9806\u3067\u91CD\u307F\u4ED8\u3051\u3057\u305F\u6E80\u8DB3\u5EA6\u3092\
      \u6700\u5927\u306B\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StableGapBridges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StableGapBridges.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct StableGapBridges{std::size_t\
    \ groups;std::vector<std::tuple<std::int64_t,std::int64_t,std::uint64_t>> bridged;};\n\
    inline StableGapBridges stable_gap_bridges(std::span<const std::int64_t> values,std::uint64_t\
    \ d,std::uint64_t k){\n    if(!d)throw std::invalid_argument(\"positive neighbor\
    \ bound\");\n    std::vector<std::int64_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::pair<std::uint64_t,std::size_t>>\
    \ cost;\n    for(std::size_t i=1;i<a.size();++i){auto g=std::uint64_t(a[i])-std::uint64_t(a[i-1]);if(g>d)cost.emplace_back((g-1)/d,i);}\n\
    \    StableGapBridges out{cost.size()+(!a.empty()),{}};std::sort(cost.begin(),cost.end());for(auto\
    \ [c,i]:cost){if(c>k)break;k-=c;--out.groups;out.bridged.emplace_back(a[i-1],a[i],c);}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RankedQuartersPursuit.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedQuartersPursuit.hpp.html\n\
    #line 16 \"daily/algorithm/RankedQuartersPursuit.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t ranked_quarters_pursuit(std::span<const std::uint32_t>\
    \ own,std::span<const std::uint32_t> rival,std::uint32_t max_score=100){\n   \
    \ using U=std::uint64_t;U n=own.size();if(own.size()!=rival.size()||n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"equal bounded score lists\");\n    auto prefix=[&](auto\
    \ a){std::vector<std::uint32_t> s(a.begin(),a.end());std::sort(s.rbegin(),s.rend());std::vector<U>\
    \ p(s.size()+1);for(std::size_t i=0;i<s.size();++i){if(s[i]>max_score)throw std::out_of_range(\"\
    score\");p[i+1]=p[i]+s[i];}return p;};\n    auto p=prefix(own),q=prefix(rival);auto\
    \ reaches=[&](U x){U keep=n+x-(n+x)/4,added=std::min(x,keep),op=q[std::min(n,keep)],old=p[std::min(n,keep-added)];return\
    \ old>=op || (max_score && added>(op-old-1)/max_score);};\n    U lo=0,hi=4*n;while(lo<hi){U\
    \ m=lo+(hi-lo)/2;if(reaches(m))hi=m;else lo=m+1;}return lo;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/RisingDailyStorePrices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RisingDailyStorePrices.hpp.html\n\
    #line 16 \"daily/algorithm/RisingDailyStorePrices.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t rising_daily_purchase_count(std::span<const std::uint32_t>\
    \ prices,std::uint32_t budget){\n    using U=std::uint64_t;if(prices.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"stores\");\n    std::vector<std::uint32_t>a(prices.begin(),prices.end());std::sort(a.begin(),a.end());U\
    \ sum=0,out=0;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(sum>budget)break;out+=1+(budget-sum)/(i+1);}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExtremeOneOrTwoDisposals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeOneOrTwoDisposals.hpp.html\n\
    #line 16 \"daily/algorithm/ExtremeOneOrTwoDisposals.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ExtremeDisposal{std::int64_t retained;std::size_t doubles;};\ninline\
    \ std::optional<ExtremeDisposal> extreme_one_two_disposals(std::span<const std::int32_t>\
    \ values,std::size_t k){\n    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"item count\");\n    auto n=values.size();if(k>n)return std::nullopt;std::vector<std::int32_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::int64_t>\
    \ s(n+1);\n    for(std::size_t i=0;i<n;++i)s[i+1]=s[i]+a[i];\n    ExtremeDisposal\
    \ best{s[n-k],0};for(std::size_t t=1;t<=std::min(n-k,k);++t){auto v=s[n-k+t]-s[2*t];if(v>best.retained)best={v,t};}return\
    \ best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PriorityQuantumCompletions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityQuantumCompletions.hpp.html\n\
    #line 16 \"daily/algorithm/PriorityQuantumCompletions.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> priority_quantum_completions(std::span<const\
    \ std::uint64_t> work,std::uint64_t k){\n    if(!k)throw std::invalid_argument(\"\
    positive quantum\");\n    std::vector<std::uint64_t> rem;rem.reserve(work.size());for(auto\
    \ w:work){if(!w)throw std::invalid_argument(\"positive work\");rem.push_back((w-1)%k);}\n\
    \    std::vector<std::size_t> p(work.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto\
    \ i,auto j){return rem[i]!=rem[j]?rem[i]>rem[j]:i<j;});return p;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ExactTwoComponentPurchase.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoComponentPurchase.hpp.html\n\
    #line 16 \"daily/algorithm/ExactTwoComponentPurchase.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoComponentPack{std::uint16_t a,b;std::uint32_t cost;};\ninline std::optional<std::uint64_t>\
    \ exact_two_component_purchase(std::span<const TwoComponentPack> packs,std::uint16_t\
    \ ra,std::uint16_t rb,std::size_t span_limit=2000000){\n    using U=std::uint64_t;using\
    \ W=std::int64_t;if(!ra||!rb)throw std::invalid_argument(\"positive ratio\");if(packs.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"pack count\");\n    std::vector<std::pair<W,std::uint32_t>>\
    \ p;U neg=0,pos=0;auto g=std::gcd(ra,rb);ra/=g;rb/=g;for(auto v:packs)if(v.a||v.b){W\
    \ d=W(v.a)*rb-W(v.b)*ra;U shift=U(d<0?-d:d);\n        if(shift>=span_limit ||\
    \ neg+pos>=span_limit-shift || neg+pos+shift>=U(std::numeric_limits<W>::max()))throw\
    \ std::length_error(\"deviation span\");\n        (d<0?neg:pos)+=shift;p.emplace_back(d,v.cost);}\n\
    \    auto n=std::size_t(neg+pos+1);if(n>span_limit)throw std::length_error(\"\
    deviation span\");constexpr U inf=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(n,inf);\n    for(auto [d,c]:p){auto next=dp;auto base=std::size_t(W(neg)+d);next[base]=std::min<U>(next[base],c);for(std::size_t\
    \ i=0;i<n;++i)if(dp[i]!=inf){auto j=W(i)+d;if(j>=0&&U(j)<n)next[std::size_t(j)]=std::min(next[std::size_t(j)],dp[i]+c);}dp.swap(next);}\n\
    \    if(dp[neg]==inf)return std::nullopt;\n    return dp[neg];\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/CompleteSeriesBonuses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteSeriesBonuses.hpp.html\n\
    #line 16 \"daily/algorithm/CompleteSeriesBonuses.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BonusSeries{std::uint32_t count,points,bonus;};\nstruct BonusSeriesPlan{std::uint64_t\
    \ problems;std::vector<std::uint32_t> solved;};\ninline std::optional<BonusSeriesPlan>\
    \ complete_series_bonuses(std::span<const BonusSeries> tasks,std::uint64_t goal){\n\
    \    using U=std::uint64_t;using M=std::uint32_t;if(tasks.size()>22)throw std::length_error(\"\
    at most 22 series\");for(auto s:tasks)if(!s.count)throw std::invalid_argument(\"\
    nonempty series\");\n    M n=M(tasks.size()),end=M(1)<<n,bmask=0,partial=n;U best=std::numeric_limits<U>::max();M\
    \ bnum=0;auto add=[&](U x,U y){return x>=goal || y>=goal-x?goal:x+y;};\n    for(M\
    \ mask=0;mask<end;++mask){U base=0,count=0;M top=n;for(M i=0;i<n;++i){auto s=tasks[i];if(mask>>i&1){base=add(add(base,U(s.count)*s.points),s.bonus);count+=s.count;}\n\
    \            else if(top==n || s.points>tasks[top].points || (s.points==tasks[top].points\
    \ && s.count>tasks[top].count))top=i;}\n        M take=0;if(base<goal){if(top==n||!tasks[top].points)continue;U\
    \ needed=(goal-base-1)/tasks[top].points+1;if(needed>=tasks[top].count)continue;take=M(needed);count+=take;}\n\
    \        if(count<best){best=count;bmask=mask;partial=top;bnum=take;}}\n    if(best==std::numeric_limits<U>::max())return\
    \ std::nullopt;\n    BonusSeriesPlan out{best,std::vector<M>(n)};for(M i=0;i<n;++i)if(bmask>>i&1)out.solved[i]=tasks[i].count;\n\
    \    if(partial<n)out.solved[partial]=bnum;\n    return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/StickTriangleProfiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StickTriangleProfiles.hpp.html\n\
    #line 16 \"daily/algorithm/StickTriangleProfiles.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct StickAngleCounts{std::uint64_t acute=0,right=0,obtuse=0,invalid=0;};\n\
    inline StickAngleCounts stick_triangle_profiles(std::span<const std::uint32_t>\
    \ lengths){\n    using U=std::uint64_t;if(lengths.size()>3000000)throw std::length_error(\"\
    output domain\");std::vector<std::uint32_t> a(lengths.begin(),lengths.end());std::sort(a.begin(),a.end());if(!a.empty()&&a.front()==0)throw\
    \ std::invalid_argument(\"positive sides\");\n    auto n=a.size();auto sq=[](U\
    \ v){return v*v;};StickAngleCounts out;\n    for(std::size_t i=0;i<n;++i){std::size_t\
    \ right=0,obtuse=0,invalid=0;\n        for(std::size_t j=i+1;j<n;++j){auto gap=[&](std::size_t\
    \ k){return sq(a[k])-sq(a[j]);};right=std::max(right,j+1);while(right<n&&gap(right)<sq(a[i]))++right;\n\
    \            obtuse=std::max(obtuse,right);while(obtuse<n&&gap(obtuse)==sq(a[i]))++obtuse;\n\
    \            invalid=std::max(invalid,obtuse);while(invalid<n&&a[invalid]<U(a[i])+a[j])++invalid;\n\
    \            out.acute+=right-j-1;out.right+=obtuse-right;out.obtuse+=invalid-obtuse;out.invalid+=n-invalid;}}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ChangingOutputLeaders.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingOutputLeaders.hpp.html\n\
    #line 16 \"daily/algorithm/ChangingOutputLeaders.hpp\"\n\nnamespace eez::daily\
    \ {\nclass ChangingOutputLeaders{\n    using W=std::int64_t;std::vector<W> scores_;std::map<W,std::size_t>\
    \ count_;\npublic:\n    ChangingOutputLeaders(std::size_t n,W initial=0,bool static_baseline=false):scores_(n,initial){\n\
    \        if(static_baseline && n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"score count\");\n        if(n||static_baseline)count_[initial]=n+static_baseline;}\n\
    \    std::optional<W> top()const{if(count_.empty())return std::nullopt;return\
    \ count_.rbegin()->first;}\n    bool change(std::size_t person,W delta){if(person>=scores_.size())throw\
    \ std::out_of_range(\"person\");W old=scores_[person];\n        if((delta>0&&old>std::numeric_limits<W>::max()-delta)||(delta<0&&old<std::numeric_limits<W>::min()-delta))throw\
    \ std::overflow_error(\"score\");\n        auto [before,bn]=*count_.rbegin();auto\
    \ it=count_.find(old);if(!--it->second)count_.erase(it);W now=old+delta;++count_[now];scores_[person]=now;auto\
    \ [after,an]=*count_.rbegin();\n        bool a=old==before,b=now==after;return\
    \ a!=b || (a&&b&&bn!=an);}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoChoicePrioritySuffix.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoChoicePrioritySuffix.hpp.html\n\
    #line 16 \"daily/algorithm/TwoChoicePrioritySuffix.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> two_choice_priority_suffix(std::size_t item_count,std::span<const\
    \ std::pair<std::size_t,std::size_t>> preferences){\n    auto n=preferences.size();for(auto\
    \ [a,b]:preferences)if(a>=item_count||b>=item_count)throw std::out_of_range(\"\
    preference\");std::vector<std::size_t> held(item_count,n),out(n);std::size_t recipients=0;\n\
    \    for(std::size_t i=n;i--;){auto j=i,item=preferences[i].first;for(;;){auto\
    \ old=held[item];if(old<j)break;held[item]=j;\n            if(old==n){++recipients;break;}if(item==preferences[old].second)break;j=old;item=preferences[old].second;}out[i]=recipients;}\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightedCompletionDishes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedCompletionDishes.hpp.html\n\
    #line 16 \"daily/algorithm/WeightedCompletionDishes.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CompletionDishes{std::uint64_t score=0;std::vector<std::size_t> order;};\n\
    inline CompletionDishes weighted_completion_dishes(std::span<const std::int32_t>\
    \ values){\n    using U=std::uint64_t;if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"dish count\");std::vector<std::size_t> p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));\n\
    \    std::sort(p.begin(),p.end(),[&](auto i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});\n\
    \    CompletionDishes out;std::int64_t pref=0;for(auto i:p){pref+=values[i];if(pref<=0)break;if(U(pref)>std::numeric_limits<U>::max()-out.score)throw\
    \ std::overflow_error(\"dish score\");out.score+=U(pref);out.order.push_back(i);}\n\
    \    std::reverse(out.order.begin(),out.order.end());return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/RoundWeightedPairScores.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundWeightedPairScores.hpp.html\n\
    #line 5 \"daily/algorithm/RoundWeightedPairScores.hpp\"\n#include <bit>\n#line\
    \ 17 \"daily/algorithm/RoundWeightedPairScores.hpp\"\n\nnamespace eez::daily {\n\
    struct RoundPairPlan{std::uint64_t score=0;std::vector<std::pair<std::size_t,std::size_t>>\
    \ rounds;};\ninline RoundPairPlan round_weighted_pair_scores(std::span<const std::uint32_t>\
    \ a){\n    using U=std::uint64_t;using M=std::uint32_t;if(a.size()>18||a.size()%2)throw\
    \ std::invalid_argument(\"even size at most 18\");for(auto x:a)if(!x)throw std::invalid_argument(\"\
    positive values\");\n    M n=M(a.size()),end=M(1)<<n;std::vector<std::vector<M>>\
    \ g(n,std::vector<M>(n));for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)g[i][j]=std::gcd(a[i],a[j]);\n\
    \    std::vector<U> dp(end);std::vector<std::pair<std::uint8_t,std::uint8_t>>\
    \ last(end);\n    for(M mask=0;mask<end;++mask){auto used=M(std::popcount(mask));if(used%2)continue;U\
    \ round=used/2+1;\n        for(M x=(end-1)^mask;x;x&=x-1){M i=M(std::countr_zero(x));for(M\
    \ y=x&(x-1);y;y&=y-1){M j=M(std::countr_zero(y)),next=mask|(M(1)<<i)|(M(1)<<j);U\
    \ val=dp[mask]+round*g[i][j];if(val>dp[next]){dp[next]=val;last[next]={std::uint8_t(i),std::uint8_t(j)};}}}}\n\
    \    RoundPairPlan out;out.score=dp.back();for(M mask=end-1;mask;){auto [i,j]=last[mask];out.rounds.emplace_back(i,j);mask^=(M(1)<<i)|(M(1)<<j);}std::reverse(out.rounds.begin(),out.rounds.end());return\
    \ out;\n}\n} // namespace eez::daily\n#line 13 \"tests/multiset_expansion_10_samples.cpp\"\
    \n#include <iostream>\n#include <string_view>\nusing U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using W=std::int64_t;\nint main(int argc,char**argv){using namespace\
    \ eez::daily;if(argc!=2)return 1;std::string_view id=argv[1];U n;std::cin>>n;\n\
    \    if(id==\"cf1539c\"){L k,x;std::cin>>k>>x;std::vector<W>a(n);for(auto&v:a)std::cin>>v;std::cout<<stable_gap_bridges(a,x,k).groups;}\n\
    \    else if(id==\"cf1530c\"||id==\"cf1671c\"||id==\"cf1832b\"||id==\"cf1849b\"\
    ){while(n--){U size;std::cin>>size;\n        if(id==\"cf1530c\"){std::vector<U>a(size),b(size);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<ranked_quarters_pursuit(a,b);}\n\
    \        else if(id==\"cf1671c\"){U k;std::cin>>k;std::vector<U>a(size);for(auto&v:a)std::cin>>v;std::cout<<rising_daily_purchase_count(a,k);}\n\
    \        else if(id==\"cf1832b\"){U k;std::cin>>k;std::vector<I>a(size);for(auto&v:a)std::cin>>v;std::cout<<extreme_one_two_disposals(a,k).value().retained;}\n\
    \        else{L k;std::cin>>k;std::vector<L>a(size);for(auto&v:a)std::cin>>v;for(auto\
    \ i:priority_quantum_completions(a,k))std::cout<<i+1<<' ';}\n        std::cout<<'\\\
    n';}}\n    else if(id==\"abc054_d\"){std::uint16_t x,y;std::cin>>x>>y;std::vector<TwoComponentPack>p(n);for(auto&v:p)std::cin>>v.a>>v.b>>v.cost;auto\
    \ c=exact_two_component_purchase(p,x,y);if(c)std::cout<<*c;else std::cout<<-1;}\n\
    \    else if(id==\"abc104_c\"){L g;std::cin>>g;std::vector<BonusSeries>a(n);for(U\
    \ i=0;i<n;++i){auto&v=a[i];std::cin>>v.count>>v.bonus;v.points=(i+1)*100;}std::cout<<complete_series_bonuses(a,g).value().problems;}\n\
    \    else if(id==\"abc143_d\"){std::vector<U>a(n);for(auto&v:a)std::cin>>v;auto\
    \ r=stick_triangle_profiles(a);std::cout<<r.acute+r.right+r.obtuse;}\n    else\
    \ if(id==\"usaco_cereal\"){U m;std::cin>>m;std::vector<std::pair<std::size_t,std::size_t>>p(n);for(auto&[x,y]:p){std::cin>>x>>y;--x;--y;}for(auto\
    \ c:two_choice_priority_suffix(m,p))std::cout<<c<<'\\n';}\n    else if(id==\"\
    usaco_measurement\"){W g;std::cin>>g;std::map<U,std::size_t> names;std::vector<std::tuple<U,U,I>>\
    \ logs(n);for(auto&[day,cow,delta]:logs){std::cin>>day>>cow>>delta;names.try_emplace(cow,names.size());}std::sort(logs.begin(),logs.end());ChangingOutputLeaders\
    \ board(names.size(),g,true);U changed=0;for(auto [d,c,v]:logs){(void)d;changed+=board.change(names.at(c),v);}std::cout<<changed;}\n\
    \    else if(id==\"lc1402\"){std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<weighted_completion_dishes(a).score;}\n\
    \    else if(id==\"lc1799\"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<round_weighted_pair_scores(a).score;}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  code: "#include \"daily/algorithm/StableGapBridges.hpp\"\n#include \"daily/algorithm/RankedQuartersPursuit.hpp\"\
    \n#include \"daily/algorithm/RisingDailyStorePrices.hpp\"\n#include \"daily/algorithm/ExtremeOneOrTwoDisposals.hpp\"\
    \n#include \"daily/algorithm/PriorityQuantumCompletions.hpp\"\n#include \"daily/algorithm/ExactTwoComponentPurchase.hpp\"\
    \n#include \"daily/algorithm/CompleteSeriesBonuses.hpp\"\n#include \"daily/algorithm/StickTriangleProfiles.hpp\"\
    \n#include \"daily/algorithm/ChangingOutputLeaders.hpp\"\n#include \"daily/algorithm/TwoChoicePrioritySuffix.hpp\"\
    \n#include \"daily/algorithm/WeightedCompletionDishes.hpp\"\n#include \"daily/algorithm/RoundWeightedPairScores.hpp\"\
    \n#include <iostream>\n#include <string_view>\nusing U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using W=std::int64_t;\nint main(int argc,char**argv){using namespace\
    \ eez::daily;if(argc!=2)return 1;std::string_view id=argv[1];U n;std::cin>>n;\n\
    \    if(id==\"cf1539c\"){L k,x;std::cin>>k>>x;std::vector<W>a(n);for(auto&v:a)std::cin>>v;std::cout<<stable_gap_bridges(a,x,k).groups;}\n\
    \    else if(id==\"cf1530c\"||id==\"cf1671c\"||id==\"cf1832b\"||id==\"cf1849b\"\
    ){while(n--){U size;std::cin>>size;\n        if(id==\"cf1530c\"){std::vector<U>a(size),b(size);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<ranked_quarters_pursuit(a,b);}\n\
    \        else if(id==\"cf1671c\"){U k;std::cin>>k;std::vector<U>a(size);for(auto&v:a)std::cin>>v;std::cout<<rising_daily_purchase_count(a,k);}\n\
    \        else if(id==\"cf1832b\"){U k;std::cin>>k;std::vector<I>a(size);for(auto&v:a)std::cin>>v;std::cout<<extreme_one_two_disposals(a,k).value().retained;}\n\
    \        else{L k;std::cin>>k;std::vector<L>a(size);for(auto&v:a)std::cin>>v;for(auto\
    \ i:priority_quantum_completions(a,k))std::cout<<i+1<<' ';}\n        std::cout<<'\\\
    n';}}\n    else if(id==\"abc054_d\"){std::uint16_t x,y;std::cin>>x>>y;std::vector<TwoComponentPack>p(n);for(auto&v:p)std::cin>>v.a>>v.b>>v.cost;auto\
    \ c=exact_two_component_purchase(p,x,y);if(c)std::cout<<*c;else std::cout<<-1;}\n\
    \    else if(id==\"abc104_c\"){L g;std::cin>>g;std::vector<BonusSeries>a(n);for(U\
    \ i=0;i<n;++i){auto&v=a[i];std::cin>>v.count>>v.bonus;v.points=(i+1)*100;}std::cout<<complete_series_bonuses(a,g).value().problems;}\n\
    \    else if(id==\"abc143_d\"){std::vector<U>a(n);for(auto&v:a)std::cin>>v;auto\
    \ r=stick_triangle_profiles(a);std::cout<<r.acute+r.right+r.obtuse;}\n    else\
    \ if(id==\"usaco_cereal\"){U m;std::cin>>m;std::vector<std::pair<std::size_t,std::size_t>>p(n);for(auto&[x,y]:p){std::cin>>x>>y;--x;--y;}for(auto\
    \ c:two_choice_priority_suffix(m,p))std::cout<<c<<'\\n';}\n    else if(id==\"\
    usaco_measurement\"){W g;std::cin>>g;std::map<U,std::size_t> names;std::vector<std::tuple<U,U,I>>\
    \ logs(n);for(auto&[day,cow,delta]:logs){std::cin>>day>>cow>>delta;names.try_emplace(cow,names.size());}std::sort(logs.begin(),logs.end());ChangingOutputLeaders\
    \ board(names.size(),g,true);U changed=0;for(auto [d,c,v]:logs){(void)d;changed+=board.change(names.at(c),v);}std::cout<<changed;}\n\
    \    else if(id==\"lc1402\"){std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<weighted_completion_dishes(a).score;}\n\
    \    else if(id==\"lc1799\"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<round_weighted_pair_scores(a).score;}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/StableGapBridges.hpp
  - daily/algorithm/RankedQuartersPursuit.hpp
  - daily/algorithm/RisingDailyStorePrices.hpp
  - daily/algorithm/ExtremeOneOrTwoDisposals.hpp
  - daily/algorithm/PriorityQuantumCompletions.hpp
  - daily/algorithm/ExactTwoComponentPurchase.hpp
  - daily/algorithm/CompleteSeriesBonuses.hpp
  - daily/algorithm/StickTriangleProfiles.hpp
  - daily/algorithm/ChangingOutputLeaders.hpp
  - daily/algorithm/TwoChoicePrioritySuffix.hpp
  - daily/algorithm/WeightedCompletionDishes.hpp
  - daily/algorithm/RoundWeightedPairScores.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_10_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_10_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_10_samples.cpp
- /library/tests/multiset_expansion_10_samples.cpp.html
title: tests/multiset_expansion_10_samples.cpp
---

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
    \ out;\n}\n} // namespace eez::daily\n#line 14 \"tests/multiset_expansion_10.cpp\"\
    \n#include <iostream>\n#include <random>\nusing U=std::uint32_t;using L=std::uint64_t;using\
    \ W=std::int64_t;using I=std::int32_t;using namespace eez::daily;\nstatic L checks=0;void\
    \ ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"bag operations packet\
    \ 10 check \"+std::to_string(checks));}\nint main(){\n    std::mt19937 r(10100867);auto\
    \ rd=[&](U n)->U{return r()%n;};\n    for(U z=0;z<1000;++z){\n        std::vector<W>\
    \ a(rd(7));for(auto&x:a)x=rd(10);U d=1+rd(5),budget=rd(5);std::size_t best=a.empty()?0:a.size();\n\
    \        for(U mask=0;mask<(1U<<10);++mask)if(U(std::popcount(mask))<=budget){auto\
    \ s=a;for(U i=0;i<10;++i)if(mask>>i&1)s.push_back(i);std::sort(s.begin(),s.end());\n\
    \            std::size_t cnt=s.empty()?0:1;for(std::size_t i=1;i<s.size();++i)cnt+=s[i]-s[i-1]>d;best=std::min(best,cnt);}\n\
    \        auto bridges=stable_gap_bridges(a,d,budget);ck(bridges.groups==best);L\
    \ spend=0;for(auto [l,h,k]:bridges.bridged){ck(h>l && (L(h-l)-1)/d==k);spend+=k;}ck(spend<=budget);\n\
    \        U n=rd(9),max_score=rd(8);std::vector<U> mine(n),op(n);for(auto&x:mine)x=rd(max_score+1);for(auto&x:op)x=rd(max_score+1);\n\
    \        auto quest=ranked_quarters_pursuit(mine,op,max_score);auto score=[](auto\
    \ s){std::sort(s.rbegin(),s.rend());s.resize(s.size()-s.size()/4);return std::accumulate(s.begin(),s.end(),L(0));};\n\
    \        U additions=0;while(score(mine)<score(op)){mine.push_back(max_score);op.push_back(0);++additions;}ck(quest==additions);\n\
    \        std::vector<U> prices(rd(8));for(auto&x:prices)x=rd(10);U limit=rd(16);L\
    \ count=0;for(U day=0;day<=limit;++day){U largest=0;for(U mask=0;mask<(1U<<prices.size());++mask){U\
    \ cash=0;\n            for(std::size_t i=0;i<prices.size();++i)if(mask>>i&1)cash+=prices[i]+day;\n\
    \            if(cash<=limit)largest=std::max(largest,U(std::popcount(mask)));}count+=largest;}ck(rising_daily_purchase_count(prices,limit)==count);\n\
    \        std::vector<I> small(rd(10));for(auto&x:small)x=I(rd(11))-6;U k=rd(11);auto\
    \ dispose=[&](auto&& self,auto bag,U steps)->std::optional<W>{if(!steps)return\
    \ std::accumulate(bag.begin(),bag.end(),W(0));if(bag.empty())return std::nullopt;\n\
    \            auto x=bag;x.pop_back();auto opt=self(self,x,steps-1);if(bag.size()>=2){bag.erase(bag.begin(),bag.begin()+2);auto\
    \ f=self(self,bag,steps-1);if(f&&(!opt||*opt<*f))opt=f;}return opt;};\n      \
    \  auto got=extreme_one_two_disposals(small,k);std::sort(small.begin(),small.end());auto\
    \ val=dispose(dispose,small,k);ck(bool(val)==bool(got));if(got){ck(got->retained==*val);U\
    \ t=U(got->doubles);ck(2*t<=small.size() && small.size()-(k-t)>=2*t && std::accumulate(small.begin()+2*t,small.end()-(k-t),W(0))==got->retained);}\n\
    \        std::vector<L> work(rd(10));for(auto&x:work)x=1+rd(35);k=1+rd(8);auto\
    \ order=priority_quantum_completions(work,k);std::vector<std::size_t> by;\n  \
    \      while(by.size()<work.size()){auto i=std::size_t(std::max_element(work.begin(),work.end())-work.begin());work[i]-=std::min<L>(k,work[i]);if(!work[i])by.push_back(i);}ck(order==by);\n\
    \        std::vector<TwoComponentPack> packs(rd(10));for(auto&v:packs)v={std::uint16_t(rd(6)),std::uint16_t(rd(6)),rd(8)};auto\
    \ ra=std::uint16_t(1+rd(4)),rb=std::uint16_t(1+rd(4));std::optional<L> cheap;\n\
    \        for(U mask=1;mask<(1U<<packs.size());++mask){L x=0,y=0,cost=0;for(U i=0;i<packs.size();++i)if(mask>>i&1){x+=packs[i].a;y+=packs[i].b;cost+=packs[i].cost;}if(x&&y&&x*rb==y*ra&&(!cheap||*cheap>cost))cheap=cost;}ck(exact_two_component_purchase(packs,ra,rb)==cheap);\n\
    \        std::vector<BonusSeries> tasks(rd(6));for(auto&t:tasks)t={1+rd(4),rd(6),rd(8)};U\
    \ target=rd(55);std::optional<L> minq;\n        auto ask=[&](auto&&self,U i,L\
    \ q,L pts)->void{if(i==tasks.size()){if(pts>=target&&(!minq||*minq>q))minq=q;return;}auto\
    \ t=tasks[i];for(U solved=0;solved<=t.count;++solved)self(self,i+1,q+solved,pts+solved*t.points+(solved==t.count?t.bonus:0));};ask(ask,0,0,0);\n\
    \        auto bonus=complete_series_bonuses(tasks,target);ck(bool(bonus)==bool(minq));if(bonus){ck(bonus->problems==*minq);L\
    \ num=0,pts=0;for(U i=0;i<tasks.size();++i){auto c=bonus->solved[i];ck(c<=tasks[i].count);num+=c;pts+=c*tasks[i].points+(c==tasks[i].count?tasks[i].bonus:0);}ck(num==*minq&&pts>=target);}\n\
    \        std::vector<U> sticks(rd(13));for(auto&s:sticks)s=1+rd(20);StickAngleCounts\
    \ cnt{};for(U i=0;i<sticks.size();++i)for(U j=i+1;j<sticks.size();++j)for(U k=j+1;k<sticks.size();++k){std::array<L,3>b{sticks[i],sticks[j],sticks[k]};std::sort(b.begin(),b.end());\n\
    \            if(b[0]+b[1]<=b[2])++cnt.invalid;else if(b[0]*b[0]+b[1]*b[1]==b[2]*b[2])++cnt.right;else\
    \ if(b[0]*b[0]+b[1]*b[1]>b[2]*b[2])++cnt.acute;else ++cnt.obtuse;}\n        auto\
    \ tri=stick_triangle_profiles(sticks);ck(tri.acute==cnt.acute&&tri.obtuse==cnt.obtuse&&tri.invalid==cnt.invalid&&tri.right==cnt.right);\n\
    \        n=1+rd(7);bool base=rd(2);ChangingOutputLeaders board(n,5,base);std::vector<W>\
    \ vals(n+base,5);auto leaders=[&](){std::set<std::size_t>s;auto h=*std::max_element(vals.begin(),vals.end());for(std::size_t\
    \ i=0;i<vals.size();++i)if(vals[i]==h)s.insert(i);return s;};\n        for(U step=0;step<14;++step){auto\
    \ old=leaders();U i=rd(n);I delta=I(rd(9))-4;vals[i]+=delta;ck(board.change(i,delta)==(old!=leaders()));ck(board.top()==*std::max_element(vals.begin(),vals.end()));}\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> pref(rd(20));U m=1+rd(8);for(auto&[a,b]:pref){a=rd(m);b=rd(m);}auto\
    \ cereals=two_choice_priority_suffix(m,pref);\n        for(U start=0;start<pref.size();++start){std::vector<bool>\
    \ used(m);for(U i=start;i<pref.size();++i){auto [a,b]=pref[i];if(!used[a])used[a]=true;else\
    \ if(!used[b])used[b]=true;}ck(cereals[start]==std::size_t(std::count(used.begin(),used.end(),true)));}\n\
    \        std::vector<I>dishes(rd(7));for(auto&x:dishes)x=I(rd(17))-8;std::vector<U>perm(dishes.size());std::iota(perm.begin(),perm.end(),0U);W\
    \ bestscore=0;\n        do{W total=0;for(std::size_t i=0;i<perm.size();++i){total+=W(i+1)*dishes[perm[i]];bestscore=std::max(bestscore,total);}}while(std::next_permutation(perm.begin(),perm.end()));\n\
    \        auto plate=weighted_completion_dishes(dishes);ck(plate.score==L(bestscore));W\
    \ replay=0;std::set<std::size_t> ids;for(std::size_t i=0;i<plate.order.size();++i){ck(ids.insert(plate.order[i]).second);replay+=W(i+1)*dishes[plate.order[i]];}ck(replay==bestscore);\n\
    \    }\n    for(U z=0;z<500;++z){std::vector<U>a(2*rd(5));for(auto&x:a)x=1+rd(20);L\
    \ best=0;std::vector<U> gains;\n        auto matching=[&](auto&&self,U mask)->void{if(!mask){auto\
    \ g=gains;std::sort(g.begin(),g.end());L v=0;for(U i=0;i<g.size();++i)v+=L(i+1)*g[i];best=std::max(best,v);return;}U\
    \ i=U(std::countr_zero(mask));for(U j=i+1;j<a.size();++j)if(mask>>j&1){gains.push_back(std::gcd(a[i],a[j]));self(self,mask^(1U<<i)^(1U<<j));gains.pop_back();}};\n\
    \        matching(matching,(1U<<a.size())-1);auto plan=round_weighted_pair_scores(a);ck(plan.score==best);U\
    \ used=0;L v=0;for(U r=0;r<plan.rounds.size();++r){auto [i,j]=plan.rounds[r];ck(i!=j\
    \ && i<a.size()&&j<a.size() && !(used>>i&1)&&!(used>>j&1));used|=(1U<<i)|(1U<<j);v+=L(r+1)*std::gcd(a[i],a[j]);}ck(v==best&&used==(1U<<a.size())-1);}\n\
    \    std::vector<W> wide{INT64_MIN,INT64_MAX};ck(stable_gap_bridges(wide,1,UINT64_MAX-1).groups==1);ck(stable_gap_bridges(wide,1,UINT64_MAX-2).groups==2);\n\
    \    std::vector<U>edge{UINT32_MAX,UINT32_MAX,UINT32_MAX};ck(stick_triangle_profiles(edge).acute==1);ChangingOutputLeaders\
    \ edgeboard(1,INT64_MAX);bool threw=false;try{edgeboard.change(0,1);}catch(std::overflow_error\
    \ const&){threw=true;}ck(threw&&edgeboard.top()==INT64_MAX);\n    std::cout<<checks<<\"\
    \ independent and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/StableGapBridges.hpp\"\n#include \"daily/algorithm/RankedQuartersPursuit.hpp\"\
    \n#include \"daily/algorithm/RisingDailyStorePrices.hpp\"\n#include \"daily/algorithm/ExtremeOneOrTwoDisposals.hpp\"\
    \n#include \"daily/algorithm/PriorityQuantumCompletions.hpp\"\n#include \"daily/algorithm/ExactTwoComponentPurchase.hpp\"\
    \n#include \"daily/algorithm/CompleteSeriesBonuses.hpp\"\n#include \"daily/algorithm/StickTriangleProfiles.hpp\"\
    \n#include \"daily/algorithm/ChangingOutputLeaders.hpp\"\n#include \"daily/algorithm/TwoChoicePrioritySuffix.hpp\"\
    \n#include \"daily/algorithm/WeightedCompletionDishes.hpp\"\n#include \"daily/algorithm/RoundWeightedPairScores.hpp\"\
    \n#include <bit>\n#include <iostream>\n#include <random>\nusing U=std::uint32_t;using\
    \ L=std::uint64_t;using W=std::int64_t;using I=std::int32_t;using namespace eez::daily;\n\
    static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"\
    bag operations packet 10 check \"+std::to_string(checks));}\nint main(){\n   \
    \ std::mt19937 r(10100867);auto rd=[&](U n)->U{return r()%n;};\n    for(U z=0;z<1000;++z){\n\
    \        std::vector<W> a(rd(7));for(auto&x:a)x=rd(10);U d=1+rd(5),budget=rd(5);std::size_t\
    \ best=a.empty()?0:a.size();\n        for(U mask=0;mask<(1U<<10);++mask)if(U(std::popcount(mask))<=budget){auto\
    \ s=a;for(U i=0;i<10;++i)if(mask>>i&1)s.push_back(i);std::sort(s.begin(),s.end());\n\
    \            std::size_t cnt=s.empty()?0:1;for(std::size_t i=1;i<s.size();++i)cnt+=s[i]-s[i-1]>d;best=std::min(best,cnt);}\n\
    \        auto bridges=stable_gap_bridges(a,d,budget);ck(bridges.groups==best);L\
    \ spend=0;for(auto [l,h,k]:bridges.bridged){ck(h>l && (L(h-l)-1)/d==k);spend+=k;}ck(spend<=budget);\n\
    \        U n=rd(9),max_score=rd(8);std::vector<U> mine(n),op(n);for(auto&x:mine)x=rd(max_score+1);for(auto&x:op)x=rd(max_score+1);\n\
    \        auto quest=ranked_quarters_pursuit(mine,op,max_score);auto score=[](auto\
    \ s){std::sort(s.rbegin(),s.rend());s.resize(s.size()-s.size()/4);return std::accumulate(s.begin(),s.end(),L(0));};\n\
    \        U additions=0;while(score(mine)<score(op)){mine.push_back(max_score);op.push_back(0);++additions;}ck(quest==additions);\n\
    \        std::vector<U> prices(rd(8));for(auto&x:prices)x=rd(10);U limit=rd(16);L\
    \ count=0;for(U day=0;day<=limit;++day){U largest=0;for(U mask=0;mask<(1U<<prices.size());++mask){U\
    \ cash=0;\n            for(std::size_t i=0;i<prices.size();++i)if(mask>>i&1)cash+=prices[i]+day;\n\
    \            if(cash<=limit)largest=std::max(largest,U(std::popcount(mask)));}count+=largest;}ck(rising_daily_purchase_count(prices,limit)==count);\n\
    \        std::vector<I> small(rd(10));for(auto&x:small)x=I(rd(11))-6;U k=rd(11);auto\
    \ dispose=[&](auto&& self,auto bag,U steps)->std::optional<W>{if(!steps)return\
    \ std::accumulate(bag.begin(),bag.end(),W(0));if(bag.empty())return std::nullopt;\n\
    \            auto x=bag;x.pop_back();auto opt=self(self,x,steps-1);if(bag.size()>=2){bag.erase(bag.begin(),bag.begin()+2);auto\
    \ f=self(self,bag,steps-1);if(f&&(!opt||*opt<*f))opt=f;}return opt;};\n      \
    \  auto got=extreme_one_two_disposals(small,k);std::sort(small.begin(),small.end());auto\
    \ val=dispose(dispose,small,k);ck(bool(val)==bool(got));if(got){ck(got->retained==*val);U\
    \ t=U(got->doubles);ck(2*t<=small.size() && small.size()-(k-t)>=2*t && std::accumulate(small.begin()+2*t,small.end()-(k-t),W(0))==got->retained);}\n\
    \        std::vector<L> work(rd(10));for(auto&x:work)x=1+rd(35);k=1+rd(8);auto\
    \ order=priority_quantum_completions(work,k);std::vector<std::size_t> by;\n  \
    \      while(by.size()<work.size()){auto i=std::size_t(std::max_element(work.begin(),work.end())-work.begin());work[i]-=std::min<L>(k,work[i]);if(!work[i])by.push_back(i);}ck(order==by);\n\
    \        std::vector<TwoComponentPack> packs(rd(10));for(auto&v:packs)v={std::uint16_t(rd(6)),std::uint16_t(rd(6)),rd(8)};auto\
    \ ra=std::uint16_t(1+rd(4)),rb=std::uint16_t(1+rd(4));std::optional<L> cheap;\n\
    \        for(U mask=1;mask<(1U<<packs.size());++mask){L x=0,y=0,cost=0;for(U i=0;i<packs.size();++i)if(mask>>i&1){x+=packs[i].a;y+=packs[i].b;cost+=packs[i].cost;}if(x&&y&&x*rb==y*ra&&(!cheap||*cheap>cost))cheap=cost;}ck(exact_two_component_purchase(packs,ra,rb)==cheap);\n\
    \        std::vector<BonusSeries> tasks(rd(6));for(auto&t:tasks)t={1+rd(4),rd(6),rd(8)};U\
    \ target=rd(55);std::optional<L> minq;\n        auto ask=[&](auto&&self,U i,L\
    \ q,L pts)->void{if(i==tasks.size()){if(pts>=target&&(!minq||*minq>q))minq=q;return;}auto\
    \ t=tasks[i];for(U solved=0;solved<=t.count;++solved)self(self,i+1,q+solved,pts+solved*t.points+(solved==t.count?t.bonus:0));};ask(ask,0,0,0);\n\
    \        auto bonus=complete_series_bonuses(tasks,target);ck(bool(bonus)==bool(minq));if(bonus){ck(bonus->problems==*minq);L\
    \ num=0,pts=0;for(U i=0;i<tasks.size();++i){auto c=bonus->solved[i];ck(c<=tasks[i].count);num+=c;pts+=c*tasks[i].points+(c==tasks[i].count?tasks[i].bonus:0);}ck(num==*minq&&pts>=target);}\n\
    \        std::vector<U> sticks(rd(13));for(auto&s:sticks)s=1+rd(20);StickAngleCounts\
    \ cnt{};for(U i=0;i<sticks.size();++i)for(U j=i+1;j<sticks.size();++j)for(U k=j+1;k<sticks.size();++k){std::array<L,3>b{sticks[i],sticks[j],sticks[k]};std::sort(b.begin(),b.end());\n\
    \            if(b[0]+b[1]<=b[2])++cnt.invalid;else if(b[0]*b[0]+b[1]*b[1]==b[2]*b[2])++cnt.right;else\
    \ if(b[0]*b[0]+b[1]*b[1]>b[2]*b[2])++cnt.acute;else ++cnt.obtuse;}\n        auto\
    \ tri=stick_triangle_profiles(sticks);ck(tri.acute==cnt.acute&&tri.obtuse==cnt.obtuse&&tri.invalid==cnt.invalid&&tri.right==cnt.right);\n\
    \        n=1+rd(7);bool base=rd(2);ChangingOutputLeaders board(n,5,base);std::vector<W>\
    \ vals(n+base,5);auto leaders=[&](){std::set<std::size_t>s;auto h=*std::max_element(vals.begin(),vals.end());for(std::size_t\
    \ i=0;i<vals.size();++i)if(vals[i]==h)s.insert(i);return s;};\n        for(U step=0;step<14;++step){auto\
    \ old=leaders();U i=rd(n);I delta=I(rd(9))-4;vals[i]+=delta;ck(board.change(i,delta)==(old!=leaders()));ck(board.top()==*std::max_element(vals.begin(),vals.end()));}\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> pref(rd(20));U m=1+rd(8);for(auto&[a,b]:pref){a=rd(m);b=rd(m);}auto\
    \ cereals=two_choice_priority_suffix(m,pref);\n        for(U start=0;start<pref.size();++start){std::vector<bool>\
    \ used(m);for(U i=start;i<pref.size();++i){auto [a,b]=pref[i];if(!used[a])used[a]=true;else\
    \ if(!used[b])used[b]=true;}ck(cereals[start]==std::size_t(std::count(used.begin(),used.end(),true)));}\n\
    \        std::vector<I>dishes(rd(7));for(auto&x:dishes)x=I(rd(17))-8;std::vector<U>perm(dishes.size());std::iota(perm.begin(),perm.end(),0U);W\
    \ bestscore=0;\n        do{W total=0;for(std::size_t i=0;i<perm.size();++i){total+=W(i+1)*dishes[perm[i]];bestscore=std::max(bestscore,total);}}while(std::next_permutation(perm.begin(),perm.end()));\n\
    \        auto plate=weighted_completion_dishes(dishes);ck(plate.score==L(bestscore));W\
    \ replay=0;std::set<std::size_t> ids;for(std::size_t i=0;i<plate.order.size();++i){ck(ids.insert(plate.order[i]).second);replay+=W(i+1)*dishes[plate.order[i]];}ck(replay==bestscore);\n\
    \    }\n    for(U z=0;z<500;++z){std::vector<U>a(2*rd(5));for(auto&x:a)x=1+rd(20);L\
    \ best=0;std::vector<U> gains;\n        auto matching=[&](auto&&self,U mask)->void{if(!mask){auto\
    \ g=gains;std::sort(g.begin(),g.end());L v=0;for(U i=0;i<g.size();++i)v+=L(i+1)*g[i];best=std::max(best,v);return;}U\
    \ i=U(std::countr_zero(mask));for(U j=i+1;j<a.size();++j)if(mask>>j&1){gains.push_back(std::gcd(a[i],a[j]));self(self,mask^(1U<<i)^(1U<<j));gains.pop_back();}};\n\
    \        matching(matching,(1U<<a.size())-1);auto plan=round_weighted_pair_scores(a);ck(plan.score==best);U\
    \ used=0;L v=0;for(U r=0;r<plan.rounds.size();++r){auto [i,j]=plan.rounds[r];ck(i!=j\
    \ && i<a.size()&&j<a.size() && !(used>>i&1)&&!(used>>j&1));used|=(1U<<i)|(1U<<j);v+=L(r+1)*std::gcd(a[i],a[j]);}ck(v==best&&used==(1U<<a.size())-1);}\n\
    \    std::vector<W> wide{INT64_MIN,INT64_MAX};ck(stable_gap_bridges(wide,1,UINT64_MAX-1).groups==1);ck(stable_gap_bridges(wide,1,UINT64_MAX-2).groups==2);\n\
    \    std::vector<U>edge{UINT32_MAX,UINT32_MAX,UINT32_MAX};ck(stick_triangle_profiles(edge).acute==1);ChangingOutputLeaders\
    \ edgeboard(1,INT64_MAX);bool threw=false;try{edgeboard.change(0,1);}catch(std::overflow_error\
    \ const&){threw=true;}ck(threw&&edgeboard.top()==INT64_MAX);\n    std::cout<<checks<<\"\
    \ independent and boundary checks passed\\n\";\n}\n"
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
  path: tests/multiset_expansion_10.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_10.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_10.cpp
- /library/tests/multiset_expansion_10.cpp.html
title: tests/multiset_expansion_10.cpp
---

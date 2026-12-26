---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ActiveCohortRewards.hpp
    title: "\u51FA\u5E2D\u8005\u3092\u5207\u308A\u66FF\u3048\u3066\u5168\u54E1\u306B\
      \u51FA\u5E2D\u4EBA\u6570\u5206\u3092\u914D\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BestNearbyBagTrade.hpp
    title: "\u4FA1\u683C\u5DEE\u306B\u4E0A\u9650\u3092\u4ED8\u3051\u3066\u4E8C\u888B\
      \u304B\u3089\u4E00\u54C1\u305A\u3064\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/DiscardConsecutiveResidues.hpp
    title: "\u540C\u3058\u5270\u4F59\u304B\u6B21\u306E\u5270\u4F59\u306E\u672D\u3092\
      \u7D9A\u3051\u3066\u6368\u3066\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctLabelSubsets.hpp
    title: "\u5168\u3066\u7570\u306A\u308B\u30E9\u30D9\u30EB\u304B\u3089\u306A\u308B\
      \u54C1\u306E\u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FiniteDeckDigitDuel.hpp
    title: "\u6709\u9650\u306E\u6570\u5B57\u5C71\u672D\u304B\u3089\u4E00\u679A\u305A\
      \u3064\u914D\u3063\u305F\u6642\u306E\u52DD\u7387\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FixedSubsetSpreadSum.hpp
    title: "\u5168\u3066\u306E\u5B9A\u6570\u500B\u9078\u629E\u306B\u3064\u3044\u3066\
      \u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u3092\u8DB3\u3059"
  - icon: ':warning:'
    path: daily/algorithm/GlobalBagSubstitutions.hpp
    title: "\u888B\u306E\u540C\u3058\u5024\u3092\u4E00\u62EC\u3067\u7F6E\u304D\u63DB\
      \u3048\u7DCF\u548C\u3092\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MovableGroupMaxima.hpp
    title: "\u6240\u5C5E\u304C\u5909\u308F\u308B\u305F\u3073\u306B\u5404\u7D44\u306E\
      \u6700\u9AD8\u8A55\u4FA1\u306E\u3046\u3061\u6700\u3082\u4F4E\u3044\u5024\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OverlappingProductionStreams.hpp
    title: "\u6BCE\u65E5\u4E00\u3064\u751F\u7523\u5668\u3092\u8D77\u52D5\u3057\u3001\
      \u6700\u901F\u3067\u76EE\u6A19\u91CF\u306B\u5C4A\u304F"
  - icon: ':warning:'
    path: daily/algorithm/TargetCreditRoulette.hpp
    title: "\u5F97\u70B9\u304F\u3058\u3092\u9078\u3073\u3001\u76EE\u6A19\u70B9\u307E\
      \u3067\u306E\u671F\u5F85\u8CBB\u7528\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeCounterTransferPlan.hpp
    title: "\u6307\u5B9A\u3055\u308C\u305F\u4E8C\u7A2E\u985E\u306E\u5728\u5EAB\u9593\
      \u3067\u4E00\u3064\u305A\u3064\u878D\u901A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdPatienceRemoval.hpp
    title: "\u5C71\u672D\u3092\u9802\u4E0A\u306E\u9806\u306B\u7F6E\u304D\u3001\u898F\
      \u5B9A\u679A\u6570\u3067\u5C71\u3054\u3068\u53D6\u308A\u9664\u304F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ActiveCohortRewards.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ActiveCohortRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint64_t> active_cohort_rewards(std::uint32_t n,std::span<const\
    \ std::uint32_t> toggles){\n    using U=std::uint64_t;if(toggles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"toggle count\");\n    std::vector<U> scores(n),start(n);std::vector<bool>\
    \ active(n);U total=0,count=0;\n    for(auto i:toggles){if(i>=n)throw std::out_of_range(\"\
    participant\");if(active[i]){scores[i]+=total-start[i];--count;}else{start[i]=total;++count;}active[i]=!active[i];total+=count;}\n\
    \    for(std::size_t i=0;i<n;++i)if(active[i])scores[i]+=total-start[i];\n   \
    \ return scores;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TargetCreditRoulette.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetCreditRoulette.hpp.html\n\
    #line 4 \"daily/algorithm/TargetCreditRoulette.hpp\"\n#include <cmath>\n#line\
    \ 15 \"daily/algorithm/TargetCreditRoulette.hpp\"\n\nnamespace eez::daily {\n\
    struct TargetCreditWheel{std::uint32_t price;std::vector<std::uint32_t> outcomes;};\n\
    struct TargetCreditPlan{std::vector<long double> cost;std::vector<std::optional<std::size_t>>\
    \ wheel;};\ninline std::optional<TargetCreditPlan> target_credit_roulette(std::span<const\
    \ TargetCreditWheel> wheels,std::uint32_t target){\n    bool works=false;for(auto\
    \ const&w:wheels){if(!w.price||w.outcomes.empty())throw std::invalid_argument(\"\
    positive price and nonempty outcomes\");for(auto g:w.outcomes)works|=g!=0;}\n\
    \    if(target&&!works)return std::nullopt;\n    if(std::uint64_t(target)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"target\");\n    auto len=std::size_t(target)+1;TargetCreditPlan\
    \ out{std::vector<long double>(len),std::vector<std::optional<std::size_t>>(len)};\n\
    \    for(std::size_t r=1;r<len;++r){long double best=std::numeric_limits<long\
    \ double>::infinity();\n        for(std::size_t i=0;i<wheels.size();++i){auto\
    \ const&w=wheels[i];auto sum=static_cast<long double>(w.price)*w.outcomes.size();std::size_t\
    \ positive=0;\n            for(auto g:w.outcomes)if(g){++positive;sum+=out.cost[r>g?r-g:0];}\n\
    \            if(positive && sum/positive<best){best=sum/positive;out.wheel[r]=i;}}\n\
    \        out.cost[r]=best;}\n    return out;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/OverlappingProductionStreams.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingProductionStreams.hpp.html\n\
    #line 14 \"daily/algorithm/OverlappingProductionStreams.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> earliest_overlapping_production(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> types,std::uint64_t goal){\n    using\
    \ U=std::uint64_t;if(!goal)return 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ a;for(auto [t,d]:types)if(t&&d)a.emplace_back(t,d);if(a.empty())return std::nullopt;\n\
    \    std::sort(a.begin(),a.end());std::vector<U> suffix(a.size()+1);for(std::size_t\
    \ i=a.size();i--;)suffix[i]=std::max<U>(a[i].second,suffix[i+1]);\n    const auto\
    \ mul=[&](U x,U y){return y && x>goal/y?goal:x*y;};\n    const auto plus=[&](U\
    \ x,U y){return x>=goal-y?goal:x+y;};\n    U left=1,fixed=0,remaining=goal;\n\
    \    auto chunk=[&](U r,U slope){U split=slope?std::min(r,fixed/slope):r;\n  \
    \      U nflat=split>=left?split-left+1:0;U sum=mul(fixed,nflat);\n        if(split<r){U\
    \ lo=std::max(left,split+1),count=r-lo+1;\n            U x=count,y=count-1;if(x%2)y/=2;else\
    \ x/=2;\n            sum=plus(sum,mul(slope,plus(mul(lo,count),mul(x,y))));}\n\
    \        return sum;};\n    for(std::size_t i=0;i<a.size();){U right=std::min<U>(a[i].first,goal),slope=suffix[i];U\
    \ produced=chunk(right,slope);\n        if(produced>=remaining){U l=left,r=right;while(l<r){U\
    \ m=l+(r-l)/2;if(chunk(m,slope)>=remaining)r=m;else l=m+1;}return l;}\n      \
    \  remaining-=produced;U stop=a[i].first;while(i<a.size()&&a[i].first==stop){fixed=std::max(fixed,U(a[i].first)*a[i].second);++i;}left=right+1;}\n\
    \    return left-1+(remaining-1)/fixed+1;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/BestNearbyBagTrade.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestNearbyBagTrade.hpp.html\n\
    #line 14 \"daily/algorithm/BestNearbyBagTrade.hpp\"\n\nnamespace eez::daily {\n\
    struct NearbyBagTrade{std::size_t left,right;std::int64_t sum;};\ninline std::optional<NearbyBagTrade>\
    \ best_nearby_bag_trade(std::span<const std::int64_t> a,std::span<const std::int64_t>b,std::uint64_t\
    \ d){\n    constexpr auto bound=std::numeric_limits<std::int64_t>::max()/2;\n\
    \    for(auto x:a)if(x < -bound||x>bound)throw std::out_of_range(\"price\");\n\
    \    for(auto y:b)if(y < -bound||y>bound)throw std::out_of_range(\"price\");\n\
    \    std::vector<std::pair<std::int64_t,std::size_t>> v;for(std::size_t j=0;j<b.size();++j)v.emplace_back(b[j],j);std::sort(v.begin(),v.end());std::optional<NearbyBagTrade>\
    \ best;\n    for(std::size_t i=0;i<a.size();++i){auto x=std::int64_t(a[i]);auto\
    \ it=std::upper_bound(v.begin(),v.end(),x,[d](auto y,auto z){return y<z.first\
    \ && std::uint64_t(z.first-y)>d;});\n        if(it!=v.begin()){--it;if((it->first>=x\
    \ || std::uint64_t(x-it->first)<=d) && (!best||x+it->first>best->sum))best=NearbyBagTrade{i,it->second,x+it->first};}}\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DiscardConsecutiveResidues.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscardConsecutiveResidues.hpp.html\n\
    #line 14 \"daily/algorithm/DiscardConsecutiveResidues.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t minimum_residue_discard_remainder(std::span<const std::uint32_t>\
    \ cards,std::uint32_t m){\n    if(!m)throw std::invalid_argument(\"positive modulus\"\
    );\n    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    card count\");\n    std::vector<std::uint32_t>a(cards.begin(),cards.end());if(a.empty())return\
    \ 0;std::sort(a.begin(),a.end());if(a.back()>=m)throw std::out_of_range(\"residue\"\
    );\n    std::vector<std::uint64_t> sums(1);std::uint64_t total=0;for(std::size_t\
    \ i=0;i<a.size();++i){if(i && a[i]-a[i-1]>1)sums.push_back(0);sums.back()+=a[i];total+=a[i];}\n\
    \    auto best=*std::max_element(sums.begin(),sums.end());if(sums.size()>1 &&\
    \ a.front()==0 && a.back()==m-1)best=std::max(best,sums.back()+sums.front());\n\
    \    return total-best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThresholdPatienceRemoval.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdPatienceRemoval.hpp.html\n\
    #line 14 \"daily/algorithm/ThresholdPatienceRemoval.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> threshold_patience_removal(std::span<const\
    \ std::int32_t> arrivals,std::size_t k){\n    if(!k)throw std::invalid_argument(\"\
    positive stack size\");\n    std::set<std::int32_t> seen;std::map<std::int32_t,std::size_t>\
    \ tops;auto n=arrivals.size();std::vector<std::size_t> under(n,n),count(n,1),answer(n);\n\
    \    for(std::size_t i=0;i<n;++i){auto x=arrivals[i];if(!seen.insert(x).second)throw\
    \ std::invalid_argument(\"distinct cards\");auto it=tops.lower_bound(x);\n   \
    \     if(it!=tops.end()){under[i]=it->second;count[i]+=count[it->second];tops.erase(it);}\n\
    \        if(count[i]==k){for(auto j=i;j!=n;j=under[j])answer[j]=i+1;}else tops.emplace(x,i);}\n\
    \    return answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DistinctLabelSubsets.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctLabelSubsets.hpp.html\n\
    #line 14 \"daily/algorithm/DistinctLabelSubsets.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t distinct_label_subsets(std::span<const std::int32_t>\
    \ labels,std::size_t k,std::uint32_t mod){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(k==0)return 1%mod;\n    if(k>labels.size())return\
    \ 0;\n    std::map<std::int32_t,std::uint32_t> freq;for(auto x:labels){auto& f=freq[x];f=std::uint32_t((std::uint64_t(f)+1)%mod);}\n\
    \    if(k>freq.size())return 0;\n    std::vector<std::uint32_t> dp(k+1);dp[0]=1%mod;std::size_t\
    \ seen=0;for(auto [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j)\n\
    \        dp[j]=std::uint32_t((dp[j]+std::uint64_t(f)*dp[j-1])%mod);}\n    return\
    \ dp[k];\n}\n// An overflow in a lower degree does not by itself imply overflow\
    \ in degree k.\ninline std::optional<std::uint64_t> distinct_label_subsets_exact(std::span<const\
    \ std::int32_t> labels,std::size_t k){\n    using U=std::uint64_t;if(k==0)return\
    \ 1;if(k>labels.size())return 0;\n    std::map<std::int32_t,U> freq;for(auto x:labels)++freq[x];\n\
    \    if(k>freq.size())return 0;\n    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(k+1);std::vector<bool> over(k+1);dp[0]=1;std::size_t seen=0;\n    for(auto\
    \ [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j){\n        if(over[j]||over[j-1]||dp[j-1]>(hi-dp[j])/f)over[j]=true;else\
    \ dp[j]+=dp[j-1]*f;}}\n    if(over[k])return std::nullopt;\n    return dp[k];\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/FiniteDeckDigitDuel.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteDeckDigitDuel.hpp.html\n\
    #line 4 \"daily/algorithm/FiniteDeckDigitDuel.hpp\"\n#include <array>\n#line 9\
    \ \"daily/algorithm/FiniteDeckDigitDuel.hpp\"\n#include <numeric>\n#line 16 \"\
    daily/algorithm/FiniteDeckDigitDuel.hpp\"\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::uint64_t>\
    \ finite_deck_digit_duel(std::uint32_t k,const std::array<std::uint8_t,4>& first,const\
    \ std::array<std::uint8_t,4>&second){\n    using U=std::uint64_t;if(k>100000000)throw\
    \ std::out_of_range(\"copies\");\n    std::array<std::uint32_t,10> left{};left.fill(k);std::array<U,10>a{},b{};a.fill(1);b.fill(1);\n\
    \    auto take=[&](auto const& hand,auto& powers){for(auto v:hand){if(v<1||v>9||!left[v])throw\
    \ std::invalid_argument(\"invalid digit hand\");--left[v];powers[v]*=10;}};take(first,a);take(second,b);\n\
    \    U n=U(k)*9-8;if(n<2)throw std::invalid_argument(\"two cards required\");U\
    \ x=0,y=0,won=0,total=n*(n-1);\n    for(unsigned d=1;d<=9;++d){x+=a[d]*d;y+=b[d]*d;}\n\
    \    for(unsigned i=1;i<=9;++i)if(left[i])for(unsigned j=1;j<=9;++j)if(left[j]\
    \ && x+9*i*a[i]>y+9*j*b[j])won+=U(left[i])*(left[j]-(i==j));\n    U g=std::gcd(won,total);return\
    \ {won/g,total/g};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GlobalBagSubstitutions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalBagSubstitutions.hpp.html\n\
    #line 14 \"daily/algorithm/GlobalBagSubstitutions.hpp\"\n\nnamespace eez::daily\
    \ {\nclass GlobalBagSubstitutions{\n    using W=std::uint32_t;using U=std::uint64_t;std::map<W,W>\
    \ f_;U sum_=0;\npublic:\n    explicit GlobalBagSubstitutions(std::span<const W>\
    \ a){if(a.size()>std::numeric_limits<W>::max())throw std::length_error(\"size\"\
    );for(auto x:a){++f_[x];sum_+=x;}}\n    U sum()const{return sum_;}\n    W count(W\
    \ x)const{auto it=f_.find(x);return it==f_.end()?0:it->second;}\n    U replace_all(W\
    \ x,W y){if(x==y)return sum_;auto it=f_.find(x);if(it==f_.end())return sum_;W\
    \ k=it->second;f_[y]+=k;f_.erase(it);sum_=sum_-U(x)*k+U(y)*k;return sum_;}\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/MovableGroupMaxima.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MovableGroupMaxima.hpp.html\n\
    #line 14 \"daily/algorithm/MovableGroupMaxima.hpp\"\n\nnamespace eez::daily {\n\
    class MovableGroupMaxima{\n    using V=std::int32_t;using Member=std::pair<std::size_t,V>;std::vector<Member>\
    \ people_;std::vector<std::multiset<V>> groups_;std::multiset<V> reps_;\n    void\
    \ unlist(std::size_t g){if(!groups_[g].empty())reps_.erase(reps_.find(*groups_[g].rbegin()));}\n\
    \    void list(std::size_t g){if(!groups_[g].empty())reps_.insert(*groups_[g].rbegin());}\n\
    public:\n    MovableGroupMaxima(std::size_t groups,std::span<const Member> members):people_(members.begin(),members.end()),groups_(groups){\n\
    \        for(auto [g,v]:people_){if(g>=groups)throw std::out_of_range(\"group\"\
    );groups_[g].insert(v);}for(std::size_t g=0;g<groups;++g)list(g);}\n    std::optional<V>\
    \ floor()const{if(reps_.empty())return std::nullopt;return *reps_.begin();}\n\
    \    std::optional<V> move(std::size_t person,std::size_t to){if(person>=people_.size()||to>=groups_.size())throw\
    \ std::out_of_range(\"member or group\");auto&[from,v]=people_[person];\n    \
    \    if(from!=to){unlist(from);unlist(to);groups_[from].erase(groups_[from].find(v));groups_[to].insert(v);list(from);list(to);from=to;}return\
    \ floor();}\n};\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeCounterTransferPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCounterTransferPlan.hpp.html\n\
    #line 15 \"daily/algorithm/ThreeCounterTransferPlan.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint8_t>> three_counter_transfers(std::array<std::uint32_t,3>\
    \ initial,std::span<const std::pair<std::uint8_t,std::uint8_t>> pairs){\n    if(pairs.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"step count\");\n    for(auto [a,b]:pairs)if(a>=3||b>=3||a==b)throw\
    \ std::invalid_argument(\"distinct pair in 0..2\");\n    std::array<std::uint64_t,3>\
    \ c{initial[0],initial[1],initial[2]};std::vector<std::uint8_t> answer;answer.reserve(pairs.size());\n\
    \    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];if(!c[a]&&!c[b])return\
    \ std::nullopt;\n        if(c[a]>c[b] || (c[a]==c[b]&&i+1<pairs.size()&&pairs[i+1].first!=a&&pairs[i+1].second!=a))std::swap(a,b);\n\
    \        ++c[a];--c[b];answer.push_back(a);}\n    return answer;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/FixedSubsetSpreadSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedSubsetSpreadSum.hpp.html\n\
    #line 14 \"daily/algorithm/FixedSubsetSpreadSum.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t fixed_subset_spread_sum(std::span<const std::int32_t>\
    \ values,std::size_t k){\n    using U=std::uint64_t;constexpr U p=1000000007;const\
    \ auto n=values.size();if(n>=p)throw std::length_error(\"size below modulus required\"\
    );\n    if(k<=1||k>n)return 0;\n    std::vector<std::int32_t> a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<U>\
    \ inv(n+1);inv[1]=1;\n    for(std::size_t i=2;i<=n;++i)inv[i]=p-p/i*inv[p%i]%p;\n\
    \    U choose=1,sum=0;for(std::size_t i=k-1;i<n;++i){auto diff=std::int64_t(a[i])-a[n-1-i];U\
    \ v=U((diff%std::int64_t(p)+std::int64_t(p))%std::int64_t(p));sum=(sum+v*choose)%p;\n\
    \        if(i+1<n)choose=choose*(i+1)%p*inv[i+2-k]%p;}\n    return std::uint32_t(sum);\n\
    }\n} // namespace eez::daily\n#line 15 \"tests/multiset_expansion_08.cpp\"\n#include\
    \ <bit>\n#line 18 \"tests/multiset_expansion_08.cpp\"\n#include <iostream>\n#line\
    \ 20 \"tests/multiset_expansion_08.cpp\"\n#include <random>\n#line 22 \"tests/multiset_expansion_08.cpp\"\
    \nusing namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using W=std::int64_t;using B=std::uint8_t;\nstatic L checks=0;\n\
    void ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"bag operations packet\
    \ 08 check \"+std::to_string(checks));}\nint main(){\n    std::mt19937 rng(808347);auto\
    \ rd=[&](U n)->U{return rng()%n;};\n    for(int z=0;z<1400;++z){\n        U n=1+rd(7);std::vector<U>\
    \ history(rd(21));std::vector<L> score(n);std::vector<bool> in(n);\n        for(auto&\
    \ t:history){t=rd(n);in[t]=!in[t];auto count=std::count(in.begin(),in.end(),true);for(U\
    \ i=0;i<n;++i)if(in[i])score[i]+=count;}ck(active_cohort_rewards(n,history)==score);\n\
    \        std::vector<W>a(rd(8)),b(rd(8));for(auto&x:a)x=I(rd(61))-30;for(auto&x:b)x=I(rd(61))-30;L\
    \ gap=rd(12);std::optional<W> best;\n        for(auto x:a)for(auto y:b)if(L(std::abs(x-y))<=gap\
    \ && (!best||x+y>*best))best=x+y;\n        auto trade=best_nearby_bag_trade(a,b,gap);ck(bool(trade)==bool(best));if(trade)ck(trade->sum==*best\
    \ && trade->left<a.size() && trade->right<b.size() && trade->sum==a[trade->left]+b[trade->right]);\n\
    \        U m=1+rd(8);std::vector<U> c(rd(8));for(auto&x:c)x=rd(m);L best_rem=std::accumulate(c.begin(),c.end(),L(0));\n\
    \        auto discard=[&](auto&&self,U mask,U prev,L rem)->void{best_rem=std::min(rem,best_rem);for(U\
    \ i=0;i<c.size();++i)if(!(mask>>i&1) && (!mask||c[i]==prev||c[i]==(prev+1)%m))self(self,mask|(U(1)<<i),c[i],rem-c[i]);};\n\
    \        discard(discard,0,0,best_rem);ck(minimum_residue_discard_remainder(c,m)==best_rem);\n\
    \        std::vector<I> cards(rd(11));std::iota(cards.begin(),cards.end(),-5);std::shuffle(cards.begin(),cards.end(),rng);U\
    \ k=1+rd(6);std::vector<std::vector<std::size_t>> stacks;std::vector<std::size_t>\
    \ times(cards.size());\n        for(std::size_t i=0;i<cards.size();++i){std::size_t\
    \ j=stacks.size();for(std::size_t h=0;h<stacks.size();++h)if(cards[stacks[h].back()]>=cards[i]\
    \ && (j==stacks.size()||cards[stacks[h].back()]<cards[stacks[j].back()]))j=h;\n\
    \            if(j==stacks.size())stacks.emplace_back();\n            stacks[j].push_back(i);if(stacks[j].size()==k){for(auto\
    \ p:stacks[j])times[p]=i+1;stacks.erase(stacks.begin()+std::ptrdiff_t(j));}}\n\
    \        ck(threshold_patience_removal(cards,k)==times);\n        std::vector<I>\
    \ labels(rd(11));for(auto&x:labels)x=I(rd(9))-5;k=rd(12);L ss=0,distinct=0;for(U\
    \ mask=0;mask<(U(1)<<labels.size());++mask)if(U(std::popcount(mask))==k){\n  \
    \          std::vector<I>s;for(U i=0;i<labels.size();++i)if(mask>>i&1)s.push_back(labels[i]);std::sort(s.begin(),s.end());if(!s.empty())ss+=L(W(s.back())-s.front());if(std::adjacent_find(s.begin(),s.end())==s.end())++distinct;}\n\
    \        U mod=1+rd(40);ck(distinct_label_subsets(labels,k,mod)==distinct%mod);ck(distinct_label_subsets_exact(labels,k)==distinct);ck(fixed_subset_spread_sum(labels,k)==ss%1000000007);\n\
    \        std::vector<U> vals(rd(13));for(auto&x:vals)x=rd(12);GlobalBagSubstitutions\
    \ sg(vals);\n        for(int i=0;i<12;++i){U from=rd(15),to=rd(15);std::replace(vals.begin(),vals.end(),from,to);ck(sg.replace_all(from,to)==std::accumulate(vals.begin(),vals.end(),L(0)));ck(sg.count(to)==std::count(vals.begin(),vals.end(),to));}\n\
    \        std::vector<std::pair<std::size_t,I>> people(n);U groups=1+rd(6);for(auto&[g,s]:people){g=rd(groups);s=I(rd(11))-6;}MovableGroupMaxima\
    \ reps(groups,people);\n        for(int i=0;i<12;++i){U person=rd(n),g=rd(groups);people[person].first=g;std::map<std::size_t,I>\
    \ high;for(auto [group,rating]:people){if(!high.count(group))high[group]=rating;else\
    \ high[group]=std::max(high[group],rating);}\n            I floor=99;for(auto\
    \ [group,mx]:high){(void)group;floor=std::min(floor,mx);}ck(reps.move(person,g)==floor);}\n\
    \    }\n    for(U t=0;t<900;++t){U n=rd(4);std::vector<std::pair<U,U>> types(n);for(auto&[life,rate]:types){life=rd(5);rate=rd(6);}\n\
    \        L target=rd(22);std::optional<L> day;for(U d=0;d<=target&&!day;++d){L\
    \ capacity=0;for(U start=0;start<d;++start){L gain=0;for(auto [life,rate]:types){L\
    \ x=0;for(U now=start;now<d&&now-start<life;++now)x+=rate;gain=std::max(gain,x);}capacity+=gain;}\n\
    \            if(capacity>=target)day=d;}ck(earliest_overlapping_production(types,target)==day);}\n\
    \    for(U z=0;z<400;++z){U k=2+rd(4);std::vector<B> deck;for(U d=1;d<=9;++d)for(U\
    \ j=0;j<k;++j)deck.push_back(B(d));std::shuffle(deck.begin(),deck.end(),rng);\n\
    \        std::array<B,4>a{},b{};std::copy_n(deck.begin(),4,a.begin());std::copy_n(deck.begin()+4,4,b.begin());\n\
    \        auto calc=[](auto const&hand,B extra){std::array<U,10> freq{};for(auto\
    \ v:hand)++freq[v];++freq[extra];U ans=0;for(U i=1;i<=9;++i){U v=i;for(U h=0;h<freq[i];++h)v*=10;ans+=v;}return\
    \ ans;};\n        L wins=0,tot=0;for(auto i=std::size_t(8);i<deck.size();++i)for(auto\
    \ j=std::size_t(8);j<deck.size();++j)if(i!=j){++tot;if(calc(a,deck[i])>calc(b,deck[j]))++wins;}\n\
    \        auto [p,q]=finite_deck_digit_duel(k,a,b);ck(p*tot==wins*q&&std::gcd(p,q)==1);}\n\
    \    for(U z=0;z<280;++z){U k=1+rd(5);std::vector<TargetCreditWheel> wheel(1+rd(3));for(auto&w:wheel){w.price=1+rd(5);w.outcomes.resize(1+rd(4));for(auto&x:w.outcomes)x=rd(4);}\n\
    \        // Enumerate all deterministic policies, and solve the expectation of\
    \ each fixed policy by Gaussian elimination.\n        std::vector<U> policy(k);long\
    \ double best=std::numeric_limits<long double>::infinity();\n        auto enumerate=[&](auto&&self,U\
    \ i)->void{if(i!=k){for(U j=0;j<wheel.size();++j){policy[i]=j;self(self,i+1);}return;}\n\
    \            std::vector<std::vector<long double>> mat(k,std::vector<long double>(k+1));for(U\
    \ r=1;r<=k;++r){auto const&w=wheel[policy[r-1]];mat[r-1][r-1]+=w.outcomes.size();mat[r-1][k]=static_cast<long\
    \ double>(w.price)*w.outcomes.size();for(auto g:w.outcomes)if(g<r)mat[r-1][r-g-1]-=1;}\n\
    \            for(U row=0;row<k;++row){long double pivot=mat[row][row];if(pivot==0)return;for(U\
    \ c=0;c<=k;++c)mat[row][c]/=pivot;for(U other=0;other<k;++other)if(other!=row){auto\
    \ mult=mat[other][row];for(U c=0;c<=k;++c)mat[other][c]-=mult*mat[row][c];}}\n\
    \            best=std::min(best,mat[k-1][k]);};enumerate(enumerate,0);auto ans=target_credit_roulette(wheel,k);ck(bool(ans)==std::isfinite(best));if(ans)ck(std::abs(ans->cost.back()-best)<1e-9L);}\n\
    \    std::array<std::pair<B,B>,3> opts{std::pair<B,B>{0,1},{0,2},{1,2}};\n   \
    \ for(U z=0;z<8000;++z){std::array<U,3> a{rd(4),rd(4),rd(4)};std::vector<std::pair<B,B>>\
    \ pairs(rd(11));for(auto&v:pairs)v=opts[rd(3)];\n        auto dfs=[&](auto&&self,std::array<U,3>\
    \ stock,std::size_t i)->bool{if(i==pairs.size())return true;auto [x,y]=pairs[i];for(int\
    \ f=0;f<2;++f){if(stock[x]){auto next=stock;--next[x];++next[y];if(self(self,next,i+1))return\
    \ true;}std::swap(x,y);}return false;};\n        auto plan=three_counter_transfers(a,pairs);ck(bool(plan)==dfs(dfs,a,0));if(plan){ck(plan->size()==pairs.size());for(std::size_t\
    \ i=0;i<pairs.size();++i){auto [x,y]=pairs[i];auto inc=(*plan)[i];ck((inc==x||inc==y)&&a[inc==x?y:x]>0);++a[inc];--a[inc==x?y:x];}}}\n\
    \    std::vector<std::pair<U,U>> stream{{1,1}};ck(earliest_overlapping_production(stream,UINT64_MAX)==UINT64_MAX);stream={{UINT32_MAX,UINT32_MAX}};L\
    \ target=UINT64_MAX;\n    auto big=earliest_overlapping_production(stream,target);ck(big\
    \ && *big==92682);\n    std::vector<I> many(80);std::iota(many.begin(),many.end(),-40);ck(!distinct_label_subsets_exact(many,40));ck(distinct_label_subsets_exact(many,80)==1);\n\
    \    std::vector<W> top{1000000000000000000LL},other{999999999999999999LL};ck(best_nearby_bag_trade(top,other,1)->sum==1999999999999999999LL);\n\
    \    ck(!MovableGroupMaxima(0,{}).floor());ck(!target_credit_roulette({},1));ck(target_credit_roulette({},0)->cost[0]==0);\n\
    \    bool threw=false;try{std::vector<I>a{2,2};(void)threshold_patience_removal(a,2);}catch(const\
    \ std::invalid_argument&){threw=true;}ck(threw);\n    std::cout<<checks<<\" independent\
    \ and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ActiveCohortRewards.hpp\"\n#include \"daily/algorithm/TargetCreditRoulette.hpp\"\
    \n#include \"daily/algorithm/OverlappingProductionStreams.hpp\"\n#include \"daily/algorithm/BestNearbyBagTrade.hpp\"\
    \n#include \"daily/algorithm/DiscardConsecutiveResidues.hpp\"\n#include \"daily/algorithm/ThresholdPatienceRemoval.hpp\"\
    \n#include \"daily/algorithm/DistinctLabelSubsets.hpp\"\n#include \"daily/algorithm/FiniteDeckDigitDuel.hpp\"\
    \n#include \"daily/algorithm/GlobalBagSubstitutions.hpp\"\n#include \"daily/algorithm/MovableGroupMaxima.hpp\"\
    \n#include \"daily/algorithm/ThreeCounterTransferPlan.hpp\"\n#include \"daily/algorithm/FixedSubsetSpreadSum.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cmath>\n#include\
    \ <cstdint>\n#include <iostream>\n#include <numeric>\n#include <random>\n#include\
    \ <stdexcept>\nusing namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using\
    \ I=std::int32_t;using W=std::int64_t;using B=std::uint8_t;\nstatic L checks=0;\n\
    void ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"bag operations packet\
    \ 08 check \"+std::to_string(checks));}\nint main(){\n    std::mt19937 rng(808347);auto\
    \ rd=[&](U n)->U{return rng()%n;};\n    for(int z=0;z<1400;++z){\n        U n=1+rd(7);std::vector<U>\
    \ history(rd(21));std::vector<L> score(n);std::vector<bool> in(n);\n        for(auto&\
    \ t:history){t=rd(n);in[t]=!in[t];auto count=std::count(in.begin(),in.end(),true);for(U\
    \ i=0;i<n;++i)if(in[i])score[i]+=count;}ck(active_cohort_rewards(n,history)==score);\n\
    \        std::vector<W>a(rd(8)),b(rd(8));for(auto&x:a)x=I(rd(61))-30;for(auto&x:b)x=I(rd(61))-30;L\
    \ gap=rd(12);std::optional<W> best;\n        for(auto x:a)for(auto y:b)if(L(std::abs(x-y))<=gap\
    \ && (!best||x+y>*best))best=x+y;\n        auto trade=best_nearby_bag_trade(a,b,gap);ck(bool(trade)==bool(best));if(trade)ck(trade->sum==*best\
    \ && trade->left<a.size() && trade->right<b.size() && trade->sum==a[trade->left]+b[trade->right]);\n\
    \        U m=1+rd(8);std::vector<U> c(rd(8));for(auto&x:c)x=rd(m);L best_rem=std::accumulate(c.begin(),c.end(),L(0));\n\
    \        auto discard=[&](auto&&self,U mask,U prev,L rem)->void{best_rem=std::min(rem,best_rem);for(U\
    \ i=0;i<c.size();++i)if(!(mask>>i&1) && (!mask||c[i]==prev||c[i]==(prev+1)%m))self(self,mask|(U(1)<<i),c[i],rem-c[i]);};\n\
    \        discard(discard,0,0,best_rem);ck(minimum_residue_discard_remainder(c,m)==best_rem);\n\
    \        std::vector<I> cards(rd(11));std::iota(cards.begin(),cards.end(),-5);std::shuffle(cards.begin(),cards.end(),rng);U\
    \ k=1+rd(6);std::vector<std::vector<std::size_t>> stacks;std::vector<std::size_t>\
    \ times(cards.size());\n        for(std::size_t i=0;i<cards.size();++i){std::size_t\
    \ j=stacks.size();for(std::size_t h=0;h<stacks.size();++h)if(cards[stacks[h].back()]>=cards[i]\
    \ && (j==stacks.size()||cards[stacks[h].back()]<cards[stacks[j].back()]))j=h;\n\
    \            if(j==stacks.size())stacks.emplace_back();\n            stacks[j].push_back(i);if(stacks[j].size()==k){for(auto\
    \ p:stacks[j])times[p]=i+1;stacks.erase(stacks.begin()+std::ptrdiff_t(j));}}\n\
    \        ck(threshold_patience_removal(cards,k)==times);\n        std::vector<I>\
    \ labels(rd(11));for(auto&x:labels)x=I(rd(9))-5;k=rd(12);L ss=0,distinct=0;for(U\
    \ mask=0;mask<(U(1)<<labels.size());++mask)if(U(std::popcount(mask))==k){\n  \
    \          std::vector<I>s;for(U i=0;i<labels.size();++i)if(mask>>i&1)s.push_back(labels[i]);std::sort(s.begin(),s.end());if(!s.empty())ss+=L(W(s.back())-s.front());if(std::adjacent_find(s.begin(),s.end())==s.end())++distinct;}\n\
    \        U mod=1+rd(40);ck(distinct_label_subsets(labels,k,mod)==distinct%mod);ck(distinct_label_subsets_exact(labels,k)==distinct);ck(fixed_subset_spread_sum(labels,k)==ss%1000000007);\n\
    \        std::vector<U> vals(rd(13));for(auto&x:vals)x=rd(12);GlobalBagSubstitutions\
    \ sg(vals);\n        for(int i=0;i<12;++i){U from=rd(15),to=rd(15);std::replace(vals.begin(),vals.end(),from,to);ck(sg.replace_all(from,to)==std::accumulate(vals.begin(),vals.end(),L(0)));ck(sg.count(to)==std::count(vals.begin(),vals.end(),to));}\n\
    \        std::vector<std::pair<std::size_t,I>> people(n);U groups=1+rd(6);for(auto&[g,s]:people){g=rd(groups);s=I(rd(11))-6;}MovableGroupMaxima\
    \ reps(groups,people);\n        for(int i=0;i<12;++i){U person=rd(n),g=rd(groups);people[person].first=g;std::map<std::size_t,I>\
    \ high;for(auto [group,rating]:people){if(!high.count(group))high[group]=rating;else\
    \ high[group]=std::max(high[group],rating);}\n            I floor=99;for(auto\
    \ [group,mx]:high){(void)group;floor=std::min(floor,mx);}ck(reps.move(person,g)==floor);}\n\
    \    }\n    for(U t=0;t<900;++t){U n=rd(4);std::vector<std::pair<U,U>> types(n);for(auto&[life,rate]:types){life=rd(5);rate=rd(6);}\n\
    \        L target=rd(22);std::optional<L> day;for(U d=0;d<=target&&!day;++d){L\
    \ capacity=0;for(U start=0;start<d;++start){L gain=0;for(auto [life,rate]:types){L\
    \ x=0;for(U now=start;now<d&&now-start<life;++now)x+=rate;gain=std::max(gain,x);}capacity+=gain;}\n\
    \            if(capacity>=target)day=d;}ck(earliest_overlapping_production(types,target)==day);}\n\
    \    for(U z=0;z<400;++z){U k=2+rd(4);std::vector<B> deck;for(U d=1;d<=9;++d)for(U\
    \ j=0;j<k;++j)deck.push_back(B(d));std::shuffle(deck.begin(),deck.end(),rng);\n\
    \        std::array<B,4>a{},b{};std::copy_n(deck.begin(),4,a.begin());std::copy_n(deck.begin()+4,4,b.begin());\n\
    \        auto calc=[](auto const&hand,B extra){std::array<U,10> freq{};for(auto\
    \ v:hand)++freq[v];++freq[extra];U ans=0;for(U i=1;i<=9;++i){U v=i;for(U h=0;h<freq[i];++h)v*=10;ans+=v;}return\
    \ ans;};\n        L wins=0,tot=0;for(auto i=std::size_t(8);i<deck.size();++i)for(auto\
    \ j=std::size_t(8);j<deck.size();++j)if(i!=j){++tot;if(calc(a,deck[i])>calc(b,deck[j]))++wins;}\n\
    \        auto [p,q]=finite_deck_digit_duel(k,a,b);ck(p*tot==wins*q&&std::gcd(p,q)==1);}\n\
    \    for(U z=0;z<280;++z){U k=1+rd(5);std::vector<TargetCreditWheel> wheel(1+rd(3));for(auto&w:wheel){w.price=1+rd(5);w.outcomes.resize(1+rd(4));for(auto&x:w.outcomes)x=rd(4);}\n\
    \        // Enumerate all deterministic policies, and solve the expectation of\
    \ each fixed policy by Gaussian elimination.\n        std::vector<U> policy(k);long\
    \ double best=std::numeric_limits<long double>::infinity();\n        auto enumerate=[&](auto&&self,U\
    \ i)->void{if(i!=k){for(U j=0;j<wheel.size();++j){policy[i]=j;self(self,i+1);}return;}\n\
    \            std::vector<std::vector<long double>> mat(k,std::vector<long double>(k+1));for(U\
    \ r=1;r<=k;++r){auto const&w=wheel[policy[r-1]];mat[r-1][r-1]+=w.outcomes.size();mat[r-1][k]=static_cast<long\
    \ double>(w.price)*w.outcomes.size();for(auto g:w.outcomes)if(g<r)mat[r-1][r-g-1]-=1;}\n\
    \            for(U row=0;row<k;++row){long double pivot=mat[row][row];if(pivot==0)return;for(U\
    \ c=0;c<=k;++c)mat[row][c]/=pivot;for(U other=0;other<k;++other)if(other!=row){auto\
    \ mult=mat[other][row];for(U c=0;c<=k;++c)mat[other][c]-=mult*mat[row][c];}}\n\
    \            best=std::min(best,mat[k-1][k]);};enumerate(enumerate,0);auto ans=target_credit_roulette(wheel,k);ck(bool(ans)==std::isfinite(best));if(ans)ck(std::abs(ans->cost.back()-best)<1e-9L);}\n\
    \    std::array<std::pair<B,B>,3> opts{std::pair<B,B>{0,1},{0,2},{1,2}};\n   \
    \ for(U z=0;z<8000;++z){std::array<U,3> a{rd(4),rd(4),rd(4)};std::vector<std::pair<B,B>>\
    \ pairs(rd(11));for(auto&v:pairs)v=opts[rd(3)];\n        auto dfs=[&](auto&&self,std::array<U,3>\
    \ stock,std::size_t i)->bool{if(i==pairs.size())return true;auto [x,y]=pairs[i];for(int\
    \ f=0;f<2;++f){if(stock[x]){auto next=stock;--next[x];++next[y];if(self(self,next,i+1))return\
    \ true;}std::swap(x,y);}return false;};\n        auto plan=three_counter_transfers(a,pairs);ck(bool(plan)==dfs(dfs,a,0));if(plan){ck(plan->size()==pairs.size());for(std::size_t\
    \ i=0;i<pairs.size();++i){auto [x,y]=pairs[i];auto inc=(*plan)[i];ck((inc==x||inc==y)&&a[inc==x?y:x]>0);++a[inc];--a[inc==x?y:x];}}}\n\
    \    std::vector<std::pair<U,U>> stream{{1,1}};ck(earliest_overlapping_production(stream,UINT64_MAX)==UINT64_MAX);stream={{UINT32_MAX,UINT32_MAX}};L\
    \ target=UINT64_MAX;\n    auto big=earliest_overlapping_production(stream,target);ck(big\
    \ && *big==92682);\n    std::vector<I> many(80);std::iota(many.begin(),many.end(),-40);ck(!distinct_label_subsets_exact(many,40));ck(distinct_label_subsets_exact(many,80)==1);\n\
    \    std::vector<W> top{1000000000000000000LL},other{999999999999999999LL};ck(best_nearby_bag_trade(top,other,1)->sum==1999999999999999999LL);\n\
    \    ck(!MovableGroupMaxima(0,{}).floor());ck(!target_credit_roulette({},1));ck(target_credit_roulette({},0)->cost[0]==0);\n\
    \    bool threw=false;try{std::vector<I>a{2,2};(void)threshold_patience_removal(a,2);}catch(const\
    \ std::invalid_argument&){threw=true;}ck(threw);\n    std::cout<<checks<<\" independent\
    \ and boundary checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ActiveCohortRewards.hpp
  - daily/algorithm/TargetCreditRoulette.hpp
  - daily/algorithm/OverlappingProductionStreams.hpp
  - daily/algorithm/BestNearbyBagTrade.hpp
  - daily/algorithm/DiscardConsecutiveResidues.hpp
  - daily/algorithm/ThresholdPatienceRemoval.hpp
  - daily/algorithm/DistinctLabelSubsets.hpp
  - daily/algorithm/FiniteDeckDigitDuel.hpp
  - daily/algorithm/GlobalBagSubstitutions.hpp
  - daily/algorithm/MovableGroupMaxima.hpp
  - daily/algorithm/ThreeCounterTransferPlan.hpp
  - daily/algorithm/FixedSubsetSpreadSum.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_08.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_08.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_08.cpp
- /library/tests/multiset_expansion_08.cpp.html
title: tests/multiset_expansion_08.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalancedTwoSlotChambers.hpp
    title: "\u5404\u5BA4\u4E8C\u54C1\u307E\u3067\u3067\u90E8\u5C4B\u306E\u91CD\u3055\
      \u3092\u5E73\u5747\u306B\u8FD1\u3065\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BudgetedSkillPartitions.hpp
    title: "\u73ED\u3054\u3068\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\
      \u5DEE\u306E\u5408\u8A08\u304C\u4E88\u7B97\u4EE5\u4E0B\u306B\u306A\u308B\u73ED\
      \u5206\u3051\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CardDuelOutcomeTable.hpp
    title: "\u52DD\u6557\u6570\u3092\u6307\u5B9A\u3057\u305F\u3068\u304D\u4E8C\u4EBA\
      \u306E\u672D\u9806\u306E\u7D44\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExplicitSubsetGcdHistogram.hpp
    title: "\u9078\u3093\u3060\u54C1\u306E\u6700\u5927\u516C\u7D04\u6570\u3054\u3068\
      \u306B\u90E8\u5206\u96C6\u5408\u306E\u6570\u3092\u96C6\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HappyParticipationSizes.hpp
    title: "\u53C2\u52A0\u30FB\u4E0D\u53C2\u52A0\u306E\u5168\u54E1\u304C\u898F\u6A21\
      \u306B\u7D0D\u5F97\u3067\u304D\u308B\u4EBA\u6570\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RankedShareGroups.hpp
    title: "\u540C\u4EBA\u6570\u306E\u5404\u7D44\u3067\u6307\u5B9A\u9806\u4F4D\u306E\
      \u54C1\u306E\u4FA1\u5024\u3092\u53D6\u308A\u51FA\u3059"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPrizeMaximum.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u62BD\u9078\u3092\u7E70\u308A\u8FD4\u3057\u3066\
      \u5F97\u308B\u6700\u9AD8\u666F\u54C1\u5024\u306E\u671F\u5F85\u5024\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReusableRecipeUnlocks.hpp
    title: "\u6750\u6599\u3092\u6D88\u8CBB\u305B\u305A\u306B\u4F5C\u308C\u308B\u6599\
      \u7406\u3092\u9806\u756A\u306B\u89E3\u653E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TolerantApartmentMatches.hpp
    title: "\u5E0C\u671B\u9762\u7A4D\u3068\u306E\u8A31\u5BB9\u5DEE\u3092\u5B88\u3063\
      \u3066\u90E8\u5C4B\u3092\u3067\u304D\u308B\u3060\u3051\u591A\u304F\u5272\u308A\
      \u5F53\u3066\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TriggeredRebateShopping.hpp
    title: "\u4E00\u5B9A\u984D\u3092\u8D85\u3059\u3068\u9084\u5143\u3055\u308C\u308B\
      \u5E97\u3067\u6E80\u8DB3\u5EA6\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoDimensionalCoinRadius.hpp
    title: "\u4E8C\u6210\u5206\u306E\u786C\u8CA8\u3092\u91CD\u306D\u3066\u6307\u5B9A\
      \u534A\u5F84\u306B\u5C4A\u304F\u6700\u5C11\u679A\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniformDiceSumDistribution.hpp
    title: "\u72EC\u7ACB\u306A\u4E00\u69D8\u30C0\u30A4\u30B9\u306E\u5408\u8A08\u70B9\
      \u304C\u6307\u5B9A\u7BC4\u56F2\u306B\u5165\u308B\u78BA\u7387\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/detail/BagProbabilityRounding.hpp
    title: daily/algorithm/detail/BagProbabilityRounding.hpp
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/BudgetedSkillPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedSkillPartitions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint32_t budgeted_skill_partitions(std::span<const\
    \ std::int32_t> values,std::uint32_t budget,std::uint32_t mod=1000000007){\n \
    \   using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );if(values.size()>=std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    group count\");\n    U w=U(budget)+1;auto n=values.size();if(n+1>std::numeric_limits<std::size_t>::max()/w)throw\
    \ std::length_error(\"DP dimensions\");\n    std::vector<std::int32_t> a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::uint32_t>\
    \ dp((n+1)*w),nxt(dp.size());dp[0]=1%mod;\n    auto plus=[&](auto&dest,U val){dest=std::uint32_t((dest+val)%mod);};\n\
    \    for(std::size_t i=0;i<n;++i){std::fill(nxt.begin(),nxt.end(),0);U gap=i?U(std::int64_t(a[i])-a[i-1]):0;\n\
    \        for(std::size_t j=0;j<=i;++j){U inc=gap*j;if(inc>budget)continue;for(U\
    \ cost=0;cost+inc<=budget;++cost){\n            U v=dp[j*w+cost];if(!v)continue;auto\
    \ idx=j*w+cost+inc;plus(nxt[idx],(j+1)*v);plus(nxt[idx+w],v);if(j)plus(nxt[idx-w],j*v);}}dp.swap(nxt);}\n\
    \    U total=0;for(U s=0;s<w;++s)total=(total+dp[s])%mod;return std::uint32_t(total);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TolerantApartmentMatches.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TolerantApartmentMatches.hpp.html\n\
    #line 16 \"daily/algorithm/TolerantApartmentMatches.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t,std::size_t>> tolerant_apartment_matches(std::span<const\
    \ std::int64_t> wanted,std::span<const std::int64_t> offered,std::uint64_t d){\n\
    \    using U=std::uint64_t;auto sorted=[](auto list){std::vector<std::pair<std::int64_t,std::size_t>>\
    \ s;for(std::size_t i=0;i<list.size();++i)s.emplace_back(list[i],i);std::sort(s.begin(),s.end());return\
    \ s;};\n    auto a=sorted(wanted),b=sorted(offered);std::size_t i=0,j=0;std::vector<std::pair<std::size_t,std::size_t>>\
    \ out;\n    while(i<a.size()&&j<b.size()){auto x=a[i].first,y=b[j].first;if(x<y&&U(y)-U(x)>d)++i;else\
    \ if(y<x&&U(x)-U(y)>d)++j;else{out.emplace_back(a[i].second,b[j].second);++i;++j;}}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CardDuelOutcomeTable.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CardDuelOutcomeTable.hpp.html\n\
    #line 16 \"daily/algorithm/CardDuelOutcomeTable.hpp\"\n\nnamespace eez::daily\
    \ {\nclass CardDuelOutcomeTable{\n    using V=std::uint32_t;using U=std::uint64_t;V\
    \ mod_;std::vector<std::vector<V>> choose_,d_;std::vector<V> fact_;\n    void\
    \ check(V n)const{if(n>=fact_.size())throw std::out_of_range(\"table size\");}\n\
    public:\n    CardDuelOutcomeTable(V max_n,V mod=1000000007):mod_(mod){if(!mod||max_n>5000)throw\
    \ std::invalid_argument(\"positive modulus and bound <=5000\");\n        choose_.resize(max_n+1);d_.resize(max_n+1);fact_.resize(max_n+1);choose_[0]={1%mod};d_[0]={1%mod};fact_[0]=1%mod;\n\
    \        for(V n=1;n<=max_n;++n){fact_[n]=V(U(fact_[n-1])*n%mod);choose_[n].assign(n+1,1%mod);d_[n].assign(n+1,0);\n\
    \            for(V k=1;k<n;++k){choose_[n][k]=V((U(choose_[n-1][k-1])+choose_[n-1][k])%mod);\n\
    \                U x=U(k)*d_[n-1][k]+U(n-k)*d_[n-1][k-1];if(n>1)x+=U(n-1)*d_[n-2][k-1];d_[n][k]=V(x%mod);}}}\n\
    \    V count(V n,V a,V b)const{check(n);if(U(a)+b>n)return 0;auto m=a+b;return\
    \ V(U(fact_[n])*choose_[n][m]%mod_*d_[m][a]%mod_);}\n    std::optional<std::pair<std::vector<V>,std::vector<V>>>\
    \ example(V n,V a,V b)const{check(n);if(U(a)+b>n||((a==0)!=(b==0)))return std::nullopt;auto\
    \ m=a+b;\n        std::vector<V> p(n),q(n);for(V i=0;i<n;++i){p[i]=i+1;q[i]=i<m?(i+a)%m+1:i+1;}return\
    \ std::pair{std::move(p),std::move(q)};}\n};\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/UniformDiceSumDistribution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDiceSumDistribution.hpp.html\n\
    #line 2 \"daily/algorithm/detail/BagProbabilityRounding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/BagProbabilityRounding.hpp.html\n\
    #line 2 \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
    #include <compare>\n#line 8 \"daily/math/SignedDecimalInteger.hpp\"\n#include\
    \ <string>\n#include <string_view>\n#line 12 \"daily/math/SignedDecimalInteger.hpp\"\
    \n\nnamespace eez::daily {\n\n// Signed decimal I/O and ordinary integer arithmetic.\
    \ Multiplication is schoolbook.\nclass SignedDecimalInteger {\n    using U=std::uint32_t;\n\
    \    using W=std::uint64_t;\n    static constexpr U base=1'000'000'000;\n    std::vector<U>\
    \ limbs_;\n    bool negative_=false;\n    void normalize() {\n        while(!limbs_.empty()&&!limbs_.back())limbs_.pop_back();\n\
    \        if(limbs_.empty())negative_=false;\n    }\n    static std::strong_ordering\
    \ compare_abs(const SignedDecimalInteger& a,const SignedDecimalInteger& b) {\n\
    \        if(a.limbs_.size()!=b.limbs_.size())return a.limbs_.size()<=>b.limbs_.size();\n\
    \        for(auto i=a.limbs_.size();i-- >0;)if(a.limbs_[i]!=b.limbs_[i])return\
    \ a.limbs_[i]<=>b.limbs_[i];\n        return std::strong_ordering::equal;\n  \
    \  }\n    static void sub_abs(std::vector<U>& a,const std::vector<U>& b) {\n \
    \       U carry=0;\n        for(std::size_t i=0;i<a.size();++i){\n           \
    \ const U v=(i<b.size()?b[i]:0)+carry;\n            carry=a[i]<v;\n          \
    \  a[i]=a[i]+(carry?base:0)-v;\n        }\n    }\npublic:\n    SignedDecimalInteger()=default;\n\
    \    explicit SignedDecimalInteger(std::string_view s) {\n        std::size_t\
    \ begin=0;\n        if(!s.empty()&&(s[0]=='-'||s[0]=='+')){negative_=s[0]=='-';++begin;}\n\
    \        if(begin==s.size())throw std::invalid_argument(\"missing integer digits\"\
    );\n        for(auto end=s.size();end>begin;){\n            const auto first=end-begin>9?end-9:begin;\n\
    \            U v=0;\n            for(auto i=first;i<end;++i){\n              \
    \  if(s[i]<'0'||s[i]>'9')throw std::invalid_argument(\"invalid decimal digit\"\
    );\n                v=10*v+U(s[i]-'0');\n            }\n            limbs_.push_back(v);\n\
    \            end=first;\n        }\n        normalize();\n    }\n    std::string\
    \ str() const {\n        if(limbs_.empty())return \"0\";\n        std::string\
    \ out=negative_?\"-\":\"\";\n        out+=std::to_string(limbs_.back());\n   \
    \     for(auto i=limbs_.size()-1;i-- >0;){\n            const auto s=std::to_string(limbs_[i]);\n\
    \            out.append(9-s.size(),'0');out+=s;\n        }\n        return out;\n\
    \    }\n    friend bool operator==(const SignedDecimalInteger&,const SignedDecimalInteger&)=default;\n\
    \    friend std::strong_ordering operator<=>(const SignedDecimalInteger& a,const\
    \ SignedDecimalInteger& b){\n        if(a.negative_!=b.negative_)return a.negative_?std::strong_ordering::less:std::strong_ordering::greater;\n\
    \        const auto r=compare_abs(a,b);\n        return a.negative_?0<=>r:r;\n\
    \    }\n    SignedDecimalInteger operator-() const {\n        auto out=*this;\n\
    \        if(!limbs_.empty())out.negative_=!negative_;\n        return out;\n \
    \   }\n    friend SignedDecimalInteger operator+(SignedDecimalInteger a,SignedDecimalInteger\
    \ b){\n        if(a.negative_!=b.negative_){\n            if(compare_abs(a,b)<0)std::swap(a,b);\n\
    \            sub_abs(a.limbs_,b.limbs_);a.normalize();\n            return a;\n\
    \        }\n        if(a.limbs_.size()<b.limbs_.size())std::swap(a,b);\n     \
    \   U carry=0;\n        for(std::size_t i=0;i<a.limbs_.size();++i){\n        \
    \    const U x=a.limbs_[i]+(i<b.limbs_.size()?b.limbs_[i]:0)+carry;\n        \
    \    carry=x>=base;a.limbs_[i]=x-(carry?base:0);\n        }\n        if(carry)a.limbs_.push_back(carry);\n\
    \        return a;\n    }\n    friend SignedDecimalInteger operator-(const SignedDecimalInteger&\
    \ a,const SignedDecimalInteger& b){return a+(-b);}\n    friend SignedDecimalInteger\
    \ operator*(const SignedDecimalInteger& a,const SignedDecimalInteger& b){\n  \
    \      SignedDecimalInteger c;\n        if(a.limbs_.empty()||b.limbs_.empty())return\
    \ c;\n        if(a.limbs_.size()>c.limbs_.max_size()-b.limbs_.size())\n      \
    \      throw std::length_error(\"decimal product length overflow\");\n       \
    \ c.limbs_.resize(a.limbs_.size()+b.limbs_.size());\n        c.negative_=a.negative_!=b.negative_;\n\
    \        for(std::size_t i=0;i<a.limbs_.size();++i){\n            W carry=0;\n\
    \            for(std::size_t j=0;j<b.limbs_.size();++j){\n                const\
    \ W v=W(a.limbs_[i])*b.limbs_[j]+c.limbs_[i+j]+carry;\n                c.limbs_[i+j]=U(v%base);carry=v/base;\n\
    \            }\n            c.limbs_[i+b.limbs_.size()]=U(carry);\n        }\n\
    \        c.normalize();\n        return c;\n    }\n    std::pair<SignedDecimalInteger,std::int64_t>\
    \ divmod(U d) const {\n        if(!d)throw std::invalid_argument(\"integer division\
    \ by zero\");\n        auto a=*this;\n        W r=0;\n        for(auto i=a.limbs_.size();i--\
    \ >0;){\n            const W v=r*base+a.limbs_[i];\n            a.limbs_[i]=U(v/d);r=v%d;\n\
    \        }\n        a.normalize();\n        const auto signed_r=std::int64_t(r);\n\
    \        return {std::move(a),negative_?-signed_r:signed_r};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 6 \"daily/algorithm/detail/BagProbabilityRounding.hpp\"\
    \n\nnamespace eez::daily::bag_probability_detail {\nusing Big=SignedDecimalInteger;\n\
    inline Big integer(std::uint64_t n){return Big(std::to_string(n));}\ninline Big\
    \ power(Big a,std::uint32_t exponent){auto r=integer(1);for(;exponent;exponent>>=1){if(exponent&1)r=r*a;if(exponent>1)a=a*a;}return\
    \ r;}\n// Positive denominator; the caller supplies an upper bound for the absolute\
    \ integer part.\ninline std::int64_t millionths(const Big& value,const Big& den,std::uint64_t\
    \ bound){\n    bool negative=value<Big{};auto scaled=(negative?-value:value)*integer(1000000);std::uint64_t\
    \ lo=0,hi=bound*1000000;\n    while(lo<hi){auto diff=hi-lo,mid=lo+diff/2+diff%2;if(den*integer(mid)<=scaled)lo=mid;else\
    \ hi=mid-1;}\n    auto twice=(scaled-den*integer(lo))*integer(2);if(twice>den||(twice==den&&(lo&1)))++lo;\n\
    \    return negative?-std::int64_t(lo):std::int64_t(lo);\n}\n}\n#line 17 \"daily/algorithm/UniformDiceSumDistribution.hpp\"\
    \n\nnamespace eez::daily {\nstruct UniformDiceDistribution{std::uint64_t lower;std::vector<long\
    \ double> masses;\n    long double between(std::uint64_t l,std::uint64_t r)const{if(l>r||r<lower)return\
    \ 0;l=std::max(l,lower)-lower;r=std::min<std::uint64_t>(r-lower,masses.size()-1);\n\
    \        long double total=0;for(auto i=l;i<=r;++i)total+=masses[i];return std::clamp(total,0.L,1.L);}\n\
    };\ninline UniformDiceDistribution uniform_dice_sum_distribution(std::span<const\
    \ std::uint32_t> sides,std::size_t limit=2000000){\n    if(!limit)throw std::length_error(\"\
    state limit\");\n    std::vector<long double> dp{1};for(auto s:sides){if(!s)throw\
    \ std::invalid_argument(\"positive sides\");if(s==1)continue;\n        if(s-1>limit-dp.size())throw\
    \ std::length_error(\"state limit\");\n    std::vector<long double> next(dp.size()+s-1);long\
    \ double window=0;\n        for(std::size_t t=0;t<=(next.size()-1)/2;++t){if(t<dp.size())window+=dp[t];if(t>=s)window-=dp[t-s];auto\
    \ val=std::max(0.L,window/s);next[t]=val;next[next.size()-1-t]=val;}dp.swap(next);}\n\
    \    if(sides.size()>std::numeric_limits<std::uint64_t>::max()-(dp.size()-1))throw\
    \ std::overflow_error(\"sum support\");\n    return {sides.size(),std::move(dp)};\n\
    }\ninline std::int64_t exact_dice_interval_millionths(std::span<const std::uint32_t>\
    \ sides,std::uint64_t l,std::uint64_t r){\n    using namespace bag_probability_detail;if(sides.size()>150)throw\
    \ std::length_error(\"exact dice limit\");\n    std::vector<Big> dp{integer(1)};auto\
    \ total=integer(1);for(auto s:sides){if(!s)throw std::invalid_argument(\"positive\
    \ sides\");if(s==1)continue;\n        if(s-1>4096-dp.size())throw std::length_error(\"\
    exact sum support\");\n        total=total*integer(s);std::vector<Big> next(dp.size()+s-1);Big\
    \ window;\n        for(std::size_t t=0;t<=(next.size()-1)/2;++t){if(t<dp.size())window=window+dp[t];if(t>=s)window=window-dp[t-s];next[t]=window;next[next.size()-1-t]=window;}dp.swap(next);}\n\
    \    Big good;for(std::size_t i=0;i<dp.size();++i){auto v=i+sides.size();if(l<=v&&v<=r)good=good+dp[i];}\n\
    \    return millionths(good,total,1);\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/RepeatedPrizeMaximum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrizeMaximum.hpp.html\n\
    #line 6 \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\n#include <cmath>\n#line\
    \ 18 \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<long double> expected_best_prize(std::span<const std::pair<std::int32_t,std::uint32_t>>\
    \ prizes,std::uint64_t draws){\n    using U=std::uint64_t;if(!draws)throw std::invalid_argument(\"\
    positive draws\");std::map<std::int32_t,U> mass;U total=0;for(auto [v,w]:prizes)if(w){if(w>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"total weight\");total+=w;mass[v]+=w;}\n    if(mass.empty())return\
    \ std::nullopt;\n    auto it=mass.begin();auto old=it->first;long double ans=old;U\
    \ lower=it->second;for(++it;it!=mass.end();++it){auto [value,w]=*it;\n       \
    \ auto logp=lower<total-lower?std::log(static_cast<long double>(lower)/total):std::log1p(-static_cast<long\
    \ double>(total-lower)/total);\n        ans+=(std::int64_t(value)-old)*(-std::expm1(static_cast<long\
    \ double>(draws)*logp));lower+=w;old=value;}return ans;\n}\ninline std::optional<std::int64_t>\
    \ exact_best_prize_millionths(std::span<const std::pair<std::int32_t,std::uint32_t>>\
    \ prizes,std::uint32_t draws){\n    using namespace bag_probability_detail;using\
    \ U=std::uint64_t;if(!draws||draws>256)throw std::invalid_argument(\"exact draws\
    \ in 1..256\");\n    std::map<std::int32_t,U> mass;U total=0;for(auto [v,w]:prizes)if(w){if(w>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"total weight\");total+=w;mass[v]+=w;}\n    if(mass.size()>4096)throw\
    \ std::length_error(\"exact support\");\n    if(mass.empty())return std::nullopt;\n\
    \    U prefix=0;Big prev,numerator;for(auto [value,w]:mass){prefix+=w;auto next=power(integer(prefix),draws);\n\
    \        numerator=numerator+(next-prev)*Big(std::to_string(value));prev=std::move(next);}\n\
    \    return millionths(numerator,prev,U(1)<<31);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ExplicitSubsetGcdHistogram.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExplicitSubsetGcdHistogram.hpp.html\n\
    #line 16 \"daily/algorithm/ExplicitSubsetGcdHistogram.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint32_t> explicit_subset_gcd_histogram(std::span<const\
    \ std::uint32_t> a,std::uint32_t mod=1000000007,std::uint32_t dense_limit=2000000){\n\
    \    using U=std::uint64_t;if(!mod)throw std::invalid_argument(\"positive modulus\"\
    );if(a.empty())return {0};\n    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max()||a.size()==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"dense table\");\n    std::vector<std::size_t> f(std::size_t(mx)+1);for(auto\
    \ x:a){if(!x)throw std::invalid_argument(\"positive values\");++f[x];}\n    std::vector<std::uint32_t>\
    \ pow2(a.size()+1),out(f.size());pow2[0]=1%mod;for(std::size_t i=1;i<pow2.size();++i)pow2[i]=std::uint32_t(U(pow2[i-1])*2%mod);\n\
    \    for(U d=mx;d;--d){std::size_t count=0;U higher=0;for(U x=d;x<=mx;x+=d){count+=f[x];higher=(higher+out[x])%mod;}out[d]=std::uint32_t((U(pow2[count])+2*U(mod)-1-higher)%mod);}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HappyParticipationSizes.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HappyParticipationSizes.hpp.html\n\
    #line 16 \"daily/algorithm/HappyParticipationSizes.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> happy_participation_sizes(std::span<const\
    \ std::int32_t> thresholds){\n    if(thresholds.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"participants\");\n    std::vector<std::int32_t>a(thresholds.begin(),thresholds.end());std::sort(a.begin(),a.end());std::vector<std::size_t>\
    \ out;\n    for(std::size_t k=0;;++k){auto n=std::int64_t(k);if((!k||a[k-1]<n)&&(k==a.size()||n<a[k]))out.push_back(k);if(k==a.size())break;}return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ReusableRecipeUnlocks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableRecipeUnlocks.hpp.html\n\
    #line 16 \"daily/algorithm/ReusableRecipeUnlocks.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ReusableRecipe{std::size_t output;std::vector<std::size_t> inputs;};\n\
    struct RecipeUnlockList{std::vector<bool> available;std::vector<std::size_t> produced;};\n\
    inline RecipeUnlockList reusable_recipe_unlocks(std::size_t items,std::span<const\
    \ ReusableRecipe> rules,std::span<const std::size_t> supplies){\n    std::vector<bool>\
    \ declared(items);std::vector<std::vector<std::size_t>> used(items);std::vector<std::size_t>\
    \ missing(rules.size());\n    for(std::size_t r=0;r<rules.size();++r){auto const&[out,in]=rules[r];if(out>=items||declared[out])throw\
    \ std::invalid_argument(\"unique recipe per registered item\");declared[out]=true;missing[r]=in.size();for(auto\
    \ x:in){if(x>=items)throw std::out_of_range(\"ingredient\");used[x].push_back(r);}}\n\
    \    RecipeUnlockList result{std::vector<bool>(items),{}};std::vector<std::size_t>\
    \ queue;\n    auto activate=[&](std::size_t x,bool made){if(!result.available[x]){result.available[x]=true;queue.push_back(x);if(made)result.produced.push_back(x);}};\n\
    \    for(auto x:supplies){if(x>=items)throw std::out_of_range(\"supply\");activate(x,false);}for(std::size_t\
    \ r=0;r<rules.size();++r)if(!missing[r])activate(rules[r].output,true);\n    for(std::size_t\
    \ i=0;i<queue.size();++i)for(auto r:used[queue[i]])if(!--missing[r])activate(rules[r].output,true);\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RankedShareGroups.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedShareGroups.hpp.html\n\
    #line 16 \"daily/algorithm/RankedShareGroups.hpp\"\n\nnamespace eez::daily {\n\
    struct RankedSharePlan{std::int64_t score=0;std::vector<std::vector<std::size_t>>\
    \ groups;};\ninline RankedSharePlan ranked_share_groups(std::span<const std::int32_t>\
    \ values,std::size_t s,std::size_t r){\n    if(!r||r>s||values.size()%s||values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"group size and rank\");\n    std::vector<std::size_t>\
    \ p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto\
    \ i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});\n    std::size_t\
    \ n=values.size()/s,hi=0,lo=n*r;RankedSharePlan out;out.groups.resize(n);for(auto&g:out.groups){g.reserve(s);for(std::size_t\
    \ i=0;i<r;++i)g.push_back(p[hi++]);out.score+=values[g.back()];for(std::size_t\
    \ i=r;i<s;++i)g.push_back(p[lo++]);}return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TwoDimensionalCoinRadius.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDimensionalCoinRadius.hpp.html\n\
    #line 16 \"daily/algorithm/TwoDimensionalCoinRadius.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::size_t>> two_dimensional_coin_radius(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> coins,std::uint32_t r,std::size_t state_limit=4000000){\n\
    \    using U=std::uint64_t;if(!r)return std::vector<std::size_t>{};U axis=U(r)+1;if(axis>state_limit/axis)throw\
    \ std::length_error(\"disk state budget\");std::size_t sz=std::size_t(axis*axis);\n\
    \    std::vector<std::size_t> from(sz,sz),which(sz),queue{0};from[0]=0;U goal=U(r)*r;for(std::size_t\
    \ h=0;h<queue.size();++h){auto id=queue[h];U x=id/axis,y=id%axis;\n        for(std::size_t\
    \ c=0;c<coins.size();++c){auto [dx,dy]=coins[c];U u=x+dx,v=y+dy;if(u>r||v>r)continue;U\
    \ cmp=goal-u*u;if(v*v>cmp)continue;\n            auto j=std::size_t(u*axis+v);if(from[j]!=sz)continue;from[j]=id;which[j]=c;if(v*v==cmp){std::vector<std::size_t>\
    \ path;for(auto i=j;i;i=from[i])path.push_back(which[i]);std::reverse(path.begin(),path.end());return\
    \ path;}queue.push_back(j);}}\n    return std::nullopt;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TriggeredRebateShopping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TriggeredRebateShopping.hpp.html\n\
    #line 16 \"daily/algorithm/TriggeredRebateShopping.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RebateShoppingChoice{std::uint64_t value=0,listed=0;};\ninline RebateShoppingChoice\
    \ triggered_rebate_shopping(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ items,std::uint32_t budget,std::uint32_t threshold,std::uint32_t rebate,std::size_t\
    \ cap_limit=2000000){\n    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"items\");U listed=0;for(auto [p,v]:items){(void)v;listed+=p;}U\
    \ cap=std::min(listed,U(budget)+rebate);\n    if(cap>cap_limit||cap>=std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"checkout table\");\n    std::vector<std::optional<U>> dp(std::size_t(cap)+1);dp[0]=0;for(auto\
    \ [price,val]:items){for(std::size_t k=dp.size();k-->price;)if(dp[k-price]){U\
    \ next=*dp[k-price]+val;if(!dp[k]||next>*dp[k])dp[k]=next;}}\n    RebateShoppingChoice\
    \ out;for(std::size_t k=0;k<dp.size();++k)if(dp[k] && (k<=budget||k>threshold)\
    \ && *dp[k]>out.value)out={*dp[k],k};return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/BalancedTwoSlotChambers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoSlotChambers.hpp.html\n\
    #line 16 \"daily/algorithm/BalancedTwoSlotChambers.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoSlotChambers{std::uint64_t numerator=0;std::vector<std::vector<std::size_t>>\
    \ rooms;};\ninline TwoSlotChambers balanced_two_slot_chambers(std::span<const\
    \ std::uint32_t> mass,std::uint32_t chambers){\n    using U=std::uint64_t;if(!chambers||chambers>1000000||mass.size()>2*std::size_t(chambers))throw\
    \ std::invalid_argument(\"room capacity\");std::vector<std::pair<std::uint32_t,std::size_t>>\
    \ p(2*std::size_t(chambers),{0,mass.size()});\n    U total=0;for(std::size_t i=0;i<mass.size();++i){p[i]={mass[i],i};total+=mass[i];}std::sort(p.begin(),p.end());TwoSlotChambers\
    \ out;out.rooms.resize(chambers);\n    for(std::size_t i=0;i<chambers;++i){auto\
    \ [a,ja]=p[i];auto [b,jb]=p[p.size()-1-i];if(ja!=mass.size())out.rooms[i].push_back(ja);if(jb!=mass.size())out.rooms[i].push_back(jb);\n\
    \        U scaled=(U(a)+b)*chambers,delta=scaled>=total?scaled-total:total-scaled;if(delta>std::numeric_limits<U>::max()-out.numerator)throw\
    \ std::overflow_error(\"chamber deviation\");out.numerator+=delta;}\n    return\
    \ out;\n}\n} // namespace eez::daily\n#line 13 \"tests/multiset_expansion_11.cpp\"\
    \n#include <bit>\n#include <iostream>\n#include <random>\nusing U=std::uint32_t;using\
    \ L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;using namespace eez::daily;\n\
    static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"\
    bag test packet 11 check \"+std::to_string(checks));}\nstatic W round6(W p,W q){bool\
    \ neg=p<0;p=std::abs(p)*1000000;W w=p/q,r=p%q;if(2*r>q||(2*r==q&&w%2))++w;return\
    \ neg?-w:w;}\nint main(){\n    for(U mod:{1U,8U,1000000007U}){CardDuelOutcomeTable\
    \ duel(9,mod);U fact=1;for(U n=0;n<=9;++n){if(n)fact*=n;std::vector<U> p(n);std::iota(p.begin(),p.end(),1U);std::vector<std::vector<L>>\
    \ count(n+1,std::vector<L>(n+1));\n        do{U a=0,b=0;for(U i=0;i<n;++i){a+=i+1>p[i];b+=i+1<p[i];}count[a][b]+=fact;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(U a=0;a<=n;++a)for(U b=0;b<=n;++b){ck(duel.count(n,a,b)==count[a][b]%mod);auto\
    \ ex=duel.example(n,a,b);ck(bool(ex)==(count[a][b]!=0));if(ex){auto [x,y]=*ex;U\
    \ w=0,l=0;\n            for(U i=0;i<n;++i){w+=x[i]>y[i];l+=x[i]<y[i];}ck(w==a&&l==b);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());ck(x==p&&y==p);}}}}\n\
    \    std::mt19937 rng(110197);auto rd=[&](U n)->U{return rng()%n;};\n    for(U\
    \ z=0;z<600;++z){\n        std::vector<I> skill(rd(8));for(auto&x:skill)x=I(rd(9))-4;U\
    \ budget=rd(16),mod=1+rd(50);std::vector<std::vector<I>>groups;L num=0;\n    \
    \    auto assign=[&](auto&&self,U i)->void{if(i==skill.size()){U width=0;for(auto\
    \ const&g:groups){auto [lo,hi]=std::minmax_element(g.begin(),g.end());width+=U(*hi-*lo);}num+=width<=budget;return;}\n\
    \            auto m=groups.size();for(U j=0;j<m;++j){groups[j].push_back(skill[i]);self(self,i+1);groups[j].pop_back();}groups.push_back({skill[i]});self(self,i+1);groups.pop_back();};assign(assign,0);\n\
    \        ck(budgeted_skill_partitions(skill,budget,mod)==num%mod);\n        std::vector<W>a(rd(7)),b(rd(7));for(auto&x:a)x=I(rd(11))-5;for(auto&y:b)y=I(rd(11))-5;U\
    \ d=rd(5);auto find=[&](auto&&self,U i,U used)->U{if(i==a.size())return 0;U best=self(self,i+1,used);\n\
    \            for(U j=0;j<b.size();++j)if(!(used>>j&1)&&std::abs(a[i]-b[j])<=d)best=std::max(best,1+self(self,i+1,used|(1U<<j)));\n\
    \            return best;};\n        auto pairs=tolerant_apartment_matches(a,b,d);ck(pairs.size()==find(find,0,0));U\
    \ seen1=0,seen2=0;for(auto [i,j]:pairs){ck(i<a.size()&&j<b.size()&&std::abs(a[i]-b[j])<=d&&!(seen1>>i&1)&&!(seen2>>j&1));seen1|=1U<<i;seen2|=1U<<j;}\n\
    \        std::vector<U> dice(rd(6));for(auto&s:dice)s=1+rd(5);U lo=rd(12),hi=lo+rd(12);std::map<U,L>\
    \ counts;auto roll=[&](auto&&self,U i,U sum)->void{if(i==dice.size()){++counts[sum];return;}for(U\
    \ v=1;v<=dice[i];++v)self(self,i+1,sum+v);};roll(roll,0,0);\n        auto dist=uniform_dice_sum_distribution(dice);L\
    \ ways=0,good=0;for(auto [v,c]:counts){ways+=c;if(lo<=v&&v<=hi)good+=c;}for(auto\
    \ [v,c]:counts)ck(std::abs(dist.masses[v-dist.lower]*ways-c)<1e-9L);ck(std::abs(dist.between(lo,hi)*ways-good)<1e-9L);ck(exact_dice_interval_millionths(dice,lo,hi)==round6(W(good),W(ways)));\n\
    \        std::vector<std::pair<I,U>> prizes(1+rd(4));for(auto&[v,w]:prizes){v=I(rd(12))-6;w=rd(5);}U\
    \ pulls=1+rd(4);W total=0,top=0;\n        auto draw=[&](auto&&self,U i,I best,W\
    \ mult)->void{if(i==pulls){total+=mult;top+=mult*best;return;}for(auto [v,w]:prizes)if(w)self(self,i+1,std::max(v,best),mult*w);};draw(draw,0,INT32_MIN,1);\n\
    \        auto pr=expected_best_prize(prizes,pulls);auto ex=exact_best_prize_millionths(prizes,pulls);ck(bool(pr)==bool(total)&&bool(ex)==bool(total));if(pr){ck(std::abs(*pr*total-top)<1e-8L);ck(*ex==round6(top,total));}\n\
    \        std::vector<U> vals(rd(10));for(auto&x:vals)x=1+rd(12);auto hist=explicit_subset_gcd_histogram(vals,mod);std::vector<U>\
    \ actual(hist.size());for(U mask=1;mask<(1U<<vals.size());++mask){U gcd=0;for(U\
    \ i=0;i<vals.size();++i)if(mask>>i&1)gcd=std::gcd(gcd,vals[i]);actual[gcd]=(actual[gcd]+1)%mod;}ck(hist==actual);\n\
    \        std::vector<I> threshold(rd(10));for(auto&x:threshold)x=I(rd(12))-2;std::vector<std::size_t>\
    \ possible;for(U mask=0;mask<(1U<<threshold.size());++mask){I k=std::popcount(mask);bool\
    \ ok=true;for(U i=0;i<threshold.size();++i)ok&=(mask>>i&1)?k>threshold[i]:k<threshold[i];if(ok)possible.push_back(std::size_t(k));}\n\
    \        std::sort(possible.begin(),possible.end());ck(happy_participation_sizes(threshold)==possible);\n\
    \        U n=1+rd(9);std::vector<ReusableRecipe> recipes;std::vector<bool> on(n);std::vector<std::size_t>\
    \ supplied;\n        for(U v=0;v<n;++v){if(rd(3)==0){on[v]=true;supplied.push_back(v);}if(rd(3)){recipes.push_back({v,{}});for(U\
    \ q=rd(4);q--;)recipes.back().inputs.push_back(rd(n));}}\n        auto unlock=reusable_recipe_unlocks(n,recipes,supplied);auto\
    \ rst=on;for(auto res:unlock.produced){ck(!rst[res]);auto it=std::find_if(recipes.begin(),recipes.end(),[&](auto\
    \ const&r){return r.output==res;});ck(it!=recipes.end());for(auto v:it->inputs)ck(rst[v]);rst[res]=true;}ck(rst==unlock.available);\n\
    \        for(U pass=0;pass<n;++pass)for(auto const&recipe:recipes)if(std::all_of(recipe.inputs.begin(),recipe.inputs.end(),[&](auto\
    \ v){return on[v];}))on[recipe.output]=true;\n        ck(on==unlock.available);\n\
    \        U size=1+rd(3),rank=1+rd(size),g=rd(2)+(size<=3?1:0);std::vector<I> items(g*size);for(auto&v:items)v=I(rd(12))-6;std::sort(items.begin(),items.end());W\
    \ best=INT64_MIN;\n        do{W sum=0;for(U j=0;j<g;++j){std::vector<I> cur(items.begin()+j*size,items.begin()+(j+1)*size);std::sort(cur.rbegin(),cur.rend());sum+=cur[rank-1];}best=std::max(best,sum);}while(std::next_permutation(items.begin(),items.end()));auto\
    \ shares=ranked_share_groups(items,size,rank);ck(shares.score==best);std::set<std::size_t>\
    \ take;W sum=0;\n        for(auto const& group:shares.groups){std::vector<I> s;for(auto\
    \ i:group){ck(i<items.size()&&take.insert(i).second);s.push_back(items[i]);}std::sort(s.rbegin(),s.rend());ck(s.size()==size);sum+=s[rank-1];}ck(sum==best&&take.size()==items.size());\n\
    \        U radius=rd(9);std::vector<std::pair<U,U>> coins(rd(6));for(auto&[x,y]:coins){x=rd(5);y=rd(5);}std::vector<std::vector<int>>\
    \ dp(radius+1,std::vector<int>(radius+1,999));dp[0][0]=0;int reached=999;\n  \
    \      for(U x=0;x<=radius;++x)for(U y=0;y<=radius;++y){for(auto [a,b]:coins)if((a||b)&&x>=a&&y>=b)dp[x][y]=std::min(dp[x][y],dp[x-a][y-b]+1);if(x*x+y*y==radius*radius)reached=std::min(reached,dp[x][y]);}\n\
    \        auto path=two_dimensional_coin_radius(coins,radius);ck(bool(path)==(reached<999));if(path){ck(int(path->size())==reached);U\
    \ x=0,y=0;for(auto j:*path){ck(j<coins.size());x+=coins[j].first;y+=coins[j].second;}ck(x*x+y*y==radius*radius);}\n\
    \        std::vector<std::pair<U,U>> shop(rd(11));for(auto&[price,happy]:shop){price=rd(12);happy=rd(12);}U\
    \ cap=rd(20),trigger=rd(25),reb=rd(15),max_value=0,listed=0;for(U mask=0;mask<(1U<<shop.size());++mask){U\
    \ p=0,v=0;for(U j=0;j<shop.size();++j)if(mask>>j&1){p+=shop[j].first;v+=shop[j].second;}\n\
    \            if((p<=cap || (p>trigger&&p<=cap+reb))&&(v>max_value||(v==max_value&&p<listed))){max_value=v;listed=p;}}\n\
    \        auto choice=triggered_rebate_shopping(shop,cap,trigger,reb);ck(choice.value==max_value&&choice.listed==listed);\n\
    \        U rooms=1+rd(4);std::vector<U> mass(rd(2*rooms+1));for(auto&x:mass)x=rd(20);auto\
    \ bal=balanced_two_slot_chambers(mass,rooms);U total_mass=std::accumulate(mass.begin(),mass.end(),U(0));L\
    \ obs=0,least=UINT64_MAX;std::set<std::size_t> seen;\n        for(auto const&room:bal.rooms){ck(room.size()<=2);U\
    \ load=0;for(auto i:room){ck(i<mass.size()&&seen.insert(i).second);load+=mass[i];}obs+=L(std::abs(W(load)*rooms-total_mass));}ck(seen.size()==mass.size()&&obs==bal.numerator);\n\
    \        mass.resize(2*rooms);auto chambers=[&](auto&&self,U mask,L penalty)->void{if(!mask){least=std::min(least,penalty);return;}U\
    \ i=U(std::countr_zero(mask));for(U j=i+1;j<mass.size();++j)if(mask>>j&1)self(self,mask^(1U<<i)^(1U<<j),penalty+L(std::abs(W(mass[i]+mass[j])*rooms-total_mass)));};chambers(chambers,(1U<<mass.size())-1,0);ck(obs==least);\n\
    \    }\n    std::vector<U> die{128};ck(exact_dice_interval_millionths(die,1,1)==7812);ck(exact_dice_interval_millionths(die,1,3)==23438);\n\
    \    std::vector<std::pair<I,U>> prizes{{0,127},{1,1}};ck(exact_best_prize_millionths(prizes,1)==7812);prizes={{-1,3},{0,125}};ck(exact_best_prize_millionths(prizes,1)==-23438);\n\
    \    std::vector<W> a{INT64_MIN},b{INT64_MAX};ck(tolerant_apartment_matches(a,b,UINT64_MAX).size()==1);ck(tolerant_apartment_matches(a,b,UINT64_MAX-1).empty());\n\
    \    {CardDuelOutcomeTable largest(5000);ck(largest.count(5000,0,1)==0);ck(largest.example(5000,2500,2500)->first.size()==5000);}\n\
    \    std::cout<<checks<<\" independent and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/BudgetedSkillPartitions.hpp\"\n#include \"daily/algorithm/TolerantApartmentMatches.hpp\"\
    \n#include \"daily/algorithm/CardDuelOutcomeTable.hpp\"\n#include \"daily/algorithm/UniformDiceSumDistribution.hpp\"\
    \n#include \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\n#include \"daily/algorithm/ExplicitSubsetGcdHistogram.hpp\"\
    \n#include \"daily/algorithm/HappyParticipationSizes.hpp\"\n#include \"daily/algorithm/ReusableRecipeUnlocks.hpp\"\
    \n#include \"daily/algorithm/RankedShareGroups.hpp\"\n#include \"daily/algorithm/TwoDimensionalCoinRadius.hpp\"\
    \n#include \"daily/algorithm/TriggeredRebateShopping.hpp\"\n#include \"daily/algorithm/BalancedTwoSlotChambers.hpp\"\
    \n#include <bit>\n#include <iostream>\n#include <random>\nusing U=std::uint32_t;using\
    \ L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;using namespace eez::daily;\n\
    static L checks=0;void ck(bool ok){++checks;if(!ok)throw std::runtime_error(\"\
    bag test packet 11 check \"+std::to_string(checks));}\nstatic W round6(W p,W q){bool\
    \ neg=p<0;p=std::abs(p)*1000000;W w=p/q,r=p%q;if(2*r>q||(2*r==q&&w%2))++w;return\
    \ neg?-w:w;}\nint main(){\n    for(U mod:{1U,8U,1000000007U}){CardDuelOutcomeTable\
    \ duel(9,mod);U fact=1;for(U n=0;n<=9;++n){if(n)fact*=n;std::vector<U> p(n);std::iota(p.begin(),p.end(),1U);std::vector<std::vector<L>>\
    \ count(n+1,std::vector<L>(n+1));\n        do{U a=0,b=0;for(U i=0;i<n;++i){a+=i+1>p[i];b+=i+1<p[i];}count[a][b]+=fact;}while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(U a=0;a<=n;++a)for(U b=0;b<=n;++b){ck(duel.count(n,a,b)==count[a][b]%mod);auto\
    \ ex=duel.example(n,a,b);ck(bool(ex)==(count[a][b]!=0));if(ex){auto [x,y]=*ex;U\
    \ w=0,l=0;\n            for(U i=0;i<n;++i){w+=x[i]>y[i];l+=x[i]<y[i];}ck(w==a&&l==b);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());ck(x==p&&y==p);}}}}\n\
    \    std::mt19937 rng(110197);auto rd=[&](U n)->U{return rng()%n;};\n    for(U\
    \ z=0;z<600;++z){\n        std::vector<I> skill(rd(8));for(auto&x:skill)x=I(rd(9))-4;U\
    \ budget=rd(16),mod=1+rd(50);std::vector<std::vector<I>>groups;L num=0;\n    \
    \    auto assign=[&](auto&&self,U i)->void{if(i==skill.size()){U width=0;for(auto\
    \ const&g:groups){auto [lo,hi]=std::minmax_element(g.begin(),g.end());width+=U(*hi-*lo);}num+=width<=budget;return;}\n\
    \            auto m=groups.size();for(U j=0;j<m;++j){groups[j].push_back(skill[i]);self(self,i+1);groups[j].pop_back();}groups.push_back({skill[i]});self(self,i+1);groups.pop_back();};assign(assign,0);\n\
    \        ck(budgeted_skill_partitions(skill,budget,mod)==num%mod);\n        std::vector<W>a(rd(7)),b(rd(7));for(auto&x:a)x=I(rd(11))-5;for(auto&y:b)y=I(rd(11))-5;U\
    \ d=rd(5);auto find=[&](auto&&self,U i,U used)->U{if(i==a.size())return 0;U best=self(self,i+1,used);\n\
    \            for(U j=0;j<b.size();++j)if(!(used>>j&1)&&std::abs(a[i]-b[j])<=d)best=std::max(best,1+self(self,i+1,used|(1U<<j)));\n\
    \            return best;};\n        auto pairs=tolerant_apartment_matches(a,b,d);ck(pairs.size()==find(find,0,0));U\
    \ seen1=0,seen2=0;for(auto [i,j]:pairs){ck(i<a.size()&&j<b.size()&&std::abs(a[i]-b[j])<=d&&!(seen1>>i&1)&&!(seen2>>j&1));seen1|=1U<<i;seen2|=1U<<j;}\n\
    \        std::vector<U> dice(rd(6));for(auto&s:dice)s=1+rd(5);U lo=rd(12),hi=lo+rd(12);std::map<U,L>\
    \ counts;auto roll=[&](auto&&self,U i,U sum)->void{if(i==dice.size()){++counts[sum];return;}for(U\
    \ v=1;v<=dice[i];++v)self(self,i+1,sum+v);};roll(roll,0,0);\n        auto dist=uniform_dice_sum_distribution(dice);L\
    \ ways=0,good=0;for(auto [v,c]:counts){ways+=c;if(lo<=v&&v<=hi)good+=c;}for(auto\
    \ [v,c]:counts)ck(std::abs(dist.masses[v-dist.lower]*ways-c)<1e-9L);ck(std::abs(dist.between(lo,hi)*ways-good)<1e-9L);ck(exact_dice_interval_millionths(dice,lo,hi)==round6(W(good),W(ways)));\n\
    \        std::vector<std::pair<I,U>> prizes(1+rd(4));for(auto&[v,w]:prizes){v=I(rd(12))-6;w=rd(5);}U\
    \ pulls=1+rd(4);W total=0,top=0;\n        auto draw=[&](auto&&self,U i,I best,W\
    \ mult)->void{if(i==pulls){total+=mult;top+=mult*best;return;}for(auto [v,w]:prizes)if(w)self(self,i+1,std::max(v,best),mult*w);};draw(draw,0,INT32_MIN,1);\n\
    \        auto pr=expected_best_prize(prizes,pulls);auto ex=exact_best_prize_millionths(prizes,pulls);ck(bool(pr)==bool(total)&&bool(ex)==bool(total));if(pr){ck(std::abs(*pr*total-top)<1e-8L);ck(*ex==round6(top,total));}\n\
    \        std::vector<U> vals(rd(10));for(auto&x:vals)x=1+rd(12);auto hist=explicit_subset_gcd_histogram(vals,mod);std::vector<U>\
    \ actual(hist.size());for(U mask=1;mask<(1U<<vals.size());++mask){U gcd=0;for(U\
    \ i=0;i<vals.size();++i)if(mask>>i&1)gcd=std::gcd(gcd,vals[i]);actual[gcd]=(actual[gcd]+1)%mod;}ck(hist==actual);\n\
    \        std::vector<I> threshold(rd(10));for(auto&x:threshold)x=I(rd(12))-2;std::vector<std::size_t>\
    \ possible;for(U mask=0;mask<(1U<<threshold.size());++mask){I k=std::popcount(mask);bool\
    \ ok=true;for(U i=0;i<threshold.size();++i)ok&=(mask>>i&1)?k>threshold[i]:k<threshold[i];if(ok)possible.push_back(std::size_t(k));}\n\
    \        std::sort(possible.begin(),possible.end());ck(happy_participation_sizes(threshold)==possible);\n\
    \        U n=1+rd(9);std::vector<ReusableRecipe> recipes;std::vector<bool> on(n);std::vector<std::size_t>\
    \ supplied;\n        for(U v=0;v<n;++v){if(rd(3)==0){on[v]=true;supplied.push_back(v);}if(rd(3)){recipes.push_back({v,{}});for(U\
    \ q=rd(4);q--;)recipes.back().inputs.push_back(rd(n));}}\n        auto unlock=reusable_recipe_unlocks(n,recipes,supplied);auto\
    \ rst=on;for(auto res:unlock.produced){ck(!rst[res]);auto it=std::find_if(recipes.begin(),recipes.end(),[&](auto\
    \ const&r){return r.output==res;});ck(it!=recipes.end());for(auto v:it->inputs)ck(rst[v]);rst[res]=true;}ck(rst==unlock.available);\n\
    \        for(U pass=0;pass<n;++pass)for(auto const&recipe:recipes)if(std::all_of(recipe.inputs.begin(),recipe.inputs.end(),[&](auto\
    \ v){return on[v];}))on[recipe.output]=true;\n        ck(on==unlock.available);\n\
    \        U size=1+rd(3),rank=1+rd(size),g=rd(2)+(size<=3?1:0);std::vector<I> items(g*size);for(auto&v:items)v=I(rd(12))-6;std::sort(items.begin(),items.end());W\
    \ best=INT64_MIN;\n        do{W sum=0;for(U j=0;j<g;++j){std::vector<I> cur(items.begin()+j*size,items.begin()+(j+1)*size);std::sort(cur.rbegin(),cur.rend());sum+=cur[rank-1];}best=std::max(best,sum);}while(std::next_permutation(items.begin(),items.end()));auto\
    \ shares=ranked_share_groups(items,size,rank);ck(shares.score==best);std::set<std::size_t>\
    \ take;W sum=0;\n        for(auto const& group:shares.groups){std::vector<I> s;for(auto\
    \ i:group){ck(i<items.size()&&take.insert(i).second);s.push_back(items[i]);}std::sort(s.rbegin(),s.rend());ck(s.size()==size);sum+=s[rank-1];}ck(sum==best&&take.size()==items.size());\n\
    \        U radius=rd(9);std::vector<std::pair<U,U>> coins(rd(6));for(auto&[x,y]:coins){x=rd(5);y=rd(5);}std::vector<std::vector<int>>\
    \ dp(radius+1,std::vector<int>(radius+1,999));dp[0][0]=0;int reached=999;\n  \
    \      for(U x=0;x<=radius;++x)for(U y=0;y<=radius;++y){for(auto [a,b]:coins)if((a||b)&&x>=a&&y>=b)dp[x][y]=std::min(dp[x][y],dp[x-a][y-b]+1);if(x*x+y*y==radius*radius)reached=std::min(reached,dp[x][y]);}\n\
    \        auto path=two_dimensional_coin_radius(coins,radius);ck(bool(path)==(reached<999));if(path){ck(int(path->size())==reached);U\
    \ x=0,y=0;for(auto j:*path){ck(j<coins.size());x+=coins[j].first;y+=coins[j].second;}ck(x*x+y*y==radius*radius);}\n\
    \        std::vector<std::pair<U,U>> shop(rd(11));for(auto&[price,happy]:shop){price=rd(12);happy=rd(12);}U\
    \ cap=rd(20),trigger=rd(25),reb=rd(15),max_value=0,listed=0;for(U mask=0;mask<(1U<<shop.size());++mask){U\
    \ p=0,v=0;for(U j=0;j<shop.size();++j)if(mask>>j&1){p+=shop[j].first;v+=shop[j].second;}\n\
    \            if((p<=cap || (p>trigger&&p<=cap+reb))&&(v>max_value||(v==max_value&&p<listed))){max_value=v;listed=p;}}\n\
    \        auto choice=triggered_rebate_shopping(shop,cap,trigger,reb);ck(choice.value==max_value&&choice.listed==listed);\n\
    \        U rooms=1+rd(4);std::vector<U> mass(rd(2*rooms+1));for(auto&x:mass)x=rd(20);auto\
    \ bal=balanced_two_slot_chambers(mass,rooms);U total_mass=std::accumulate(mass.begin(),mass.end(),U(0));L\
    \ obs=0,least=UINT64_MAX;std::set<std::size_t> seen;\n        for(auto const&room:bal.rooms){ck(room.size()<=2);U\
    \ load=0;for(auto i:room){ck(i<mass.size()&&seen.insert(i).second);load+=mass[i];}obs+=L(std::abs(W(load)*rooms-total_mass));}ck(seen.size()==mass.size()&&obs==bal.numerator);\n\
    \        mass.resize(2*rooms);auto chambers=[&](auto&&self,U mask,L penalty)->void{if(!mask){least=std::min(least,penalty);return;}U\
    \ i=U(std::countr_zero(mask));for(U j=i+1;j<mass.size();++j)if(mask>>j&1)self(self,mask^(1U<<i)^(1U<<j),penalty+L(std::abs(W(mass[i]+mass[j])*rooms-total_mass)));};chambers(chambers,(1U<<mass.size())-1,0);ck(obs==least);\n\
    \    }\n    std::vector<U> die{128};ck(exact_dice_interval_millionths(die,1,1)==7812);ck(exact_dice_interval_millionths(die,1,3)==23438);\n\
    \    std::vector<std::pair<I,U>> prizes{{0,127},{1,1}};ck(exact_best_prize_millionths(prizes,1)==7812);prizes={{-1,3},{0,125}};ck(exact_best_prize_millionths(prizes,1)==-23438);\n\
    \    std::vector<W> a{INT64_MIN},b{INT64_MAX};ck(tolerant_apartment_matches(a,b,UINT64_MAX).size()==1);ck(tolerant_apartment_matches(a,b,UINT64_MAX-1).empty());\n\
    \    {CardDuelOutcomeTable largest(5000);ck(largest.count(5000,0,1)==0);ck(largest.example(5000,2500,2500)->first.size()==5000);}\n\
    \    std::cout<<checks<<\" independent and boundary checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BudgetedSkillPartitions.hpp
  - daily/algorithm/TolerantApartmentMatches.hpp
  - daily/algorithm/CardDuelOutcomeTable.hpp
  - daily/algorithm/UniformDiceSumDistribution.hpp
  - daily/algorithm/detail/BagProbabilityRounding.hpp
  - daily/math/SignedDecimalInteger.hpp
  - daily/algorithm/RepeatedPrizeMaximum.hpp
  - daily/algorithm/ExplicitSubsetGcdHistogram.hpp
  - daily/algorithm/HappyParticipationSizes.hpp
  - daily/algorithm/ReusableRecipeUnlocks.hpp
  - daily/algorithm/RankedShareGroups.hpp
  - daily/algorithm/TwoDimensionalCoinRadius.hpp
  - daily/algorithm/TriggeredRebateShopping.hpp
  - daily/algorithm/BalancedTwoSlotChambers.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_11.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_11.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_11.cpp
- /library/tests/multiset_expansion_11.cpp.html
title: tests/multiset_expansion_11.cpp
---

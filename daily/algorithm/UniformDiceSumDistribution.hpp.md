---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/BagProbabilityRounding.hpp
    title: daily/algorithm/detail/BagProbabilityRounding.hpp
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDiceSumDistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformDiceSumDistribution.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformDiceSumDistribution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDiceSumDistribution.hpp.html\n\
    #line 2 \"daily/algorithm/detail/BagProbabilityRounding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/BagProbabilityRounding.hpp.html\n\
    #line 2 \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
    #include <compare>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Signed decimal I/O and ordinary\
    \ integer arithmetic. Multiplication is schoolbook.\nclass SignedDecimalInteger\
    \ {\n    using U=std::uint32_t;\n    using W=std::uint64_t;\n    static constexpr\
    \ U base=1'000'000'000;\n    std::vector<U> limbs_;\n    bool negative_=false;\n\
    \    void normalize() {\n        while(!limbs_.empty()&&!limbs_.back())limbs_.pop_back();\n\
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
    \    return negative?-std::int64_t(lo):std::int64_t(lo);\n}\n}\n#line 4 \"daily/algorithm/UniformDiceSumDistribution.hpp\"\
    \n#include <algorithm>\n#include <array>\n#line 9 \"daily/algorithm/UniformDiceSumDistribution.hpp\"\
    \n#include <map>\n#include <numeric>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#line 17 \"daily/algorithm/UniformDiceSumDistribution.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct UniformDiceDistribution{std::uint64_t lower;std::vector<long\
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
    \    return millionths(good,total,1);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformDiceSumDistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDiceSumDistribution.hpp.html\n\
    #include \"detail/BagProbabilityRounding.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <set>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct UniformDiceDistribution{std::uint64_t lower;std::vector<long double>\
    \ masses;\n    long double between(std::uint64_t l,std::uint64_t r)const{if(l>r||r<lower)return\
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
    \    return millionths(good,total,1);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/BagProbabilityRounding.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformDiceSumDistribution.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformDiceSumDistribution.hpp
layout: document
title: "\u72EC\u7ACB\u306A\u4E00\u69D8\u30C0\u30A4\u30B9\u306E\u5408\u8A08\u70B9\u304C\
  \u6307\u5B9A\u7BC4\u56F2\u306B\u5165\u308B\u78BA\u7387\u3092\u6C42\u3081\u308B"
---

各サイコロは1からその面数までを等確率で出す。全てを独立に一回ずつ振る。 合計点の確率分布と、指定した閉区間内に入る確率を返す。

## API

`uniform_dice_sum_distribution(sides,limit=2000000)` の `lower` が最小合計、`masses[i]` が合計 $lower+i$ の確率。`between(l,r)` は区間確率（long double近似）。正面数、状態数が上限を超すと例外。空の袋は合計0に確率1。CSESの厳密な小数第6位までの最近接偶数丸めには、`exact_dice_interval_millionths(sides,l,r)` が確率の100万倍を偶数丸めした整数を返す（150個以下、合計値の幅4096以下）。

~~~cpp
#include "daily/algorithm/UniformDiceSumDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{6,6}; auto d=uniform_dice_sum_distribution(a); assert(d.between(7,7)>0.166L && d.between(7,7)<0.167L);
}
~~~

## 正当性と計算量

各出目から1を引いた分布を作る。$s$ 面ダイスを追加した後の各係数は、直前の分布の連続する $s$ 個の係数和を $s$ で割ったもの。窓を一つずつずらして更新する。各ダイスが対称なため左半分を計算し右半分へ写せる。

ダイス数 $N$・最終状態数 $W=1+\sum(s_i-1)$ として時間 $O(NW)$、空間 $O(W)$。区間照会は対象状態数に比例する。

厳密版は同じ漸化式で確率ではなく多倍長整数の出目通り数を数える。分母は面数の積。商の偶奇と余りの2倍を調べるので、ちょうど中点でも浮動小数の誤差がない。上記時間の各加減算に分母の桁数分の費用が掛かる。

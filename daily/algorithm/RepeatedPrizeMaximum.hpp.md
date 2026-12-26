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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrizeMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrizeMaximum.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrizeMaximum.hpp.html\n\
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
    \    return negative?-std::int64_t(lo):std::int64_t(lo);\n}\n}\n#line 4 \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cmath>\n#line 10 \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\
    \n#include <map>\n#include <numeric>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#line 18 \"daily/algorithm/RepeatedPrizeMaximum.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<long double> expected_best_prize(std::span<const std::pair<std::int32_t,std::uint32_t>>\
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
    \    return millionths(numerator,prev,U(1)<<31);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrizeMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrizeMaximum.hpp.html\n\
    #include \"detail/BagProbabilityRounding.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<long double> expected_best_prize(std::span<const\
    \ std::pair<std::int32_t,std::uint32_t>> prizes,std::uint64_t draws){\n    using\
    \ U=std::uint64_t;if(!draws)throw std::invalid_argument(\"positive draws\");std::map<std::int32_t,U>\
    \ mass;U total=0;for(auto [v,w]:prizes)if(w){if(w>std::numeric_limits<U>::max()-total)throw\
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
    \    return millionths(numerator,prev,U(1)<<31);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/BagProbabilityRounding.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/algorithm/RepeatedPrizeMaximum.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedPrizeMaximum.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u62BD\u9078\u3092\u7E70\u308A\u8FD4\u3057\u3066\u5F97\
  \u308B\u6700\u9AD8\u666F\u54C1\u5024\u306E\u671F\u5F85\u5024\u3092\u6C42\u3081\u308B"
---

各景品の値と正または0の抽選重みがある。同じ分布で独立に $N$ 回引き、一番大きい値を受け取る。 受け取る値の期待値を返す。

## API

`expected_best_prize(prizes,draws)`。符号付き32ビット値・非負32ビット重み、正の抽選回数。正重みがない場合は `nullopt`。返値はlong double近似。 `exact_best_prize_millionths(prizes,draws)` は期待値の100万倍を厳密に最近接偶数丸めした符号付き整数（1..256回、4096種類以下）。

~~~cpp
#include "daily/algorithm/RepeatedPrizeMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::uint32_t>> p{ {0,1},{8,1} }; auto e=expected_best_prize(p,2); assert(e && *e>5.9999L && *e<6.0001L);
}
~~~

## 正当性と計算量

値の異なる景品を昇順に並べる。隣り合う値 $v<w$ の差は、少なくとも一回 $w$ 以上が出るときだけ最大値に付け足される。$w$ 未満を引く確率が $p$ ならこの確率は $1-p^N$。最小値から各差を重み付けして足す。稀な当たりでは log1p / expm1 を使い減算の桁落ちを抑える。

種類数 $D$、入力件数 $M$ として時間 $O(M\log(D+2))$、空間 $O(D)$。

厳密版では、景品値以下の累積重みを $S$ とし、隣り合う $S^N$ の差で各値が最大となる通り数を得る。多倍長演算 $O(D\log N)$ 回ののち、最後に一度だけ偶数丸めする。

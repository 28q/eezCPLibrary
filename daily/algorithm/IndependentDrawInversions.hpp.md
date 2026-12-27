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
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentDrawInversions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentDrawInversions.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndependentDrawInversions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentDrawInversions.hpp.html\n\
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
    \    return negative?-std::int64_t(lo):std::int64_t(lo);\n}\n}\n#line 4 \"daily/algorithm/IndependentDrawInversions.hpp\"\
    \n#include <array>\n#line 6 \"daily/algorithm/IndependentDrawInversions.hpp\"\n\
    #include <span>\n#line 8 \"daily/algorithm/IndependentDrawInversions.hpp\"\n\n\
    namespace eez::daily {\ninline std::uint64_t independent_draw_inversion_millionths(std::span<const\
    \ unsigned> r){\n    using namespace bag_probability_detail;using U=std::uint64_t;if(r.size()>1000)throw\
    \ std::length_error(\"up to 1000 draws\");\n    std::array<U,101> freq{},coef{};for(auto\
    \ b:r){if(!b||b>100)throw std::invalid_argument(\"upper bound 1..100\");for(unsigned\
    \ a=1;a<=100;++a)if(freq[a]){\n        if(a<=b)coef[b]+=freq[a]*(a-1);else coef[a]+=freq[a]*(2*a-b-1);}\n\
    \        ++freq[b];}\n    Big den=integer(1),num;for(unsigned d=1;d<=100;++d)if(coef[d]){auto\
    \ t=integer(2*d);num=num*t+den*integer(coef[d]);den=den*t;}\n    auto n=U(r.size());return\
    \ U(millionths(num,den,n?n*(n-1)/2:0));\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentDrawInversions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentDrawInversions.hpp.html\n\
    #include \"detail/BagProbabilityRounding.hpp\"\n#include <array>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ independent_draw_inversion_millionths(std::span<const unsigned> r){\n    using\
    \ namespace bag_probability_detail;using U=std::uint64_t;if(r.size()>1000)throw\
    \ std::length_error(\"up to 1000 draws\");\n    std::array<U,101> freq{},coef{};for(auto\
    \ b:r){if(!b||b>100)throw std::invalid_argument(\"upper bound 1..100\");for(unsigned\
    \ a=1;a<=100;++a)if(freq[a]){\n        if(a<=b)coef[b]+=freq[a]*(a-1);else coef[a]+=freq[a]*(2*a-b-1);}\n\
    \        ++freq[b];}\n    Big den=integer(1),num;for(unsigned d=1;d<=100;++d)if(coef[d]){auto\
    \ t=integer(2*d);num=num*t+den*integer(coef[d]);den=den*t;}\n    auto n=U(r.size());return\
    \ U(millionths(num,den,n?n*(n-1)/2:0));\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/BagProbabilityRounding.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/algorithm/IndependentDrawInversions.hpp
  requiredBy:
  - tests/multiset_expansion_16.cpp
  - tests/multiset_expansion_16_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentDrawInversions.hpp
layout: document
title: "\u72EC\u7ACB\u306A\u4E00\u69D8\u62BD\u9078\u5024\u3092\u4E26\u3079\u305F\u3068\
  \u304D\u306E\u671F\u5F85\u8EE2\u5012\u6570\u3092\u5C0F\u6570\u516D\u6841\u306B\u6B63\
  \u78BA\u306B\u4E38\u3081\u308B"
---

位置 $i$ の整数は $1,\ldots,R_i$ から独立一様に一個選ぶ。転倒は $i<j$ かつ左の値が右より大きい場合だけを数える。 期待転倒数を最近接・同距離偶数丸めした百万分率で返す。

## API

`independent_draw_inversion_millionths(r)`。$1\le R_i\le100$、列長1000以下。返値が1057143なら期待転倒数の6桁表示は1.057143。

~~~cpp
#include "daily/algorithm/IndependentDrawInversions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{5,2,7}; assert(independent_draw_inversion_millionths(a)==1057143);
}
~~~

## 正当性と計算量

左上限 $a$、右上限 $b$ の一対の確率は $a\le b$ なら $(a-1)/(2b)$、それ以外は $(2a-b-1)/(2a)$。前に出た上限の度数を使い、同じ分母の分子をまとめる。最後に多倍長整数の有理数として足し、百万倍の商と余りを比較して同距離を偶数に丸める。

上限値 $V\le100$ に対し集計 $O(NV)$。最後の有理数は $O(V\log V+\log(N+2))$ ビット、$O(V+\log(N+2))$ 回の小整数乗算・加減算・比較。

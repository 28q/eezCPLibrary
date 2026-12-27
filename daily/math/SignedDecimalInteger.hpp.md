---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/IndependentDrawInversions.hpp
    title: "\u72EC\u7ACB\u306A\u4E00\u69D8\u62BD\u9078\u5024\u3092\u4E26\u3079\u305F\
      \u3068\u304D\u306E\u671F\u5F85\u8EE2\u5012\u6570\u3092\u5C0F\u6570\u516D\u6841\
      \u306B\u6B63\u78BA\u306B\u4E38\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatedPrizeMaximum.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u62BD\u9078\u3092\u7E70\u308A\u8FD4\u3057\u3066\
      \u5F97\u308B\u6700\u9AD8\u666F\u54C1\u5024\u306E\u671F\u5F85\u5024\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniformDiceSumDistribution.hpp
    title: "\u72EC\u7ACB\u306A\u4E00\u69D8\u30C0\u30A4\u30B9\u306E\u5408\u8A08\u70B9\
      \u304C\u6307\u5B9A\u7BC4\u56F2\u306B\u5165\u308B\u78BA\u7387\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/detail/BagProbabilityRounding.hpp
    title: daily/algorithm/detail/BagProbabilityRounding.hpp
  - icon: ':warning:'
    path: daily/string/DecimalAndBinaryWordChanges.hpp
    title: "\u5341\u9032\u30FB\u4E8C\u9032\u8A9E\u306E\u5909\u63DB\u3068\u5206\u5272"
  - icon: ':warning:'
    path: daily/string/DecimalWordAssembly.hpp
    title: "\u5341\u9032\u8868\u8A18\u306E\u5206\u5272\u30FB\u4F75\u5408\u30FB\u96A3\
      \u63A5\u548C"
  - icon: ':warning:'
    path: daily/string/DivisibilityAndPeriodEdits.hpp
    title: "\u500D\u6570\u4F4D\u7F6E\u30FB\u5468\u671F\u30FB\u6841\u306B\u5236\u7D04\
      \u306E\u3042\u308B\u6587\u5B57\u5217\u7DE8\u96C6"
  - icon: ':warning:'
    path: daily/string/WordTrainAndFrontier.hpp
    title: "\u8A9E\u306E\u5217\u8ECA\u30FB\u5217\u6319\u9806\u30FB\u4E21\u7AEF\u633F\
      \u5165"
  - icon: ':warning:'
    path: tests/daily_integer_and_sparse_tools.cpp
    title: tests/daily_integer_and_sparse_tools.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_07.cpp
    title: tests/fixed_string_operations_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_04.cpp
    title: tests/sequence_text2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_10.cpp
    title: tests/sequence_text2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_10_samples.cpp
    title: tests/sequence_text2_10_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_13.cpp
    title: tests/sequence_text2_13.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-decimal-integer-addition.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-decimal-integer-addition.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SignedDecimalInteger.hpp
  bundledCode: "#line 2 \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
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
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SignedDecimalInteger.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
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
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SignedDecimalInteger.hpp
  requiredBy:
  - tests/sequence_text2_10_samples.cpp
  - tests/multiset_expansion_16_samples.cpp
  - tests/fixed_string_operations_07.cpp
  - tests/sequence_text2_13.cpp
  - tests/sequence_text2_04.cpp
  - tests/sequence_text2_10.cpp
  - tests/multiset_expansion_11.cpp
  - tests/daily_integer_and_sparse_tools.cpp
  - tests/multiset_expansion_16.cpp
  - tests/multiset_expansion_11_samples.cpp
  - daily/string/DecimalAndBinaryWordChanges.hpp
  - daily/string/DecimalWordAssembly.hpp
  - daily/string/WordTrainAndFrontier.hpp
  - daily/string/DivisibilityAndPeriodEdits.hpp
  - daily/algorithm/UniformDiceSumDistribution.hpp
  - daily/algorithm/detail/BagProbabilityRounding.hpp
  - daily/algorithm/RepeatedPrizeMaximum.hpp
  - daily/algorithm/IndependentDrawInversions.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-decimal-integer-addition.test.cpp
documentation_of: daily/math/SignedDecimalInteger.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
---

10進文字列として与えられた整数について、正確な大小比較・符号反転・加減乗算、および1ワード整数による除算を行う。

## API

- `SignedDecimalInteger()` は0。`SignedDecimalInteger(s)` は `string_view` の10進文字列を読む。先頭の `+`・`-`、前置きの0を許す。
  空白や桁区切りは無視しない。数字以外の文字や、数字がない入力には `std::invalid_argument`。
- `str()` は先頭ゼロや正の符号を付けない10進表現。入力が `-0` でも出力は `"0"`。`+`、`-`、`*`、比較が可能。
- `divmod(d)` は正の32ビットの $d$ で割った商と余り。商は零への丸め。余りは `int64_t` で、0でなければ被除数と同じ符号。$d=0$ は `std::invalid_argument`。多倍長の除数には対応しない。

## 計算量

10進 $9$ 桁を1ワードとして保持する。ワード数を $N,M$ とすると、加減比較は $O(N+M)$、乗算は筆算で $O(NM)$、1ワード除算は $O(N)$。

~~~cpp
#include "daily/math/SignedDecimalInteger.hpp"
#include <cassert>
int main() {
    using B=eez::daily::SignedDecimalInteger;
    const B a("-100000000000000000000"),b("7");
    assert((a+b).str()=="-99999999999999999993");
    const auto [q,r]=b.divmod(3);
    assert(q.str()=="2" && r==1);
}
~~~

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadratic_rank_and_symmetric.cpp
    title: tests/daily_quadratic_rank_and_symmetric.cpp
  - icon: ':warning:'
    path: verify/custom/codeforces-919b.cpp
    title: verify/custom/codeforces-919b.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/DigitSumIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DigitSumIndex.hpp
  bundledCode: "#line 2 \"daily/dp/DigitSumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DigitSumIndex.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <vector>\n#include <algorithm>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nclass DigitSumIndex {\n    using U=std::uint64_t;\n    using I=std::size_t;\n\
    \    const U upper_;\n    const unsigned base_,sum_;\n    std::vector<unsigned>\
    \ digits_;\n    std::vector<std::vector<U>> free_,tight_;\n\n    static U sat_add(U\
    \ x,U y) {\n        constexpr auto max=std::numeric_limits<U>::max();\n      \
    \  return x>max-y?max:x+y;\n    }\n\npublic:\n    // Numbers in [0,upper] with\
    \ the selected base-b digit sum, in numeric order.\n    DigitSumIndex(U upper,unsigned\
    \ base,unsigned digit_sum)\n        : upper_(upper),base_(base),sum_(digit_sum)\
    \ {\n        if(base<2 || base>36) throw std::invalid_argument(\"digit sum base\
    \ must be in [2,36]\");\n        for(auto x=upper;;x/=base) {\n            digits_.push_back(static_cast<unsigned>(x%base));\n\
    \            if(x<base) break;\n        }\n        std::reverse(digits_.begin(),digits_.end());\n\
    \        const auto n=digits_.size();\n        if(digit_sum>n*(base-1)) return;\n\
    \        free_.assign(n+1,std::vector<U>(digit_sum+1));\n        tight_=free_;\n\
    \        free_[n][0]=tight_[n][0]=1;\n        for(auto i=n;i-- >0;) for(unsigned\
    \ s=0;s<=digit_sum;++s) {\n            for(unsigned d=0;d<base && d<=s;++d) {\n\
    \                free_[i][s]=sat_add(free_[i][s],free_[i+1][s-d]);\n         \
    \       if(d<=digits_[i]) {\n                    const auto& row=d==digits_[i]?tight_[i+1]:free_[i+1];\n\
    \                    tight_[i][s]=sat_add(tight_[i][s],row[s-d]);\n          \
    \      }\n            }\n        }\n    }\n\n    U count() const { return tight_.empty()?0:tight_[0][sum_];\
    \ }\n\n    std::optional<U> kth(U k) const {\n        if(k>=count()) return std::nullopt;\n\
    \        U x=0;\n        auto remain=sum_;\n        bool tight=true;\n       \
    \ for(I i=0;i<digits_.size();++i) {\n            const auto lim=tight?digits_[i]:base_-1;\n\
    \            for(unsigned d=0;d<=lim && d<=remain;++d) {\n                const\
    \ bool next_tight=tight && d==digits_[i];\n                const auto ways=(next_tight?tight_:free_)[i+1][remain-d];\n\
    \                if(k>=ways) { k-=ways;continue; }\n                x=x*base_+d;\n\
    \                remain-=d;tight=next_tight;\n                break;\n       \
    \     }\n        }\n        return x;\n    }\n\n    std::optional<U> rank(U x)\
    \ const {\n        if(x>upper_ || !count()) return std::nullopt;\n        auto\
    \ digits=digits_;\n        for(auto i=digits.size();i-- >0;) { digits[i]=static_cast<unsigned>(x%base_);x/=base_;\
    \ }\n        auto remain=sum_;\n        U ans=0;\n        for(I i=0;i<digits.size();++i)\
    \ {\n            const auto c=digits[i];\n            if(c>remain) return std::nullopt;\n\
    \            for(unsigned d=0;d<c;++d) ans+=free_[i+1][remain-d];\n          \
    \  remain-=c;\n        }\n        if(remain) return std::nullopt;\n        return\
    \ ans;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DigitSumIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/DigitSumIndex.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <vector>\n#include <algorithm>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nclass DigitSumIndex {\n    using U=std::uint64_t;\n    using I=std::size_t;\n\
    \    const U upper_;\n    const unsigned base_,sum_;\n    std::vector<unsigned>\
    \ digits_;\n    std::vector<std::vector<U>> free_,tight_;\n\n    static U sat_add(U\
    \ x,U y) {\n        constexpr auto max=std::numeric_limits<U>::max();\n      \
    \  return x>max-y?max:x+y;\n    }\n\npublic:\n    // Numbers in [0,upper] with\
    \ the selected base-b digit sum, in numeric order.\n    DigitSumIndex(U upper,unsigned\
    \ base,unsigned digit_sum)\n        : upper_(upper),base_(base),sum_(digit_sum)\
    \ {\n        if(base<2 || base>36) throw std::invalid_argument(\"digit sum base\
    \ must be in [2,36]\");\n        for(auto x=upper;;x/=base) {\n            digits_.push_back(static_cast<unsigned>(x%base));\n\
    \            if(x<base) break;\n        }\n        std::reverse(digits_.begin(),digits_.end());\n\
    \        const auto n=digits_.size();\n        if(digit_sum>n*(base-1)) return;\n\
    \        free_.assign(n+1,std::vector<U>(digit_sum+1));\n        tight_=free_;\n\
    \        free_[n][0]=tight_[n][0]=1;\n        for(auto i=n;i-- >0;) for(unsigned\
    \ s=0;s<=digit_sum;++s) {\n            for(unsigned d=0;d<base && d<=s;++d) {\n\
    \                free_[i][s]=sat_add(free_[i][s],free_[i+1][s-d]);\n         \
    \       if(d<=digits_[i]) {\n                    const auto& row=d==digits_[i]?tight_[i+1]:free_[i+1];\n\
    \                    tight_[i][s]=sat_add(tight_[i][s],row[s-d]);\n          \
    \      }\n            }\n        }\n    }\n\n    U count() const { return tight_.empty()?0:tight_[0][sum_];\
    \ }\n\n    std::optional<U> kth(U k) const {\n        if(k>=count()) return std::nullopt;\n\
    \        U x=0;\n        auto remain=sum_;\n        bool tight=true;\n       \
    \ for(I i=0;i<digits_.size();++i) {\n            const auto lim=tight?digits_[i]:base_-1;\n\
    \            for(unsigned d=0;d<=lim && d<=remain;++d) {\n                const\
    \ bool next_tight=tight && d==digits_[i];\n                const auto ways=(next_tight?tight_:free_)[i+1][remain-d];\n\
    \                if(k>=ways) { k-=ways;continue; }\n                x=x*base_+d;\n\
    \                remain-=d;tight=next_tight;\n                break;\n       \
    \     }\n        }\n        return x;\n    }\n\n    std::optional<U> rank(U x)\
    \ const {\n        if(x>upper_ || !count()) return std::nullopt;\n        auto\
    \ digits=digits_;\n        for(auto i=digits.size();i-- >0;) { digits[i]=static_cast<unsigned>(x%base_);x/=base_;\
    \ }\n        auto remain=sum_;\n        U ans=0;\n        for(I i=0;i<digits.size();++i)\
    \ {\n            const auto c=digits[i];\n            if(c>remain) return std::nullopt;\n\
    \            for(unsigned d=0;d<c;++d) ans+=free_[i+1][remain-d];\n          \
    \  remain-=c;\n        }\n        if(remain) return std::nullopt;\n        return\
    \ ans;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/DigitSumIndex.hpp
  requiredBy:
  - verify/custom/codeforces-919b.cpp
  - tests/daily_quadratic_rank_and_symmetric.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/DigitSumIndex.hpp
layout: document
title: "\u6841\u306E\u548C\u306B\u3088\u308B\u6574\u6570\u306E\u9806\u4F4D\u30FB\u5FA9\
  \u5143"
---

## 問題

整数の上限 $$U$$、基数 $$b$$、桁和 $$S$$ が与えられる。$$[0,U]$$ の該当する整数の個数、順位、指定順位の値を求める。

## API

`DigitSumIndex(upper,base,digit_sum), count(), kth(k), rank(x)`

$$2\le b\le36$$、上限は符号なし 64 ビット。桁数をそろえるための先頭 0 は桁和を変えない。
順位は 0 始まり、数値順。不正な値や順位には `nullopt`。数字 0 は桁和 0 のときだけ含む。
前処理の内部で大きい桁 DP 個数は飽和させるが、指定範囲での結果は 64 ビットに正確に収まる。$$D$$ は桁数。

[Codeforces 919B: Perfect Number](https://codeforces.com/problemset/problem/919/B) は十進桁和 10 の例。

## 計算量

前処理 $$O(Db(S+1))$$、領域 $$O(D(S+1))$$、照会 $$O(Db)$$。

## 使用例

~~~cpp
#include "daily/dp/DigitSumIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::DigitSumIndex index(98,10,10);
    assert(index.kth(0)==19 && index.rank(28)==1);
}
~~~

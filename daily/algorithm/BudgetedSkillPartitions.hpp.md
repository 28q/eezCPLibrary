---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedSkillPartitions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedSkillPartitions.hpp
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
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedSkillPartitions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedSkillPartitions.hpp.html\n\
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
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedSkillPartitions.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedSkillPartitions.hpp
layout: document
title: "\u73ED\u3054\u3068\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\
  \u306E\u5408\u8A08\u304C\u4E88\u7B97\u4EE5\u4E0B\u306B\u306A\u308B\u73ED\u5206\u3051\
  \u3092\u6570\u3048\u308B"
---

番号付きの人がそれぞれ一つの技能値を持つ。全員を無名の空でない班へ分ける。各班の費用は最大技能値から最小技能値を引いたもの。 全班の費用合計が上限以下となる分け方の個数を指定法で求める。

## API

`budgeted_skill_partitions(values,budget,mod=1000000007)`。技能値は符号付き32ビット、予算は非負32ビット、法は正32ビット。空入力は一通り。

~~~cpp
#include "daily/algorithm/BudgetedSkillPartitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,5,3}; assert(budgeted_skill_partitions(a,2)==3);
}
~~~

## 正当性と計算量

技能値と元添字で昇順に処理する。班の最小値を見て最大値がまだなら「開いた班」と呼ぶ。隣接値差 $d$ を跨ぐたび、開いた班 $j$ 個に合計 $jd$ の費用が加わる。今の人を一人班にする・新規班を開く・既存班に足して開いたままにする・既存班に足して閉じるの四通りを数える。既存班の選び方は各 $j$ 通り。最後に開いた班が0の状態だけを足す。

時間 $O(N^2(B+1))$、空間 $O(N(B+1))$。

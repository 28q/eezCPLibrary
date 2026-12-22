---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_certificates_and_digits.cpp
    title: tests/daily_certificates_and_digits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/LargeTargetCoinChange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LargeTargetCoinChange.hpp
  bundledCode: "#line 2 \"daily/optimization/LargeTargetCoinChange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/LargeTargetCoinChange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class CoinChangeStatus\
    \ { Optimal, Impossible, OutsideBudget };\nstruct CoinChangeCount { CoinChangeStatus\
    \ status; std::uint64_t count=0; };\nstruct CoinChangePlan {\n    CoinChangeCount\
    \ summary;\n    std::vector<std::pair<std::uint64_t,std::uint64_t>> denomination_counts;\n\
    };\n\nclass LargeTargetCoinChange {\n    using U=std::uint64_t;\n    using I=std::size_t;\n\
    \    static constexpr auto inf=std::numeric_limits<U>::max();\n    struct Label\
    \ { U deficit=inf, paid=inf; I coin=0; };\n    U gcd_=0,mod_=0;\n    std::vector<U>\
    \ coins_,dp_;\n    std::vector<I> choice_;\n    std::vector<Label> dist_;\n\n\
    public:\n    // small_limit is expressed in units of gcd(denominations).\n   \
    \ LargeTargetCoinChange(std::vector<U> denominations,I residue_budget=100000,I\
    \ small_limit=100000)\n        : coins_(std::move(denominations)) {\n        static_assert(std::numeric_limits<I>::digits<=64);\n\
    \        if(coins_.empty() || small_limit>=dp_.max_size()) throw std::invalid_argument(\"\
    invalid coin-change bounds\");\n        for(auto c:coins_) {\n            if(!c)\
    \ throw std::invalid_argument(\"coin denomination must be positive\");\n     \
    \       gcd_=std::gcd(gcd_,c);\n        }\n        std::sort(coins_.begin(),coins_.end());\n\
    \        coins_.erase(std::unique(coins_.begin(),coins_.end()),coins_.end());\n\
    \        for(auto& c:coins_) c/=gcd_;\n        mod_=coins_.back();\n        if(mod_>std::numeric_limits<std::uint32_t>::max()\
    \ || mod_>residue_budget)\n            throw std::length_error(\"coin-change residue\
    \ budget exceeded\");\n        dist_.resize(static_cast<I>(mod_));\n        dist_[0]={0,0,0};\n\
    \        using Entry=std::tuple<U,U,U>;\n        std::set<Entry> queue;\n    \
    \    queue.emplace(0,0,0);\n        while(!queue.empty()) {\n            const\
    \ auto [def,paid,r]=*queue.begin();\n            queue.erase(queue.begin());\n\
    \            for(I j=0;j+1<coins_.size();++j) {\n                const auto c=coins_[j],v=(r+c)%mod_,nd=def+mod_-c,np=paid+c;\n\
    \                auto& cur=dist_[v];\n                if(std::pair{nd,np}>=std::pair{cur.deficit,cur.paid})\
    \ continue;\n                if(cur.deficit!=inf) queue.erase({cur.deficit,cur.paid,v});\n\
    \                cur={nd,np,j};\n                queue.emplace(nd,np,v);\n   \
    \         }\n        }\n        dp_.assign(small_limit+1,inf);\n        choice_.resize(small_limit+1);\n\
    \        dp_[0]=0;\n        for(I x=1;x<=small_limit;++x) for(I j=0;j<coins_.size()\
    \ && coins_[j]<=x;++j) {\n            const auto from=dp_[x-coins_[j]];\n    \
    \        if(from!=inf && from+1<dp_[x]) { dp_[x]=from+1;choice_[x]=j; }\n    \
    \    }\n    }\n\n    CoinChangeCount minimum_count(U amount) const {\n       \
    \ using S=CoinChangeStatus;\n        if(amount%gcd_) return {S::Impossible};\n\
    \        const auto x=amount/gcd_;\n        const auto& l=dist_[x%mod_];\n   \
    \     if(l.deficit==inf) return {S::Impossible};\n        if(x>=l.paid) return\
    \ {S::Optimal,(x-l.paid)/mod_+(l.deficit+l.paid)/mod_};\n        if(x>=dp_.size())\
    \ return {S::OutsideBudget};\n        return dp_[x]==inf?CoinChangeCount{S::Impossible}:CoinChangeCount{S::Optimal,dp_[x]};\n\
    \    }\n\n    CoinChangePlan representation(U amount) const {\n        const auto\
    \ out=minimum_count(amount);\n        CoinChangePlan plan{out,{}};\n        if(out.status!=CoinChangeStatus::Optimal)\
    \ return plan;\n        auto x=amount/gcd_;\n        std::vector<U> count(coins_.size(),0);\n\
    \        auto r=x%mod_;\n        if(x>=dist_[r].paid) {\n            count.back()=(x-dist_[r].paid)/mod_;\n\
    \            while(r) {\n                const auto j=dist_[r].coin;\n       \
    \         ++count[j];\n                r=(r+mod_-coins_[j])%mod_;\n          \
    \  }\n        } else {\n            while(x) {\n                const auto j=choice_[x];\n\
    \                ++count[j];x-=coins_[j];\n            }\n        }\n        for(I\
    \ j=0;j<coins_.size();++j) if(count[j])\n            plan.denomination_counts.push_back({coins_[j]*gcd_,count[j]});\n\
    \        return plan;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LargeTargetCoinChange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/LargeTargetCoinChange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class CoinChangeStatus\
    \ { Optimal, Impossible, OutsideBudget };\nstruct CoinChangeCount { CoinChangeStatus\
    \ status; std::uint64_t count=0; };\nstruct CoinChangePlan {\n    CoinChangeCount\
    \ summary;\n    std::vector<std::pair<std::uint64_t,std::uint64_t>> denomination_counts;\n\
    };\n\nclass LargeTargetCoinChange {\n    using U=std::uint64_t;\n    using I=std::size_t;\n\
    \    static constexpr auto inf=std::numeric_limits<U>::max();\n    struct Label\
    \ { U deficit=inf, paid=inf; I coin=0; };\n    U gcd_=0,mod_=0;\n    std::vector<U>\
    \ coins_,dp_;\n    std::vector<I> choice_;\n    std::vector<Label> dist_;\n\n\
    public:\n    // small_limit is expressed in units of gcd(denominations).\n   \
    \ LargeTargetCoinChange(std::vector<U> denominations,I residue_budget=100000,I\
    \ small_limit=100000)\n        : coins_(std::move(denominations)) {\n        static_assert(std::numeric_limits<I>::digits<=64);\n\
    \        if(coins_.empty() || small_limit>=dp_.max_size()) throw std::invalid_argument(\"\
    invalid coin-change bounds\");\n        for(auto c:coins_) {\n            if(!c)\
    \ throw std::invalid_argument(\"coin denomination must be positive\");\n     \
    \       gcd_=std::gcd(gcd_,c);\n        }\n        std::sort(coins_.begin(),coins_.end());\n\
    \        coins_.erase(std::unique(coins_.begin(),coins_.end()),coins_.end());\n\
    \        for(auto& c:coins_) c/=gcd_;\n        mod_=coins_.back();\n        if(mod_>std::numeric_limits<std::uint32_t>::max()\
    \ || mod_>residue_budget)\n            throw std::length_error(\"coin-change residue\
    \ budget exceeded\");\n        dist_.resize(static_cast<I>(mod_));\n        dist_[0]={0,0,0};\n\
    \        using Entry=std::tuple<U,U,U>;\n        std::set<Entry> queue;\n    \
    \    queue.emplace(0,0,0);\n        while(!queue.empty()) {\n            const\
    \ auto [def,paid,r]=*queue.begin();\n            queue.erase(queue.begin());\n\
    \            for(I j=0;j+1<coins_.size();++j) {\n                const auto c=coins_[j],v=(r+c)%mod_,nd=def+mod_-c,np=paid+c;\n\
    \                auto& cur=dist_[v];\n                if(std::pair{nd,np}>=std::pair{cur.deficit,cur.paid})\
    \ continue;\n                if(cur.deficit!=inf) queue.erase({cur.deficit,cur.paid,v});\n\
    \                cur={nd,np,j};\n                queue.emplace(nd,np,v);\n   \
    \         }\n        }\n        dp_.assign(small_limit+1,inf);\n        choice_.resize(small_limit+1);\n\
    \        dp_[0]=0;\n        for(I x=1;x<=small_limit;++x) for(I j=0;j<coins_.size()\
    \ && coins_[j]<=x;++j) {\n            const auto from=dp_[x-coins_[j]];\n    \
    \        if(from!=inf && from+1<dp_[x]) { dp_[x]=from+1;choice_[x]=j; }\n    \
    \    }\n    }\n\n    CoinChangeCount minimum_count(U amount) const {\n       \
    \ using S=CoinChangeStatus;\n        if(amount%gcd_) return {S::Impossible};\n\
    \        const auto x=amount/gcd_;\n        const auto& l=dist_[x%mod_];\n   \
    \     if(l.deficit==inf) return {S::Impossible};\n        if(x>=l.paid) return\
    \ {S::Optimal,(x-l.paid)/mod_+(l.deficit+l.paid)/mod_};\n        if(x>=dp_.size())\
    \ return {S::OutsideBudget};\n        return dp_[x]==inf?CoinChangeCount{S::Impossible}:CoinChangeCount{S::Optimal,dp_[x]};\n\
    \    }\n\n    CoinChangePlan representation(U amount) const {\n        const auto\
    \ out=minimum_count(amount);\n        CoinChangePlan plan{out,{}};\n        if(out.status!=CoinChangeStatus::Optimal)\
    \ return plan;\n        auto x=amount/gcd_;\n        std::vector<U> count(coins_.size(),0);\n\
    \        auto r=x%mod_;\n        if(x>=dist_[r].paid) {\n            count.back()=(x-dist_[r].paid)/mod_;\n\
    \            while(r) {\n                const auto j=dist_[r].coin;\n       \
    \         ++count[j];\n                r=(r+mod_-coins_[j])%mod_;\n          \
    \  }\n        } else {\n            while(x) {\n                const auto j=choice_[x];\n\
    \                ++count[j];x-=coins_[j];\n            }\n        }\n        for(I\
    \ j=0;j<coins_.size();++j) if(count[j])\n            plan.denomination_counts.push_back({coins_[j]*gcd_,count[j]});\n\
    \        return plan;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/LargeTargetCoinChange.hpp
  requiredBy:
  - tests/daily_certificates_and_digits.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/LargeTargetCoinChange.hpp
layout: document
title: "\u5927\u304D\u306A\u91D1\u984D\u306E\u6700\u5C11\u679A\u6570\u786C\u8CA8\u5206\
  \u89E3"
---

## 問題

正の額面列と金額が与えられる。各額面を何枚でも使えるとき、指定の金額を作る最少枚数と、その内訳を求める。

## API

`LargeTargetCoinChange(coins[,residue_budget,small_limit]), minimum_count(amount), representation(amount)`

額面・金額は `uint64_t`。額面は順不同で重複を除いて扱う。空の額面列や0の額面は `std::invalid_argument`。
最大公約数で割った後の最大額面を $M$、入力額面数を $C$、割った単位での小額DP上限を $L$ とする。両予算の既定値は100000。
`Optimal` は最適枚数、`Impossible` は表現不能。剰余類ごとのしきい値未満で DP の範囲外なら `OutsideBudget` を返し、不可能とは区別する。
`representation` は `summary` に枚数照会と同じ状態を格納する。`Optimal` の場合に限り、
`denomination_counts` に使った `(元の額面, 枚数)` を額面昇順で返す。金額0は `Optimal` の0枚で、内訳は空。必要な時間は最悪 $$O(C+M+L)$$。$M$ が剰余予算または `UINT32_MAX` を超えると `std::length_error`。

## 計算量

異なる額面数を $D$ とすると、構築 $O(C\log(C+1)+MD\log(M+1)+LD)$、領域 $O(M+L+C)$、枚数照会 $O(1)$。

## 使用例

~~~cpp
#include "daily/optimization/LargeTargetCoinChange.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::LargeTargetCoinChange p({1,8,10},100,50);
    const auto m=p.minimum_count(1000000002);
    assert(m.status==eez::daily::CoinChangeStatus::Optimal && m.count==100000001);
}
~~~

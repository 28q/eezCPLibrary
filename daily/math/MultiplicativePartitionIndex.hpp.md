---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_multiplicative_partition_index.cpp
    title: tests/daily_multiplicative_partition_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/MultiplicativePartitionIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultiplicativePartitionIndex.hpp
  bundledCode: "#line 2 \"daily/math/MultiplicativePartitionIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativePartitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass MultiplicativePartitionIndex\
    \ {\n    using U=std::uint64_t;\n    static constexpr U max=std::numeric_limits<U>::max();\n\
    \    struct Direct {};\n\npublic:\n    struct Count { U value; bool truncated;\
    \ }; // value=min(actual,cap); truncated iff actual>cap.\n\nprivate:\n    U n_=1,cap_;\n\
    \    std::size_t state_limit_;\n    std::vector<U> divisors_{1};\n    std::map<std::pair<U,U>,Count>\
    \ memo_;\n\n    static std::vector<U> trial(U n,U max_trial) {\n        if (!n)\
    \ throw std::invalid_argument(\"zero has no finite multiplicative partitions\"\
    );\n        std::vector<U> primes;\n        for (U d=2;d<=n/d;d+=(d==2?1:2)) {\n\
    \            if (d>max_trial) throw std::length_error(\"multiplicative trial division\
    \ budget\");\n            while (n%d==0) { primes.push_back(d);n/=d; }\n     \
    \   }\n        if (n>1) primes.push_back(n);\n        return primes;\n    }\n\n\
    \    MultiplicativePartitionIndex(std::vector<U> factors,U cap,std::size_t states,Direct):\n\
    \        cap_(cap),state_limit_(states) {\n        if (!cap_) throw std::invalid_argument(\"\
    multiplicative count cap must be positive\");\n        for (const auto p:factors)\
    \ {\n            if (p<2) throw std::invalid_argument(\"invalid multiplicative\
    \ prime factor\");\n            if (n_>max/p) throw std::overflow_error(\"factor\
    \ product exceeds uint64\");\n            n_*=p;\n        }\n        std::sort(factors.begin(),factors.end());\n\
    \        for (std::size_t i=0;i<factors.size();) {\n            const auto p=factors[i];\n\
    \            const auto old=divisors_.size();\n            U power=1;\n      \
    \      do {\n                power*=p;\n                for (std::size_t k=0;k<old;++k)\
    \ divisors_.push_back(divisors_[k]*power);\n                ++i;\n           \
    \ } while (i<factors.size()&&factors[i]==p);\n        }\n        std::sort(divisors_.begin(),divisors_.end());\n\
    \    }\n\n    Count count_from(U rest,U least) {\n        if (rest==1) return\
    \ {1,false};\n        const auto state=std::pair{rest,least};\n        if (const\
    \ auto it=memo_.find(state);it!=memo_.end()) return it->second;\n        if (memo_.size()>=state_limit_)\
    \ throw std::length_error(\"multiplicative partition state budget\");\n      \
    \  Count total{1,false}; // Last factor can be rest itself (least<=rest).\n  \
    \      for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \             it!=divisors_.end()&&*it<=rest / (*it);++it) {\n            const\
    \ auto d=*it;\n            if (rest%d) continue;\n            const auto next=count_from(rest/d,d);\n\
    \            if (next.truncated||next.value>cap_-total.value) { total={cap_,true};break;\
    \ }\n            total.value+=next.value;\n        }\n        if (memo_.size()>=state_limit_)\
    \ throw std::length_error(\"multiplicative partition state budget\");\n      \
    \  memo_.emplace(state,total);\n        return total;\n    }\n\npublic:\n    explicit\
    \ MultiplicativePartitionIndex(U n,U cap=max,std::size_t max_states=250000,\n\
    \                                          U max_trial=1000000):\n        MultiplicativePartitionIndex(trial(n,max_trial),cap,max_states,Direct{})\
    \ {}\n\n    // Each supplied factor must be prime. Repeated factors encode multiplicity.\n\
    \    static MultiplicativePartitionIndex from_prime_factors(\n            std::span<const\
    \ U> primes,U cap=max,std::size_t max_states=250000) {\n        return MultiplicativePartitionIndex({primes.begin(),primes.end()},cap,max_states,Direct{});\n\
    \    }\n\n    U number() const noexcept { return n_; }\n    Count count() { return\
    \ count_from(n_,2); }\n\n    std::optional<std::vector<U>> kth(U rank) {\n   \
    \     if (rank>=cap_||rank>=count().value) return std::nullopt;\n        std::vector<U>\
    \ parts;\n        U rest=n_,least=2;\n        while (rest>1) {\n            U\
    \ selected=rest;\n            for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \                 it!=divisors_.end()&&*it<=rest / (*it);++it) {\n           \
    \     const auto d=*it;\n                if (rest%d) continue;\n             \
    \   const auto ways=count_from(rest/d,d).value;\n                if (rank<ways)\
    \ { selected=d;break; }\n                rank-=ways;\n            }\n        \
    \    parts.push_back(selected);\n            rest/=selected;\n            least=selected;\n\
    \        }\n        return parts;\n    }\n\n    std::optional<U> rank_of(std::span<const\
    \ U> parts) {\n        U rank=0,rest=n_,least=2;\n        for (const auto f:parts)\
    \ {\n            if (f<least||f>rest||rest%f) return std::nullopt;\n         \
    \   for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \                 it!=divisors_.end()&&*it<f&&*it<=rest / (*it);++it) {\n    \
    \            const auto d=*it;\n                if (rest%d) continue;\n      \
    \          const auto ways=count_from(rest/d,d).value;\n                if (ways>=cap_-rank)\
    \ return std::nullopt;\n                rank+=ways;\n            }\n         \
    \   rest/=f;\n            least=f;\n        }\n        return rest==1?std::optional<U>{rank}:std::nullopt;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultiplicativePartitionIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/MultiplicativePartitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass MultiplicativePartitionIndex\
    \ {\n    using U=std::uint64_t;\n    static constexpr U max=std::numeric_limits<U>::max();\n\
    \    struct Direct {};\n\npublic:\n    struct Count { U value; bool truncated;\
    \ }; // value=min(actual,cap); truncated iff actual>cap.\n\nprivate:\n    U n_=1,cap_;\n\
    \    std::size_t state_limit_;\n    std::vector<U> divisors_{1};\n    std::map<std::pair<U,U>,Count>\
    \ memo_;\n\n    static std::vector<U> trial(U n,U max_trial) {\n        if (!n)\
    \ throw std::invalid_argument(\"zero has no finite multiplicative partitions\"\
    );\n        std::vector<U> primes;\n        for (U d=2;d<=n/d;d+=(d==2?1:2)) {\n\
    \            if (d>max_trial) throw std::length_error(\"multiplicative trial division\
    \ budget\");\n            while (n%d==0) { primes.push_back(d);n/=d; }\n     \
    \   }\n        if (n>1) primes.push_back(n);\n        return primes;\n    }\n\n\
    \    MultiplicativePartitionIndex(std::vector<U> factors,U cap,std::size_t states,Direct):\n\
    \        cap_(cap),state_limit_(states) {\n        if (!cap_) throw std::invalid_argument(\"\
    multiplicative count cap must be positive\");\n        for (const auto p:factors)\
    \ {\n            if (p<2) throw std::invalid_argument(\"invalid multiplicative\
    \ prime factor\");\n            if (n_>max/p) throw std::overflow_error(\"factor\
    \ product exceeds uint64\");\n            n_*=p;\n        }\n        std::sort(factors.begin(),factors.end());\n\
    \        for (std::size_t i=0;i<factors.size();) {\n            const auto p=factors[i];\n\
    \            const auto old=divisors_.size();\n            U power=1;\n      \
    \      do {\n                power*=p;\n                for (std::size_t k=0;k<old;++k)\
    \ divisors_.push_back(divisors_[k]*power);\n                ++i;\n           \
    \ } while (i<factors.size()&&factors[i]==p);\n        }\n        std::sort(divisors_.begin(),divisors_.end());\n\
    \    }\n\n    Count count_from(U rest,U least) {\n        if (rest==1) return\
    \ {1,false};\n        const auto state=std::pair{rest,least};\n        if (const\
    \ auto it=memo_.find(state);it!=memo_.end()) return it->second;\n        if (memo_.size()>=state_limit_)\
    \ throw std::length_error(\"multiplicative partition state budget\");\n      \
    \  Count total{1,false}; // Last factor can be rest itself (least<=rest).\n  \
    \      for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \             it!=divisors_.end()&&*it<=rest / (*it);++it) {\n            const\
    \ auto d=*it;\n            if (rest%d) continue;\n            const auto next=count_from(rest/d,d);\n\
    \            if (next.truncated||next.value>cap_-total.value) { total={cap_,true};break;\
    \ }\n            total.value+=next.value;\n        }\n        if (memo_.size()>=state_limit_)\
    \ throw std::length_error(\"multiplicative partition state budget\");\n      \
    \  memo_.emplace(state,total);\n        return total;\n    }\n\npublic:\n    explicit\
    \ MultiplicativePartitionIndex(U n,U cap=max,std::size_t max_states=250000,\n\
    \                                          U max_trial=1000000):\n        MultiplicativePartitionIndex(trial(n,max_trial),cap,max_states,Direct{})\
    \ {}\n\n    // Each supplied factor must be prime. Repeated factors encode multiplicity.\n\
    \    static MultiplicativePartitionIndex from_prime_factors(\n            std::span<const\
    \ U> primes,U cap=max,std::size_t max_states=250000) {\n        return MultiplicativePartitionIndex({primes.begin(),primes.end()},cap,max_states,Direct{});\n\
    \    }\n\n    U number() const noexcept { return n_; }\n    Count count() { return\
    \ count_from(n_,2); }\n\n    std::optional<std::vector<U>> kth(U rank) {\n   \
    \     if (rank>=cap_||rank>=count().value) return std::nullopt;\n        std::vector<U>\
    \ parts;\n        U rest=n_,least=2;\n        while (rest>1) {\n            U\
    \ selected=rest;\n            for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \                 it!=divisors_.end()&&*it<=rest / (*it);++it) {\n           \
    \     const auto d=*it;\n                if (rest%d) continue;\n             \
    \   const auto ways=count_from(rest/d,d).value;\n                if (rank<ways)\
    \ { selected=d;break; }\n                rank-=ways;\n            }\n        \
    \    parts.push_back(selected);\n            rest/=selected;\n            least=selected;\n\
    \        }\n        return parts;\n    }\n\n    std::optional<U> rank_of(std::span<const\
    \ U> parts) {\n        U rank=0,rest=n_,least=2;\n        for (const auto f:parts)\
    \ {\n            if (f<least||f>rest||rest%f) return std::nullopt;\n         \
    \   for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \                 it!=divisors_.end()&&*it<f&&*it<=rest / (*it);++it) {\n    \
    \            const auto d=*it;\n                if (rest%d) continue;\n      \
    \          const auto ways=count_from(rest/d,d).value;\n                if (ways>=cap_-rank)\
    \ return std::nullopt;\n                rank+=ways;\n            }\n         \
    \   rest/=f;\n            least=f;\n        }\n        return rest==1?std::optional<U>{rank}:std::nullopt;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/MultiplicativePartitionIndex.hpp
  requiredBy:
  - tests/daily_multiplicative_partition_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/MultiplicativePartitionIndex.hpp
layout: document
title: "\u4E57\u6CD5\u5206\u5272\u306E\u500B\u6570\u30FB\u9806\u4F4D"
---

## 問題

正整数 \\(N\\) に対して、積が \\(N\\) になる 2 以上の因子の非減少列を数える。
因子の並べ替えは同じ分割として扱い、辞書順の順位と k 番目の分割も求める。
\\(N=1\\) では空列を一通りと数える。

## API

- `MultiplicativePartitionIndex(N, cap, max_states, max_trial)`:
  $N$ は正の `uint64_t`。必要な試し割り候補が `max_trial`（既定 $10^6$）を超えたら `std::length_error`。
  これは $N$ や素因数そのものの上限ではなく、試す除数の上限。試し割りが不要なら `max_trial=0` でも構築できる。
  `from_prime_factors(primes, cap, max_states)` なら既知の素因数列から構築できる。
  因子は順不同で、重複は指数を表す。空列は $N=1$。2未満は `std::invalid_argument`。
  各因子の素数性は検査しないため、素数であることは呼び出し側の前提。積の範囲外は std::overflow_error。
- `number()` は分割する元の整数を返す。`count()`: value は \\(\min(\text{実際の個数},\mathrm{cap})\\)。
  truncated は実際の個数が cap を厳密に超えるときだけ真。
- `kth(k)` / `rank_of(parts)`: 0-indexed の辞書順順位で相互に変換する。
  未存在・不正な分割・順位が cap 以上の場合は std::nullopt。
- `N` と `cap` は正で、0は `std::invalid_argument`。`cap` の既定値は `UINT64_MAX`。
  `max_states`（既定250000）の検査は必要な部分問題の登録時に行い、予算を超えると `std::length_error`。
  構築の成功だけでは全照会が通るとは限らない。照会はメモを更新し、同一インスタンスに対する並行照会には同期が必要。

## 計算量

約数数を \\(D\\)、探索した状態数を \\(S\\)、素因数列の長さを \\(F\\) とする。
試し割りを除く構築は \\(O(F\log(F+1)+D\log(D+1))\\)、計数は最悪
\\(O(SD\log(S+1))\\)、保存は \\(O(D+S)\\)。
順位変換では必要に応じて未計算の部分問題を追加し、各因子につき高々 \\(D\\) 候補を調べる。

状態は残りの積と最後に使った因子。次の因子が残りの積の平方根以下なら再帰し、
残りの積そのものを末尾の一因子とする場合を加える。因子の非減少性で重複をなくす。

## 使用例

~~~cpp
#include "daily/math/MultiplicativePartitionIndex.hpp"
#include <cassert>
int main() {
    eez::daily::MultiplicativePartitionIndex index(12);
    assert(index.count().value==4);
    const auto x=index.kth(1);
    assert(x&&(x.value()==std::vector<std::uint64_t>{2,6}));
    assert(index.rank_of(std::vector<std::uint64_t>{3,4})==2);
}
~~~

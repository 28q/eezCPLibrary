---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PivotalVotingCoalitions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotalVotingCoalitions.hpp
  bundledCode: "#line 2 \"daily/algorithm/PivotalVotingCoalitions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotalVotingCoalitions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::uint64_t> pivotal_voting_coalitions(std::span<const\
    \ std::uint32_t> weights,std::uint32_t quota){\n    using U=std::uint64_t;if(weights.size()>60)throw\
    \ std::length_error(\"at most 60 blocs\");std::vector<U> out(weights.size());U\
    \ sum=0;for(auto x:weights)sum+=x;\n    if(!quota||sum<quota)return out;\n   \
    \ std::vector<U> all(quota);all[0]=1;for(auto x:weights){for(std::size_t s=all.size();s-->x;)all[s]+=all[s-x];}\n\
    \    std::vector<U> without(quota);for(std::size_t i=0;i<weights.size();++i){auto\
    \ w=weights[i];if(!w)continue;for(std::size_t s=0;s<quota;++s){without[s]=all[s]-(s>=w?without[s-w]:0);if(U(s)+w>=quota)out[i]+=without[s];}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotalVotingCoalitions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PivotalVotingCoalitions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::uint64_t> pivotal_voting_coalitions(std::span<const\
    \ std::uint32_t> weights,std::uint32_t quota){\n    using U=std::uint64_t;if(weights.size()>60)throw\
    \ std::length_error(\"at most 60 blocs\");std::vector<U> out(weights.size());U\
    \ sum=0;for(auto x:weights)sum+=x;\n    if(!quota||sum<quota)return out;\n   \
    \ std::vector<U> all(quota);all[0]=1;for(auto x:weights){for(std::size_t s=all.size();s-->x;)all[s]+=all[s-x];}\n\
    \    std::vector<U> without(quota);for(std::size_t i=0;i<weights.size();++i){auto\
    \ w=weights[i];if(!w)continue;for(std::size_t s=0;s<quota;++s){without[s]=all[s]-(s>=w?without[s-w]:0);if(U(s)+w>=quota)out[i]+=without[s];}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PivotalVotingCoalitions.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PivotalVotingCoalitions.hpp
layout: document
title: "\u3042\u308B\u7968\u56E3\u304C\u52A0\u308F\u308B\u3053\u3068\u3067\u521D\u3081\
  \u3066\u53EF\u6C7A\u3055\u308C\u308B\u9023\u5408\u306E\u6570\u3092\u6C42\u3081\u308B"
---

各票団の票数と可決に必要な票数 $Q$ がある。票団 $i$ を含まない連合で、参加前は否決、$i$ 参加後は可決となるものを数える。 全票団について自身が決定票となる連合の個数を返す。

## API

`pivotal_voting_coalitions(weights,quota)`。票数・可決票数は非負32ビット。票団60以下で厳密64ビット計数。可決票数0なら全員0。票団は同票数でも区別する。

~~~cpp
#include "daily/algorithm/PivotalVotingCoalitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>w{2,1,1}; assert((pivotal_voting_coalitions(w,3)==std::vector<std::uint64_t>{3,1,1}));
}
~~~

## 正当性と計算量

全票団から選んで重み和 $s<Q$ にする個数 $F_s$ を計算する。要素 $i$ を除いた個数は $G_s=F_s-G_{s-w_i}$ で小さい和から復元できる。$Q-w_i\le s<Q$ の $G_s$ を集計する。重み0の票団は決定票にならず、その存在は他の票団に対する連合数を倍にする。

時間 $O(NQ+N)$、補助空間 $O(Q)$。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PositionalBallotRankings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositionalBallotRankings.hpp
  bundledCode: "#line 2 \"daily/algorithm/PositionalBallotRankings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PositionalBallotRankings.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PositionalRanking{std::vector<std::size_t> order;std::vector<std::vector<std::size_t>>\
    \ frequency;};\ninline PositionalRanking positional_ballot_rankings(std::size_t\
    \ n,std::span<const std::vector<std::size_t>> ballots){\n    PositionalRanking\
    \ out{std::vector<std::size_t>(n),std::vector<std::vector<std::size_t>>(n,std::vector<std::size_t>(n))};std::iota(out.order.begin(),out.order.end(),std::size_t(0));\n\
    \    for(auto const& b:ballots){if(b.size()!=n)throw std::invalid_argument(\"\
    complete ballot\");std::vector<bool> seen(n);for(std::size_t i=0;i<n;++i){auto\
    \ v=b[i];if(v>=n||seen[v])throw std::invalid_argument(\"ballot permutation\");seen[v]=true;++out.frequency[v][i];}}\n\
    \    std::sort(out.order.begin(),out.order.end(),[&](auto i,auto j){return out.frequency[i]!=out.frequency[j]?out.frequency[i]>out.frequency[j]:i<j;});return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositionalBallotRankings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PositionalBallotRankings.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PositionalRanking{std::vector<std::size_t> order;std::vector<std::vector<std::size_t>>\
    \ frequency;};\ninline PositionalRanking positional_ballot_rankings(std::size_t\
    \ n,std::span<const std::vector<std::size_t>> ballots){\n    PositionalRanking\
    \ out{std::vector<std::size_t>(n),std::vector<std::vector<std::size_t>>(n,std::vector<std::size_t>(n))};std::iota(out.order.begin(),out.order.end(),std::size_t(0));\n\
    \    for(auto const& b:ballots){if(b.size()!=n)throw std::invalid_argument(\"\
    complete ballot\");std::vector<bool> seen(n);for(std::size_t i=0;i<n;++i){auto\
    \ v=b[i];if(v>=n||seen[v])throw std::invalid_argument(\"ballot permutation\");seen[v]=true;++out.frequency[v][i];}}\n\
    \    std::sort(out.order.begin(),out.order.end(),[&](auto i,auto j){return out.frequency[i]!=out.frequency[j]?out.frequency[i]>out.frequency[j]:i<j;});return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PositionalBallotRankings.hpp
  requiredBy:
  - tests/multiset_expansion_12_samples.cpp
  - tests/multiset_expansion_12.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PositionalBallotRankings.hpp
layout: document
title: "\u5404\u9806\u4F4D\u306E\u5F97\u7968\u6570\u3092\u4E0A\u4F4D\u304B\u3089\u6BD4\
  \u3079\u3066\u5168\u5019\u88DC\u3092\u9806\u4F4D\u4ED8\u3051\u3059\u308B"
---

各投票用紙は全候補を重複なく並べた順位表。第一位票が多い候補を上に置き、同数なら第二位票、以後同様。全順位が同じなら候補番号の小さい方を優先する。 全候補の最終順位と候補別の順位票数を返す。

## API

`positional_ballot_rankings(n,ballots)`。候補は0..N-1。各用紙は順列でなければ例外。用紙なしなら元番号順。

~~~cpp
#include "daily/algorithm/PositionalBallotRankings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> b{ {1,0,2},{0,1,2} }; auto r=positional_ballot_rankings(3,b); assert((r.order==std::vector<std::size_t>{0,1,2}));
}
~~~

## 正当性と計算量

各有効票から候補・順位の組の頻度表を作る。規則は各候補の頻度ベクトルを上位順位から比較する辞書順そのものなので、これを降順、同点を番号順に整列すればよい。

用紙数 $V$、候補数 $N$ に対して時間 $O(VN+N^2\log(N+2))$、空間 $O(N^2)$。

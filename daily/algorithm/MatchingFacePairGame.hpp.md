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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingFacePairGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingFacePairGame.hpp
  bundledCode: "#line 2 \"daily/algorithm/MatchingFacePairGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingFacePairGame.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MatchingFaceGame{bool first_wins;std::optional<std::pair<std::size_t,std::size_t>>\
    \ opening;};\ninline MatchingFaceGame matching_face_pair_game(std::span<const\
    \ std::pair<std::int32_t,std::int32_t>> cards){\n    if(cards.size()>22)throw\
    \ std::length_error(\"at most 22 cards\");\n    using M=std::uint32_t;M n=M(cards.size()),end=M(1)<<n;std::vector<M>\
    \ partner(n);for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)if(cards[i].first==cards[j].first||cards[i].second==cards[j].second)partner[i]|=M(1)<<j;\n\
    \    std::vector<std::uint8_t> win(end);std::optional<std::pair<std::size_t,std::size_t>>\
    \ opening;\n    for(M mask=1;mask<end;++mask){for(M x=mask;x&&!win[mask];x&=x-1){M\
    \ i=M(std::countr_zero(x));\n        for(M y=mask&partner[i];y;y&=y-1){M j=M(std::countr_zero(y));if(!win[mask^(M(1)<<i)^(M(1)<<j)]){win[mask]=1;if(mask==end-1)opening=std::pair<std::size_t,std::size_t>{i,j};break;}}}}\n\
    \    return {win.back()!=0,opening};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingFacePairGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingFacePairGame.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct MatchingFaceGame{bool first_wins;std::optional<std::pair<std::size_t,std::size_t>>\
    \ opening;};\ninline MatchingFaceGame matching_face_pair_game(std::span<const\
    \ std::pair<std::int32_t,std::int32_t>> cards){\n    if(cards.size()>22)throw\
    \ std::length_error(\"at most 22 cards\");\n    using M=std::uint32_t;M n=M(cards.size()),end=M(1)<<n;std::vector<M>\
    \ partner(n);for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)if(cards[i].first==cards[j].first||cards[i].second==cards[j].second)partner[i]|=M(1)<<j;\n\
    \    std::vector<std::uint8_t> win(end);std::optional<std::pair<std::size_t,std::size_t>>\
    \ opening;\n    for(M mask=1;mask<end;++mask){for(M x=mask;x&&!win[mask];x&=x-1){M\
    \ i=M(std::countr_zero(x));\n        for(M y=mask&partner[i];y;y&=y-1){M j=M(std::countr_zero(y));if(!win[mask^(M(1)<<i)^(M(1)<<j)]){win[mask]=1;if(mask==end-1)opening=std::pair<std::size_t,std::size_t>{i,j};break;}}}}\n\
    \    return {win.back()!=0,opening};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MatchingFacePairGame.hpp
  requiredBy:
  - tests/multiset_expansion_09.cpp
  - tests/multiset_expansion_09_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatchingFacePairGame.hpp
layout: document
title: "\u8868\u307E\u305F\u306F\u88CF\u306E\u5370\u304C\u7B49\u3057\u3044\u30AB\u30FC\
  \u30C9\u4E8C\u679A\u3092\u4EA4\u4E92\u306B\u53D6\u308A\u9664\u304F"
---

各札には二つの印がある。手番プレイヤーは第一の印同士または第二の印同士が等しい二枚を一緒に除く。動けない側が負ける。 先手勝敗と、勝てるときの初手を返す。

## API

`matching_face_pair_game(cards)`。最大22枚。各印は符号付き32ビット。返値 `first_wins, opening` は勝敗と元添字対。

~~~cpp
#include "daily/algorithm/MatchingFacePairGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> c{ {2,0},{2,1},{5,9} }; auto r=matching_face_pair_game(c); assert(r.first_wins && r.opening->first==0);
}
~~~

## 正当性と計算量

残るカードの集合だけで合法手と以後の状態が決まる。小さい集合から順に、合法な二枚を除いた先に負け状態が一つでもあれば勝ち、なければ負けとする。勝ちの場合はその二枚が証拠になる。

時間 $O(N^2 2^N)$、空間 $O(2^N+N)$。

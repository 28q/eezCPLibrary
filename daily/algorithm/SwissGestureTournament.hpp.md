---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwissGestureTournament.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwissGestureTournament.hpp
  bundledCode: "#line 2 \"daily/algorithm/SwissGestureTournament.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwissGestureTournament.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t,std::size_t>> swiss_gesture_tournament(std::span<const\
    \ std::string> moves){\n    auto n=moves.size();if(n%2)throw std::invalid_argument(\"\
    even player count\");auto r=n?moves[0].size():0;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ rank;for(std::size_t i=0;i<n;++i){if(moves[i].size()!=r||moves[i].find_first_not_of(\"\
    GCP\")!=std::string::npos)throw std::invalid_argument(\"equal rounds of GCP\"\
    );rank.emplace_back(i,0);}\n    auto wins=[](char a,char b){return (a=='G'&&b=='C')||(a=='C'&&b=='P')||(a=='P'&&b=='G');};\n\
    \    for(std::size_t j=0;j<r;++j){for(std::size_t i=0;i<n;i+=2){auto& x=rank[i];auto&\
    \ y=rank[i+1];char a=moves[x.first][j],b=moves[y.first][j];x.second+=wins(a,b);y.second+=wins(b,a);}\n\
    \        std::sort(rank.begin(),rank.end(),[](auto x,auto y){return x.second!=y.second?x.second>y.second:x.first<y.first;});}return\
    \ rank;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwissGestureTournament.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SwissGestureTournament.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t,std::size_t>> swiss_gesture_tournament(std::span<const\
    \ std::string> moves){\n    auto n=moves.size();if(n%2)throw std::invalid_argument(\"\
    even player count\");auto r=n?moves[0].size():0;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ rank;for(std::size_t i=0;i<n;++i){if(moves[i].size()!=r||moves[i].find_first_not_of(\"\
    GCP\")!=std::string::npos)throw std::invalid_argument(\"equal rounds of GCP\"\
    );rank.emplace_back(i,0);}\n    auto wins=[](char a,char b){return (a=='G'&&b=='C')||(a=='C'&&b=='P')||(a=='P'&&b=='G');};\n\
    \    for(std::size_t j=0;j<r;++j){for(std::size_t i=0;i<n;i+=2){auto& x=rank[i];auto&\
    \ y=rank[i+1];char a=moves[x.first][j],b=moves[y.first][j];x.second+=wins(a,b);y.second+=wins(b,a);}\n\
    \        std::sort(rank.begin(),rank.end(),[](auto x,auto y){return x.second!=y.second?x.second>y.second:x.first<y.first;});}return\
    \ rank;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SwissGestureTournament.hpp
  requiredBy:
  - tests/multiset_expansion_13_samples.cpp
  - tests/multiset_expansion_13.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwissGestureTournament.hpp
layout: document
title: "3 \u5024\u306E\u52DD\u6557\u95A2\u4FC2\u3068\u9806\u4F4D\u96A3\u63A5\u30DA\
  \u30A2\u306B\u3088\u308B\u53CD\u5FA9\u9806\u4F4D\u66F4\u65B0"
---

偶数個の要素について、各反復時の 3 値ラベルが与えられる。順位で隣接する二要素を組にし、循環的勝敗関係で勝者へ 1 加算する。順位は得点降順、同点は元添字昇順。 反復終了後の順位と得点を返す。

## API

`swiss_gesture_tournament(moves)`。文字はグーG、チョキC、パーP、手数は全員同じ。人の番号は0始まり。

~~~cpp
#include "daily/algorithm/SwissGestureTournament.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> moves{"G","C","P","G"}; auto p=swiss_gesture_tournament(moves); assert(p[0].first==0 && p[1].first==2);
}
~~~

## 正当性と計算量

直前順位から重複しない組を作り、与えられた手で勝敗を確定させる。一ラウンド全員処理した後だけ順位を再整列するので、同じラウンドの結果が対戦組に入り込まない。

人数 $N$・回数 $R$ に対して時間 $O(N+RN\log(N+2))$、入力を除く空間 $O(N)$。

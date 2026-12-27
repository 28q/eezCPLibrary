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
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwissGestureTournament.hpp
layout: document
title: "\u5404\u30E9\u30A6\u30F3\u30C9\u76F4\u524D\u306E\u9806\u4F4D\u9806\u306B\u4E8C\
  \u4EBA\u305A\u3064\u5BFE\u6226\u3055\u305B\u3066\u6700\u7D42\u9806\u4F4D\u3092\u6C42\
  \u3081\u308B"
---

偶数人の各ラウンドのじゃんけんの手が与えられる。隣接順位同士で対戦し、勝者に1点、引き分けは双方0点。次の順位は勝数降順、同点は元番号昇順。 最終の順位順に元番号と勝数を返す。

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

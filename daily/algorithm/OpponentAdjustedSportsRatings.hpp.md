---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OpponentAdjustedSportsRatings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpponentAdjustedSportsRatings.hpp
  bundledCode: "#line 2 \"daily/algorithm/OpponentAdjustedSportsRatings.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/OpponentAdjustedSportsRatings.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct OpponentAdjustedRating {\n\
    \    long double wins = 0, opponents = 0, second_opponents = 0, overall = 0;\n\
    };\ninline std::vector<OpponentAdjustedRating>\nopponent_adjusted_sports_ratings(std::span<const\
    \ std::string> table) {\n    auto n = table.size();\n    for (auto const &r :\
    \ table)\n        if (r.size() != n)\n            throw std::invalid_argument(\"\
    square results\");\n    std::vector<std::size_t> w(n), g(n);\n    std::vector<OpponentAdjustedRating>\
    \ v(n);\n    for (std::size_t i = 0; i < n; ++i) {\n        for (std::size_t j\
    \ = 0; j < n; ++j) {\n            auto a = table[i][j], b = table[j][i];\n   \
    \         if (!((a == '.' && b == '.') || (i != j && ((a == '1' && b == '0') ||\
    \ (a == '0' && b == '1')))))\n                throw std::invalid_argument(\"asymmetric\
    \ result\");\n            w[i] += a == '1';\n            g[i] += a != '.';\n \
    \       }\n        if (g[i] < 2)\n            throw std::invalid_argument(\"each\
    \ team needs two games\");\n        v[i].wins = static_cast<long double>(w[i])\
    \ / g[i];\n    }\n    for (std::size_t i = 0; i < n; ++i) {\n        for (std::size_t\
    \ j = 0; j < n; ++j)\n            if (table[i][j] != '.')\n                v[i].opponents\
    \ += static_cast<long double>(w[j] - (table[j][i] == '1')) / (g[j] - 1);\n   \
    \     v[i].opponents /= g[i];\n    }\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        for (std::size_t j = 0; j < n; ++j)\n            if (table[i][j]\
    \ != '.')\n                v[i].second_opponents += v[j].opponents;\n        v[i].second_opponents\
    \ /= g[i];\n        v[i].overall = (v[i].wins + 2 * v[i].opponents + v[i].second_opponents)\
    \ / 4;\n    }\n    return v;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpponentAdjustedSportsRatings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OpponentAdjustedSportsRatings.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct OpponentAdjustedRating {\n\
    \    long double wins = 0, opponents = 0, second_opponents = 0, overall = 0;\n\
    };\ninline std::vector<OpponentAdjustedRating>\nopponent_adjusted_sports_ratings(std::span<const\
    \ std::string> table) {\n    auto n = table.size();\n    for (auto const &r :\
    \ table)\n        if (r.size() != n)\n            throw std::invalid_argument(\"\
    square results\");\n    std::vector<std::size_t> w(n), g(n);\n    std::vector<OpponentAdjustedRating>\
    \ v(n);\n    for (std::size_t i = 0; i < n; ++i) {\n        for (std::size_t j\
    \ = 0; j < n; ++j) {\n            auto a = table[i][j], b = table[j][i];\n   \
    \         if (!((a == '.' && b == '.') || (i != j && ((a == '1' && b == '0') ||\
    \ (a == '0' && b == '1')))))\n                throw std::invalid_argument(\"asymmetric\
    \ result\");\n            w[i] += a == '1';\n            g[i] += a != '.';\n \
    \       }\n        if (g[i] < 2)\n            throw std::invalid_argument(\"each\
    \ team needs two games\");\n        v[i].wins = static_cast<long double>(w[i])\
    \ / g[i];\n    }\n    for (std::size_t i = 0; i < n; ++i) {\n        for (std::size_t\
    \ j = 0; j < n; ++j)\n            if (table[i][j] != '.')\n                v[i].opponents\
    \ += static_cast<long double>(w[j] - (table[j][i] == '1')) / (g[j] - 1);\n   \
    \     v[i].opponents /= g[i];\n    }\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        for (std::size_t j = 0; j < n; ++j)\n            if (table[i][j]\
    \ != '.')\n                v[i].second_opponents += v[j].opponents;\n        v[i].second_opponents\
    \ /= g[i];\n        v[i].overall = (v[i].wins + 2 * v[i].opponents + v[i].second_opponents)\
    \ / 4;\n    }\n    return v;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OpponentAdjustedSportsRatings.hpp
  requiredBy:
  - tests/multiset_expansion_19.cpp
  - tests/multiset_expansion_19_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OpponentAdjustedSportsRatings.hpp
layout: document
title: "\u76F4\u63A5\u5BFE\u6226\u5206\u3092\u9664\u3044\u305F\u5BFE\u6226\u76F8\u624B\
  \u306E\u52DD\u7387\u3067\u30EA\u30FC\u30B0\u306E\u5F37\u5EA6\u6307\u6A19\u3092\u6C42\
  \u3081\u308B"
---

チーム間の対戦有無と勝敗が与えられる。各チームについて自分の勝率、自分との試合を除く相手勝率の平均、相手のその平均値を計算する。 三指標と、重み $1:2:1$ の総合RPIをチーム順に返す。

## API

`opponent_adjusted_sports_ratings(table)`。セルは勝ち1・負け0・未対戦.の文字。一対一の試合のみで結果は対称対応、各チームは二試合以上、対角は未対戦。空リーグは空配列。

~~~cpp
#include "daily/algorithm/OpponentAdjustedSportsRatings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> t{".10","0.1","10."}; auto v=opponent_adjusted_sports_ratings(t); assert(v.size()==3 && v[0].overall==0.5L);
}
~~~

## 正当性と計算量

勝数と試合数を全チームで集計する。チーム $i$ の直接対戦相手 $j$ の調整勝率は $(W_j-[j\text{ が }i\text{ に勝利}])/(G_j-1)$。得た相手平均を全チームで一旦確定させてから、もう一度対戦表を走査して二段目の平均を取る。

チーム数 $N$ に対し時間 $O(N^2)$、入力以外の空間 $O(N)$。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/YahtzeeCategoryScorecard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/YahtzeeCategoryScorecard.hpp
  bundledCode: "#line 2 \"daily/algorithm/YahtzeeCategoryScorecard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/YahtzeeCategoryScorecard.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <numeric>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\nstruct YahtzeeScorecard{std::array<unsigned,13>\
    \ round{},score{};unsigned bonus=0,total=0;};\ninline YahtzeeScorecard yahtzee_scorecard(const\
    \ std::array<std::array<unsigned,5>,13>& rolls,bool five_is_full_house=true){\n\
    \    std::array<std::array<unsigned,13>,13> pts{};for(unsigned i=0;i<13;++i){std::array<unsigned,7>\
    \ c{};unsigned sum=0;\n        for(auto x:rolls[i]){if(x<1||x>6)throw std::invalid_argument(\"\
    die 1..6\");++c[x];sum+=x;}\n        unsigned mask=0,mx=0;bool two=false,three=false;for(unsigned\
    \ x=1;x<=6;++x){pts[i][x-1]=x*c[x];if(c[x])mask|=1u<<(x-1);mx=std::max(mx,c[x]);two|=c[x]==2;three|=c[x]==3;}\n\
    \        auto& p=pts[i];p[6]=sum;p[7]=mx>=3?sum:0;p[8]=mx>=4?sum:0;p[9]=mx==5?50:0;\n\
    \        p[10]=((mask&15)==15||(mask&30)==30||(mask&60)==60)?25:0;p[11]=((mask&31)==31||(mask&62)==62)?35:0;p[12]=((two&&three)||(five_is_full_house&&mx==5))?40:0;}\n\
    \    constexpr unsigned states=1u<<13;std::array<int,states>dp{};dp.fill(-1);dp[0]=0;std::array<unsigned\
    \ char,states> choice{};\n    for(unsigned s=0;s<states-1;++s){unsigned k=std::popcount(s);for(unsigned\
    \ bits=(states-1)^s;bits;bits&=bits-1){unsigned r=std::countr_zero(bits),t=s|(1u<<r);int\
    \ val=dp[s]+int(pts[r][k]);\n            if(k==5&&val>=63)val+=35;\n         \
    \   if(val>dp[t]){dp[t]=val;choice[t]=static_cast<unsigned char>(r);}}}\n    YahtzeeScorecard\
    \ out;for(unsigned s=states-1,k=13;k;){auto r=choice[s];--k;out.round[k]=r;out.score[k]=pts[r][k];s^=1u<<r;}out.bonus=std::accumulate(out.score.begin(),out.score.begin()+6,0u)>=63?35:0;out.total=unsigned(dp.back());return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/YahtzeeCategoryScorecard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/YahtzeeCategoryScorecard.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <numeric>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\nstruct YahtzeeScorecard{std::array<unsigned,13>\
    \ round{},score{};unsigned bonus=0,total=0;};\ninline YahtzeeScorecard yahtzee_scorecard(const\
    \ std::array<std::array<unsigned,5>,13>& rolls,bool five_is_full_house=true){\n\
    \    std::array<std::array<unsigned,13>,13> pts{};for(unsigned i=0;i<13;++i){std::array<unsigned,7>\
    \ c{};unsigned sum=0;\n        for(auto x:rolls[i]){if(x<1||x>6)throw std::invalid_argument(\"\
    die 1..6\");++c[x];sum+=x;}\n        unsigned mask=0,mx=0;bool two=false,three=false;for(unsigned\
    \ x=1;x<=6;++x){pts[i][x-1]=x*c[x];if(c[x])mask|=1u<<(x-1);mx=std::max(mx,c[x]);two|=c[x]==2;three|=c[x]==3;}\n\
    \        auto& p=pts[i];p[6]=sum;p[7]=mx>=3?sum:0;p[8]=mx>=4?sum:0;p[9]=mx==5?50:0;\n\
    \        p[10]=((mask&15)==15||(mask&30)==30||(mask&60)==60)?25:0;p[11]=((mask&31)==31||(mask&62)==62)?35:0;p[12]=((two&&three)||(five_is_full_house&&mx==5))?40:0;}\n\
    \    constexpr unsigned states=1u<<13;std::array<int,states>dp{};dp.fill(-1);dp[0]=0;std::array<unsigned\
    \ char,states> choice{};\n    for(unsigned s=0;s<states-1;++s){unsigned k=std::popcount(s);for(unsigned\
    \ bits=(states-1)^s;bits;bits&=bits-1){unsigned r=std::countr_zero(bits),t=s|(1u<<r);int\
    \ val=dp[s]+int(pts[r][k]);\n            if(k==5&&val>=63)val+=35;\n         \
    \   if(val>dp[t]){dp[t]=val;choice[t]=static_cast<unsigned char>(r);}}}\n    YahtzeeScorecard\
    \ out;for(unsigned s=states-1,k=13;k;){auto r=choice[s];--k;out.round[k]=r;out.score[k]=pts[r][k];s^=1u<<r;}out.bonus=std::accumulate(out.score.begin(),out.score.begin()+6,0u)>=63?35:0;out.total=unsigned(dp.back());return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/YahtzeeCategoryScorecard.hpp
  requiredBy:
  - tests/multiset_expansion_14.cpp
  - tests/multiset_expansion_14_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/YahtzeeCategoryScorecard.hpp
layout: document
title: "\u65E2\u77E5\u306E13\u56DE\u306E\u30C0\u30A4\u30B9\u7D50\u679C\u3092\u5F79\
  \u306B\u4E00\u5EA6\u305A\u3064\u5F53\u3066\u306F\u3081\u3001\u4E0A\u6BB5\u30DC\u30FC\
  \u30CA\u30B9\u8FBC\u307F\u306E\u6700\u5927\u5F97\u70B9\u3092\u6C42\u3081\u308B"
---

各回の五個の出目はすべて既知。六つの出目別合計、任意合計、同数3・4・5個、4・5連番、フルハウスの13枠に各回を一度ずつ割り当てる。 上段合計63以上の35点ボーナスも含む最大得点と、その役別の割当を求める。

## API

`yahtzee_scorecard(rolls,five_is_full_house=true)` は役順の回番号、点数、bonus、totalを返す。短順25、長順35、五つ同じ50、フルハウス40。フルハウスに同目5個を含めるかは指定できる。

~~~cpp
#include "daily/algorithm/YahtzeeCategoryScorecard.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::array<unsigned,5>,13> a; for(auto& row:a)row={1,2,3,4,5}; auto s=yahtzee_scorecard(a); assert(s.total==90);
}
~~~

## 正当性と計算量

役を上記の順で決め、どの回を既に使ったかを状態とする。最初の6役を使い切るタイミングで、それまでの合計点が63以上ならボーナスを加える。それ以前の状態では上段得点が大きいほどボーナス判定も有利、それ以降は追加効果がない。各状態で最大合計ひとつを持てば十分。

役・回数を定数 $R=13$ として時間 $O(R2^R)$、空間 $O(2^R)$。

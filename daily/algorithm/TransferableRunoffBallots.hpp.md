---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TransferableRunoffBallots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransferableRunoffBallots.hpp
  bundledCode: "#line 2 \"daily/algorithm/TransferableRunoffBallots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TransferableRunoffBallots.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct RunoffResult{std::vector<std::size_t>\
    \ winners;std::vector<std::vector<std::size_t>> eliminated;};\ninline RunoffResult\
    \ transferable_runoff(std::size_t candidates,const std::vector<std::vector<std::size_t>>&\
    \ ballots){\n    const auto n=candidates,b=ballots.size();std::vector<std::size_t>\
    \ mark(n,b),cursor(b);std::vector<bool> alive(n,true);\n    std::vector<std::vector<std::size_t>>\
    \ voters(n);RunoffResult out;\n    for(std::size_t j=0;j<b;++j){const auto& row=ballots[j];if(row.size()!=n)throw\
    \ std::invalid_argument(\"full ballot required\");\n        for(auto v:row){if(v>=n||mark[v]==j)throw\
    \ std::invalid_argument(\"ballot must be a permutation\");mark[v]=j;}if(n)voters[row[0]].push_back(j);}\n\
    \    while(n){\n        std::size_t low=std::numeric_limits<std::size_t>::max(),high=0;\n\
    \        for(std::size_t i=0;i<n;++i)if(alive[i]){low=std::min(low,voters[i].size());high=std::max(high,voters[i].size());}\n\
    \        if(low==high || high>b/2){for(std::size_t i=0;i<n;++i)if(alive[i]&&voters[i].size()==high)out.winners.push_back(i);break;}\n\
    \        auto& gone=out.eliminated.emplace_back();\n        for(std::size_t i=0;i<n;++i)if(alive[i]\
    \ && voters[i].size()==low){alive[i]=false;gone.push_back(i);}\n        for(auto\
    \ i:gone){for(auto j:voters[i]){auto& p=cursor[j];while(!alive[ballots[j][p]])++p;voters[ballots[j][p]].push_back(j);}\n\
    \            std::vector<std::size_t>().swap(voters[i]);}\n    }return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransferableRunoffBallots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TransferableRunoffBallots.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct RunoffResult{std::vector<std::size_t>\
    \ winners;std::vector<std::vector<std::size_t>> eliminated;};\ninline RunoffResult\
    \ transferable_runoff(std::size_t candidates,const std::vector<std::vector<std::size_t>>&\
    \ ballots){\n    const auto n=candidates,b=ballots.size();std::vector<std::size_t>\
    \ mark(n,b),cursor(b);std::vector<bool> alive(n,true);\n    std::vector<std::vector<std::size_t>>\
    \ voters(n);RunoffResult out;\n    for(std::size_t j=0;j<b;++j){const auto& row=ballots[j];if(row.size()!=n)throw\
    \ std::invalid_argument(\"full ballot required\");\n        for(auto v:row){if(v>=n||mark[v]==j)throw\
    \ std::invalid_argument(\"ballot must be a permutation\");mark[v]=j;}if(n)voters[row[0]].push_back(j);}\n\
    \    while(n){\n        std::size_t low=std::numeric_limits<std::size_t>::max(),high=0;\n\
    \        for(std::size_t i=0;i<n;++i)if(alive[i]){low=std::min(low,voters[i].size());high=std::max(high,voters[i].size());}\n\
    \        if(low==high || high>b/2){for(std::size_t i=0;i<n;++i)if(alive[i]&&voters[i].size()==high)out.winners.push_back(i);break;}\n\
    \        auto& gone=out.eliminated.emplace_back();\n        for(std::size_t i=0;i<n;++i)if(alive[i]\
    \ && voters[i].size()==low){alive[i]=false;gone.push_back(i);}\n        for(auto\
    \ i:gone){for(auto j:voters[i]){auto& p=cursor[j];while(!alive[ballots[j][p]])++p;voters[ballots[j][p]].push_back(j);}\n\
    \            std::vector<std::size_t>().swap(voters[i]);}\n    }return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TransferableRunoffBallots.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TransferableRunoffBallots.hpp
layout: document
title: "\u9806\u4F4D\u7968\u3092\u79FB\u8B72\u3057\u6700\u4E0B\u4F4D\u3092\u540C\u6642\
  \u9664\u5916\u3059\u308B\u9078\u6319\u3092\u96C6\u8A08\u3059\u308B"
---

全候補の厳密な順位を書いた複数の票がある。各票を残存候補のうち最上位に数え、過半数なら当選、全員同数なら全員同着、そうでなければ最下位を全員同時に除外して繰り返す。 最終当選候補の添字と各回で除外した候補を求める。

## API

`transferable_runoff(candidates,ballots)` は `winners` と `eliminated`。入力各票は全候補の順列。0 票なら全候補が同着、候補数 0 なら当選なし。

~~~cpp
#include "daily/algorithm/TransferableRunoffBallots.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> votes{ {0,1,2},{1,2,0},{0,2,1},{2,1,0} };
    auto p=transferable_runoff(3,votes); assert((p.winners==std::vector<std::size_t>{0}));
}
~~~

## 正当性と計算量

各票の現在の投票先を候補別バケットに保持する。最下位の集合全体を先に除外し、その後でバケットを移すため、同時脱落の票を誤って相互に移さない。各順位カーソルは同じ候補を二度読まない。

票数 $B$、候補数 $N$ に対し時間 $O(BN+B+N^2)$、入力を除き出力込み空間 $O(B+N)$。

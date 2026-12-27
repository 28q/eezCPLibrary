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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPenaltyScoreboard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestPenaltyScoreboard.hpp
  bundledCode: "#line 2 \"daily/algorithm/ContestPenaltyScoreboard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPenaltyScoreboard.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ContestSubmission{unsigned\
    \ team,problem;std::uint32_t time;char verdict;};\nstruct ContestStanding{unsigned\
    \ team;std::size_t solved=0;std::uint64_t penalty=0;};\ninline std::vector<ContestStanding>\
    \ contest_penalty_scoreboard(std::span<const ContestSubmission> log,std::uint32_t\
    \ penalty=20){\n    using U=std::uint64_t;std::map<unsigned,ContestStanding> teams;std::map<std::pair<unsigned,unsigned>,std::pair<bool,U>>\
    \ seen;\n    std::uint32_t previous=0;\n    for(auto [t,p,time,v]:log){if(time<previous)throw\
    \ std::invalid_argument(\"chronological submissions\");previous=time;\n      \
    \  auto &row=teams[t];row.team=t;auto& [done,bad]=seen[{t,p}];if(done)continue;\n\
    \        if(v=='I'){if(bad==std::numeric_limits<U>::max())throw std::overflow_error(\"\
    wrong attempts\");++bad;}\n        if(v=='C'){U room=std::numeric_limits<U>::max()-row.penalty;if(time>room||(penalty&&bad>(room-time)/penalty))throw\
    \ std::overflow_error(\"penalty\");\n            row.penalty+=time+bad*penalty;++row.solved;done=true;}}\n\
    \    std::vector<ContestStanding> out;for(auto const&[id,row]:teams)out.push_back(row);\n\
    \    std::sort(out.begin(),out.end(),[](auto a,auto b){if(a.solved!=b.solved)return\
    \ a.solved>b.solved;return std::tie(a.penalty,a.team)<std::tie(b.penalty,b.team);});return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestPenaltyScoreboard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContestPenaltyScoreboard.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ContestSubmission{unsigned\
    \ team,problem;std::uint32_t time;char verdict;};\nstruct ContestStanding{unsigned\
    \ team;std::size_t solved=0;std::uint64_t penalty=0;};\ninline std::vector<ContestStanding>\
    \ contest_penalty_scoreboard(std::span<const ContestSubmission> log,std::uint32_t\
    \ penalty=20){\n    using U=std::uint64_t;std::map<unsigned,ContestStanding> teams;std::map<std::pair<unsigned,unsigned>,std::pair<bool,U>>\
    \ seen;\n    std::uint32_t previous=0;\n    for(auto [t,p,time,v]:log){if(time<previous)throw\
    \ std::invalid_argument(\"chronological submissions\");previous=time;\n      \
    \  auto &row=teams[t];row.team=t;auto& [done,bad]=seen[{t,p}];if(done)continue;\n\
    \        if(v=='I'){if(bad==std::numeric_limits<U>::max())throw std::overflow_error(\"\
    wrong attempts\");++bad;}\n        if(v=='C'){U room=std::numeric_limits<U>::max()-row.penalty;if(time>room||(penalty&&bad>(room-time)/penalty))throw\
    \ std::overflow_error(\"penalty\");\n            row.penalty+=time+bad*penalty;++row.solved;done=true;}}\n\
    \    std::vector<ContestStanding> out;for(auto const&[id,row]:teams)out.push_back(row);\n\
    \    std::sort(out.begin(),out.end(),[](auto a,auto b){if(a.solved!=b.solved)return\
    \ a.solved>b.solved;return std::tie(a.penalty,a.team)<std::tie(b.penalty,b.team);});return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ContestPenaltyScoreboard.hpp
  requiredBy:
  - tests/multiset_expansion_14.cpp
  - tests/multiset_expansion_14_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContestPenaltyScoreboard.hpp
layout: document
title: "\u63D0\u51FA\u8A18\u9332\u304B\u3089\u521D\u6B63\u89E3\u307E\u3067\u306E\u8AA4\
  \u7B54\u6642\u9593\u3092\u542B\u3080\u5927\u4F1A\u9806\u4F4D\u8868\u3092\u4F5C\u308B"
---

記録は時刻順。各問題の最初の正解に限り、提出時刻とそれ以前の誤答回数に応じた時間を加える。その他の判定は得点に影響しない。 参加者を正解数降順、総時間昇順、番号昇順で返す。

## API

`contest_penalty_scoreboard(log,penalty=20)`。記録は `ContestSubmission{team,problem,time,verdict}`。Cは正解、Iは誤答、残りは無採点。時刻の逆行は例外、64ビット集計が範囲外なら例外。

~~~cpp
#include "daily/algorithm/ContestPenaltyScoreboard.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ContestSubmission>a{ {1,1,10,'I'},{2,1,12,'R'},{1,1,20,'C'} }; auto v=contest_penalty_scoreboard(a); assert(v[0].penalty==40 && v[1].solved==0);
}
~~~

## 正当性と計算量

各参加者・問題ごとに未正解時の誤答数を保持し、初正解時に一度だけ加算する。未正解問題は最終的に時間を一切加えない。無採点の提出しかない参加者も表に載せ、結果の三つのキーで整列する。

記録数 $S$、チーム数 $T$ に対し時間 $O(S\log(S+2)+T\log(T+2))$、空間 $O(S+T)$。

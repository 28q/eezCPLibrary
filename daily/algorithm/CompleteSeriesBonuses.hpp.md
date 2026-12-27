---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteSeriesBonuses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteSeriesBonuses.hpp
  bundledCode: "#line 2 \"daily/algorithm/CompleteSeriesBonuses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteSeriesBonuses.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BonusSeries{std::uint32_t count,points,bonus;};\n\
    struct BonusSeriesPlan{std::uint64_t problems;std::vector<std::uint32_t> solved;};\n\
    inline std::optional<BonusSeriesPlan> complete_series_bonuses(std::span<const\
    \ BonusSeries> tasks,std::uint64_t goal){\n    using U=std::uint64_t;using M=std::uint32_t;if(tasks.size()>22)throw\
    \ std::length_error(\"at most 22 series\");for(auto s:tasks)if(!s.count)throw\
    \ std::invalid_argument(\"nonempty series\");\n    M n=M(tasks.size()),end=M(1)<<n,bmask=0,partial=n;U\
    \ best=std::numeric_limits<U>::max();M bnum=0;auto add=[&](U x,U y){return x>=goal\
    \ || y>=goal-x?goal:x+y;};\n    for(M mask=0;mask<end;++mask){U base=0,count=0;M\
    \ top=n;for(M i=0;i<n;++i){auto s=tasks[i];if(mask>>i&1){base=add(add(base,U(s.count)*s.points),s.bonus);count+=s.count;}\n\
    \            else if(top==n || s.points>tasks[top].points || (s.points==tasks[top].points\
    \ && s.count>tasks[top].count))top=i;}\n        M take=0;if(base<goal){if(top==n||!tasks[top].points)continue;U\
    \ needed=(goal-base-1)/tasks[top].points+1;if(needed>=tasks[top].count)continue;take=M(needed);count+=take;}\n\
    \        if(count<best){best=count;bmask=mask;partial=top;bnum=take;}}\n    if(best==std::numeric_limits<U>::max())return\
    \ std::nullopt;\n    BonusSeriesPlan out{best,std::vector<M>(n)};for(M i=0;i<n;++i)if(bmask>>i&1)out.solved[i]=tasks[i].count;\n\
    \    if(partial<n)out.solved[partial]=bnum;\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteSeriesBonuses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteSeriesBonuses.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BonusSeries{std::uint32_t count,points,bonus;};\n\
    struct BonusSeriesPlan{std::uint64_t problems;std::vector<std::uint32_t> solved;};\n\
    inline std::optional<BonusSeriesPlan> complete_series_bonuses(std::span<const\
    \ BonusSeries> tasks,std::uint64_t goal){\n    using U=std::uint64_t;using M=std::uint32_t;if(tasks.size()>22)throw\
    \ std::length_error(\"at most 22 series\");for(auto s:tasks)if(!s.count)throw\
    \ std::invalid_argument(\"nonempty series\");\n    M n=M(tasks.size()),end=M(1)<<n,bmask=0,partial=n;U\
    \ best=std::numeric_limits<U>::max();M bnum=0;auto add=[&](U x,U y){return x>=goal\
    \ || y>=goal-x?goal:x+y;};\n    for(M mask=0;mask<end;++mask){U base=0,count=0;M\
    \ top=n;for(M i=0;i<n;++i){auto s=tasks[i];if(mask>>i&1){base=add(add(base,U(s.count)*s.points),s.bonus);count+=s.count;}\n\
    \            else if(top==n || s.points>tasks[top].points || (s.points==tasks[top].points\
    \ && s.count>tasks[top].count))top=i;}\n        M take=0;if(base<goal){if(top==n||!tasks[top].points)continue;U\
    \ needed=(goal-base-1)/tasks[top].points+1;if(needed>=tasks[top].count)continue;take=M(needed);count+=take;}\n\
    \        if(count<best){best=count;bmask=mask;partial=top;bnum=take;}}\n    if(best==std::numeric_limits<U>::max())return\
    \ std::nullopt;\n    BonusSeriesPlan out{best,std::vector<M>(n)};for(M i=0;i<n;++i)if(bmask>>i&1)out.solved[i]=tasks[i].count;\n\
    \    if(partial<n)out.solved[partial]=bnum;\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompleteSeriesBonuses.hpp
  requiredBy:
  - tests/multiset_expansion_10_samples.cpp
  - tests/multiset_expansion_10.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompleteSeriesBonuses.hpp
layout: document
title: "\u5404\u7D44\u3092\u5B8C\u7B54\u3057\u305F\u6642\u3060\u3051\u306E\u30DC\u30FC\
  \u30CA\u30B9\u3092\u542B\u3081\u3066\u76EE\u6A19\u70B9\u306B\u5C4A\u304F"
---

各組には同じ配点の問題が複数あり、組の全問題を解くと一度だけ追加点を得る。組をまたいで解いてよい。 目標に到達する最少問数と、組ごとの解答数を返す。

## API

`complete_series_bonuses(series,goal)`。組数22以下、各 `BonusSeries{count,points,bonus}` の count は正、各値は非負32ビット。不可は `nullopt`。

~~~cpp
#include "daily/algorithm/CompleteSeriesBonuses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<BonusSeries>a{ {2,2,10},{3,3,1} }; auto r=complete_series_bonuses(a,11); assert(r && r->problems==2 && r->solved[0]==2);
}
~~~

## 正当性と計算量

全問解く組を列挙する。未完答の中で単価最大の組に、他の未完答の組から解答を一つ移しても得点は減らない。繰り返せばある組が完答になり別の列挙対象に移るか、部分解答の組が高々一つになる。この形には必ず最適解がある。

組数 $G$ に対して時間 $O(G2^G)$、空間 $O(G)$。

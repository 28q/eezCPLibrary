---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedTeamWidths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedTeamWidths.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedTeamWidths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedTeamWidths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct WidthTeamPlan\
    \ { std::uint64_t cost; std::vector<std::vector<std::size_t>> teams; };\ninline\
    \ std::optional<WidthTeamPlan> minimum_bounded_team_widths(std::span<const std::uint32_t>\
    \ skill, std::size_t lo,std::size_t hi) {\n    if (!lo || lo>hi) throw std::invalid_argument(\"\
    team size bounds\");\n    const auto n=skill.size();\n    if(n>=std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many people\");\n    std::vector<std::size_t>\
    \ order(n),parent(n+1);\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return skill[i]<skill[j];});\n\
    \    const auto inf=std::numeric_limits<std::int64_t>::max();\n    std::vector<std::int64_t>\
    \ dp(n+1,inf); dp[0]=0;\n    std::deque<std::size_t> candidates;\n    auto key=[&](auto\
    \ i){return dp[i]-skill[order[i]];};\n    for(std::size_t j=1;j<=n;++j){\n   \
    \     if(j>=lo && dp[j-lo]!=inf){\n            const auto i=j-lo;\n          \
    \  while(!candidates.empty() && key(candidates.back())>=key(i)) candidates.pop_back();\n\
    \            candidates.push_back(i);\n        }\n        while(!candidates.empty()\
    \ && j-candidates.front()>hi) candidates.pop_front();\n        if(!candidates.empty()){\n\
    \            parent[j]=candidates.front();\n            dp[j]=key(parent[j])+skill[order[j-1]];\n\
    \        }\n    }\n    if(dp[n]==inf) return std::nullopt;\n    WidthTeamPlan\
    \ plan{static_cast<std::uint64_t>(dp[n]),{}};\n    for(std::size_t j=n;j;j=parent[j])\
    \ plan.teams.emplace_back(order.begin()+parent[j],order.begin()+j);\n    std::reverse(plan.teams.begin(),plan.teams.end());\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedTeamWidths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedTeamWidths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct WidthTeamPlan\
    \ { std::uint64_t cost; std::vector<std::vector<std::size_t>> teams; };\ninline\
    \ std::optional<WidthTeamPlan> minimum_bounded_team_widths(std::span<const std::uint32_t>\
    \ skill, std::size_t lo,std::size_t hi) {\n    if (!lo || lo>hi) throw std::invalid_argument(\"\
    team size bounds\");\n    const auto n=skill.size();\n    if(n>=std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many people\");\n    std::vector<std::size_t>\
    \ order(n),parent(n+1);\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return skill[i]<skill[j];});\n\
    \    const auto inf=std::numeric_limits<std::int64_t>::max();\n    std::vector<std::int64_t>\
    \ dp(n+1,inf); dp[0]=0;\n    std::deque<std::size_t> candidates;\n    auto key=[&](auto\
    \ i){return dp[i]-skill[order[i]];};\n    for(std::size_t j=1;j<=n;++j){\n   \
    \     if(j>=lo && dp[j-lo]!=inf){\n            const auto i=j-lo;\n          \
    \  while(!candidates.empty() && key(candidates.back())>=key(i)) candidates.pop_back();\n\
    \            candidates.push_back(i);\n        }\n        while(!candidates.empty()\
    \ && j-candidates.front()>hi) candidates.pop_front();\n        if(!candidates.empty()){\n\
    \            parent[j]=candidates.front();\n            dp[j]=key(parent[j])+skill[order[j-1]];\n\
    \        }\n    }\n    if(dp[n]==inf) return std::nullopt;\n    WidthTeamPlan\
    \ plan{static_cast<std::uint64_t>(dp[n]),{}};\n    for(std::size_t j=n;j;j=parent[j])\
    \ plan.teams.emplace_back(order.begin()+parent[j],order.begin()+j);\n    std::reverse(plan.teams.begin(),plan.teams.end());\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedTeamWidths.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedTeamWidths.hpp
layout: document
title: "\u30B5\u30A4\u30BA\u306B\u4E0A\u4E0B\u9650\u306E\u3042\u308B\u5206\u5272\u3067\
  \u5404\u7D44\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u306E\u7DCF\
  \u548C\u3092\u6700\u5C0F\u5316"
---

全要素をサイズが $L$ 以上 $U$ 以下の組に分ける。各組の費用は最大値と最小値の差。 最小総費用と要素の分割を求める。

## API

`minimum_bounded_team_widths(skill,lo,hi)` は `optional<WidthTeamPlan>`。各班を元配列の 0 始まりの添字で返す。空入力の最適値は 0、未達なら `nullopt`。$1\le L\le U$、人数は $2^{32}-1$ 未満、各技能は非負32ビット。

~~~cpp
#include "daily/algorithm/BoundedTeamWidths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,2,9,10,12};
    auto p=minimum_bounded_team_widths(a,2,3);
    assert(p && p->cost==4 && p->teams.size()==2);
}
~~~

## 正当性と計算量

技能順の各隣接ギャップの長さは、その両側にまたがる班の数だけ総費用に寄与する。どの班もまたがないギャップで切った各部分内で、元の各班人数を保ったまま連続区間に再分割すると、新しい寄与回数は元以下。従って連続班だけでよい。先頭 $j$ 人までの最小費用は、直前の班の開始 $i\in[j-U,j-L]$ に対して $dp_i-a_i$ を最小化すれば得られる。単調キューでこの区間最小と復元先を保持する。

人数 $N$ に対して整列込みで時間 $O(N\log N)$、追加空間 $O(N)$。

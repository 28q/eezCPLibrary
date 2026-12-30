---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_chain_and_anchored_plans.cpp
    title: tests/daily_chain_and_anchored_plans.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MultistageSwitchingPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MultistageSwitchingPlan.hpp
  bundledCode: "#line 2 \"daily/dp/MultistageSwitchingPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MultistageSwitchingPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MultistageSwitchingPlan\
    \ {\n    std::int64_t cost;\n    std::vector<std::size_t> states;\n};\n\ninline\
    \ std::optional<MultistageSwitchingPlan> multistage_switching_plan(\n    std::span<const\
    \ std::int64_t> positions,\n    const std::vector<std::vector<std::optional<std::int64_t>>>&\
    \ fees,\n    std::span<const std::uint64_t> rates) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    const auto k=positions.size(),t=fees.size();\n\
    \    if(rates.size()!=(t?t-1:0))throw std::invalid_argument(\"switching rate count\"\
    );\n    if(!std::is_sorted(positions.begin(),positions.end()))throw std::invalid_argument(\"\
    unsorted switching positions\");\n    for(const auto& row:fees)if(row.size()!=k)throw\
    \ std::invalid_argument(\"ragged switching fees\");\n    if(!t)return MultistageSwitchingPlan{0,{}};\n\
    \    if(!k)return std::nullopt;\n    const auto add=[](I a,I b){\n        if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))\n\
    \            throw std::overflow_error(\"switching total cost\");\n        return\
    \ a+b;\n    };\n    // Compute signed cost plus an unsigned move cost without\
    \ requiring\n    // the move cost itself to fit in a signed integer.\n    const\
    \ auto move=[&](I base,std::size_t i,std::size_t j,U rate)->I{\n        const\
    \ auto diff=U(positions[j])-U(positions[i]); // j >= i\n        constexpr auto\
    \ hi=std::numeric_limits<I>::max();\n        const U allowance=U(hi)-U(base);\n\
    \        if(diff&&rate>allowance/diff)throw std::overflow_error(\"switching move\
    \ cost\");\n        const U v=rate*diff;\n        if(v<=U(hi))return add(base,I(v));\n\
    \        // This can only fit if base is negative; remove its magnitude first.\n\
    \        return I(v-(U(0)-U(base)));\n    };\n    using Best=std::optional<std::pair<I,std::size_t>>;\n\
    \    std::vector<std::optional<I>> dp=fees.front();\n    std::vector<std::vector<std::size_t>>\
    \ pred(t,std::vector<std::size_t>(k));\n    std::vector<Best> left(k);\n    for(std::size_t\
    \ s=1;s<t;++s){\n        const auto rate=rates[s-1];\n        Best best;\n   \
    \     for(std::size_t i=0;i<k;++i){\n            if(best)best->first=move(best->first,i-1,i,rate);\n\
    \            if(dp[i]){\n                const auto now=std::pair{*dp[i],i};\n\
    \                if(!best||now<*best)best=now;\n            }\n            left[i]=best;\n\
    \        }\n        best=std::nullopt;\n        for(std::size_t i=k;i--;){\n \
    \           if(best)best->first=move(best->first,i,i+1,rate);\n            if(dp[i]){\n\
    \                const auto now=std::pair{*dp[i],i};\n                if(!best||now<*best)best=now;\n\
    \            }\n            const auto candidate=left[i]&&best?Best{std::min(*left[i],*best)}:left[i]?left[i]:best;\n\
    \            dp[i]=std::nullopt;\n            if(candidate&&fees[s][i]){\n   \
    \             dp[i]=add(candidate->first,*fees[s][i]);pred[s][i]=candidate->second;\n\
    \            }\n        }\n    }\n    Best best;\n    for(std::size_t i=0;i<k;++i)if(dp[i]){\n\
    \        const auto now=std::pair{*dp[i],i};\n        if(!best||now<*best)best=now;\n\
    \    }\n    if(!best)return std::nullopt;\n    MultistageSwitchingPlan res{best->first,std::vector<std::size_t>(t)};\n\
    \    for(auto i=best->second,s=t;s--;){res.states[s]=i;i=pred[s][i];}\n    return\
    \ res;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MultistageSwitchingPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MultistageSwitchingPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MultistageSwitchingPlan\
    \ {\n    std::int64_t cost;\n    std::vector<std::size_t> states;\n};\n\ninline\
    \ std::optional<MultistageSwitchingPlan> multistage_switching_plan(\n    std::span<const\
    \ std::int64_t> positions,\n    const std::vector<std::vector<std::optional<std::int64_t>>>&\
    \ fees,\n    std::span<const std::uint64_t> rates) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    const auto k=positions.size(),t=fees.size();\n\
    \    if(rates.size()!=(t?t-1:0))throw std::invalid_argument(\"switching rate count\"\
    );\n    if(!std::is_sorted(positions.begin(),positions.end()))throw std::invalid_argument(\"\
    unsorted switching positions\");\n    for(const auto& row:fees)if(row.size()!=k)throw\
    \ std::invalid_argument(\"ragged switching fees\");\n    if(!t)return MultistageSwitchingPlan{0,{}};\n\
    \    if(!k)return std::nullopt;\n    const auto add=[](I a,I b){\n        if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))\n\
    \            throw std::overflow_error(\"switching total cost\");\n        return\
    \ a+b;\n    };\n    // Compute signed cost plus an unsigned move cost without\
    \ requiring\n    // the move cost itself to fit in a signed integer.\n    const\
    \ auto move=[&](I base,std::size_t i,std::size_t j,U rate)->I{\n        const\
    \ auto diff=U(positions[j])-U(positions[i]); // j >= i\n        constexpr auto\
    \ hi=std::numeric_limits<I>::max();\n        const U allowance=U(hi)-U(base);\n\
    \        if(diff&&rate>allowance/diff)throw std::overflow_error(\"switching move\
    \ cost\");\n        const U v=rate*diff;\n        if(v<=U(hi))return add(base,I(v));\n\
    \        // This can only fit if base is negative; remove its magnitude first.\n\
    \        return I(v-(U(0)-U(base)));\n    };\n    using Best=std::optional<std::pair<I,std::size_t>>;\n\
    \    std::vector<std::optional<I>> dp=fees.front();\n    std::vector<std::vector<std::size_t>>\
    \ pred(t,std::vector<std::size_t>(k));\n    std::vector<Best> left(k);\n    for(std::size_t\
    \ s=1;s<t;++s){\n        const auto rate=rates[s-1];\n        Best best;\n   \
    \     for(std::size_t i=0;i<k;++i){\n            if(best)best->first=move(best->first,i-1,i,rate);\n\
    \            if(dp[i]){\n                const auto now=std::pair{*dp[i],i};\n\
    \                if(!best||now<*best)best=now;\n            }\n            left[i]=best;\n\
    \        }\n        best=std::nullopt;\n        for(std::size_t i=k;i--;){\n \
    \           if(best)best->first=move(best->first,i,i+1,rate);\n            if(dp[i]){\n\
    \                const auto now=std::pair{*dp[i],i};\n                if(!best||now<*best)best=now;\n\
    \            }\n            const auto candidate=left[i]&&best?Best{std::min(*left[i],*best)}:left[i]?left[i]:best;\n\
    \            dp[i]=std::nullopt;\n            if(candidate&&fees[s][i]){\n   \
    \             dp[i]=add(candidate->first,*fees[s][i]);pred[s][i]=candidate->second;\n\
    \            }\n        }\n    }\n    Best best;\n    for(std::size_t i=0;i<k;++i)if(dp[i]){\n\
    \        const auto now=std::pair{*dp[i],i};\n        if(!best||now<*best)best=now;\n\
    \    }\n    if(!best)return std::nullopt;\n    MultistageSwitchingPlan res{best->first,std::vector<std::size_t>(t)};\n\
    \    for(auto i=best->second,s=t;s--;){res.states[s]=i;i=pred[s][i];}\n    return\
    \ res;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/MultistageSwitchingPlan.hpp
  requiredBy:
  - tests/daily_chain_and_anchored_plans.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MultistageSwitchingPlan.hpp
layout: document
title: "\u5404\u6BB5\u968E\u306E\u72B6\u614B\u9078\u629E\u3068\u8DDD\u96E2\u6BD4\u4F8B\
  \u5207\u66FF\u8CBB\u7528\u306E\u6700\u5C0F\u5316 DP"
---

昇順の状態座標、各段階の状態費用、段階間の切替係数に対して、状態費用と座標差に比例する切替費用の総和を最小にする経路を求める。

## API

- `multistage_switching_plan(positions,fees,rates)`： `fees[t][s]` は段階 $t$ の状態 $s$ の費用。 `nullopt` は使用不能。`rates[t]` は段階 $t$ から $t+1$ への係数で、切替費用は $$rate_t\lvert x_i-x_j\rvert$$。
- `cost` が最小値、`states` が段階順の状態番号。実現不能なら `nullopt`、段階なしなら空の計画。

## 制約（適用条件）

- 座標は符号付き64ビットで昇順（同値可）。状態費用・DP中の費用は符号付き64ビットに収まること。係数は符号なし64ビット。
- 左右二方向の走査で各状態の最適な直前状態を求める。段階数 $T$、状態数 $S$ に対し、時間・復元込み空間 $O(TS)$。

検索例：場所を毎日選び移動距離と維持費の総和を最小化、linear absolute switching cost path DP.

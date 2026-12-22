---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dimer_svd_and_annealing.cpp
    title: tests/daily_dimer_svd_and_annealing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/SimulatedAnnealing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimulatedAnnealing.hpp
  bundledCode: "#line 2 \"daily/optimization/SimulatedAnnealing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SimulatedAnnealing.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n\nnamespace eez::daily {\n\nstruct\
    \ SimulatedAnnealingOptions {\n    std::size_t restarts=1,iterations=10000;\n\
    \    long double hot=1,cold=0.001L;\n    std::uint64_t seed=0x3af9d830591f37a3ULL;\n\
    \    bool maximize=true;\n};\n\ntemplate<class State>\nstruct SimulatedAnnealingResult\
    \ {\n    State best;\n    long double score;\n    std::size_t attempted,accepted;\n\
    };\n\n// propose(const State&, rng) returns optional<Move>. Apply only runs on\
    \ acceptance.\ntemplate<class Make,class Score,class Propose,class CandidateScore,class\
    \ Apply>\nauto simulated_annealing(Make make,Score score,Propose propose,CandidateScore\
    \ candidate_score,\n                         Apply apply,SimulatedAnnealingOptions\
    \ options={}) {\n    using R=long double;\n    using State=std::remove_cvref_t<std::invoke_result_t<Make&,std::size_t,std::mt19937_64&>>;\n\
    \    using Result=SimulatedAnnealingResult<State>;\n    if(!options.restarts ||\
    \ options.iterations>std::numeric_limits<std::size_t>::max()/options.restarts\
    \ ||\n       !std::isfinite(options.hot) || !std::isfinite(options.cold) ||\n\
    \       !(options.hot>=options.cold && options.cold>=0) || (options.hot>0 && options.cold==0))\n\
    \        throw std::invalid_argument(\"invalid annealing budget or temperatures\"\
    );\n    const bool greedy=options.hot==0;\n    const R log_hot=greedy?0:std::log(options.hot),log_cold=greedy?0:std::log(options.cold);\n\
    \    auto rng=std::mt19937_64(options.seed);\n    std::optional<Result> result;\n\
    \    std::size_t attempted=0,accepted=0;\n    const auto better=[&](R a,R b){\
    \ return options.maximize?a>b:a<b; };\n    for(std::size_t restart=0;restart<options.restarts;++restart)\
    \ {\n        auto state=make(restart,rng);\n        R current=score(static_cast<const\
    \ State&>(state));\n        if(!std::isfinite(current)) throw std::invalid_argument(\"\
    nonfinite annealing score\");\n        if(!result || better(current,result->score))\
    \ result=Result{state,current,0,0};\n        for(std::size_t i=0;i<options.iterations;++i)\
    \ {\n            ++attempted;\n            const auto move=propose(static_cast<const\
    \ State&>(state),rng);\n            if(!move) continue;\n            const R next=candidate_score(static_cast<const\
    \ State&>(state),*move,current);\n            if(!std::isfinite(next)) throw std::domain_error(\"\
    nonfinite annealing candidate score\");\n            bool accept=!better(current,next);\n\
    \            if(!accept && !greedy) {\n                const R f=options.iterations>1?R(i)/R(options.iterations-1):0;\n\
    \                const R t=std::clamp(std::exp(std::lerp(log_hot,log_cold,f)),options.cold,options.hot);\n\
    \                const R gain=options.maximize?next-current:current-next;\n  \
    \              const R u=R((rng()>>12)+1)/4503599627370497.0L;\n             \
    \   accept=std::log(u)*t<gain;\n            }\n            if(!accept) continue;\n\
    \            apply(state,*move);current=next;++accepted;\n            if(better(current,result->score))\
    \ result=Result{state,current,0,0};\n        }\n    }\n    result->attempted=attempted;result->accepted=accepted;\n\
    \    return std::move(*result);\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimulatedAnnealing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/SimulatedAnnealing.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n\nnamespace eez::daily {\n\nstruct\
    \ SimulatedAnnealingOptions {\n    std::size_t restarts=1,iterations=10000;\n\
    \    long double hot=1,cold=0.001L;\n    std::uint64_t seed=0x3af9d830591f37a3ULL;\n\
    \    bool maximize=true;\n};\n\ntemplate<class State>\nstruct SimulatedAnnealingResult\
    \ {\n    State best;\n    long double score;\n    std::size_t attempted,accepted;\n\
    };\n\n// propose(const State&, rng) returns optional<Move>. Apply only runs on\
    \ acceptance.\ntemplate<class Make,class Score,class Propose,class CandidateScore,class\
    \ Apply>\nauto simulated_annealing(Make make,Score score,Propose propose,CandidateScore\
    \ candidate_score,\n                         Apply apply,SimulatedAnnealingOptions\
    \ options={}) {\n    using R=long double;\n    using State=std::remove_cvref_t<std::invoke_result_t<Make&,std::size_t,std::mt19937_64&>>;\n\
    \    using Result=SimulatedAnnealingResult<State>;\n    if(!options.restarts ||\
    \ options.iterations>std::numeric_limits<std::size_t>::max()/options.restarts\
    \ ||\n       !std::isfinite(options.hot) || !std::isfinite(options.cold) ||\n\
    \       !(options.hot>=options.cold && options.cold>=0) || (options.hot>0 && options.cold==0))\n\
    \        throw std::invalid_argument(\"invalid annealing budget or temperatures\"\
    );\n    const bool greedy=options.hot==0;\n    const R log_hot=greedy?0:std::log(options.hot),log_cold=greedy?0:std::log(options.cold);\n\
    \    auto rng=std::mt19937_64(options.seed);\n    std::optional<Result> result;\n\
    \    std::size_t attempted=0,accepted=0;\n    const auto better=[&](R a,R b){\
    \ return options.maximize?a>b:a<b; };\n    for(std::size_t restart=0;restart<options.restarts;++restart)\
    \ {\n        auto state=make(restart,rng);\n        R current=score(static_cast<const\
    \ State&>(state));\n        if(!std::isfinite(current)) throw std::invalid_argument(\"\
    nonfinite annealing score\");\n        if(!result || better(current,result->score))\
    \ result=Result{state,current,0,0};\n        for(std::size_t i=0;i<options.iterations;++i)\
    \ {\n            ++attempted;\n            const auto move=propose(static_cast<const\
    \ State&>(state),rng);\n            if(!move) continue;\n            const R next=candidate_score(static_cast<const\
    \ State&>(state),*move,current);\n            if(!std::isfinite(next)) throw std::domain_error(\"\
    nonfinite annealing candidate score\");\n            bool accept=!better(current,next);\n\
    \            if(!accept && !greedy) {\n                const R f=options.iterations>1?R(i)/R(options.iterations-1):0;\n\
    \                const R t=std::clamp(std::exp(std::lerp(log_hot,log_cold,f)),options.cold,options.hot);\n\
    \                const R gain=options.maximize?next-current:current-next;\n  \
    \              const R u=R((rng()>>12)+1)/4503599627370497.0L;\n             \
    \   accept=std::log(u)*t<gain;\n            }\n            if(!accept) continue;\n\
    \            apply(state,*move);current=next;++accepted;\n            if(better(current,result->score))\
    \ result=Result{state,current,0,0};\n        }\n    }\n    result->attempted=attempted;result->accepted=accepted;\n\
    \    return std::move(*result);\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/SimulatedAnnealing.hpp
  requiredBy:
  - tests/daily_dimer_svd_and_annealing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/SimulatedAnnealing.hpp
layout: document
title: "\u53CD\u5FA9\u4E88\u7B97\u3068\u518D\u59CB\u52D5\u3092\u6307\u5B9A\u3059\u308B\
  \u713C\u304D\u306A\u307E\u3057"
---

## 問題

初期状態、評価、候補生成と適用方法が与えられる。固定の反復予算で探索し、訪れた中で最良の状態を返す。

## API

`simulated_annealing(make,score,propose,candidate_score,apply[,options])`

`make(restart,rng)` は初期状態、`score(state)` は初期評価、`propose(state,rng)` は `optional<Move>` を返す。
`candidate_score(state,move,current)` は差分ではなく候補の絶対評価。`apply(state,move)` は受理されたときだけ呼ぶ。実装は適用後の評価を取り直さないため、`candidate_score` は適用後の状態と一致させる。
最大化が既定。温度を両方 0 にすると、改悪を受理しない。同点の候補は受理するが、既にある最良解は置き換えない。温度は $0<\texttt{cold}\le\texttt{hot}$ か、両方 $0$。正の温度では対数温度を線形補間する。
$$R$$ は再始動回数、$$I$$ は各反復数。再始動数は1以上。反復数0なら初期状態同士だけを比べる。戻り値は `best,score,attempted,accepted`。
`attempted` は候補なしの反復も数える。初期評価が非有限なら `std::invalid_argument`、候補評価が非有限なら `std::domain_error`。
同じ環境・決定的なコールバック・シードなら再現可能。大域最適性は保証しない。

## 計算量

候補試行 $$O(RI)$$ 回と、候補作成・評価・適用・状態コピーの時間。追加領域は定数個の状態。

## 使用例

~~~cpp
#include "daily/optimization/SimulatedAnnealing.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    eez::daily::SimulatedAnnealingOptions o;
    o.hot=o.cold=0; o.iterations=3;
    const auto r=eez::daily::simulated_annealing(
        [](auto,auto&){return 0;},[](int x){return x;},
        [](int,auto&){return std::optional<int>(1);},
        [](int x,int d,long double){return x+d;},
        [](int& x,int d){x+=d;},o);
    assert(r.best==3 && r.accepted==3);
}
~~~

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_regular_subsequence.cpp
    title: tests/daily_weighted_regular_subsequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WeightedRegularSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedRegularSubsequence.hpp
  bundledCode: "#line 2 \"daily/string/WeightedRegularSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedRegularSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct WeightedRegularSubsequence {\n    std::int64_t\
    \ weight;\n    std::size_t final_state;\n    std::vector<std::size_t> positions;\n\
    };\n\n// next(q,i) returns the state after keeping i, or nullopt to forbid keeping\
    \ it.\ntemplate<class Next>\nstd::optional<WeightedRegularSubsequence> maximum_weight_regular_subsequence(\n\
    \    std::span<const std::int64_t> weights,std::size_t states,std::size_t start,\n\
    \    std::span<const std::size_t> accepting,Next&& next,bool reconstruct=true)\
    \ {\n    using I=std::int64_t;\n    using Z=std::size_t;\n    if (start>=states)\
    \ throw std::invalid_argument(\"regular subsequence start state\");\n    std::vector<unsigned\
    \ char> final(states,0);\n    for (auto q:accepting) {\n        if (q>=states)\
    \ throw std::invalid_argument(\"regular subsequence accepting state\");\n    \
    \    final[q]=1;\n    }\n    constexpr auto none=std::numeric_limits<Z>::max();\n\
    \    std::vector<Z> prev;\n    if (reconstruct) {\n        if (weights.size()>prev.max_size()/states)\n\
    \            throw std::length_error(\"regular subsequence traceback table too\
    \ large\");\n        prev.assign(weights.size()*states,none);\n    }\n    std::vector<std::optional<I>>\
    \ cur(states),after(states);\n    cur[start]=0;\n    for (Z i=0;i<weights.size();++i)\
    \ {\n        after=cur;\n        const I w=weights[i];\n        for (Z q=0;q<states;++q)\
    \ if (cur[q]) {\n            const std::optional<Z> target=next(q,i);\n      \
    \      if (!target) continue;\n            const auto r=*target;\n           \
    \ if (r>=states) throw std::out_of_range(\"regular subsequence transition state\"\
    );\n            const I a=*cur[q];\n            if ((w>0 && a>std::numeric_limits<I>::max()-w)\n\
    \                || (w<0 && a<std::numeric_limits<I>::min()-w))\n            \
    \    throw std::overflow_error(\"regular subsequence weight overflows int64\"\
    );\n            const I score=a+w;\n            if (!after[r] || *after[r]<score)\
    \ {\n                after[r]=score;\n                if (reconstruct) prev[i*states+r]=q;\n\
    \            }\n        }\n        cur.swap(after);\n    }\n    Z best=none;\n\
    \    for (Z q=0;q<states;++q)\n        if (final[q] && cur[q] && (best==none ||\
    \ *cur[q]>*cur[best])) best=q;\n    if (best==none) return std::nullopt;\n   \
    \ WeightedRegularSubsequence result{*cur[best],best,{}};\n    if (reconstruct)\n\
    \        for (Z i=weights.size(),q=best;i;) {\n            --i;\n            if\
    \ (auto p=prev[i*states+q];p!=none) {\n                result.positions.push_back(i);\n\
    \                q=p;\n            }\n        }\n    std::reverse(result.positions.begin(),result.positions.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedRegularSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WeightedRegularSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct WeightedRegularSubsequence {\n    std::int64_t\
    \ weight;\n    std::size_t final_state;\n    std::vector<std::size_t> positions;\n\
    };\n\n// next(q,i) returns the state after keeping i, or nullopt to forbid keeping\
    \ it.\ntemplate<class Next>\nstd::optional<WeightedRegularSubsequence> maximum_weight_regular_subsequence(\n\
    \    std::span<const std::int64_t> weights,std::size_t states,std::size_t start,\n\
    \    std::span<const std::size_t> accepting,Next&& next,bool reconstruct=true)\
    \ {\n    using I=std::int64_t;\n    using Z=std::size_t;\n    if (start>=states)\
    \ throw std::invalid_argument(\"regular subsequence start state\");\n    std::vector<unsigned\
    \ char> final(states,0);\n    for (auto q:accepting) {\n        if (q>=states)\
    \ throw std::invalid_argument(\"regular subsequence accepting state\");\n    \
    \    final[q]=1;\n    }\n    constexpr auto none=std::numeric_limits<Z>::max();\n\
    \    std::vector<Z> prev;\n    if (reconstruct) {\n        if (weights.size()>prev.max_size()/states)\n\
    \            throw std::length_error(\"regular subsequence traceback table too\
    \ large\");\n        prev.assign(weights.size()*states,none);\n    }\n    std::vector<std::optional<I>>\
    \ cur(states),after(states);\n    cur[start]=0;\n    for (Z i=0;i<weights.size();++i)\
    \ {\n        after=cur;\n        const I w=weights[i];\n        for (Z q=0;q<states;++q)\
    \ if (cur[q]) {\n            const std::optional<Z> target=next(q,i);\n      \
    \      if (!target) continue;\n            const auto r=*target;\n           \
    \ if (r>=states) throw std::out_of_range(\"regular subsequence transition state\"\
    );\n            const I a=*cur[q];\n            if ((w>0 && a>std::numeric_limits<I>::max()-w)\n\
    \                || (w<0 && a<std::numeric_limits<I>::min()-w))\n            \
    \    throw std::overflow_error(\"regular subsequence weight overflows int64\"\
    );\n            const I score=a+w;\n            if (!after[r] || *after[r]<score)\
    \ {\n                after[r]=score;\n                if (reconstruct) prev[i*states+r]=q;\n\
    \            }\n        }\n        cur.swap(after);\n    }\n    Z best=none;\n\
    \    for (Z q=0;q<states;++q)\n        if (final[q] && cur[q] && (best==none ||\
    \ *cur[q]>*cur[best])) best=q;\n    if (best==none) return std::nullopt;\n   \
    \ WeightedRegularSubsequence result{*cur[best],best,{}};\n    if (reconstruct)\n\
    \        for (Z i=weights.size(),q=best;i;) {\n            --i;\n            if\
    \ (auto p=prev[i*states+q];p!=none) {\n                result.positions.push_back(i);\n\
    \                q=p;\n            }\n        }\n    std::reverse(result.positions.begin(),result.positions.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WeightedRegularSubsequence.hpp
  requiredBy:
  - tests/daily_weighted_regular_subsequence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WeightedRegularSubsequence.hpp
layout: document
title: "\u30AA\u30FC\u30C8\u30DE\u30C8\u30F3\u306B\u53D7\u7406\u3055\u308C\u308B\u6700\
  \u5927\u91CD\u307F\u90E8\u5206\u5217"
---

## 問題

各位置に符号付き重みを持つ列と決定性オートマトンに対して、受理される部分列のうち、採用した位置の重みの合計が最大のものを求める。

## API

- `maximum_weight_regular_subsequence(weights, states, start, accepting, next, reconstruct=true)`。状態は0始まり。重みは `span<const int64_t>`、`accepting` は受理状態の列。開始・受理状態が範囲外なら `std::invalid_argument`。
- `next(q,i)` は位置 $i$ を採用する場合の遷移先の番号（採用できなければ `nullopt`）。範囲外の遷移先を返すと `std::out_of_range`。到達不能な状態の遷移は呼ばない。入力の値はコールバック内で参照する。位置を飛ばすと状態は変わらない。
- 結果は `weight,final_state,positions`。開始状態が受理状態なら空の部分列も候補。受理される部分列がなければ `nullopt`。
- `positions` は0始まり昇順。同じ最大重みの受理状態が複数なら状態番号の最小のものを返す。
  `reconstruct=false` では位置列は空。比較中の候補の和が符号付き64ビットの範囲を超えると `std::overflow_error`。

~~~cpp
#include "daily/string/WeightedRegularSubsequence.hpp"
#include <cassert>
int main() {
    const std::int64_t w[] = {2, -1, 7};
    const std::size_t accept[] = {1};
    // Accept exactly one element.
    const auto r=eez::daily::maximum_weight_regular_subsequence(w,2,0,accept,
        [](std::size_t q,std::size_t)->std::optional<std::size_t> {
            if (q==0) return 1;
            return std::nullopt;
        });
    assert(r && r->weight==7 && r->positions[0]==2);
}
~~~

## 計算量

列長 $N$、状態数 $S$、受理状態列の長さ $A$、遷移の評価を定数時間とする。
非空列の時間 $O(NS+A)$。領域は復元なしなら $O(S)$、復元ありなら $O(NS)$。空列では時間 $O(S+A)$、領域 $O(S)$。

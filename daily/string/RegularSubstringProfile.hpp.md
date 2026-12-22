---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_regular_substring_profile.cpp
    title: tests/daily_regular_substring_profile.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_regular_substring_index.cpp
    title: tests/fast_dynamic_regular_substring_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RegularSubstringProfile.hpp
  bundledCode: "#line 2 \"daily/string/RegularSubstringProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RegularSubstringProfile {\n    std::uint64_t\
    \ total = 0;\n    std::vector<std::uint64_t> ending_at, by_final_state;\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest, longest;\n};\n\ntemplate<class Seq, class Step, class Accept>\nRegularSubstringProfile\n\
    regular_substring_profile(const Seq& text, std::size_t states, std::size_t initial,\n\
    \                          Step step, Accept accept, std::uint64_t mod) {\n  \
    \  using Id = std::size_t;\n    using U = std::uint64_t;\n    if (initial >= states\
    \ || mod == 0) throw std::invalid_argument(\"invalid regular substring profile\
    \ DFA or modulus\");\n    constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Group { U count = 0; Id first = absent, last = 0; };\n    std::vector<Group>\
    \ current(states), next(states);\n    std::vector<bool> accepting(states);\n \
    \   for (Id q=0;q<states;++q) accepting[q]=accept(q);\n    RegularSubstringProfile\
    \ out;\n    const Id n = text.size();\n    out.ending_at.resize(n);\n    out.by_final_state.resize(states);\n\
    \    const auto add=[&](U a,U b) { return a>=mod-b ? a-(mod-b) : a+b; };\n   \
    \ const auto update=[](auto& result, Id l, Id r, bool longest) {\n        if (result)\
    \ {\n            const Id old=result->second-result->first, len=r-l;\n       \
    \     if (len==old ? l>=result->first : (longest ? len<old : len>old)) return;\n\
    \        }\n        result.emplace(l,r);\n    };\n\n    for (Id i=0;i<n;++i) {\n\
    \        auto& start=current[initial];\n        start.count=add(start.count,U(1)%mod);\n\
    \        if (start.first==absent) start.first=i;\n        start.last=i;\n    \
    \    std::fill(next.begin(),next.end(),Group{});\n        for (Id q=0;q<states;++q)\
    \ {\n            const auto& from=current[q];\n            if (from.first==absent)\
    \ continue;\n            const std::optional<Id> v=step(q,text[i]);\n        \
    \    if (!v) continue;\n            if (*v>=states) throw std::out_of_range(\"\
    regular substring DFA transition\");\n            auto& to=next[*v];\n       \
    \     to.count=add(to.count,from.count);\n            to.first=std::min(to.first,from.first);\n\
    \            to.last=std::max(to.last,from.last);\n        }\n        for (Id\
    \ q=0;q<states;++q) {\n            const auto& v=next[q];\n            if (v.first==absent)\
    \ continue;\n            out.by_final_state[q]=add(out.by_final_state[q],v.count);\n\
    \            if (accepting[q]) {\n                out.ending_at[i]=add(out.ending_at[i],v.count);\n\
    \                update(out.longest,v.first,i+1,true);\n                update(out.shortest,v.last,i+1,false);\n\
    \            }\n        }\n        out.total=add(out.total,out.ending_at[i]);\n\
    \        current.swap(next);\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RegularSubstringProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RegularSubstringProfile {\n    std::uint64_t\
    \ total = 0;\n    std::vector<std::uint64_t> ending_at, by_final_state;\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest, longest;\n};\n\ntemplate<class Seq, class Step, class Accept>\nRegularSubstringProfile\n\
    regular_substring_profile(const Seq& text, std::size_t states, std::size_t initial,\n\
    \                          Step step, Accept accept, std::uint64_t mod) {\n  \
    \  using Id = std::size_t;\n    using U = std::uint64_t;\n    if (initial >= states\
    \ || mod == 0) throw std::invalid_argument(\"invalid regular substring profile\
    \ DFA or modulus\");\n    constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Group { U count = 0; Id first = absent, last = 0; };\n    std::vector<Group>\
    \ current(states), next(states);\n    std::vector<bool> accepting(states);\n \
    \   for (Id q=0;q<states;++q) accepting[q]=accept(q);\n    RegularSubstringProfile\
    \ out;\n    const Id n = text.size();\n    out.ending_at.resize(n);\n    out.by_final_state.resize(states);\n\
    \    const auto add=[&](U a,U b) { return a>=mod-b ? a-(mod-b) : a+b; };\n   \
    \ const auto update=[](auto& result, Id l, Id r, bool longest) {\n        if (result)\
    \ {\n            const Id old=result->second-result->first, len=r-l;\n       \
    \     if (len==old ? l>=result->first : (longest ? len<old : len>old)) return;\n\
    \        }\n        result.emplace(l,r);\n    };\n\n    for (Id i=0;i<n;++i) {\n\
    \        auto& start=current[initial];\n        start.count=add(start.count,U(1)%mod);\n\
    \        if (start.first==absent) start.first=i;\n        start.last=i;\n    \
    \    std::fill(next.begin(),next.end(),Group{});\n        for (Id q=0;q<states;++q)\
    \ {\n            const auto& from=current[q];\n            if (from.first==absent)\
    \ continue;\n            const std::optional<Id> v=step(q,text[i]);\n        \
    \    if (!v) continue;\n            if (*v>=states) throw std::out_of_range(\"\
    regular substring DFA transition\");\n            auto& to=next[*v];\n       \
    \     to.count=add(to.count,from.count);\n            to.first=std::min(to.first,from.first);\n\
    \            to.last=std::max(to.last,from.last);\n        }\n        for (Id\
    \ q=0;q<states;++q) {\n            const auto& v=next[q];\n            if (v.first==absent)\
    \ continue;\n            out.by_final_state[q]=add(out.by_final_state[q],v.count);\n\
    \            if (accepting[q]) {\n                out.ending_at[i]=add(out.ending_at[i],v.count);\n\
    \                update(out.longest,v.first,i+1,true);\n                update(out.shortest,v.last,i+1,false);\n\
    \            }\n        }\n        out.total=add(out.total,out.ending_at[i]);\n\
    \        current.swap(next);\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/RegularSubstringProfile.hpp
  requiredBy:
  - tests/daily_regular_substring_profile.cpp
  - tests/fast_dynamic_regular_substring_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RegularSubstringProfile.hpp
layout: document
title: "DFA\u304C\u53D7\u7406\u3059\u308B\u9023\u7D9A\u90E8\u5206\u5217\u306E\u500B\
  \u6570\u3068\u6700\u77ED\u30FB\u6700\u9577\u533A\u9593"
---

## 問題

列 $S$ と決定性有限オートマトンに対して、受理される空でない連続部分列を数える。
同じ値列でも位置が異なれば別の区間として数え、最短・最長の区間も求める。

## API

- `eez::daily::regular_substring_profile(text,states,initial,step,accept,mod)`：状態番号は $[0,states)$。入力列は `size()` と添字アクセスを備える。`step(state,symbol)` は次状態の番号、または `optional<size_t>` を返す。`nullopt` で打ち切った区間は、それ以降の右端まで延ばしても集計されない。受理状態は `accept(state)` で指定する。
- 返値の `total` は受理区間の総数、`ending_at[i]` は最後の位置が $i$ の受理区間数。`by_final_state[q]` は受理・不受理を問わず状態 $q$ で終わる区間数。個数は `uint64_t` の非零の法 `mod` で集計する。
- `shortest` と `longest` は半開区間。長さが同じなら左端が最小のものを選ぶ。存在しなければ `nullopt`。個数が法で0でも区間は返る。
- 空入力では個数と `by_final_state` の各要素が0、極値区間は両方 `nullopt`。
- 状態数0、初期状態または法が不正なら `invalid_argument`。到達した状態から範囲外へ遷移すると `out_of_range`。

~~~cpp
#include "daily/string/RegularSubstringProfile.hpp"
#include <cassert>
#include <string_view>
int main() {
    const auto p = eez::daily::regular_substring_profile(
        std::string_view("aba"), 2, 0,
        [](std::size_t, char c) -> std::size_t { return c == 'a'; },
        [](std::size_t q) { return q == 1; }, 1000);
    assert(p.total == 4 && p.ending_at[2] == 3);
    assert(p.longest && p.longest->first == 0 && p.longest->second == 3);
}
~~~

## 計算量

右端を1つずつ進め、各状態にたどり着く区間数と左端の最小・最大を集約する。

列長 $N$、状態数 $Q$ に対して非空列の時間 $O(NQ)$（空列では各状態の出力を用意するため $O(Q)$）。出力以外の領域は $O(Q)$。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u5168\u30DA\u30A2\u7D76\
      \u5BFE\u5DEE\u30FB\u4E2D\u592E\u5024"
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeFrequencyProfile.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u51FA\u73FE\u983B\u5EA6\
      \u5206\u5E03"
  - icon: ':warning:'
    path: daily/algorithm/OfflineRangeModeByValue.hpp
    title: "\u70B9\u5909\u66F4\u5C65\u6B74\u3068\u5024\u57DF\u3092\u6307\u5B9A\u3059\
      \u308B\u533A\u9593\u6700\u983B\u5024"
  - icon: ':warning:'
    path: tests/daily_offline_range_absolute_differences.cpp
    title: tests/daily_offline_range_absolute_differences.cpp
  - icon: ':warning:'
    path: tests/daily_offline_range_frequency_profile.cpp
    title: tests/daily_offline_range_frequency_profile.cpp
  - icon: ':warning:'
    path: tests/daily_offline_range_mode_by_value.cpp
    title: tests/daily_offline_range_mode_by_value.cpp
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MoWithUpdates.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoWithUpdates.hpp
  bundledCode: "#line 2 \"daily/algorithm/MoWithUpdates.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoWithUpdates.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct TimedRange {\n    int l,r;\n    std::size_t\
    \ time; // use the first 'time' assignments\n};\ntemplate<class T>\nstruct MoPointAssignment\
    \ { int index; T value; };\n\n// State initially represents the empty range. Adds/removes\
    \ get actions in\n// their boundary order; replace is called only for an active\
    \ index.\ntemplate<class T,class State>\nvoid run_mo_with_updates(std::span<const\
    \ T> initial,std::span<const MoPointAssignment<T>> changes,\n                \
    \         std::span<const TimedRange> queries,State& state,int block_size=0) {\n\
    \    if (!std::in_range<int>(initial.size())) throw std::length_error(\"Mo array\
    \ length\");\n    const int n=static_cast<int>(initial.size());\n    if (block_size<0)\
    \ throw std::invalid_argument(\"Mo block size\");\n    if (!block_size) block_size=std::max(1,static_cast<int>(std::pow(n,2.0/3)));\n\
    \    for (const auto& [i,value]:changes) {\n        if (i<0 || i>=n) throw std::out_of_range(\"\
    Mo update index\");\n    }\n    for (auto [l,r,t]:queries)\n        if (l<0 ||\
    \ l>r || r>n || t>changes.size()) throw std::out_of_range(\"Mo query\");\n   \
    \ if (queries.empty()) return;\n    std::vector<T> current(initial.begin(),initial.end()),\
    \ old;\n    old.reserve(changes.size());\n    for (const auto& [i,value]:changes)\
    \ {\n        old.push_back(current[i]);\n        current[i]=value;\n    }\n  \
    \  std::copy(initial.begin(),initial.end(),current.begin());\n    std::vector<std::size_t>\
    \ order(queries.size());\n    std::iota(order.begin(),order.end(),std::size_t{});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j) {\n        const auto\
    \ [l,r,t]=queries[i];\n        const auto [a,b,s]=queries[j];\n        const int\
    \ x=l/block_size,y=r/block_size,u=a/block_size,v=b/block_size;\n        if (x!=u)\
    \ return x<u;\n        if (y!=v) return x%2?y>v:y<v;\n        return (x%2)!=(y%2)?t>s:t<s;\n\
    \    });\n    int l=0,r=0;\n    std::size_t t=0;\n    auto change=[&](std::size_t\
    \ i,bool forward) {\n        const auto& u=changes[i];\n        const T from=current[u.index],to=forward?u.value:old[i];\n\
    \        if (l<=u.index && u.index<r) state.replace(u.index,from,to);\n      \
    \  current[u.index]=to;\n    };\n    for (auto i:order) {\n        const auto\
    \ [a,b,s]=queries[i];\n        while (t<s) change(t++,true);\n        while (t>s)\
    \ change(--t,false);\n        while (a<l) { --l; state.add_left(l,T(current[l]));\
    \ }\n        while (r<b) { state.add_right(r,T(current[r])); ++r; }\n        while\
    \ (l<a) { state.remove_left(l,T(current[l])); ++l; }\n        while (b<r) { --r;\
    \ state.remove_right(r,T(current[r])); }\n        state.answer(i);\n    }\n  \
    \  while (l<r) { --r; state.remove_right(r,T(current[r])); }\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoWithUpdates.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MoWithUpdates.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct TimedRange {\n    int l,r;\n    std::size_t\
    \ time; // use the first 'time' assignments\n};\ntemplate<class T>\nstruct MoPointAssignment\
    \ { int index; T value; };\n\n// State initially represents the empty range. Adds/removes\
    \ get actions in\n// their boundary order; replace is called only for an active\
    \ index.\ntemplate<class T,class State>\nvoid run_mo_with_updates(std::span<const\
    \ T> initial,std::span<const MoPointAssignment<T>> changes,\n                \
    \         std::span<const TimedRange> queries,State& state,int block_size=0) {\n\
    \    if (!std::in_range<int>(initial.size())) throw std::length_error(\"Mo array\
    \ length\");\n    const int n=static_cast<int>(initial.size());\n    if (block_size<0)\
    \ throw std::invalid_argument(\"Mo block size\");\n    if (!block_size) block_size=std::max(1,static_cast<int>(std::pow(n,2.0/3)));\n\
    \    for (const auto& [i,value]:changes) {\n        if (i<0 || i>=n) throw std::out_of_range(\"\
    Mo update index\");\n    }\n    for (auto [l,r,t]:queries)\n        if (l<0 ||\
    \ l>r || r>n || t>changes.size()) throw std::out_of_range(\"Mo query\");\n   \
    \ if (queries.empty()) return;\n    std::vector<T> current(initial.begin(),initial.end()),\
    \ old;\n    old.reserve(changes.size());\n    for (const auto& [i,value]:changes)\
    \ {\n        old.push_back(current[i]);\n        current[i]=value;\n    }\n  \
    \  std::copy(initial.begin(),initial.end(),current.begin());\n    std::vector<std::size_t>\
    \ order(queries.size());\n    std::iota(order.begin(),order.end(),std::size_t{});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j) {\n        const auto\
    \ [l,r,t]=queries[i];\n        const auto [a,b,s]=queries[j];\n        const int\
    \ x=l/block_size,y=r/block_size,u=a/block_size,v=b/block_size;\n        if (x!=u)\
    \ return x<u;\n        if (y!=v) return x%2?y>v:y<v;\n        return (x%2)!=(y%2)?t>s:t<s;\n\
    \    });\n    int l=0,r=0;\n    std::size_t t=0;\n    auto change=[&](std::size_t\
    \ i,bool forward) {\n        const auto& u=changes[i];\n        const T from=current[u.index],to=forward?u.value:old[i];\n\
    \        if (l<=u.index && u.index<r) state.replace(u.index,from,to);\n      \
    \  current[u.index]=to;\n    };\n    for (auto i:order) {\n        const auto\
    \ [a,b,s]=queries[i];\n        while (t<s) change(t++,true);\n        while (t>s)\
    \ change(--t,false);\n        while (a<l) { --l; state.add_left(l,T(current[l]));\
    \ }\n        while (r<b) { state.add_right(r,T(current[r])); ++r; }\n        while\
    \ (l<a) { state.remove_left(l,T(current[l])); ++l; }\n        while (b<r) { --r;\
    \ state.remove_right(r,T(current[r])); }\n        state.answer(i);\n    }\n  \
    \  while (l<r) { --r; state.remove_right(r,T(current[r])); }\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MoWithUpdates.hpp
  requiredBy:
  - daily/algorithm/OfflineRangeModeByValue.hpp
  - daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
  - daily/algorithm/OfflineRangeFrequencyProfile.hpp
  - tests/daily_offline_range_mode_by_value.cpp
  - tests/daily_offline_range_frequency_profile.cpp
  - tests/daily_offline_range_absolute_differences.cpp
  - tests/daily_temporal_and_subarray_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MoWithUpdates.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u7167\u4F1A\u3092\u51E6\u7406\
  \u3059\u308B Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0"
---

初期配列、点代入の列、区間照会 $(l,r,t)$ が与えられる。
各照会に対し、先頭 $t$ 回の点代入を適用した後の区間 $[l,r)$ を集計する。

## API

- `MoPointAssignment<T>{index,value}`：位置に値を代入する操作。
- `TimedRange{l,r,time}`：$0$ 始まりの半開区間と、適用する代入の個数。0 は初期配列、点代入の総数を指定すれば全代入後。
- `run_mo_with_updates<T>(initial,changes,queries,state,block_size=0)`：照会を並べ替えて処理する。block_size=0 は自動指定で、ブロック長は $\max(1,\lfloor N^{2/3}\rfloor)$ に近い値。

最初に `state` は空区間を表す。
`add_left(i,x)`、`add_right(i,x)`、`remove_left(i,x)`、`remove_right(i,x)` が受け取るのは、現在時刻の値。
時刻移動時に位置 $i$ が区間内にあれば `replace(i,old_value,new_value)` が呼ばれる。巻き戻し時も第 2 引数が現在時刻の値、第 3 引数が戻した後の値。区間外の位置の時刻変更では `replace` を呼ばない。区間内であれば代入前後の値が等しくても呼ぶ。
各照会の状態で `answer(index)` が呼ばれる。index は照会の入力順の添字で、呼び出し順は異なる。結果はこの添字を使って保存する。
処理終了時は、最後に処理した時刻の値を使って右端から要素を取り除き、空区間にする。時刻を初期状態に戻すためのコールバックはない。

区間内の頻度・異なる値の個数・頻度の二乗和など、端の増減と内部の一点変更を処理できる統計に使える。
値はコピー構築・コピー代入できること。配列長・空でない区間の端点と代入先は int の範囲内。
全照会の境界・時刻と全変更の位置をコールバックの前に検査する。無効な変更位置・照会なら `std::out_of_range`、負のブロック長は `std::invalid_argument`、長すぎる配列は `std::length_error`。照会がなくても入力検査を行うが、配列のコピーやコールバックは実行しない。
点代入がなく端の増減だけでよい場合は `MoOrder` で足りる。

## 計算量

$N$ 要素、$Q$ 照会、$U$ 更新では、並べ替えと準備が $O(N+U+Q\log Q)$、領域が $O(N+U+Q)$。整列する照会が $1$ 件以下なら整列は定数時間。
ブロック長を $B$、区間端が属するブロック数を $L=\lfloor N/B\rfloor+1$ とすると、
区間端は $O(QB+NL)$ 回、時刻は $O(U\min(Q,L^2))$ 回動く。
$U,Q=\Theta(N)$、既定のブロック長では $O(N^{5/3})$ 回の状態操作。
状態と値の操作に要する費用は別に求める。

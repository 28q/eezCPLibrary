---
title: DFAが受理する連続部分列の個数と最短・最長区間
documentation_of: ../../daily/string/RegularSubstringProfile.hpp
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

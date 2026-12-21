---
title: オートマトンに受理される最大重み部分列
documentation_of: ../../daily/string/WeightedRegularSubsequence.hpp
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

---
title: オートマトンに受理される最大重み部分列
documentation_of: ../../daily/string/WeightedRegularSubsequence.hpp
---

## 問題

各位置に符号付き重みを持つ列と決定性オートマトンに対して、受理される部分列のうち、採用した位置の重みの合計が最大のものを求める。

## API

- `maximum_weight_regular_subsequence(weights, states, start, accepting, next, reconstruct=true)`。状態は0始まり。 `accepting` は受理状態の列。
- `next(q,i)` は位置 $i$ を採用する場合の遷移先（採用できなければ `nullopt`）。入力の値はコールバック内で参照する。位置を飛ばすと状態は変わらない。
- 結果は `weight,final_state,positions`。開始状態が受理状態なら空の部分列も候補。受理される部分列がなければ `nullopt`。
- `reconstruct=false` では位置列を復元しない。比較した候補の和が符号付き64ビットの範囲を超えると例外。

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
時間 $O((N+1)S+A)$。領域は復元なしなら $O(S)$、復元ありなら $O((N+1)S)$。

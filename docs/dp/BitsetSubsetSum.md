---
title: ビット集合を使った部分和
documentation_of: ../../daily/dp/BitsetSubsetSum.hpp
---

非負整数の品物が追加されるとき、各品物を高々1回使って、指定した合計を作れるか求める。
合計の上限 $S$ を指定し、必要なら選んだ品物も復元する。

## API

- `BitsetSubsetSum(S,keep_witness=false)`：追跡する合計を $[0,S]$ に制限する。構築時の上限は `limit()` で確認できる。上限・品物の重さ・照会の和の型は `std::size_t`。
  初期状態では空集合で $0$ のみを作れる。
- `add(weight)`：品物を1つ追加し、0始まりの番号を返す。
  $weight=0$ や $weight>S$ の場合も番号は進む。
- `possible(sum)`：到達可否。$sum>S$ は偽。
- `witness(sum)`：到達できれば品物番号の昇順列、できなければ `std::nullopt`。
  $sum=0$ では空列。復元を有効にしなかった場合は $sum=0$ でも `std::logic_error`。復元は一例で、最小品物数などを保証しない。後から復元を有効にはできない。

## 計算量

ビット表を $B=1+\lfloor S/64\rfloor$ ワードとする。追加1回あたり高々 $O(B)$ 回のワード演算（重さ0または上限超えは定数時間）。可否照会は $O(1)$。
復元を有効にすると、新しく到達した合計ごとに $O(1)$ を追加で使う（全追加を通じて合計 $O(S)$）。
復元の補助表は $S+1$ 要素。復元時間は出力する品物数に比例し、空結果は定数時間。

~~~cpp
#include <cassert>
#include "daily/dp/BitsetSubsetSum.hpp"
int main() {
    eez::daily::BitsetSubsetSum dp(100, true);
    dp.add(60);
    dp.add(15);
    dp.add(44);
    assert(dp.possible(75) && !dp.possible(90));
    assert((*dp.witness(75) == std::vector<std::size_t>{0,1}));
}
~~~

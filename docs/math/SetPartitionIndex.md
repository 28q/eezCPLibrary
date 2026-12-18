---
title: 集合分割の辞書順索引
documentation_of: ../../daily/math/SetPartitionIndex.hpp
---

## 問題

相異なる \(N\) 個の要素の集合分割を、要素順に付けたブロック番号列で表す。
各ブロックには初登場順に \(0,1,\ldots\) の番号を付ける。
この番号列の辞書順で、分割の順位または指定順位の分割を求める。

ブロック数を \(K\) に固定してもよい。例えば \(N=3,K=2\) なら、
順に \((0,0,1),(0,1,0),(0,1,1)\) の3通りとなる。

## API

- `SetPartitionIndex(N,K=std::nullopt)`: \(K\) を指定した場合だけ、
  ちょうどその数のブロックを使う分割に絞る。\(K>N\) は例外。
- `count()`: 総数、または総数が \(2^{64}-1\) を超えるとき `std::nullopt`。
- `rank(word)`: 0 始まりの順位。順位が \(2^{64}-1\) を超えるとき
  `std::nullopt`。番号の振り方・長さ・指定されたブロック数が不正なら
  `std::invalid_argument`。
- `select(rank)`: 指定順位の番号列、または範囲外なら `std::nullopt`。
  総数が整数型の範囲外でも \(2^{64}-1\) 以下の順位は指定できる。
- 残り個数と既出ブロック数ごとに補完数を持ち、既出ブロックに追加する場合と
  新規ブロックを作る場合に分ける。

## 計算量

\(K\) の指定がなければ以下の式では \(K=N\) とする。
前処理時間と空間は \(O((N+1)(K+1))\)、順位計算と選択は各 \(O(N)\)、
総数の取得は \(O(1)\)。

## 使用例

~~~cpp
#include "daily/math/SetPartitionIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    const eez::daily::SetPartitionIndex index(3,2);
    const std::vector<std::size_t> word{0,1,0};
    assert(index.count()==3 && index.rank(word)==1 && index.select(1)==word);
}
~~~

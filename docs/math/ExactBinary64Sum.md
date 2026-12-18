---
title: binary64 の丸めを一回にする正確な総和
documentation_of: ../../daily/math/ExactBinary64Sum.hpp
---

## 問題

有限の binary64 値が一つずつ与えられる。
それらを実数として足した真の和を、最近接・偶数丸めで一度だけ binary64 に丸めて求める。
入力順や集計の分割によって結果が変わらないことを要求する。

## API

- `ExactBinary64Sum`: 空の集計を作る。IEEE 754 binary64 の値とビット配置を持つ double を使う。
- `add(x)`: 有限 double を追加する。無限大と NaN は std::invalid_argument。
- `merge(other)`: 二つの集計を合算する。元の観測が重複していればその分も数える。
- `size()` / `value()`: 有限入力数と、丸めた和。真の和がゼロなら +0。
  binary64 への出力だけがオーバーフローする場合は、符号付きの無限大を返す。
  value() が無限大を返した後でも、反対符号の項を追加して相殺できる。

追加・結合で入力数が uint64_t の最大値を超える場合は std::overflow_error。
入力を double に変換する前の丸め誤差は対象外。浮動小数点の丸めモードは変更しない。

## 計算量

各操作は最大 68 語分程度の整数演算で、入力数に対し時間・空間ともに \\(O(1)\\)。
高い演算速度よりも順序非依存の正確さを優先する。

各有限値を \\(2^{-1074}\\) の整数倍として分解し、正と負を別々に固定長の整数で保持する。
入力が最大 \\(2^{64}-1\\) 個なので、符号ごとの絶対値の合計は 68 個の 32 ビット語に収まる。
差分の上位 53 ビットと、それより下の丸めビットを調べて結果を構成する。

## 使用例

~~~cpp
#include "daily/math/ExactBinary64Sum.hpp"
#include <cassert>
int main() {
    eez::daily::ExactBinary64Sum a,b;
    a.add(1e300);
    a.add(1.0);
    b.add(-1e300);
    a.merge(b);
    assert(a.value()==1.0);
}
~~~

---
title: 偶奇位置を別々の定数へ最少置換する
documentation_of: ../../daily/algorithm/SameParityClassRepairs.hpp
---

任意の点を任意の整数へ置換できる。偶数位置はすべて一つの値、奇数位置はすべてそれとは異なる一つの値に揃える最少回数を求める。

## API

`eez::daily::same_parity_class_repairs(a)`

最少の置換回数と偶数・奇数位置の目標値。 長さ 0 または 1 でも、使われない側には別の整数を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SameParityClassRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=same_parity_class_repairs({3,1,3,2,4,3}); assert(p.changes==3);
}
~~~

## 成立する理由

置換数は各位置クラスで既に目標に一致する個数を引いたもの。片方の値を固定して除外しても、もう片方の最良候補はその最頻値と次点のいずれかにある。未出現値の頻度 0 の候補も用意する。

**関連問題：** [LC2170](https://leetcode.com/problems/minimum-operations-to-make-the-array-alternating/)

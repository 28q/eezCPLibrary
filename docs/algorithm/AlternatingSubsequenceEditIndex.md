---
title: 点更新や交換後の交代符号部分列の最大値を即答する
documentation_of: ../../daily/algorithm/AlternatingSubsequenceEditIndex.hpp
---

整数列の一点を変更または二点を交換する。任意の半開区間から一部の点を順に選び、最初を正、以降正負を交互につけて作る和の最大値を求める。

## API

`eez::daily::AlternatingSubsequenceEditIndex(a); set(i,x); swap_points(i,j); best(l,r)`

更新後の区間の最大交代和。何も選ばない得点 0 を許す。 値は符号付き int。全入力範囲で得点は 64-bit に収まる。範囲外は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、更新・区間照会 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingSubsequenceEditIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AlternatingSubsequenceEditIndex p({4,2,5,3}); assert(p.best(0,4)==7); p.set(2,-5); assert(p.best(0,4)==12);
}
~~~

## 成立する理由

必要な次の符号（正か負か）を二状態とし、区間通過前後の符号ごとの最良得点を $2\times2$ 表に記録する。葉では飛ばすか一度採るかの二通り。隣接区間の表は間の符号を二通り比較して順序通りに結合できる。

**関連問題：** [CF1420C2](https://codeforces.com/problemset/problem/1420/C2)

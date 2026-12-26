---
title: 一つの区間を積に圧縮し列全体の和を最大にする
documentation_of: ../../daily/algorithm/ProductCollapseMaximumSum.hpp
---

正整数列の一つの非空区間を、その全要素の積一つに置き換える。操作後の列の総和が最大の区間を求める。

## API

`eez::daily::product_collapse_maximum_sum(a)`

厳密に最適な半開区間。最大総和が int64_t に収まるときだけその値も返す。 正整数のみ。空列では nullopt。積が巨大でも区間の最適性は厳密。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\log^2(S+1))$ 時間、$O(N)$ 空間。$S$ は元の総和。

## 使用例

~~~cpp
#include "daily/algorithm/ProductCollapseMaximumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=product_collapse_maximum_sum({1,3,1,4,1}); assert(p && p->left==1 && p->right==4 && p->sum==14);
}
~~~

## 成立する理由

一以外の全要素の積が $2S$ を超えるなら、一つでも除いた積は半分以下になり、区間を短くして回復できる元の和を上回る損になる。それ以外は一以外の項が対数個以下なので、両端を列挙できる。

**関連問題：** [CF1872G](https://codeforces.com/contest/1872/problem/G)

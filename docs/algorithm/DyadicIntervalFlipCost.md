---
title: 二分区間だけを反転する最小費用
documentation_of: ../../daily/algorithm/DyadicIntervalFlipCost.hpp
---

長さが 2 の冪の二値列に対し、完全二分木の節点に対応する区間だけを反転して一致させる最小費用を求める。

## API

`eez::daily::dyadic_interval_flip_cost(p,q,price)`

price は 2N 要素。添字 0 は未使用で根が 1、葉 i が N+i。−1 は押せない区間、他は非負の int。空列には空の価格表を渡す。長さ違い・非二値・形状や価格の不正・到達不能は `std::nullopt`。 $N>\lfloor\mathrm{INT\_MAX}/2\rfloor$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/DyadicIntervalFlipCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,1,1,1}, c{0,3,2,2,2,2,2,2};
    auto a=dyadic_interval_flip_cost(p,q,c);
    assert(a && a->cost==3 && a->heap_nodes.front()==1);
}
~~~

## 成立する理由

ある節点より上から届く反転は偶奇だけが重要。節点の区間を使わないときは同じ偶奇で左右の最小費用を足す。使う場合は偶奇を反転して同様に足し、その節点の価格を加える。葉では最終ビットを直接確認し、根から選択を復元する。禁止節点を使う枝は除く。

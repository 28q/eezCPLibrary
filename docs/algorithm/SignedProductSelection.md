---
title: 符号付き整数から指定個数を選び積を最大にする
documentation_of: ../../daily/algorithm/SignedProductSelection.hpp
---

符号付き整数が入った袋と $K$ が与えられる。添字の重複なくちょうど $K$ 個を選ぶ。 通常の整数として積を最大にする添字を、巨大な積を実際に作らず求める。

## API

`max_product_indices(a,k)` は元添字。入力は符号付き32ビット、$0\le K\le N$。剰余が必要なら選んだ後で計算できる。

~~~cpp
#include "daily/algorithm/SignedProductSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{-10,-9,8,3};
    auto v=max_product_indices(a,3); assert(1LL*a[v[0]]*a[v[1]]*a[v[2]]==720);
}
~~~

## 正当性と計算量

絶対値上位 $K$ 個の積が非負なら最適。負なら符号を変える交換のうち絶対値の損失比が最小の 1 交換を選ぶ。正積の任意の解との差分には異符号同士の交換が奇数個あり、どの交換も絶対値を増やさないので、最良の 1 交換で十分。比は32ビットの絶対値 2 個の交差積で比較できる。正積にできず未選択の 0 があれば 0、なければ全積候補が負なので絶対値の小さい方から取る。

時間 $O(N\log N)$、空間 $O(N)$。

---
title: 再帰文字列 B S P S B の接頭辞内 P の個数と選択位置
documentation_of: ../../daily/algorithm/RecursiveBurgerLayers.hpp
---

レベル 0 は P、次のレベルは B・前レベル・P・前レベル・B の連結とする。先頭 $x$ 層の P の枚数と、第 $k$ 個の P の位置を求める。

## API

`eez::daily::RecursiveBurgerLayers(level)`

列を展開せず rank と select に答える。 レベル $0\ldots61$。prefix(x) は先頭 x 個、select(k) は 1 始まりの P 番号から 0 始まり位置。範囲外は例外。

**計算量：** 構築 $O(L)$、両照会 $O(L)$ 時間。保存領域 $O(L)$。

## 使用例

~~~cpp
#include "daily/algorithm/RecursiveBurgerLayers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RecursiveBurgerLayers a(1); assert(a.prefix(3)==2 && a.select(2)==2);
}
~~~

## 成立する理由

大きい層を二つの同形ブロックと三つの単層に分割する。丸ごと通過するブロックでは長さ・P 数を一度に処理し、境界を含む片側だけで続ける。

**関連問題：** [ABC115D](https://atcoder.jp/contests/abc115/tasks/abc115_d)

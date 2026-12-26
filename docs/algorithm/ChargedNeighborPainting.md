---
title: 隣を塗れる回数が点別に違う列の最少種点を復元する
documentation_of: ../../daily/algorithm/ChargedNeighborPainting.hpp
---

初めすべて白の列で、一点を有料で赤くするか、赤い点の残回数を一消費し白い隣点を赤くできる。全赤にする最少の有料点と無料操作の順を求める。

## API

`eez::daily::charged_neighbor_painting(charges)`

有料の種点と、そこから実行できる順に並んだ (塗り元,塗り先) の列。 回数は非負。隣は直近左右だけで、塗り直しはしない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ChargedNeighborPainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=charged_neighbor_painting({0,2,0}); assert(p.seeds==std::vector<int>{1} && p.spread.size()==2);
}
~~~

## 成立する理由

使った各隣接辺を塗り元から先へ向ければ、各頂点の入次数は高々一、出次数は予算以下で、入次数零が種点となる。パスには循環がないので逆も実現できる。隣接辺の三状態（不使用・右・左）をDPで選び、種点から順に展開する。

**関連問題：** [CF1849D](https://codeforces.com/contest/1849/problem/D)

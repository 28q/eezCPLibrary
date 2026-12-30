---
title: 点ごとの隣接有効化回数上限付きで全点を有効化する最小初期点
documentation_of: ../../daily/algorithm/ChargedNeighborPainting.hpp
---

初め全点が無効な列で、一点を有料で有効にするか、有効点の残回数を1消費して隣接無効点を有効にする。全点を有効にする最少初期点と操作順を求める。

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

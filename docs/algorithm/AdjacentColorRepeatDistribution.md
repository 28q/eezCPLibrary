---
title: 同色の隣接対の個数別に列の塗り分けを数える
documentation_of: ../../daily/algorithm/AdjacentColorRepeatDistribution.hpp
---

長さ $N$ の列を $C$ 色で塗る。同色の隣接対がちょうど $j$ 個となる塗り分け数をすべての $j$ について求める。

## API

`eez::daily::adjacent_color_repeat_distribution(n,colors)`

法 998244353 における個数分布。先頭から和を取れば「高々 $K$ 個」の答えになる。 $1\le N<998244353$、色数は非負 int。結果長は $N$。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentColorRepeatDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=adjacent_color_repeat_distribution(3,2); assert((a==std::vector<int>{2,4,2}));
}
~~~

## 成立する理由

同色とする $j$ 本の境界を決める。先頭は $C$ 通りで、異色境界だけは直前以外の $C-1$ 色から選ぶ。二項係数列と冪列を順に更新し、各 $j$ を定数時間で計算する。

**関連問題：** [ABC167E](https://atcoder.jp/contests/abc167/tasks/abc167_e)

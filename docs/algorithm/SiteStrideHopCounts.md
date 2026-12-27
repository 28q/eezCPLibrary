---
title: 現在地の歩幅の正の倍数だけ進む経路数
documentation_of: ../../daily/algorithm/SiteStrideHopCounts.hpp
---

各位置に歩幅が与えられる。現在地の歩幅の正の倍数だけ右へ飛ぶか、その位置で停止する。各出発位置からの異なる経路数を求める。

## API

`eez::daily::site_stride_hop_counts(steps,mod)`

各始点からの経路数を正の法で返す。その場で停止する長さゼロの経路も含む。 歩幅は正の int。到着位置に記された歩幅を次に用いる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\sqrt N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SiteStrideHopCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((site_stride_hop_counts({1,2,1},100)==std::vector<int>{3,1,1}));
}
~~~

## 成立する理由

右から順に経路数を計算する。大きい歩幅なら遷移先が少ない。小さい歩幅なら位置を歩幅で割った剰余ごとに計算済みの値をまとめ、同じ遷移を再度たどらない。

**関連問題：** [ABC335F](https://atcoder.jp/contests/abc335/tasks/abc335_f)

---
title: 連続して塗った各成分に得点が付く塗り方の上位を求める
documentation_of: ../../daily/algorithm/RankedRunPaintScores.hpp
---

各非空区間の得点が指定される。好きな位置を塗り、塗った連結成分ごとに得点を得るとき、異なる塗り方の合計得点を大きい順に求める。

## API

`eez::daily::ranked_run_paint_scores(reward,k)`

上位 $K$ 個、同点は異なる塗り方の個数だけ繰り返す。 reward[l][r-l] は閉区間 $[l,r]$ を一成分とした int 得点。$2^N<K$ なら全件。$K=0$ は空。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2+NK\log N)$ 時間（$N\ge2$）、入力を除いて $O(NK+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedRunPaintScores.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=ranked_run_paint_scores({ {3,1},{4} },3); assert((v==std::vector<std::int64_t>{4,3,1}));
}
~~~

## 成立する理由

最後の点を塗らない場合と、最後を塗り終わる成分の始点ごとに場合分けする。各場合は短い接頭辞の順位付きリストに定数を足したものなので、最上位候補を優先度付きキューで併合する。

**関連問題：** [CF1942D](https://codeforces.com/contest/1942/problem/D)

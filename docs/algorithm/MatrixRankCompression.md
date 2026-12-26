---
title: 同行・同列の大小と等号を保存する最小の順位行列
documentation_of: ../../daily/algorithm/MatrixRankCompression.hpp
---

各行と各列の任意の2セルについて、元の大小・等号をちょうど保つよう正整数の順位を付ける。成分ごとに最小の順位表を求める。

## API

`matrix_rank_compression(a)` は同じ形の `Matrix` を返す。同値でも行または列を共有する等号の連鎖が無い限り同じ順位を強要しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatrixRankCompression.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((matrix_rank_compression({{3,3},{2,1}})==Matrix{{3,3},{2,1}}));
}
~~~
{% endraw %}

## 正当性

同じ値を持つセルのうち行・列を共有するものをDSUでまとめる。成分に必要な下限は、触れる全行・全列での小さい値の最高順位に1を足した最大値。同値グループを一括して確定すればこの下限を達成し、値に関する帰納法で全成分の最小性が従う。

## 計算量・制約

セル数 $N=HW$ に対し時間 $O(N\log N)$、領域 $O(N)$。幅0では形状検査と出力に $O(H)$。

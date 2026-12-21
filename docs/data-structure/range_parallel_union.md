---
title: 区間の対応位置を一括結合
documentation_of: ../../daily/data-structure/range_parallel_union.hpp
---

二つの同じ長さの区間について、対応する位置を一括で結合する。
区間は重なってよく、結合済みの組を含んでもよい。
成功した結合ごとに、連結成分の集約値を更新するコールバックを渡せる。

## API

- `RangeParallelUnion uf(n)`：0 始まりの `n` 頂点を用意する。
- `uf.merge(a,b,len)`：各 `0 <= i < len` について `a+i` と `b+i` を結合し、
  頂点の連結成分が実際に併合された回数を返す。二つの対応位置が既に同じ成分なら数えない。
- `uf.merge(a,b,len,hook)`：成功した結合ごとに `hook(winner,loser)` が
  1 回呼ばれる。引数は結合直前の代表で、
  呼び出し時点では `winner` が新しい代表になっている。
  上位の区間用 Union-Find の内部結合では呼ばない。代表の選ばれ方や呼び出し順に依存しないこと。
  コールバックから同じ構造の merge を呼ばず、例外を投げないこと。
- `uf.leader(i)`、`uf.same(i,j)`、`uf.size(i)`：代表、同一成分か、成分の大きさ。

区間は半開区間。両方とも `[0,n)` 内に収まること。
長さ 0 のときは何も変えず 0 を返し、開始位置として `n` も指定できる。
正しい範囲で同じ開始位置の区間を結合する場合も何も変更しない。空構造での有効な結合は `merge(0,0,0)` のみ。

```cpp
#include "daily/data-structure/range_parallel_union.hpp"

int main() {
    eez::daily::RangeParallelUnion uf(6);
    std::vector<int> sums{1, 2, 3, 4, 5, 6};
    uf.merge(0, 2, 3, [&](int winner, int loser) {
        sums[winner] += sums[loser];
    });
    // 0、2、4 が同じ成分になる。
    return sums[uf.leader(0)] == 9 ? 0 : 1;
}
```

### 原理と計算量

各段 $j$ に、長さ $2^j$ の区間の開始位置を扱う Union-Find を置く。
同じ段で初めて結合した区間だけを二分して下の段へ伝える。
任意の長さは、左右の端から取った最大の 2 冪長の区間 2 本で覆える。

$n\ge2$ とする。前処理と空間は $O(n\log n)$。
$q$ 回の `merge` の合計時間は
$O((q+n\log n)\,\alpha(n))$（コールバックの費用は別）。$n\le1$ では構築・領域と各操作はいずれも定数。
1 回の結合で多数の成分がまとまることはある。
代表・同一成分・サイズの照会は償却 $O(\alpha(n))$。

負の頂点数は `std::invalid_argument`、範囲外の区間や頂点は
`std::out_of_range` を投げる。

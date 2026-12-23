---
title: 隣り合う行・列を交換してグリッドを一致させる最小手数
documentation_of: ../../daily/algorithm/RowColumnSwapDistance.hpp
---

同じ形の長方形グリッド $P,Q$ が与えられる。1 手で隣の **2 行を丸ごと交換**するか、隣の **2 列を丸ごと交換**する。
$P$ から $Q$ にできるかを判定し、できるなら最小手数と手順を求める。セルの値は重複してよい。

[AtCoder ABC332 D: Swapping Puzzle](https://atcoder.jp/contests/abc332/tasks/abc332_d) が該当する。縦横の短い方だけを列挙するので、例えば $2\times 20000$ のグリッドでも調べる行順は高々 2 通り。

## API

`RowColumnSwapDistance::solve(p,q,order_limit=40320)`。名前空間は `eez::daily`。
グリッドには `vector<vector<int>>`、`vector<string>` など、64 ビット以下の整数・文字を並べた長方形を渡す。比較は値の完全一致。行の長さがそろっていない場合は `invalid_argument`、等形で寸法が `int` の範囲を超えれば `length_error`。

| `result.state` | 確定したこと |
|---|---|
| `State::optimal` | `result.best` が最短手順。すでに一致なら 0 手。 |
| `State::impossible` | 形が違うか、全候補を調べて変換できなかった。 |
| `State::unknown` | 短い方の長さが 8 を超えるか、順番の検査数または時間の上限に達した。**No ではない**。`best` があればその手順で到達できるが、手数が最小とは限らない。 |

- `result.examined` は検査した短い軸の順番の個数。上限を 0 にしても、形の不一致と初めから同じグリッドは判定する。上限がちょうど全候補数なら打ち切りにはならない。
- `plan.count` は手順の手数（`uint64_t`）。`row_order[i]`、`column_order[j]` は、移動後の行 $i$・列 $j$ に来る元の行・列の番号。ともに 0 始まり。
- `plan.for_each_swap(emit)` は各手を実行順に `emit(axis,i)` へ渡す。`Axis::row` なら現在の行 $i,i+1$、`Axis::column` なら現在の列 $i,i+1$ を交換する。手数・最終順だけが必要なら展開しなくてよい。

経過時間にも上限をつける場合は `solve_until(p, q, std::chrono::steady_clock::now() + std::chrono::milliseconds(50))` を使う。最後に `order_limit` も渡せる。時刻を調べるのは形・初期一致の検査後と各候補を始める前で、処理中の候補を強制中断しない。打ち切り時の `examined` は最後まで検査した候補数で、`best` はその中の実行可能な手順に限る。時刻に依存しない結果が必要なら `solve` を使う。

## 使用例

```cpp
#include "daily/algorithm/RowColumnSwapDistance.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    using D = eez::daily::RowColumnSwapDistance;
    std::vector<std::string> p{"abc", "cba"}, q{"cba", "abc"};
    auto partial = D::solve(p, q, 1); // 行順を固定した 1 候補だけ
    assert(partial.state == D::State::unknown && partial.best->count == 3);
    auto all = D::solve(p, q);        // 行を 1 回交換する方が安い
    assert(all.state == D::State::optimal && all.best->count == 1);
    all.best->for_each_swap([&](D::Axis axis, int i) {
        if (axis == D::Axis::row) std::swap(p[i], p[i+1]);
        else for (auto& row : p) std::swap(row[i], row[i+1]);
    });
    assert(p == q);
}
```

## なぜ正しいか

短い方を行と呼ぶ（必要なら転置して見る）。行交換と列交換は順序を入れ替えても結果が同じ。元の行・列の並び順がそれぞれ $u,v$ に決まれば、必要な操作回数は **$u$ の転倒数と $v$ の転倒数の和**。各軸に隣接交換がその転倒数だけ必要で、両方の下界をそのまま達成できるからである。

1. 行の並び順 $u$ を一つ仮定する。内容が完全に同じ行同士の交換は、どの列の見た目も変えない。同内容の行は元の順序で割り当てると、その並びを表す行順のうち転倒数が最小になる。よって同内容の行を区別して列挙する必要はない。
2. 各列を、上から読んだセル値の列（列の署名）で分類する。並べ替えた $P$ の列署名と $Q$ の列署名の**多重集合が一致する**ことが、この $u$ で解けるための必要十分条件。
3. 同じ署名の出現は、元の添字が小さい順に目標側の小さい添字へ割り当てる。逆に交差させた 2 出現を入れ替えても結果のグリッドは変わらず、転倒数が減るからである。これで列側も最小になり、全行順の最小値が答えになる。

## 計算量・検証

短い寸法を $K$、長い寸法を $L$、検査した行順数を $T$ とする。全候補数は $K!$ を同内容の各行の出現回数の階乗で割った値。
既定上限は $8!$。$K\le8$ ならすべての候補を尽くせる。$K>8$ は、形の不一致や初めから一致する場合を除いて対象外。

固定上限を考慮しない処理の内訳は、検査前が $O(K^2L+KL\log L)$、候補ごとに $O(KL\log L+K\log K)$。対数は 1 以上とする。作業領域は $O(K+L)$。手順の展開は手数を $S$ として $O(K+L+S)$ 時間で、全手を保存しない。

小さな二値・三値盤面は、行・列を実際に隣接交換する幅優先探索で 277,409 組を照合した。ABC332 D の公式サンプル 4 件はローカル実行で一致（オンライン提出ではない）。

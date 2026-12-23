---
title: 2 段の独立なペア交換で列を変換する最短手順
documentation_of: ../../daily/algorithm/TwoRoundSwapPlan.hpp
---

## 問題

列 $P,Q$ と、2 段分の交換候補 $M_1,M_2$ が与えられる。各段の候補は**同じ添字を共有しない**。まず $M_1$ の任意の部分集合を実行し、次に $M_2$ の任意の部分集合を実行する。$P$ を $Q$ にできるか判定し、可能なら合計交換回数が最小の手順を求める。

- 値の重複を許す。同じ添字対が両方の段に現れてもよい。
- 段を逆にしてはならない。例えば $abc\to bca$ は、第 1 段に $(0,1)$、第 2 段に $(1,2)$ があれば可能だが、2 段の順を逆にすると不可能。

## API

`eez::daily::two_round_swap_plan(p,q,first,second)` は `optional<TwoRoundSwapPlan>` を返す。`p,q` は同じ型の列で、値には等値比較のみを使う。`first,second` は 0 始まり添字対 `(int,int)` の列。

| 結果 | 意味 |
|---|---|
| `nullopt` | 長さが異なるか、許可された 2 段では変換不能 |
| `rounds[0], rounds[1]` | 各段で実行する添字対。**段内**の順序は任意 |
| `count()` | 合計交換回数の最小値 |

各段で添字が 2 つ以上の候補に含まれれば `invalid_argument`、端点が範囲外なら `out_of_range`。自己交換 $(i,i)$ は他候補と同じくその段の添字 $i$ を占めるが、何も変わらないので解には選ばない。列長は `int` に収まるものとする。各操作のコストは 1 で、重み付き最小化ではない。

~~~cpp
#include "daily/algorithm/TwoRoundSwapPlan.hpp"
#include <cassert>
#include <string>
int main() {
    using eez::daily::two_round_swap_plan;
    std::string p="abc", q="bca";
    std::vector<std::pair<int,int>> a{std::pair{0,1}}, b{std::pair{1,2}};
    auto plan=two_round_swap_plan(p,q,a,b);
    assert(plan && plan->count()==2);
    assert(!two_round_swap_plan(p,q,b,a));
    for (const auto& stage:plan->rounds)
        for (auto [u,v]:stage) std::swap(p[u],p[v]);
    assert(p==q);
}
~~~

## 原理

各段で「交換候補 1 組」を 1 グループ、候補に含まれない位置を単独グループとする。グループの選択は 0（そのまま）または 1（交換）で、単独グループは 0 に固定する。

各添字 $i$ について、中間列の $i$ 番目の値は、第 1 段を $P$ に適用しても、第 2 段を $Q$ に逆適用しても同じでなければならない。交換は自分自身が逆操作なので、対応する 2 グループの選択から、値の等否だけで判定できる。全添字でこの条件を満たせば十分でもある。

2 つの段を左右に分け、添字 $i$ を、その添字を含む左右グループ間の辺とする。各グループの次数は 1 または 2。従って成分は道または閉路（平行辺 2 本の閉路も含む）になる。道順に「直前の選択」を状態とする 2 状態 DP で、各辺の制約を満たしつつ選択 1 の総数を最小化する。閉路では最初の選択を 2 通りに固定して終端の整合も調べる。成分ごとの最適手順を合わせると全体の最適解になる。

## 計算量

列長を $N$ とすると時間・空間ともに $O(N)$。各段の候補は重複しないため高々 $N$ 個。値の等値比較を定数時間とする。

---
title: 1 要素を任意の位置へ再挿入する最小回数
documentation_of: ../../daily/algorithm/SingleElementRelocation.hpp
---

## 問題

列 $P,Q$ が与えられる。1 回の操作で、$P$ から 1 要素を抜き、**任意の位置**（先頭・末尾も可）に挿し直せる。$P$ を $Q$ にできるかを判定し、可能なら最小操作回数と手順を求める。同じ値が複数回現れてよい。

たとえば $[3,1,2,1]$ から $[1,2,3,1]$ へは、先頭の $3$ を抜いて二つ目の $1$ の直前に挿す 1 回でよい。移動距離は数えない。

## 使用例

~~~cpp
#include "daily/algorithm/SingleElementRelocation.hpp"
#include <cassert>
#include <vector>
int main() {
    std::vector<int> p{3,1,2,1}, q{1,2,3,1};
    eez::daily::SingleElementRelocation t(p,q);
    assert(t.min_moves() == 1);
    auto w = t.plan().value();
    for (auto move : w.moves) {
        // from は削除前、to は削除後の添字。そのまま insert に渡す。
        int x = p[move.from];
        p.erase(p.begin()+move.from);
        p.insert(p.begin()+move.to,x);
    }
    assert(p == q);
}
~~~

## API

- `eez::daily::SingleElementRelocation t(p,q[,cmp])`：同一型の 2 列を受け取る。要素はコピー可能、添字アクセスは定数時間。厳密弱順序 `cmp`（既定は昇順）で同値な値は交換可能とみなす。
- `t.reachable() -> bool`：長さと各値の出現回数が一致するか。
- `t.min_moves() -> optional<size_t>`：可能なら最小回数、不可能なら `nullopt`。
- `t.plan() -> optional<Plan>`：最短手順の一例。不可能なら `nullopt`。`moves` は実行順。`kept` は一度も動かさない出現の添字対 `(元のPの位置, Qの位置)` で、両軸で狭義増加。

`Move{original_index, from, to}` の 3 値はすべて 0 始まり。`original_index` は元の $P$ における出現識別子。`from` は**操作直前**の位置、`to` は**抜いた後**の挿入位置で、右への移動でも引き直す必要はない。末尾への挿入は `to == N-1`。

## 根拠

1. 動かさない要素の並びは両方の列の部分列になる。従って、長さ $N$ の列では少なくとも $N-\mathrm{LCS}(P,Q)$ 回必要。
2. 逆に最長共通部分列に対応する出現を固定する。残った元の出現を、値の等しい未割当の目標位置に 1 対 1 で対応させる。固定した出現の間にある各目標位置へ、対応する要素を 1 回ずつ移せばよい。よって下界を達成する。
3. 具体的な添字の復元では、元の各位置に「元スロット」、目標の各位置に「到着スロット」を順序どおり予約し、固定する対応だけを同じスロットにする。この一列の占有数を Fenwick 木に置く。元スロットより前の占有数が `from`、そこを空けて到着スロットより前の占有数を求めたものが `to`。全移動後は目標順のスロットだけが埋まる。

## 計算量と使い分け

$N$ を列長とする。両列の一致する接頭辞・接尾辞はそのまま固定しても LCS を短くしない。取り除いた残りの長さを $M$、その中の異なる値の個数を $D$ とする。比較 1 回は定数時間、対数は 1 以上とする。

| 条件 | `min_moves()` | `plan()` |
|---|---|---|
| $M=0$（既に一致） | $O(1)$ | $O(N)$（固定する全添字を返す） |
| 一致する出現対の数 $R=\sum_x f_x^2\le 4M$ | $O(M\log M)$ | $O(N+M\log M)$ |
| $R>4M$（重複が密） | $O(M^2)$ | $O(N+M^2)$ |

前処理は $O(N+M\log D)$ 時間、保持領域は $O(M)$。`reachable()` は $O(1)$。結果のキャッシュはしない。手順も含む全体の領域は $O(N)$。異なる多重集合を与えた場合には前処理で検出し、以降の問い合わせは定数時間。

値が全て異なれば、$P$ の各値を $Q$ での添字に置き換えた列の LIS が LCS になる。少数の重複があるときは、元の出現ごとに一致する目標位置を**降順**に並べてから LIS をとる。同じ元位置や同じ目標位置は 2 回使われず、任意の共通部分列はこうした増加列に対応する。$R\le 4M$ とするのはメモリを線形に保つための実装上の閾値。密な場合には 1 行 DP と Hirschberg 法に切り替える。

先頭または末尾にしか挿せない問題には、任意位置を許すこの距離は使えない。挿入と削除を別々の操作として数える編集距離とも異なる。

## 検証

小さな 3 値列について、可能な全ての抜き取り・挿入操作で独立に最短距離を求め、最小回数と比較する。手順は通常の vector の erase/insert で実行し、操作時の添字・出現 ID・固定部分・最終列を確認する。20 万要素の逆順・回転・少数重複・長い一致部分でも検証する。

## 対応する問題

[CSES 1162 — Sorting Methods](https://cses.fi/problemset/task/1162/) は、$1,\ldots,N$ の順列 $P$ を昇順 $Q$ にする最小手数を、次の **4 種類それぞれの操作** について求める。挿入位置が自由なのは 3 番目だけ。

| 出力順 | 使える操作 | 対応する API |
|---|---|---|
| 1 | 隣り合う 2 要素を交換 | [`inversion_count(P)`](https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html) |
| 2 | 任意の 2 要素を交換 | [`arbitrary_swap_plan(P,Q)->swaps.size()`](https://28q.github.io/eezCPLibrary/daily/algorithm/SwapRearrangement.hpp.html)（値が相異なるので最短） |
| 3 | 1 要素を任意の位置へ移動 | `SingleElementRelocation(P,Q).min_moves().value()` |
| 4 | 1 要素を先頭に移動 | [`MoveToEndTransform(P,Q).front_count().value()`](https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html) |

順列に対する 3 番目の答えは $N-\mathrm{LIS}(P)$（狭義 LIS）に等しい。回数だけなら [`P.size() - lis_length(P)`](https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html) でもよい。4 番目は移動先が先頭に限られるので、3 番目とは別の問題。公式サンプルの 4 個の答えは順に $20,6,5,6$（ローカルで照合。オンライン提出ではない）。

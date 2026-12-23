---
title: 在庫付き区間 chmin・chmax で列を一致させる最小回数
documentation_of: ../../daily/algorithm/StockedRangeChminPlan.hpp
---

## 問題

列 $P,Q$ と、各 1 回だけ使える道具の値 $H_0,\ldots,H_{M-1}$ が与えられる。1 手で未使用の道具 $j$ と区間 $[l,r)$ を選び、その区間の全要素を $P_i\gets\min(P_i,H_j)$ とする。$P$ を $Q$ にできるか、可能なら最小回数と手順を求める。同じ値の道具が複数あってよい。全ての手が chmax の場合も扱えるが、chmin と chmax は混在させない。

**区間の端だけでなく、間の目標値が重要。** $[4,4,4]\to[2,1,2]$ では、値 2 の道具を $[0,3)$ に、値 1 の道具を $[1,2)$ に使えば 2 手。ところが $[4,5,4]\to[2,5,2]$ では、中央を 2 まで下げられないので、値 2 の道具が **2 本** 必要になる。

## 使用例

~~~cpp
#include "daily/algorithm/StockedRangeChminPlan.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{4,4,4}, q{2,1,2}, tools{1,2,2};
    auto h=stocked_range_chmin_plan(p,q,tools);
    assert(h.minimum_operations()==2);
    for (auto [l,r,id]:h.steps)
        for (auto i=l;i<r;++i) p[i]=std::min(p[i],tools[id]);
    assert(p==q);

    p={4,5,4}; q={2,5,2}; tools={2,3};
    auto fail=stocked_range_chmin_plan(p,q,tools);
    assert(fail.status==RangeClampStatus::insufficient_stock);
    auto level=fail.levels.front();
    assert(q[level.target_index]==2 && level.required==2 && level.available==1);
}
~~~

## API

`eez::daily` 内。各列は `size()` と 0 始まりの添字アクセスを持ち、各要素は共通の全順序で比較できること。全ての区間は 0 始まりの半開区間。

- `range_chmin_requirements(p,q)` / `range_chmax_requirements(p,q)`：在庫未指定で最小手順を返す。各 `{l,r}` は **値 `q[l]`** の道具を区間 $[l,r)$ に 1 回使うことを表す。長さが違うか、変更方向に反する位置があれば `nullopt`。
- `stocked_range_chmin_plan(p,q,tools)` / `stocked_range_chmax_plan(p,q,tools)`：在庫を考慮した結果を返す。`status` は `reachable` / `length_mismatch` / `wrong_direction` / `insufficient_stock` のいずれか。方向に反する場合は最初の位置を `wrong_index` に返す。
- `result.levels`：各**必要な**道具の値につき 1 項。`q[target_index]` が道具の値、`required` は最低必要本数、`available` は与えた在庫の本数。在庫不足でも全ての必要な値について返す。長さや変更方向が不正なら空。
- `result.reachable()` は可否、`result.minimum_operations()` は最小回数（不可能なら `nullopt`）。`result.steps` は成功時に最短手順 `{l,r,tool_id}` を返す。`tool_id` は**入力の道具列の添字**で、各 ID は高々 1 回。不可能なら中途半端な手順を返さず空。初めから一致なら 0 手である。

道具数の制限付き区間 chmin は [Codeforces 1779D: Boris and His Amazing Haircut](https://codeforces.com/problemset/problem/1779/D) に対応する。区間を**現在の最大値・最小値**に揃える操作とは異なる。

## 必要十分条件と最小性

chmin ではまず全ての位置で $P_i\ge Q_i$ が必要。ある値 $h$ について、$P_i>Q_i=h$ となる位置を考える。そこを $h$ にするには、どこかで**ちょうど $h$** の道具を使わなければならない。一方、$Q_j>h$ の位置を区間に含めると取り返せない。従って、$Q_j\le h$ が連続する各ブロックのうち、このような変更必須位置を含むものの数だけ $h$ の道具が要る。

各ブロックの最初と最後の変更必須位置を 1 本の区間で覆えば、この下界に等しい。どの区間も途中の目標値を割らず、必要な全位置にちょうどその目標値の道具が届く。chmin は可換なので区間の実行順は任意。こうして得る値別の必要本数は**同時に達成**され、その和が総手数の最小値。在庫との比較がそのまま必要十分条件になる。chmax では大小を全て逆にするだけでよく、符号反転は不要。

## 計算量と検証

左から目標列を走査し、使用中の区間の値を単調スタックに保持する。今の $Q_i$ によって続けられなくなった区間を pop し、変更が必要なら同じ値の区間を延ばすか 1 つ開く。各区間は高々 1 回ずつ push・pop される。

- 在庫なしの要求計算：$O(N)$ 時間、$O(K)$ 領域（$K\le N$ は必要な道具数）。
- 在庫付き：要求と道具を値別に整列して割り当てる。$O(N+K\log K+M\log M)$ 時間、$O(K+M)$ 領域。各要素の比較・添字アクセスは定数時間とする。
- 小さい列では実際の「列と残り在庫」を状態に全探索し、最短回数と使用 ID を照合。特定の高さだけを 1 手、他を 0 手とする別の 0-1 BFS で、値別の必要本数も検証した。両方向に対して実施している。

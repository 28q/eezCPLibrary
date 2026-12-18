---
title: 木のパス集合に対する一括照会（Mo 法）
documentation_of: ../../daily/tree/OfflineTreePathMo.hpp
---

無向の森と頂点対の質問列に対し、二頂点を結ぶパスの頂点集合を一括処理し、色の種類数などの集計を求める。

パス上の出現順を使わない集合の集計向け。各頂点は高々一度だけ入る。異なる木の間の照会は空集合として通知し、同じ頂点同士の照会ではその頂点一つを含みます。
入力順に答えを得るには照会番号に保存します。

## 問題例

木に色が付いている。二地点の道に何種類の色が現れるか、または各色の出現回数から得られる得点を一括で求める。

## API

`run_offline_tree_path_mo(n, edges, query, add, remove, answer)`。外部の集計状態を事前に空にし、`add(v)` と `remove(v)` で更新します。
`answer(id, connected)` の `id` は $0$ 始まりの入力番号。連結ならパスの頂点集合、非連結なら空集合を渡した状態で呼ぶ。非連結照会の回答は入力順で、連結照会に先立つ。連結照会の順序は入力順とは限らない。
`answer` で集計状態を変更しない。正常終了時は空集合に戻るが、コールバックから例外が出た場合の復元は保証しない。
入力は自己ループや平行辺のない無向森。範囲外の頂点・閉路は例外で、照会のすべての端点は最初のコールバックより前に検査する。

## 計算量

頂点数 $N$、照会数 $Q$、うち同じ連結成分内の照会数 $C$ とする。照会が空でも $O(1+N\log(N+1))$ の前処理を行う。
領域は $O(1+N\log(N+1)+Q)$。前処理の後は、全照会の検査 $O(Q)$、同一成分内の LCA とソート $O(C(\log(N+1)+\log(C+1)))$。
$C=0$ なら頂点の追加・削除はない。$C>0$ なら追加・削除の回数は $O(N\min(C,\sqrt{N+1})+C\sqrt{N+1})$。コールバック自体の費用は別。各頂点が入・出の二回現れる列で Mo 法を使い、必要な最小共通祖先を一時的に追加する。

```cpp
#include "daily/tree/OfflineTreePathMo.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{0,2} },q={ {1,2},{1,1} };
    int size=0;
    std::vector<int> answers(2);
    eez::daily::run_offline_tree_path_mo(3,e,q,[&](int){++size;},[&](int){--size;},
        [&](std::size_t i,bool connected){answers[i]=connected ? size : 0;});
    return !(size==0 && answers==std::vector<int>{3,1});
}
```

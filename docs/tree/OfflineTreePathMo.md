---
title: 木のパス集合に対する一括照会（Mo 法）
documentation_of: ../../daily/tree/OfflineTreePathMo.hpp
---

無向の森と頂点対の質問列に対し、二頂点を結ぶパスの頂点集合を一括処理し、色の種類数などの集計を求める。

パス上の出現順を使わない集合の集計向け。各頂点は高々一度だけ入る。異なる木の間の照会は空集合として通知する。入力順に答えを得るには照会番号に保存する。

## 問題例

木に色が付いている。二地点の道に何種類の色が現れるか、または各色の出現回数から得られる得点を一括で求める。

## API

`run_offline_tree_path_mo(n, edges, query, add, remove, answer)`。空集合から開始し、`add(v)` と `remove(v)` で状態を更新。各 `answer(id, connected)` の時点で状態はパス集合と一致し、処理終了時は空集合に戻る。連結しない質問には `connected=false`。

## 計算量

構築時間 $O(N\log(N+2))$、総時間 $O(N\log(N+2)+Q\log(N+Q+2)+(N+Q)\sqrt{N+1})$（コールバックが定数時間の場合）、領域 $O(N\log(N+2)+Q)$。各頂点が入・出の二回現れる列で Mo 法を使い、必要な最小共通祖先を一時的に追加する。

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

---
title: 木パス上の値の順位と選択
documentation_of: ../../daily/tree/TreePathOrderStatistics.hpp
---

頂点に値を持つ森と二頂点が与えられる。その間のパス上の値について、指定範囲の個数や小さい方から指定順位の値を求める。

頂点番号・順位は 0 始まり。重複する値は出現数分だけ数える。比較上同値の値を選んだときは、その同値類の代表値を返す。別の木の間では個数 0、選択結果なし。

## 問題例

家ごとに標高が付いた木状の道路網がある。二地点を結ぶ道に沿った標高の中央値と、しきい値未満の家の数を求める。

## API

`TreePathOrderStatistics(values, edges, less)` を構築する。値が付くのは頂点で、辺ではない。
- `count_less(u,v,bound)`: 比較順で `bound` より前の値の個数。
- `count_between(u,v,low,high)`: 半開区間 `[low,high)` の個数。
- `kth(u,v,k)`: $k$ 番目の値を `optional` で返す。

## 計算量

構築時間・領域 $O(N\log(N+2))$、各照会時間 $O(\log(N+2))$。根から各頂点までの頻度表を永続セグメント木に置き、四つの版の差でパスだけの頻度を得る。

```cpp
#include "daily/tree/TreePathOrderStatistics.hpp"
int main() {
    std::vector<int> a={4,1,2};
    std::vector<std::pair<int,int>> e={ {0,1},{0,2} };
    eez::daily::TreePathOrderStatistics t(a,e);
    return !(t.kth(1,2,1)==2 && t.count_between(1,2,2,5)==2);
}
```

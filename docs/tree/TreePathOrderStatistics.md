---
title: 木パス上の値の順位と選択
documentation_of: ../../daily/tree/TreePathOrderStatistics.hpp
---

頂点に値を持つ森と二頂点が与えられる。その間のパス上の値について、指定範囲の個数や小さい方から指定順位の値を求める。

頂点番号・順位は 0 始まり。重複する値は出現数分だけ数える。比較上同値の値を選んだときは、その同値類の代表値を返します。代表は元の値列全体で最初に現れたものなので、照会パスにその表現があるとは限りません。
両端を含めて数え、別の木の間では個数 $0$、選択結果なし。

## 問題例

家ごとに標高が付いた木状の道路網がある。二地点を結ぶ道に沿った標高の中央値と、しきい値未満の家の数を求める。

## API

`TreePathOrderStatistics(values, edges, less)` に頂点の値と無向森の辺を渡します。
  比較は const 呼び出し可能な狭義弱順序。頂点数は `INT_MAX` 以下。範囲外の頂点番号は `std::out_of_range`、自己ループ・平行辺・閉路のあるグラフは `std::invalid_argument`。
- `count_less(u,v,bound)`: 比較順で `bound` より前の値の個数。
- `count_between(u,v,low,high)`：比較順で半開区間 $[low,high)$ に入る個数。
  境界値は未登録でもよい。比較順の逆転は `std::invalid_argument`（頂点の連結判定より先に確認）。
- `kth(u,v,k)`：比較順で $0$ 始まりの $k$ 番目。$k<0$ やパスの頂点数以上なら `nullopt`。

## 計算量

有効な非空の森に対して構築時間・領域 $O(N\log N)$、各照会時間 $O(\log N)$。値のコピー・比較を定数時間とする。空の森を構築できるが、有効な頂点照会はない。根から各頂点までの頻度表を永続セグメント木に置き、四つの版の差でパスだけの頻度を得る。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

```cpp
#include "daily/tree/TreePathOrderStatistics.hpp"
int main() {
    std::vector<int> a={4,1,2};
    std::vector<std::pair<int,int>> e={ {0,1},{0,2} };
    eez::daily::TreePathOrderStatistics t(a,e);
    return !(t.kth(1,2,1)==2 && t.count_between(1,2,2,5)==2);
}
```

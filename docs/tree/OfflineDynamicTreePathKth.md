---
title: 頂点値の更新を含む木パスの第 K 要素 (OfflineDynamicTreePathKth)
documentation_of: ../../daily/tree/OfflineDynamicTreePathKth.hpp
---

木、頂点の初期値、頂点値の置換とパスの順位クエリからなる列が与えられる。各クエリの時点で、指定二頂点間のパスに含まれる値のうち小さい方から指定順位の値を求める。

## 問題例

道路網が木で、各地点の測定値を変更できる。過去のイベント列が与えられたとき、各照会時点のパス上の中央値や下位分位点を答える。

## API

- `offline_dynamic_tree_path_kth(initial,edges,operations,less={})`: 無向木と、時系列順の操作を渡す。既定では値の昇順。
- `TreePathKthSet<T>{vertex,key}`: 頂点値を置き換える。`TreePathKthQuery{u,v,k}`: 両端を含むパスの `k` 番目を求める。順位は 0 始まり、同じ値も頂点ごとに数える。
- 答えはクエリ順。前後の操作を一括で受け取るオフライン処理。範囲外の頂点・負またはパス長以上の順位は `std::out_of_range`。クエリがなくても木・更新を検査する。`less` は狭義弱順序で、比較同値の値は圧縮時の代表値を返す。どの入力値が代表になるかは未規定。

## 計算量

時間 $O((N+U)\log(N+U)+(N+U+Q)\log V\log N)$、領域 $O(N+U+Q)$。
$N$ は頂点数、$U$ は置換数、$Q$ はクエリ数、$V$ は現れる異なる値の数。対数の引数が $1$ 以下なら、その因子は定数とする。 C++20、AVX2 不要です。

比較同値の値への置換はイベントを追加しない。クエリがなければ、入力検査・値圧縮・初回イベント構築の後で終了し、Fenwick 木を使った分割統治はしない。
値を圧縮し、順位クエリを値域で分割統治する。あるしきい値以下の頂点を部分木への加算に変え、LCA を使ってパス上の個数を Fenwick 木で集計する。

```cpp
#include "daily/tree/OfflineDynamicTreePathKth.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> values{3,8,3};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        const std::vector<TreePathKthOperation<int>> ops{
            TreePathKthQuery{0,2,1}, TreePathKthSet<int>{1,1}, TreePathKthQuery{0,2,0}
        };
        const std::vector<int> expected{3,1};
        assert(offline_dynamic_tree_path_kth(values,edges,ops) == expected);
}
```

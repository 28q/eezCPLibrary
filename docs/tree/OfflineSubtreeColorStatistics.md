---
title: 部分木の色の出現頻度を一括集計
documentation_of: ../../daily/tree/OfflineSubtreeColorStatistics.hpp
---

頂点に色を持つ根付き森と、頂点・出現回数のしきい値を指定する質問列に対し、各部分木でしきい値以上現れる色の種類数を求める。

根の親は `-1`、他は $0$ 始まりの頂点番号。親配列と色列の長さは同じで、部分木には指定頂点自身を含めます。
しきい値は正整数。色は狭義弱順序の比較で同値なら同じとみなします。

## 問題例

分類木の各項目に色がある。指定した分類以下に二度以上現れる色の種類数や、最多の出現回数を求める。

## API

`offline_subtree_color_statistics(parent, colors, queries, less)`。質問型は `SubtreeColorQuery{vertex,threshold}`。結果は入力順で、`at_least_threshold`（しきい値以上の色数）、`distinct`（全色数）、`max_frequency`（最頻出回数。色自体は返しません）。
しきい値が部分木の大きさを超えても有効で、`at_least_threshold` だけが $0$ になる。循環する親配列や色との長さ不一致は `std::invalid_argument`、範囲外の親・照会頂点や正でないしきい値は `std::out_of_range`。

## 計算量

頂点数を $N$、照会数を $Q$ とすると、非空の森では時間 $O(N\log N+Q)$、領域 $O(N+Q)$。照会がなくても森と色を前処理する。$N=1$ の前処理は定数。空の森には有効な照会がなく、照会も空なら定数時間。DSU on tree で重い子の頻度表を残す。色の頻度を 1 増減しても変化するしきい値は一つだけなので、更新と回答は定数時間。

```cpp
#include "daily/tree/OfflineSubtreeColorStatistics.hpp"
int main() {
    std::vector<int> p={-1,0,0},c={1,2,1};
    std::vector<eez::daily::SubtreeColorQuery> q={ {0,2},{1,2} };
    auto a=eez::daily::offline_subtree_color_statistics(p,c,q);
    return !(a[0].at_least_threshold==1 && a[0].distinct==2 && a[1].at_least_threshold==0);
}
```

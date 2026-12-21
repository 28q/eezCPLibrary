---
title: 指定辺を切った木の成分集約
documentation_of: ../../daily/tree/cut_forest_fold.hpp
---

頂点値を持つ固定木と、照会ごとの削除辺集合に対し、残る各連結成分の頂点値を、元の DFS 順のまま集約する。
頂点値の点更新は次の照会に反映するが、辺削除は照会同士で累積しない。

## API

- `CutForestFold f(edges, values, e, op, root = 0)`：空でない無向木を作る。
  `edges` は端点の組の `std::vector`、`values[v]` は頂点 `v` の初期値。
  頂点・辺番号は 0 始まり。辺番号は入力順。
  `op` は単位元 `e` を持つ結合的な演算で、const 呼び出し可能であること。
- `f.set(v, value)`：頂点値を置き換える。
- `f.fold_components(cut_edges)`：切る辺番号を `std::vector<int>` で渡す。
  重複は無視する。異なる辺を $C$ 本切ると、`(代表, 集約)` の組を $C+1$ 個返す。
  切らない照会でも元の木全体を 1 組返す。
  代表は元の根に最も近い頂点。

集約の順番は、各頂点の隣接辺を入力順にたどった**元の木の DFS 行きがけ順**。
成分内に属する頂点だけを残した順で演算する。
戻り値の成分も、その代表の行きがけ順に並ぶ。
根・端点・更新頂点・切る辺番号が範囲外なら `std::out_of_range`。
辺数や木の構造が不正なら `std::invalid_argument`。

```cpp
#include "daily/tree/cut_forest_fold.hpp"
#include <string>

int main() {
    std::vector<std::pair<int, int>> edges{ {0, 1}, {0, 2}, {1, 3} };
    std::vector<std::string> values{"a", "b", "c", "d"};
    eez::daily::CutForestFold f(edges, values, std::string{},
        [](const auto& l, const auto& r) { return l + r; });
    f.set(3, "D");
    const auto ans = f.fold_components({0});
    return ans.size() == 2 && ans[0].second == "ac"
           && ans[1].first == 1 && ans[1].second == "bD" ? 0 : 1;
}
```

### 原理と計算量

辺を切ることは、その子を根とする部分木区間を親側から切り離すことに対応。
部分木区間は互いに離れるか包含し合うため、開始時刻順に並べて
スタックで包含を処理する。残った区間の集約値はセグメント木から得る。

頂点数を $n$、切る辺の入力数を $k$ とする。構築 $O(n)$、更新 $O(\log n)$、
切断辺があるなら、異なる切断辺数を $C$ として照会 $O(k\log k+C\log n)$。切断辺を指定しない照会は $O(\log n)$（$n=1$ では定数）。
常駐領域は $O(n)$、問い合わせ中の追加領域は出力を含め $O(k)$（切断辺がなければ定数）。
値の保存と演算・コピーを定数時間として数える。

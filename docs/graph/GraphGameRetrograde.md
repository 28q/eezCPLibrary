---
title: 有向ゲームグラフの勝敗と手数
documentation_of: ../../daily/graph/GraphGameRetrograde.hpp
---

有向グラフ上で交互に現在頂点を行き先へ移すゲームに対し、各開始頂点から手番側が勝ち・負け・引き分けのいずれかを求める。

行き先がないプレイヤーが負け、無限に続けば引き分けとする。引き分け頂点からは両プレイヤーが引き分けを維持できる。勝てる側は勝利までの手数を最小にし、負ける側は敗北までの手数を最大にする。

## 問題例

手を往復できるボードゲームで、開始マスごとに先手が勝てるか、最短で何手か、引き分けなら維持する手を求める。

## API

`solve_graph_game(graph)` に有向隣接リストを渡す。
頂点順の結果列を返す。空グラフは空列。自己ループ・平行辺を許し、範囲外の行き先は `std::out_of_range`、頂点数が `INT_MAX` を超える場合は `std::length_error`。

- `outcome`: 手番側の `win, lose, draw`。
- `plies`: この手数規則で終局までにかかる遷移回数（1 プレイヤーの移動を 1 手と数える）。終局頂点は 0、引き分けは `-1`。
- `next`: 次に移動する頂点 ID（辺 ID ではない）。勝ちでは最短で勝つ遷移、負けでは最長まで粘る遷移、引き分けでは引き分けを維持する遷移を一つ返す。終局頂点では `-1`。勝ち・負けの同着時に最小 ID となる保証はない。引き分けでは入力の隣接リストで最初に現れる引き分け頂点を選ぶ。

## 計算量

時間・領域 $O(N+M)$。終局を負けと置き、逆辺を用いて確定手数の昇順に伝播する。負けに進める頂点は勝ち、全ての行き先が勝ちに確定した頂点は負け、残りは引き分け。

```cpp
#include "daily/graph/GraphGameRetrograde.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1,2},{},{2} };
    auto a=eez::daily::solve_graph_game(g);
    using O=eez::daily::GraphGameOutcome;
    return !(a[0].outcome==O::win && a[0].plies==1 && a[2].outcome==O::draw);
}
```

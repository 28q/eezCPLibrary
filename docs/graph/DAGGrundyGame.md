---
title: DAG 上の Grundy 数と必勝手 (DAGGrundyGame)
documentation_of: ../../daily/graph/DAGGrundyGame.hpp
---

有向非巡回グラフと各駒の位置が与えられる。毎手一つの駒を有向辺に沿って動かし、動かせない側が負けるとき、勝敗と勝てる次の一手を求める。

## 問題例

別々の状態にある複数の駒から一つを選んで動かすゲームで、相手を必敗状態へ移す駒と遷移を求める。

## API

- `DAGGrundyGame(n,edges)`: 頂点数と有向辺の端点列。平行辺を許すが、自己ループを含む閉路は std::invalid_argument。負の頂点数も同じ例外。範囲外の端点や照会頂点は std::out_of_range。
- `grundy(v)` は頂点 $v$ の Grundy 数。`values()` は頂点 ID 順の列。
- `reducing_move(v,target)`: target は頂点番号ではなく移動先に求める Grundy 数。現在値より小さければその値に移す `{to,edge}` を返し、それ以外は `nullopt`。
  現在より大きい値への辺があっても、Grundy 数を厳密に下げる場合だけを扱う。同じ目標値へ進める辺が複数なら入力 ID が最小の辺です。
- `nim_sum(tokens)`: 駒の位置列から得られる XOR。0 が必敗。
- `winning_move(tokens)`: `{token,from,to,edge}`（駒の添字・移動元・移動先・入力辺 ID）。XOR を $0$ にでき、かつ Grundy 数を下げられる駒のうち最初の駒を選びます。必敗なら `nullopt`。
- 各駒は独立し、同じ頂点に複数置ける。駒が一つもなければ XOR は 0 で、必勝手なし。最後に動けない側が負ける通常規則に限る。

## 計算量

構築・領域 $O(N+M)$、Grundy 数・指定の減少手 $O(1)$、直和の XOR・必勝手 $O(K)$。
$N,M$ は頂点数・辺数、$K$ は駒数です。各頂点で Grundy 数より小さい値への辺を一つずつ記録します。 C++20、AVX2 不要です。

各頂点の Grundy 数を遷移先に現れない最小の非負整数として逆トポロジカル順に求める。直和では XOR が 0 になる手を選ぶ。

```cpp
#include "daily/graph/DAGGrundyGame.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> moves{ {2, 1}, {2, 0}, {1, 0} };
    const DAGGrundyGame game(3, moves);
    const std::vector<int> tokens{2, 1};
    const auto winning = game.winning_move(tokens);
    assert(winning && winning->token == 0 && winning->to == 1);
}
```

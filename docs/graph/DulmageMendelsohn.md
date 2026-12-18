---
title: 二部グラフのダルメージ・メンデルソーン分解 (DulmageMendelsohn)
documentation_of: ../../daily/graph/DulmageMendelsohn.hpp
---

二部グラフが与えられる。余り得る頂点を含む左右の不均衡ブロックと、完全マッチングを持つ中核ブロックを求める。

## 問題例

非零パターンだけから疎な長方形行列の行・列を並べ替え、ブロック上三角構造を抽出する。

## API

- `dulmage_mendelsohn(nl,nr,edges)`: 左右の頂点数と、左右別々に 0 始まりの端点を受け取る。
- `matching`: 最大マッチング一つの入力辺 ID。`left_block`・`right_block`: 各頂点のブロック ID。
- `blocks[i]` は `left` と `right` に頂点 ID の列を持つ。各入力辺の左ブロック ID は右ブロック ID 以下。
- 最初の `RightDeficient` には右側で未マッチになり得るすべての頂点と、その左の隣接頂点を入れる。
- 最後の `LeftDeficient` は逆側。中央の `Balanced` は個別に完全マッチングを持つ。不均衡領域が空なら対応するブロックはない。
- 平行辺は matching の入力 ID では区別するが、重複で到達構造は変わらない。頂点のない側も許し、左右とも空なら全出力が空。
- 中核ブロックのうち順序に制約がないものの並びは未規定。不均衡ブロックは同じ側の非連結な領域をまとめたもので、各ブロックが連結とは限らない。

## 計算量

時間 $O((N+M)\sqrt{N+1})$、領域 $O(N+M)$。
$N$ は左右の頂点数の和、$M$ は辺数です。 C++20、AVX2 不要です。

最大マッチングの交互グラフで未マッチ頂点から届く領域を分け、残りを強連結成分に分解する。

```cpp
#include "daily/graph/DulmageMendelsohn.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{ {0, 0}, {1, 0}, {2, 1} };
    const auto d = dulmage_mendelsohn(3, 2, e);
    assert(d.matching.size() == 2 && d.left_block[0] == d.left_block[1]);
    assert(d.blocks[d.left_block[2]].kind == DulmageMendelsohn::Balanced);
}
```

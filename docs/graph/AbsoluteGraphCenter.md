---
title: 辺の内部を含む無向グラフの絶対中心と最小直径全域木
documentation_of: ../../daily/graph/AbsoluteGraphCenter.hpp
---

非負重みの無向グラフ上で、指定された頂点までの最大距離を最小にする点を
求めます。頂点だけでなく、辺の内部に中心がある場合も扱います。
全頂点を対象にすると、得られた中心から最小直径全域木を構成できます。

```cpp
#include "daily/graph/AbsoluteGraphCenter.hpp"

int main() {
    using eez::daily::AbsoluteGraphCenter;
    std::vector<AbsoluteGraphCenter::Edge> edges;
    edges.push_back({0, 1, 5});
    AbsoluteGraphCenter graph(2, std::move(edges));
    auto t = graph.minimum_diameter_spanning_tree();
    if (!t || t->center.twice_radius != 5) return 1;
    return t->center.edge != 0 || t->center.twice_offset != 5;
}
```

## API

`eez::daily::AbsoluteGraphCenter(int n, std::vector<Edge> edges)`。
頂点番号・辺 ID は 0 始まり、`Edge` のフィールドは
`u, v, weight` です。重みは非負の `std::uint64_t` で、
重み 0・平行辺・自己ループを許す。0 重みの辺と自己ループの内部は追加候補として調べない（端点で同等以上の解が得られる）。頂点数は正（違反は `std::invalid_argument`）、辺数は `INT_MAX` 以下。

- `center(std::span<const int> terminals) const`:
  非空の頂点集合に対する絶対中心。`std::optional<Center>` を返し、
  指定頂点が異なる連結成分に分かれていれば `std::nullopt` です。
  同じ頂点を複数回指定しても結果は変わらない。空の指定は `std::invalid_argument`、範囲外の指定は `std::out_of_range`。
  指定頂点が同じ成分にあれば、指定されていない成分が別にあっても中心を返す。頂点で最適半径を達成できれば、辺の内部にも同じ半径の点があっても頂点を返す。
- `minimum_diameter_spanning_tree() const`:
  連結グラフの最小直径全域木。`Tree` には `center` と辺 ID の列
  `edges` が入り、木の直径は `center.twice_radius` です。
  グラフが非連結なら `std::nullopt` を返します。

`Center` の `twice_radius` は最適な最大距離の 2 倍です。
中心が頂点なら `vertex` が頂点番号で `edge=-1`、辺の内部なら
`vertex=-1` で `edge` が辺 ID、`twice_offset` がその辺の u 側端点からの
距離の 2 倍です。距離は符号なし 128 bit で扱い、丸めません。

各指定頂点から最短距離を求めます。辺上の点からある頂点への距離は、
辺の左右の端点を経由する二通りのうち短い方です。
端点での距離の組から、両側とも他の組以下になる組を除くと、
端点に対する距離の大小が逆順に並びます。
これを使い、増加する直線と減少する直線の上側包絡の最小値を調べます。

最小直径全域木は絶対中心からの最短路木です。
中心が辺の内部なら辺を分割した仮想頂点として求め、
最後に仮想頂点を取り除き、必要な場合は元の辺でつなぎます。
参考: [Hakimi](https://doi.org/10.1287/opre.12.3.450),
[Hassin・Tamir](https://www.tau.ac.il/~hassin/diameter_95.pdf)。

$N$ 頂点、$M$ 辺、重複込みの指定数 $P$、異なる指定頂点数 $K$ とし、$X=N+M$ とする。グラフ構築は時間・保持領域とも $$O(N+M)$$。以下は構築後に一回照会する費用で、重複を除くためのソート費用も含む。異なる指定頂点数は $K\le N$ のため、頂点ごとの整列と辺の走査もこの上界に含まれる。
時間 $$O(P\log P+KX\log X)$$、ピーク領域 $$O(P+NK+X)$$。$P=1$ の整列、$X=1$ のグラフ処理はそれぞれ定数時間。全頂点の最小直径全域木では $P=K=N$ で、復元の最短路探索もこの上界に含む。GCC / Clang の非標準 128 bit 整数を使いますが、
SIMD は不要です。

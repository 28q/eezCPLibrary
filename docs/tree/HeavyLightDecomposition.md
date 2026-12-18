---
title: パスの順序と根変更に対応する Heavy-Light 分解
documentation_of: ../../daily/tree/HeavyLightDecomposition.hpp
---

木とパスの両端、または部分木の根に対して、対応する頂点・辺の位置を連続した区間に分ける。
パスの区間は始点から終点の順に得られる。集約のデータ構造は含まないため、必要ならセグメント木などを組み合わせる。

```cpp
#include "daily/tree/HeavyLightDecomposition.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    edges.emplace_back(0, 2);
    eez::daily::HeavyLightDecomposition h(3, edges);
    std::vector<int> path;
    h.for_each_path(2, 1, [&](auto s) {
        for (int i = 0; i < s.r - s.l; ++i)
            path.push_back(h.vertex_at(s.reversed ? s.r - 1 - i : s.l + i));
    });
    return path != std::vector<int>{2, 0, 1};
}
```

## API

`eez::daily::HeavyLightDecomposition(int n, span<const pair<int,int>> edges, int root=0)`。
無向辺と基準の根を渡します。頂点番号・位置は 0 始まりです。
$N=0$ では辺なし・`root=0` で構築できますが、頂点の照会はできません。
`size()` は頂点数です。

- `position(v)` / `vertex_at(i)`: 頂点と平坦化された位置を相互変換します。
- `parent(v)` / `depth(v)`: 基準の根での親（根なら −1）と深さ。
- `lca(u,v)`: 基準の根での最小共通祖先。
- `ancestor(v,k)`：$v$ の $k$ 個上の祖先。$k=0$ なら $v$、存在しなければ $-1$。
- `kth_on_path(u,v,k)`：$u$ から $v$ へ $k$ 辺進んだ頂点。$k=0$ なら $u$、終点を超えれば $-1$。
  いずれも負の $k$ や範囲外の照会頂点は `std::out_of_range`。
- `subtree(v)`: 基準の根での v の部分木を半開区間 `[l,r)` で返します。
- `for_each_path(u,v,emit,edges=false)`: u から v へのパスを、
  `emit(Segment{l,r,reversed})` で始点から順に列挙します。
  `reversed` が真なら、その区間の中は `r-1` から `l` の順です。
  辺モードでは基準の根での子頂点の位置に辺を置き、パスから最小共通祖先の位置だけを除きます。
  $u=v$ の辺モードでは `emit` を呼びません。
- `for_each_rerooted_subtree(v,root,emit)`: 問い合わせごとに根を指定し、
  v の部分木を基準位置の最大二つの互いに素な半開区間として
  `emit(l,r)` で返します。構築のやり直しは不要です。
  列挙するのは**頂点**の位置です。辺モードはなく、基準の根に従う辺の位置をそのまま集約すると、部分木の外につながる辺を含む場合があります。

例えば関数合成なら、各区間の前向き・後ろ向きの両方をセグメント木に持ち、
`reversed` に応じて選んで、列挙順に合成します。
根変更後の部分木は、通常の部分木、木全体、
または新しい根へ向かう一つの子部分木の補集合です。

## 計算量

構築は時間・領域 $O(N)$。深い木でも再帰は使いません。
頂点数・位置変換・親・深さ・通常の部分木は $O(1)$。
それ以外の照会は $O(\log N)$（$N=1$ は定数時間）、パスの区間数も同じ上界です。
コールバック内で行うデータ構造の操作時間は含みません。

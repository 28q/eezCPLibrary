---
title: 点の追加・削除と凸包の面積・接線・支持点 (DynamicConvexHull)
documentation_of: ../../fast/geometry/DynamicConvexHull.hpp
---

空集合に整数点を 1 個ずつ追加・削除し、その場で凸包を調べます。座標の事前登録は不要です。
例えば、各操作後に面積を出力する問題では `area2()` だけで済みます。
外部の点から見える辺の両端は `tangents(q)`、直線の集合からある x で最小の直線を探すには
係数 (a,b) を点として登録して `minimum(x,1)` を使えます。
整数区間でどの直線が最適になるかまとめて列挙するには [IntegerLineEnvelope](https://28q.github.io/eezCPLibrary/fast/geometry/IntegerLineEnvelope.hpp.html) を使えます。

更新が多い場合は、[AmortizedDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html) で挿入・削除を償却 O(log N) にできます。既定の支持点・接線は O(N^(1/8) log N) です。

```cpp
#include "fast/geometry/DynamicConvexHull.hpp"
#include <cassert>

int main() {
    using Hull = eez::fast::DynamicConvexHull;
    using P = Hull::Point;
    Hull h;
    h.insert({0,0});
    h.insert({4,0});
    h.insert({0,4});
    h.insert({1,1});
    assert(h.area2() == 16 && h.hull_size() == 3);
    assert(h.locate({1,1}) == Hull::Location::inside);
    assert(h.maximum(1,1) == P(0,4));  // x+y = 4 の同点は辞書順
    auto [a,b] = *h.tangents({4,4});
    assert(a == P(0,4) && b == P(4,0));
    assert(h.intersects(1,1,4));
    h.erase({4,0});                   // 内部にあった (1,1) が頂点になる
    assert(h.area2() == 4 && h.kth(1) == P(1,1));
    auto [prev,next] = *h.neighbors({1,1});
    assert(prev == P(0,0) && next == P(0,4));
}
```

## API

`eez::fast::DynamicConvexHull` の `Point` は `std::pair<std::int32_t,std::int32_t>`、
`Wide` は符号付き 128 bit 整数です。点は問い合わせも含めて符号付き 32 bit 全域を使えます。
同一座標を何個でも登録でき、総数は int に収めてください。N は現在の異なる座標数、
H は辺の途中の点を除く頂点数。空間は O(N) です。

| 操作 | 結果 | 最悪時間 |
| --- | --- | --- |
| `insert(p)` / `erase(p)` | 1 個追加 / 1 個削除。削除できたときだけ true | O(log² N) |
| `count(p)` | p の多重度 | O(log N) |
| `size()` / `empty()` | 重複込みの点数 / 空か | O(1) |
| `area2()` / `hull_size()` | 面積の 2 倍 (Wide) / 頂点数 | O(1) |
| `maximum(a,b)` / `minimum(a,b)` | ax+by を最大 / 最小にする点。同点は辞書順最小、空なら nullopt | O(log N) |
| `intersects(a,b,c)` | 直線 ax+by=c と凸包に共有点があるか。接触を含む | O(log N) |
| `locate(q)` | `Location::outside`、`boundary`、`inside` のいずれか | O(log N) |
| `tangents(q)` | 外部点 q からの接点対。空集合・内部・境界なら nullopt | O(log N) |
| `kth(k)` | 辞書順最小から反時計回りで 0 始まりの第 k 頂点。範囲外なら nullopt | O(log N) |
| `neighbors(p)` | 反時計回りで p の直前・直後の頂点。頂点でないか H < 2 なら nullopt | O(log N) |
| `vertices()` | kth と同じ順の頂点列。末尾に始点を繰り返さない | O(H log N) |

凸包の頂点列挙は $N\le1$ なら定数時間。

- a,b は符号付き 64 bit、c は Wide。`intersects` では (a,b) ≠ (0,0) とします。
- 接点対 (u,v) は全点 p に対して外積 (u−q)×(p−q) ≥ 0、(v−q)×(p−q) ≤ 0 を満たします。
  接線が辺に重なる場合は q に近い端を選びます。
- 1 点や線分の内部判定は境界までです。全点が共線なら両端だけを残し、各端の前後はともに他方の端です。
  外部点も同じ直線上なら接点対は同じ端を 2 回返します。空集合の面積は 0 です。
- あらかじめ座標が分かり、境界上の全 ID や凸層が必要なら [ActiveHull](https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html)、
  更新がなければ [ConvexPolygonIndex](https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html) も使えます。

## 仕組みと計算量

Jacob・Brodal の [Dynamic Planar Convex Hull](https://arxiv.org/abs/1902.11169) の問い合わせと、
§1.1 で紹介される Overmars–van Leeuwen の分割統治を参考にしています。
同論文の定理 1 は更新が償却 O(log N) です。この実装は左右を辞書順で分ける AVL 木を採用し、
更新は最悪 O(log² N) です。

### 左右の凸鎖をつなぐ辺

異なる座標を葉に置きます。下側の凸鎖を左から右にたどると、左の子の接頭部、共通接線上の辺
(a,b)、右の子の接尾部の順になります。上側も同様です。各節点にはこの橋と集計用の差分だけを持ちます。
共線の場合は最も外側の接点を採用します。

辞書順を水平座標の順にするため、正の無限小 ε で x′ = x + εy と考えます。
向きは保存され、垂直辺も同じ計算で扱えます。分割位置 s を右の子の最小点とし、傾き t に対して
各子で y − s.y + (s.x′ − x′)t の最小値を取ると、左の値 F は狭義増加、右の値 G は非増加です。
F(t) = G(t) が共通接線を与えます。

子の候補辺の傾きを u,v とすると、辺上の点から F(u),G(v) を直接計算できます。
u < v かつ F(u) < G(v) なら F(u) < G(u) なので左の子で u より大きい傾きに絞れます。
u < v かつ F(u) ≥ G(v) なら F(v) > G(v) なので右の子で v より小さい傾きに絞れます。
u ≥ v の場合も同様に片方を 1 段降り、等号では外側の端を残します。片方が葉なら外積で判定できます。
各橋の探索は O(log N)、更新経路と回転で作り直す橋は O(log N) 本です。
古い橋の両端の間で、その橋に隠れる点が変わった場合は、その鎖の変更を祖先に伝える必要がありません。

傾きと高さの比較は分母を払って行います。高さの分子は外積になり ε が消えます。
分母の dx + εdy を掛けた結果は定数項が 0 のときだけ ε の係数を比較します。
座標差は絶対値が 2³² 未満で、比較に現れる 3 次の式は絶対値が 2⁹⁸ 未満です。

### 順位と面積

鎖の先頭から点 p までの辺数と、各辺 (u,v) の外積 u×v の和を組にしたものを P(p) とします。
左の子に残る点はそのまま、右の子に残る点は P(p) に
**左の P(a) + (1, a×b) − 右の P(b)** を足すと親での値になります。
橋の探索で右に降りるたびに差分を加えれば、両端の P も同時に求まります。
根から最右点まで 1 回降りて上下の総和を保存します。辺数の和が頂点数（空・1 点は別扱い）、
下側から上側を引いた外積和が面積の 2 倍です。

### 接線と支持点

下側の鎖で外部点 q から見える辺は、左から右に向けた辺に対し q が厳密に右側にあるものです。
辺の延長を q の水平座標で評価した高さは、q の左側では増加し、右側では減少します。
このため見える辺は連続し、q の左右で境目をそれぞれ二分探索できます。
上側では符号を逆にします。q が左右の端より外にあれば両鎖から 1 点ずつ、
端の間にあれば q がはみ出す側の鎖から 2 点を取ります。
祖先で切り落とされた辺は探索区間から除きます。支持点は目的関数に応じて上下を選び、
橋の両端の値を比較して最適点のある子だけをたどります。

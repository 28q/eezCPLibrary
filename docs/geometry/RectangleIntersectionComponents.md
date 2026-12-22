---
title: 長方形の交差グラフの連結成分と全域森
documentation_of: ../../fast/geometry/RectangleIntersectionComponents.hpp
---

## 問題

軸に平行な長方形が $N$ 個与えられる。各長方形を頂点とし、交差する2つの長方形を辺で結ぶ。このグラフの連結成分を求め、実際に交差するペアだけからなる全域森を返す。

交差の定義は選択できる。閉区間モードでは辺・角での接触も含み、点や線分に退化した長方形も頂点として扱う。正の面積モードでは、重なりの面積が正のときだけ辺を張り、退化入力は孤立頂点にする。

## API

`R = eez::daily::IntersectionRectangle`、`M = eez::daily::RectangleIntersectionMode`、`B = eez::fast::RectangleComponentsBackend` とする。

| 項目 | 意味 |
| --- | --- |
| `R{xl,xr,yl,yr}` | 横・縦それぞれの符号付き64ビット端点。 |
| `rectangle_intersection_components(rect,mode,backend,report_budget)` | `eez::fast` 内の関数。既定値は `M::closed, B::automatic, 0`。 |
| `M::closed / M::positive_area` | 接触を含む / 正の面積の重なりだけ。 |
| `result.component_of[i]` | 頂点 `i` が属する連結成分の、最も小さい元の入力番号。 |
| `result.component_count` | 連結成分の個数。 |
| `result.forest_edges` | 全域森の辺。各ペアは、実際に重なる元の入力番号2つ。 |
| `result.backend` | 選ばれた方式（`report_pairs` または `interval_tree`）。 |

`B::automatic` では、まず交差ペアを逐次列挙し、予算を超えた場合だけ区間木方式へ切り替える。途中で見つかった全域森は保持する。予算は成功した併合の回数ではなく、調べた交差ペアの数。0なら、有効な長方形数を $V$ として $\max(1024,8V)$。密だと分かっていれば `B::interval_tree` で列挙を省略できる。少数と分かっていれば `B::report_pairs` で列挙だけを行う。固定方式では予算を使わない。

端点が逆順なら `std::invalid_argument`。長方形数は `INT32_MAX / 2` 以下。座標そのものの加減算は使わない。全域森は一意とは限らないが、成分の代表番号は変わらない。

## 計算量と仕組み

長方形数 $N\ge2$、実際の交差ペア数 $X$ とする。長方形が高々1個なら時間・領域は定数。交差の列挙だけを使う場合、時間は $O((N+X)\log N)$。ペアを全て保存せず、見つけた順に Union-Find に渡す。

区間木方式の時間は $O(N\log N\alpha(N))$、追加領域は $O(N)$。$\alpha$ は Union-Find の逆 Ackermann 関数。自動選択では設定した予算を $B$ として、切り替え前に $O((N+\min(X,B))\log N)$ の時間を使う。既定予算は $O(N)$。

縦座標の区間木の各節点で、その区間を全部覆う長方形と、区間の一部だけに入る長方形を分ける。全部覆う長方形同士や、全部覆う長方形と一部に入る長方形の交差は、横座標だけで判定できる。交差する2つの長方形には、必ず両方が訪れ、片方が全部を覆う節点がある。

節点ごとに、全部覆う長方形の横区間を一掃して、横方向の連結成分を求める。一部に入る長方形が交差するのは、その連続した列。列内の隣接成分を初めて結ぶときだけ辺を追加し、削除可能な後続要素検索で済んだ箇所を飛ばす。実際に重なる長方形を辺の端点に選ぶため、Union-Find の代表点が離れていても誤った辺を返さない。区間木は深さごとに処理し、前の深さの配列を保持しない。

## 使用例

~~~cpp
#include "fast/geometry/RectangleIntersectionComponents.hpp"
#include <cassert>
#include <vector>
int main() {
    using R = eez::daily::IntersectionRectangle;
    using M = eez::daily::RectangleIntersectionMode;
    std::vector<R> rects{ {0, 2, 0, 2}, {2, 4, 1, 3}, {7, 8, 0, 1}};
    auto closed = eez::fast::rectangle_intersection_components(rects, M::closed);
    auto area = eez::fast::rectangle_intersection_components(rects, M::positive_area);
    assert(closed.component_count == 2 && closed.component_of[1] == 0);
    assert(closed.forest_edges.size() == 1);
    assert(area.component_count == 3 && area.forest_edges.empty());
}
~~~

## 実測

`benchmarks/rectangle_intersection_components.cpp` で、既存の出力依存の交差列挙と Union-Find の組合せを比較した。GCC 14、`-O3 -mno-avx -mno-avx2`、全て前処理込みの交互5回の中央値。各方式で全成分ラベルが一致することを確認した。

| 入力 | 逐次列挙 | 自動選択 | 区間木固定 |
| --- | ---: | ---: | ---: |
| 12,000長方形、互いに別の密な2群（1,800万交差） | 385.76 ms | 13.53 ms | 8.75 ms |
| 19,000長方形、端点をずらした密な2群 | 2,292.85 ms | 91.69 ms | 79.61 ms |
| 48,000長方形、横方向に互いに離れている | 22.68 ms | 20.57 ms | 63.44 ms |
| 48,000長方形、隣同士だけが交差する鎖 | 29.12 ms | 30.54 ms | 53.19 ms |

疎な入力では区間木の構築が割高になる。列挙の試行は密な入力で多少の負担になるが、自動選択なら疎な入力でその構築を避けられる。

## 参考文献

- [Imai–Asano, Finding the connected components and a maximum clique of an intersection graph of rectangles in the plane (1983)](https://doi.org/10.1016/0196-6774(83)90012-3)。長方形の連結成分には $O(N\log N)$ の既知アルゴリズムがある。ここでは全域森の実辺を生成する区間木方式を使う。

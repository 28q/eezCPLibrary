---
title: 二次元座標の半順序における最大重み下方閉集合
documentation_of: ../../fast/optimization/DominanceDownset.hpp
---

## 問題

座標と符号付き重みを持つ点の列が与えられる。点 $(x,y)$ を選んだら、$$x'\le x$$ かつ $$y'\le y$$ であるすべての点 $$(x',y')$$ も選ぶ。この条件のもとで、選んだ点の重みの和を最大にする。

点ごとに、選択必須・選択禁止を指定できる。同じ座標の点は、すべて選ぶかすべて選ばないかのどちらか。点は座標で並べ替えて渡す必要はない。

例えば、左右に進むほど高さが下がる境界の下側を選び、選ばれた点の利益と費用を最大化する問題として使える。点を選ぶ個数に制約を付ける問題ではない。

## API

`eez::fast::DominanceDownset` を使う。

| 項目 | 意味 |
| --- | --- |
| `Point{x,y,weight,rule}` | 座標と重みは符号付き64ビット。規則は `Requirement::free`（既定）、`include`（必須）、`exclude`（禁止）。 |
| `solve(points)` | 最適な選択を返す。必須・禁止が両立しない場合は `std::nullopt`。 |
| `result.weight` | 最大の重みの和。符号付き128ビット。 |
| `result.included` | 選んだ点の番号。0始まり、昇順。 |
| `result.staircase` | $x$ の昇順の `Step{x,max_y}`。その $x$ では $y\le\text{max_y}$ の点を選ぶ。 `max_y` が空ならその列の点を選ばない。 |

最大値を達成する集合が複数あれば、そのすべてに含まれる点だけを選ぶ。この共通部分も最適解になる。空入力では重み0、空の集合と境界を返す。点数は `INT_MAX/2` 未満。

## 計算量と仕組み

点数 $N\ge2$ で、時間 $O(N\log N)$、領域 $O(N)$。点が高々1個では定数時間・領域。座標の広さや、点がない格子の数には依存しない。

選択する点は、$x$ ごとの $y$ の上限で表せる。上限を $x$ が増えるにつれて下げていくと、南西閉包になる。DPでは、次の列が要求する高さ以上に前の列を置いた場合の最適値を管理する。

同じ $x$ の観測された高さで上限の候補を区切ると、各区間で加える重みは一定になる。前のDPは上限に関して単調なので、加算後も区間内では単調。右から区間を処理し、右側の最適値より小さい末尾だけを区間代入で置換すると、次のDPが得られる。区間加算・代入・最初の違反箇所の探索には既存の [LazySegmentTree](https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html) を使う。

禁止された高さ以上は候補から除き、必須の高さ以上を選べることを確かめる。復元に必要なのは、区間代入を行った範囲と元になった高さだけなので、記録数は $O(N)$。

## 使用例

~~~cpp
#include "fast/optimization/DominanceDownset.hpp"
#include <cassert>
#include <vector>

int main() {
    using Downset = eez::fast::DominanceDownset;
    const std::vector<Downset::Point> points{
        {0,0,-2}, {1,1,8}, {0,1,-3}, {2,-1,4},
        {2,2,100,Downset::Requirement::exclude},
    };
    const auto r = Downset::solve(points);
    assert(r && r->weight == 7);
    assert(r->included == std::vector<int>({0,1,2,3}));
}
~~~

## 計測

$x$ と $y$ の圧縮座標の全組を走査するDPと比較した。比較側は最大値のみ、本実装は境界と選んだ点も復元し、費用と制約を別に検証した。GCC `-O3 -mno-avx -mno-avx2`、前処理込み、5回の中央値（ms）。

| 入力 | 点数 | 圧縮格子を走査 | 本実装 |
| --- | ---: | ---: | ---: |
| どちらの座標もすべて相異なる | 14,000 | 567.60 | 21.95 |
| 座標が広く分布、必須・禁止あり | 10,000 | 185.55 | 10.26 |
| $x$ が最大900種類、$y$ が最大360種類 | 24,000 | 6.27 | 20.15 |
| 座標が300×300に集中 | 90,000 | 22.83 | 61.15 |
| 小規模 | 64 | 0.0075 | 0.0184 |

圧縮格子が小さい場合は、全格子を走査する単純なDPが速い。計測用コードは `benchmarks/dominance_downset.cpp`。

## 参考

- [Koo・Moschetti, Near-Linear Time Maximum Weight Clique for Objects Inscribed in a Circle](https://arxiv.org/abs/2611.37563) — 重み付き二色点の階段状の境界を扱う部分（Lemma 9、Theorem 6）。この実装は、1組の入力全体に対する弱い南西閉包を解き、必須・禁止と最適な点集合の復元を加えたもの。

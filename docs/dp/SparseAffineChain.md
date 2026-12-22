---
title: 2列の候補位置からギャップ罰則付き最大得点の増加列を選ぶ
documentation_of: ../../fast/dp/SparseAffineChain.hpp
---

## 問題

2列の対応候補として、座標と得点を持つ点 $ (x_i,y_i,w_i) $ が $R$ 個与えられる。両座標が狭義増加する順に点を選び、**得点の和から飛ばした位置の罰則を引いた値**を最大化する。

- 連続して選んだ点の間で、一方の列の位置を $g$ 個飛ばしたとする。その列の罰則は $g=0$ なら $0$、それ以外は $o+(g-1)e$。行と列で別々の $o,e$ を使い、両方の罰則を足す。
- 最初の点より前と最後の点より後に罰則はない。何も選ばないと得点は $0$。負の得点の点も、2つの長いギャップを防ぐ「つなぎ」として有用な場合がある。
- 候補にない組をマッチ・置換することはできない。全位置での置換を許す通常の文字列アラインメントなら [大域版](https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html)・[局所版](https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html) を使う。

## API

`eez::fast::SparseAffineChain` の `solve(anchors, row_gap, col_gap, restore=true)` が最大得点と選択した点の列を返す。

| 型・フィールド | 意味 |
| --- | --- |
| `Anchor{row,col,score}` | 座標は非負の `int64_t`、得点は符号付き `int64_t`。入力順は任意。重複座標も可。 |
| `Gap{open,extend}` | それぞれ一方の列の $o,e$。ともに非負の `int64_t`。 |
| `Result::score` | 最大得点（符号付き128ビット整数）。 |
| `Result::anchor_ids` | 最適な点列を入力時の0始まり番号で、選ぶ順に返す。`restore=false` なら空。 |

C++20、128ビット整数に対応するGCC/Clang向け。座標・罰則が負なら `std::invalid_argument`、点数が `INT_MAX` 以上なら `std::length_error`。全候補に正の得点がなければ空列を返す。

## 計算量と仕組み

時間 $O(R\log R)$、領域 $O(R)$（座標上限には依存しない）。各点で全先行点の寄与を試すと $O(R^2)$。

点 $p=(u,v)$ で終わる最適得点を $D(p)$ とする。現在の点 $(x,y)$ に移るとき、行・列ごとに「隣接」か「1個以上飛ばす」かの4通りに分ける。各場合の中で先行点の寄与順は $D(p)+e_xu+e_yv$ の大小順と一致する。2行以上前は列ごとの最大値と Fenwick 木の区間最大、直前の行は列ごとの最大値と走査中の累積最大から調べる。同じ行の点を先行点に入れない。各候補の実際の罰則と0（新しく開始）とを比較すればよい。

両軸とも $o=e$ なら隣接の場合も同じ一次式となり、Fenwick 木1本に簡約する。全点が同じ行または列なら最大得点の1点を選ぶ。ごく小さい入力は二重ループを使う。

## 使用例

~~~cpp
#include "fast/dp/SparseAffineChain.hpp"
#include <cassert>
int main() {
    using S = eez::fast::SparseAffineChain;
    std::vector<S::Anchor> a{ {0,0,10}, {2,2,10}, {1,1,-1}, {4,0,5} };
    auto r = S::solve(a, {10,1}, {10,1});
    // 0→2→1 は両軸とも連続。途中の -1 を払っても 10-1+10=19。
    assert(r.score == 19 && r.anchor_ids == std::vector<int>({0,2,1}));
}
~~~

## 速度の目安

`benchmarks/sparse_affine_chain.cpp` で、同一得点を返す符号付き64ビットの二重ループと比較（復元なし、ソート込み）。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、交互5回の中央値。入力と環境で比は変わる。

| 候補点数・分布 | 二重ループ | 本実装 |
| --- | ---: | ---: |
| 4,096・広く散った座標 | 39.98 ms | 1.39 ms |
| 4,096・座標が密集 | 27.61 ms | 1.37 ms |
| 4,096・両軸の罰則が線形 | 39.54 ms | 1.54 ms |
| 16・小さい入力 | 0.27 µs | 0.67 µs |

候補点を列の全位置対から生成する時間は含まない。候補が密なら、疎な入力についての利点は期待できない。

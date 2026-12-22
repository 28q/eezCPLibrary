---
title: 直交閉路の点包含・符号付き巻き数
documentation_of: ../../fast/geometry/OrthogonalWindingIndex.hpp
---

## 問題

頂点の順に向きが付いた、軸平行な閉路が複数与えられる。その後に 1 点ずつ与えられる問い合わせに対して、境界上かどうかと、境界外なら全閉路の符号付き巻き数を求める。

反時計回りに 1 周する単純な閉路の内部は \(+1\)、逆向きなら \(-1\)。穴・重なり・自己交差も扱う。
巻き数が非零の領域と奇数の領域は区別できる。同じ向きの輪郭が 2 枚重なった部分では前者だけが内部になる。

## API

- `eez::fast::OrthogonalWindingIndex I(walks)`：`span<const vector<Point>>` を一度前処理する。`Point{x,y}` の各座標は符号付き 64 ビット整数。各閉路の末尾から先頭にも 1 辺を張る。
- `I.query(p)`：いずれかの辺上なら `nullopt`、そうでなければ巻き数を `int64_t` で返す。向きが逆の辺が同じ場所を通っても境界は消えない。
- `I.locate(p, rule)`：`Location::boundary`、`inside`、`outside` のいずれかを返す。既定の `Fill::nonzero` は巻き数が非零なら内部。`Fill::even_odd` は巻き数が奇数なら内部。
- 空の閉路は無視する。重複頂点・長さゼロの辺を許すため、1 頂点だけの閉路でもその点は境界。閉じる辺も含め、斜めの辺があれば `invalid_argument`。

~~~cpp
#include "fast/geometry/OrthogonalWindingIndex.hpp"
#include <cassert>
int main() {
    using Index = eez::fast::OrthogonalWindingIndex;
    using Ring = std::vector<Index::Point>;
    const Ring rings[]{
        { {0,0},{8,0},{8,8},{0,8}}, // 外周：反時計回り
        { {2,2},{2,6},{6,6},{6,2}}  // 穴　：時計回り
    };
    const Index index(rings);
    assert(index.query({1,1}) == 1);
    assert(index.query({3,3}) == 0);
    assert(index.locate({2,3}) == Index::Location::boundary);
}
~~~

## 計算量・仕組み

全閉路の合計の辺数を \(E\)、閉路の個数を \(R\) とする。構築は \(O(R+E\log E)\) 時間・\(O(E\log E)\) 空間、各問い合わせは \(O(\log E)\) 時間・追加 \(O(1)\) 空間（\(E<2\) の対数項は定数）。木のノード番号は 32 ビットで、収まらない場合は `length_error`。点座標間の積・差は計算しない。

境界判定は、同じ直線上の閉区間の和集合に対する二分探索で行う。境界以外の点に対しては、左方へ伸ばした水平半直線と縦辺の交差を数える。上向きは \(-1\)、下向きは \(+1\)、高さは下端を含み上端を含まない。縦辺の両端に逆符号の差分を置けば、問い合わせの高さ以下の差分和が各辺の寄与になる。

縦辺を左から追加し、異なる \(x\) ごとに差分木の版を保存する。問い合わせ点より左にある最後の版を二分探索し、圧縮した高さ順の累積和を求める。全辺を毎回走査する方法より前処理と記憶領域が大きいため、問い合わせが数件だけなら単純走査も選択肢になる。

参考：[Sarnak–Tarjan：永続探索木による平面点位置決定](https://research.ibm.com/publications/planar-point-location-using-persistent-search-trees)、[Hormann–Agathos：巻き数と偶奇規則](https://www.inf.usi.ch/hormann/papers/Hormann.2001.TPI.pdf)。ここでは直交辺の差分を経路コピーする。一般の平面分割の線形空間アルゴリズムを実装したものではない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定の 5 回中央値。縦辺と横辺を分けた配列の直接走査と比較し、両方とも構築時間を含む。全問い合わせの答えが一致することを別に確認した。

| 入力 | 辺数 | 照会数 | 直接走査 | この索引 |
|---|---:|---:|---:|---:|
| 離れた長方形 | 1,024 | 4 | 7.5 µs | 127 µs |
| 離れた長方形 | 1,024 | 2,000 | 1.75 ms | 0.71 ms |
| 離れた長方形 | 16,384 | 10,000 | 133 ms | 10.6 ms |
| 入れ子の長方形 | 16,384 | 10,000 | 165 ms | 15.8 ms |
| 交差する長方形 | 16,384 | 10,000 | 255 ms | 15.9 ms |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/orthogonal_winding_index.cpp)。前処理が得になる境目は頂点の配置や問い合わせ数に依存する。

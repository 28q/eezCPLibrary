---
title: 少数位置の仮置換による区間重み付き転倒数の差分
documentation_of: ../../fast/data-structure/SparseInversionEditIndex.hpp
---

## 問題

位置 $i$ に値 $a_i$ と重み $w_i$ を持つ列が与えられる。
各問い合わせで少数の要素を**仮に**置き換え、
区間 $[l,r)$ における重み付き転倒スコアの変化を求める。
スコアは、$l\le i<j<r$ かつ $a_i>a_j$ を満たす組の $w_iw_j$ の総和。
重みがすべて 1 なら通常の転倒数となる。

問い合わせはそれぞれ元の列から始まり、置き換えは次の問い合わせに残らない。
置換後の値を前処理の時点で登録する必要はない。

## API

`#include "fast/data-structure/SparseInversionEditIndex.hpp"`、名前空間は `eez::fast`。

- `SparseInversionEditIndex(records)`：`WeightedInversionRecord{value,weight}` の列、
  または `int64_t` の値の列。値だけなら重みをすべて 1 にする。
  値は符号付き 64 ビット、重みは符号付き 32 ビット。
- `score()`：元の列全体のスコア。
- `delta(l,r, edits)`：区間 $[l,r)$ の「置換後 − 置換前」。
  各指定は `SparseInversionEdit{index,replacement}`。同じ位置が複数回あれば最後だけを使う。
  編集位置はすべて $[l,r)$ 内に置く。区間の元のスコア自体は返さない。
- `score_after(edits)`：仮置換後の列全体のスコア。
- `swap_after(i,j)`：値と重みを組ごと交換した場合の全体スコア。同一位置は元のスコアを返す。
  `size()`、`get(i)` は元の列を参照する。

答えは符号付き 128 ビット整数。等しい値は転倒に含めない。負の重みやスコアも扱う。
空区間に対する編集なしの変化は 0。範囲外の位置・区間や区間の外への編集は `out_of_range`、
列長が `INT_MAX` を超える場合は `length_error`。元の列はコピーする。
この上限と重みの型の下では、旧・新の重み和の差も符号付き 64 ビットに収まり、
組の積を足し引きする途中でも符号付き 128 ビットを超えない。

~~~cpp
#include "fast/data-structure/SparseInversionEditIndex.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::fast;
    const std::int64_t a[]{3,1,2,0};
    const SparseInversionEditIndex index(a);
    const SparseInversionEdit edit[]{ {1,{-2,1}} };
    assert(index.score()==5 && index.score_after(edit)==4);
    assert(index.delta(1,4,edit)==-1);
    assert(index.swap_after(0,3)==0 && index.score()==5);

    const WeightedInversionRecord b[]{ {3,2}, {1,-1} };
    const SparseInversionEditIndex weighted(b);
    const SparseInversionEdit change[]{ {1,{1,3}} };
    assert(weighted.score()==-2 && weighted.score_after(change)==6);
}
~~~

## 仕組み

一つの位置を置き換える差分は、左にあるより大きな値の重みの和と、
右にあるより小さな値の重みの和から求める。元の列に対するこの照会に Wavelet Matrix を使う。

複数の置換では、両端がともに編集された組だけを補正する。
両端が旧・両端が新の寄与を足し、「片方だけ新」の 2 通りを引けばよい。
編集位置を左から走査し、旧値に旧重み、新値に負の新重みを加える Fenwick tree で
この補正をまとめて計算する。

## 計算量

列長 $N$、置換指定数 $K$ とする（同じ位置への指定も含む）。
小さい入力では対数項を少なくとも定数とする。

- 構築 $O(N\log N)$、領域 $O(N\log N)$。
- 差分と置換後スコアは $O(K(\log N+\log K))$、追加領域 $O(K)$。
- 1 組の交換は $O(\log N)$。`score()` は $O(1)$。

列を実際に更新しながら転倒数を管理する場合は、値を事前登録する
[DynamicInversionCount](https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html)
も使える。これは仮置換を扱う別の API。

## 実測

`benchmarks/sparse_inversion_edits.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）、前処理を含む。重みなしの比較先は実際の
`DynamicInversionCount` に置換候補を登録し、照会のたびに更新して元に戻す。
重み付きの比較先は圧縮と Fenwick tree で全転倒スコアを毎回作り直す。

| 列長・照会数・1 件の指定数 | 本実装 | 比較先 |
| --- | ---: | ---: |
| 110,000・12,000・7、重みなし | 344 | 2,895 |
| 20,000・550・12、重み付き | 26.9 | 1,394 |
| 42,000・6・42,000、全要素を置換 | 592 | 47.8 |

全体に近い数を書き換える場合は、差分ではなく全体を再計算する方が速い場合がある。

検索例：仮の交換、転倒数の差分、重み付き転倒数、weighted sparse inversion edits。

---
title: 重み付き重なりの最大値とヒストグラム区間内の最大長方形
documentation_of: ../../fast/optimization/WeightedIntervalOverlap.hpp
---

## 問題

重み $w_i\ge0$ を持つ半開区間 $[a_i,b_i)$ の集合が与えられる。各クエリ $[l,r)$ に対して、最も大きい重み付き重なり

$$
\max_i w_i\max\bigl(0,\min(b_i,r)-\max(a_i,l)\bigr)
$$

を求める。最大値が正なら、元の区間の番号と実際の重なりも返す。

幅1の棒の高さが与えられた場合は、任意の部分区間に入る最大長方形をまとめて求める用途にも使える。高さの種類数に制約はない。入力・クエリがすべて先に分かっている場合を扱う。

## 使用例

```cpp
#include "fast/optimization/WeightedIntervalOverlap.hpp"
#include <cassert>
#include <vector>

int main() {
    namespace W = eez::fast::weighted_overlap;
    std::vector<W::WeightedInterval> a{ {0,5,2}, {3,9,4} };
    std::vector<W::Interval> q{ {2,6}, {9,11} };
    auto ans = W::maximum(a,q);
    assert(ans[0].score == 12 && ans[0].record == 1);
    assert(ans[0].overlap.l == 3 && ans[0].overlap.r == 6);
    assert(ans[1].score == 0 && ans[1].record == W::no_record);
    std::vector<W::Coord> heights{ 2,1,4,4 };
    auto areas = W::histogram(heights,std::vector<W::Interval>{ {1,4} });
    assert(areas[0].score == 8);
}
```

## API

- `maximum(records, queries)`：`WeightedInterval{l,r,weight}` と `Interval{l,r}` を受け取り、クエリ順に `Result` を返す。座標・重みは符号付き64ビット整数。幅0・重み0は有効、負の重み・逆順の端点は `std::invalid_argument`。
- `Result::score` は符号付き128ビット整数。正なら `record` は元の入力の 0-indexed 番号で、同値なら最小番号。`overlap` は実際の共通部分。正の候補がなければ `{0,no_record,{0,0}}`。
- `histogram(heights,queries)`：すべての高さは非負、クエリは $[0,N)$ の範囲内の半開区間。返る `overlap` は最適な長方形の底辺、正の面積なら `record` は底辺内で最低高さを与える棒の番号。最適な底辺が複数ある場合はどれか一つを返す。

積は $(2^{64}-1)(2^{63}-1) < 2^{127}$ に収まるよう、座標を引く前に128ビットへ拡張する。

## 解法と計算量

1. $b_i\le r$ なら、クエリ右端の昇順に区間を入れる。左端 $l$ に対し、全区間が入る範囲では定数、左側が切れる範囲では $w_i(b_i-l)$ なので、区間追加に対応する Li Chao 木で最大を求める。
2. $a_i\ge l$ なら、左端の降順に対称な処理を行う。右端 $r$ に対して $w_i(r-a_i)$ と定数の区間を追加する。
3. 残りは区間がクエリを覆う。$a_i\le l$ を満たす順に追加し、$b_i\ge r$ の最大重みを逆順の Fenwick 木で求める。結果に $r-l$ を掛ける。

クエリ数 $Q\ge2$、区間数 $N$ として $O((N+Q)\log(N+Q)+N\log^2 Q)$ 時間、$O(N+Q)$ 領域。少数クエリでは直積走査も候補とし、概算で選ぶ。

ヒストグラムでは各棒の高さ以上が連続する最大区間をスタックで求め、その高さを重みにする。任意の最適長方形には最低の棒があるので、このどれかをクエリと重ねれば最適値が得られる。対応する最低の棒を返すために区間最小値を使う。準備は $O(N)$、追加の問い合わせは $O(Q\log N)$。クエリの幅の総和が小さい場合は、代わりに各クエリ内だけをスタックで処理する。

## 比較

同じ環境で5回の中央値、入出力データ生成を除く。各結果を比較した上で、準備と計算を含めて測った。GCC 14.2 C++20、`-O3 -DNDEBUG -mno-avx -mno-avx2`。再現用コードは `benchmarks/weighted_interval_overlap.cpp`。

| 入力 | 比較対象 | 比較対象 → 本実装 |
|---|---|---:|
| ランダム区間8,192 / Q=10,000 | 各区間との重なりを直接比較 | 495.9 → 38.3 ms |
| 高さ20,000 / 幅の広いランダム Q=4,500 | 各クエリに対する単調スタック | 416.1 → 24.3 ms |
| 高さ20,000 / 最大幅63の Q=4,500 | 同上 | 1.89 → 2.20 ms |
| ランダム区間128 / Q=4 | 直接比較 | 1.46 → 2.08 µs |

少数・短区間のクエリでは高速化にならない場合がある。動的変更やオンラインクエリは対象外。

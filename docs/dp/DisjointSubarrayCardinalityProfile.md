---
title: 互いに素な部分配列をちょうど k 個選ぶ最大和（全 k）
documentation_of: ../../fast/dp/DisjointSubarrayCardinalityProfile.hpp
---

## 問題

長さ $N$ の符号付き整数列 $A$ が与えられる。各 $k=0,\dots,N$ について、空でない部分配列をちょうど $k$ 個、互いに重ならないように選んだときの総和 $F(k)$ の最大値を求める。

隣接する2区間は別々に数える。負の要素も区間に含められるため、個数を増やすと答えが下がる場合がある。例えば $A=(4,-2,4)$ の答えは $(0,6,8,6)$。

これは**同じ列の多くの個数を調べる場合**の前処理。長さや区間間の隙間に条件がある場合は [KDisjointSubarrayPlan](https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html) を使う。

## API

`S = eez::fast::DisjointSubarrayCardinalityProfile` とする。

| 呼び出し | 意味 |
| --- | --- |
| `S index(a, keep_plans=true)` | 符号付き64ビット整数列 `a` を前処理する。値だけの場合は `false`。 |
| `exact_scores()` | $F(0),\dots,F(N)$ の読み取り専用 `span`。寿命は `index` に従う。 |
| `exact_score(k)` | ただちに $F(k)$ を返す。 |
| `at_most(cap)` | 選ぶ区間が `cap` 個以下のときの最大和。 |
| `with_fee(fee,cap=INT_MAX)` | $k\le cap$ で $F(k)-fee\cdot k$ を最大化し、`{score,segments}` を返す。同点なら区間数が少ないほう。負の `fee` も可。 |
| `plan_exact(k)` | 最大和を達成する `k` 個の 0 始まり半開区間 `{l,r}` を左から順に返す。 |

入力は `std::span<const std::int64_t>`。得点は符号付き128ビット整数。$0\le k\le N$ を外れた正確個数は `std::out_of_range`。負の上限は `std::invalid_argument`、大きすぎる上限は $N$ に丸める。復元を無効にして $k>0$ の区間を求めると `std::logic_error`。$$N<\lfloor\texttt{INT\_MAX}/2\rfloor$$ が必要。C++20、GCC/Clang の128ビット整数を使う。

## 計算量

前処理 $O(N\log N)$ 時間・$O(N)$ 領域。`exact_score` と `at_most` は $O(1)$、`with_fee` は $O(\log N)$。復元は $O(k\log N)$ 時間・返す区間も含めて $O(k)$ の追加領域。

## 仕組み

1. 正の連続部分と負の隙間を交互に並べる。正の部分をすべて選ぶと、区間数を制限しないときの最大和になる。
2. 絶対値が最小のブロックをヒープで取り出す。内部なら両隣と合体し、端なら取れる正の部分を取り除く。正の部分が1個減り、最適値は取り出した絶対値だけ下がる。選ぶ区間を1個減らすための変更は、隣を加えるか、別の隙間で切る交換によってこの縮約に合わせられる。
3. 正の部分より多くの区間が必要なら、隣接区間に分けたり零だけの区間を足したりする。それでも足りない場合は、値が大きい負の要素から1個ずつ単独で追加する。
4. 区間数を増やしたときの得点の差分は非増加。区間当たりの料金を超える差分の個数を二分探索できる。復元用には縮約で変わったリンクだけを保存し、どの区間数でも前処理を再利用する。

## 使用例

~~~cpp
#include "fast/dp/DisjointSubarrayCardinalityProfile.hpp"
#include <cassert>
int main() {
    using S=eez::fast::DisjointSubarrayCardinalityProfile;
    S index(std::vector<std::int64_t>{4,-2,4});
    assert(index.exact_score(3)==6);
    auto p=index.plan_exact(2);
    assert(p.size()==2 && p[0].l==0 && p[1].l==2);
    assert(index.with_fee(2).segments==1); // k=1,2 はともに手数料込みで4
    assert(index.with_fee(-3).segments==3);
}
~~~

## 実測

`benchmarks/disjoint_subarray_cardinality_profile.cpp` で、必要な個数までの答えを順に求めるローリングDPと全ての得点を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、前処理込み、固定シード、交互5回の中央値。復元なしで比較。

| 列・調べる個数 | ローリングDP | 本実装 |
| --- | ---: | ---: |
| 12,000要素・0〜12,000個 | 153 ms | 2.54 ms |
| 25,000要素・0〜2,000個 | 101 ms | 6.05 ms |
| 65,000要素・0〜3個 | 0.71 ms | 14.7 ms |

本実装はどの場合も全個数を前処理する。調べる個数が少ない場合、対象だけを計算するDPのほうが速い。

---
title: 逆転した隣接対だけを交換する列変換（最短手順・反証）
documentation_of: ../../daily/algorithm/InversionOnlyAdjacentSwaps.hpp
---

## 問題

列 $P,Q$ と比較器 `less` が与えられる。隣り合う $x,y$ について **`less(y,x)` が真のときだけ**、順序を $y,x$ に替えられる。$P$ を $Q$ にできるか判定し、可能なら最短の交換手順、不可能なら理由を求める。比較器を省略すると、左の値が右より真に大きい場合に限る。値は重複してよい。

例えば $P=(1,2,3,1)$ から $Q=(1,1,3,2)$ にはできない。転倒数は 2 から 1 に減るが、もとから昇順の 2 と 3 がどこかで交差しなければならないため。

## API

`eez::daily::inversion_only_adjacent_swaps(p,q[,less])` は `InversionOnlySwapResult` を返す。2列は同型で、要素はコピー可能、`==` で比較でき、比較器は狭義弱順序を満たすこと。等しい要素は比較器でも同順位とする。**同順位の異なる値は交換できず、目標との一致は `==` で判定する。**

| `status` | 結果 |
|---|---|
| `reachable` | `plan` に [固定幅交換の圧縮手順](FixedStrideSwapPlan.hpp.html) が入る（幅 1）。`count()` は最小交換回数、`runs()` は高々 $N$ 個、`for_each_swap(emit)` で実行順の添字対を列挙できる |
| `different_length` | 長さが異なる |
| `incompatible_stable_class` | 値の個数が違うか、同順位要素の中で元の並びを維持できない。`mismatch_target` は先頭から照合して最初に対応しなかった目標添字 |
| `blocked_crossing` | `crossing` が、元の添字 $u<v$ と対応する目標位置 $t_u>t_v$ を返す。この元の対は真の逆転でないので、順序を逆にできない |

添字は 0 始まり。`less=std::greater<>{}` にすれば上りの隣接対だけを交換する。両列が空なら 0 回。

~~~cpp
#include "daily/algorithm/InversionOnlyAdjacentSwaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2,1}, q{1,2,1,3};
    auto yes=inversion_only_adjacent_swaps(p,q);
    assert(yes.plan && yes.plan->count()==3);
    yes.plan->for_each_swap([&](auto i,auto j) {
        assert(p[i]>p[j]); std::swap(p[i],p[j]);
    });
    assert(p==q);
    auto no=inversion_only_adjacent_swaps(std::vector<int>{1,2,3,1},std::vector<int>{1,1,3,2});
    assert(no.status==InversionSwapStatus::blocked_crossing);
    assert(no.crossing->source_left==1 && no.crossing->source_right==2);
}
~~~

## 必要十分条件

比較器で同順位の要素同士は追い越せない。元の出現を目標の出現に同順位内の先頭から対応させ、値そのものも一致することを確かめる。以降はその対応で出現を区別する。

$D$ を、交換方向を制限しない場合の、この対応に対する隣接交換距離とする。これは対応する元添字を目標順に並べた置換の転倒数である。$I(P),I(Q)$ を比較器に対する通常の転倒数とすると、**$I(P)-I(Q)=D$ が残る必要十分条件**。

- 合法な 1 手は $I$ をちょうど 1 減らす。同じ 2 出現は高々一度しか追い越さず、最終的に順序が異なる 2 出現は必ず一度追い越す。したがって合法な手順の長さは $I(P)-I(Q)=D$。
- 逆に等式が成り立てば、方向を無視した最短 $D$ 手の各交換が $I$ を 1 減らさなければ、合計 $D$ 減ることはない。よってそれ自体が合法な最短手順。
- 等式が破れるなら、順序を変えたいのにもとの並びが真の逆転でない対がある。元列を左から走査し、処理済み出現のうち目標位置が今より右のものの最小キーを Fenwick 木で追えば、この対を具体的に 1 組返せる。

## 計算量

列長 $N$ に対して $O(N\log N)$ 時間・$O(N)$ 空間（比較・コピーを定数時間とする）。最短回数は `uint64_t`。手順の取得までは実交換数に比例しない。列挙時だけ $D$ 回コールバックする。既存の隣接距離 API と同じく非自明な列に対し、転倒数の理論上限 $N(N-1)/2$ が収まらない場合は `length_error`。

---
title: 区間を一定値ずつ増減して目標列に合わせる
documentation_of: ../../daily/algorithm/UnitRangeAdditionTransform.hpp
---

整数列 $P,Q$ が与えられる。一回の操作で、空でない半開区間 $[l,r)$ のすべての要素に $+1$ または $-1$ を加える。$P$ を $Q$ にする最小操作回数と、その回数を達成する区間列を求める。$+1$ だけ許す場合も扱う。固定した整数 $h$ だけを加える版と、各手で $+h,-h$ を選ぶ版も同じヘッダにある。

例えば $(0,0,0)$ を $(2,1,-1)$ にするには、$[0,2)$ に $+1$、$[0,1)$ に $+1$、$[2,3)$ に $-1$ の計 $3$ 回が必要。同じ変換を $+1$ だけで行うことはできない。

## API

名前空間は `eez::daily`。入力は `size()` と添字で参照できる、64 ビット以下の符号付き整数列（`vector<int>` など）。添字の型は 64 ビット以下の `size_t`。

| 関数 | 返り値 | 時間 | 補助空間 |
|---|---|---|---|
| `unit_range_addition_count(p, q, mode)` | 最小回数。操作列は作らない | $O(N)$ | $O(1)$ |
| `unit_range_addition_plan(p, q, mode)` | 最小回数と圧縮した操作列 | $O(N)$ | $O(N)$ |

- `mode` は省略すると `UnitRangeAdditionMode::signed_unit`（両符号）。`increment_only` は加算だけを許す。$-1$ だけの最小回数は、$P,Q$ を入れ替えて `increment_only` で求められる。
- 長さが異なる場合、または `increment_only` で $P_i>Q_i$ となる位置がある場合は `std::nullopt`。等しい空列同士なら $0$ 回。
- 回数 `UnitRangeAdditionCount` は `hi` と `lo` の 64 ビット 2 語。値は $2^{64}\,\mathrm{hi}+\mathrm{lo}$。表示は `decimal()`、64 ビットに収まることが既知なら `lo` を使う。
- `plan->batches` の各要素は `{left, right, delta, repeat}`。半開区間に単位操作 `delta` を `repeat` 回行う。区間数は高々 $N$、同一操作の繰り返しを展開しない。返された操作の途中でも、各座標は初期値と目標値の間から出ない。

## 固定の刻み $h$ を使う場合

`fixed_step_range_addition_count(p,q,h,mode)` は最小回数、`fixed_step_range_addition_plan(p,q,h,mode)` は最小回数と圧縮した区間列を返す。どちらも不可能なら `nullopt`。既存の単位版と同じ最適分解を使うため、回数は $O(N)$ 時間・$O(1)$ 領域、手順は $O(N)$ 時間・領域。

- 既定の `FixedStepRangeAdditionMode::both_signs` では毎回 $+h$ または $-h$ を選ぶ。`literal_only` は**入力した $h$ そのもの**だけ。例えば $h=-3$ なら減算しかできない。
- $h=0$ では最初から一致する場合だけ可能で、最小は 0 回。$h$ は 64 ビット以下の符号付き／符号なし整数で指定する。負の絶対値が符号付き 64 ビットを超える場合は `FixedRangeAdditionStep::negative(magnitude)` を使う（例：`negative(UINT64_MAX)`）。
- 返った `plan.count` は二語の最小回数。`plan.magnitude` は非負の $\lvert h\rvert$。`plan.batches` の各 `{left,right,delta,repeat}` は $[left,right)$ に **$\mathrm{delta}\,\lvert h\rvert$ を repeat 回**加える。$h<0$ の場合も delta は実際の増減の向きで、$h$ の符号を二度掛けない。
- `plan.replay(p)` は有効な圧縮手順を $O(N+B)$ 時間・$O(N)$ 領域で適用し、`optional<vector<int64_t>>` を返す（$B$ はバッチ数）。入力長が異なる場合や結果が整数型の範囲外なら `nullopt`。1 回ずつ展開したり自分で符号付きの積を計算したりする必要はない。

**必要十分条件**：$h\ne0$ のとき各 $D_i=Q_i-P_i$ が $\lvert h\rvert$ の倍数であり、片方向版なら $D_i$ が $h$ と逆符号でないこと。十分性は各位置の単独操作から従う。区間操作の最小化では $D_i/\lvert h\rvert$ を単位版の高さと読み替える。1 回の操作が正規化後の 1 回と対応するので、最小回数も保存される。実装は符号を先に比較してから絶対差を符号なし整数で求める。$P_i$ が最小値で $Q_i$ が最大値でも、差を符号付き型で直接引かない。

~~~cpp
#include "daily/algorithm/UnitRangeAdditionTransform.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p{0, 0, 0}, q{2, 1, -1};
    auto plan = unit_range_addition_plan(p, q);
    assert(plan && plan->count.decimal() == "3");
    for (auto [l, r, delta, times] : plan->batches)
        std::cout << l << " " << r << " " << delta << " " << times << "\n";
    std::vector<int> zero(3);
    assert(!unit_range_addition_count(zero, q, UnitRangeAdditionMode::increment_only));

    std::vector<std::int64_t> a{7,1,10}, b{1,-2,10};
    auto fixed = fixed_step_range_addition_plan(a,b,-3,FixedStepRangeAdditionMode::literal_only);
    assert(fixed && fixed->count.decimal() == "2" && fixed->replay(a) == b);
    assert(!fixed_step_range_addition_count(a,b,4)); // -6,-3,0 は 4 で割り切れない。
}
~~~

## なぜ最小か

差 $D_i=Q_i-P_i$ の両端に $D_{-1}=D_N=0$ を置く。一回の区間操作は、隣接差 $D_i-D_{i-1}$ のうち二つだけを $1$ ずつ逆向きに変える。したがって必要回数は少なくとも

$$
\frac12\sum_{i=0}^N |D_i-D_{i-1}|
$$

である。逆に、差の正・負を分け、それぞれの高さを単位区間の重なりとして左から構成する。同符号の隣り合う高さでは小さい方の層を引き継ぎ、不足分だけ新しい区間を開く。符号が反転すれば開いていた区間をすべて閉じてから次を開く。開始と終了の総数は上式の和に一致し、各区間に両端が一つずつあるので、ちょうど下界の回数で足りる。

高さの同じ層はまとめてスタックに積む。閉じるたびに開始グループを使い切るか、その境界で最後の一部だけを閉じる。後者は新たに開く位置と重ならないので、出力するグループは高々 $N$ 個。

## 検証

小さい整数列では、値域を制限しない幅優先探索で最短距離を独立に求め、回数と圧縮操作の再生結果を照合する。64 ビット符号付き整数の両端、総回数が 64 ビットを超える入力、長さ 20 万の入れ子区間でも確認する。

---
title: 重み付き抽選を繰り返して得る最高景品値の期待値を求める
documentation_of: ../../daily/algorithm/RepeatedPrizeMaximum.hpp
---

各景品の値と正または0の抽選重みがある。同じ分布で独立に $N$ 回引き、一番大きい値を受け取る。 受け取る値の期待値を返す。

## API

`expected_best_prize(prizes,draws)`。符号付き32ビット値・非負32ビット重み、正の抽選回数。正重みがない場合は `nullopt`。返値はlong double近似。 `exact_best_prize_millionths(prizes,draws)` は期待値の100万倍を厳密に最近接偶数丸めした符号付き整数（1..256回、4096種類以下）。

~~~cpp
#include "daily/algorithm/RepeatedPrizeMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::uint32_t>> p{ {0,1},{8,1} }; auto e=expected_best_prize(p,2); assert(e && *e>5.9999L && *e<6.0001L);
}
~~~

## 正当性と計算量

値の異なる景品を昇順に並べる。隣り合う値 $v<w$ の差は、少なくとも一回 $w$ 以上が出るときだけ最大値に付け足される。$w$ 未満を引く確率が $p$ ならこの確率は $1-p^N$。最小値から各差を重み付けして足す。稀な当たりでは log1p / expm1 を使い減算の桁落ちを抑える。

種類数 $D$、入力件数 $M$ として時間 $O(M\log(D+2))$、空間 $O(D)$。

厳密版では、景品値以下の累積重みを $S$ とし、隣り合う $S^N$ の差で各値が最大となる通り数を得る。多倍長演算 $O(D\log N)$ 回ののち、最後に一度だけ偶数丸めする。

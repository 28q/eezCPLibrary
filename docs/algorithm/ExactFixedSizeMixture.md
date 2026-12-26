---
title: 指定個数の食塩水を混ぜ、濃度が最大になる選択を厳密に求める
documentation_of: ../../daily/algorithm/ExactFixedSizeMixture.hpp
---

容器ごとに正の重量と 0～100 の整数パーセント濃度がある。ちょうど $K$ 個を選んで全量を混ぜる。 質量加重濃度を最大にする容器と、その百分率を既約分数で返す。

## API

`best_fixed_size_mixture(items,k)` に `(重量,濃度)` を渡す。$1\le K\le N$。重量総和は $\lfloor(2^{63}-1)/100\rfloor$ 以内。結果の `numerator/denominator` は「百分率」の値で、`indices` が証人。

~~~cpp
#include "daily/algorithm/ExactFixedSizeMixture.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,100},{100,40},{1,30} };
    auto p=best_fixed_size_mixture(a,2); assert(p.numerator==65 && p.denominator==1);
}
~~~

## 正当性と計算量

濃度 $r$ を固定すると、より濃い混合が作れるのは $w_i(p_i-r)$ の上位 $K$ 項の和が正のときに限る。その上位集合の実際の濃度を次の $r$ にすれば、改善がある限り厳密に増加する。和が 0 なら現在値が最適。順位比較は既存の符号付き有理数比較に帰着し、近似誤差は入らない。2品の大小は $r$ の一次式の符号であり、各対につき高々1箇所で入れ替わるため、固定の同率処理の下で遭遇する上位集合は有限。

反復回数 $R$ に対し時間 $O(RN\log(N+2)\log(W+2))$、空間 $O(N)$。$W$ は総重量。順位交差点は $O(N^2)$ 個なので $R=O(N^2+1)$。

---
title: 客側と商品側の評価を足した支払上限から、商品別の最適売価と売上を求める
documentation_of: ../../daily/algorithm/CustomerOffsetStoreRevenue.hpp
---

客ごとの基礎評価 $B_i$ と商品ごとの評価 $C_j$ があり、売価が $B_i+C_j$ 以下なら客はその商品を一個買う。 各商品に独立な価格を付けるときの最大売上と、そのときの価格・購入人数を返す。

カタログでは同じ問題を重複計上せず、[商品価値を一律加えた購入上限から売上最大価格を選ぶ](AdditiveReservationPricing.hpp.html) に統合している。このヘッダ・APIとサンプルは引き続き利用できる。

## API

`customer_offset_store_revenue(customers,items)`。客20万人以下、評価は非負32ビット。客0人の結果は全て0。

~~~cpp
#include "daily/algorithm/CustomerOffsetStoreRevenue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,5},b{2};auto z=customer_offset_store_revenue(a,b);assert(z[0].revenue==8 && z[0].price==4);
}
~~~

## 正当性と計算量

価格を変えて人数が変わらない間は最大価格を取ればよい。客の評価を降順にし、買う人数 $s$ の候補売上は $sC_j+sB_s$。基礎評価が等しい組の最後だけを使うと人数も正確。傾きが増加する整数直線の上包絡を、初めて優越する整数位置とともに構築して二分探索する。

客数 $N$、商品数 $M$ で時間 $O((N+M)\log(N+2))$、空間 $O(N+M)$。

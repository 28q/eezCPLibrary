---
title: 貸出・返品しながら、作品別の在庫と全貸出中の明細を価格順に取得する
documentation_of: ../../daily/algorithm/RentalMarketListings.hpp
---

店舗・作品の組ごとに一個の在庫と固定価格がある。貸出・返品があり、作品別の貸出可能店と、全作品を通じた貸出中の明細が必要になる。 各時点で価格・店舗番号・作品番号を優先した上位結果を返す。

## API

`RentalMarketListings(entries)` に `{shop,movie,price}` を渡す。`rent,drop` は状態変更できたときtrue。`available(movie,k=5),rented(k=5)` は上位 $k$ 件。

~~~cpp
#include "daily/algorithm/RentalMarketListings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {0,1,6},{1,1,4} }; RentalMarketListings r(a); assert(r.available(1)[0]==1 && r.rent(1,1) && r.rented()[0].first==1 && r.drop(1,1));
}
~~~

## 正当性と計算量

未貸出在庫は作品ごとに (価格,店舗) の順序集合に、貸出中は全作品をまとめて (価格,店舗,作品) の順序集合に持つ。一件を貸出・返却する際は、一方から取り除きもう一方の正しい位置へ挿入する。

在庫数 $N$ に対し構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(\log N+k)$、空間 $O(N)$。

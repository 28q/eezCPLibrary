---
title: 建設費の異なる候補地から倉庫一か所と店舗を選び、倉庫までの距離費を含めて最小化する
documentation_of: ../../daily/algorithm/WarehouseStallSelection.hpp
---

直線上の各候補地に位置と建設費がある。異なる場所に倉庫一つと $K$ 店舗を建てると、全建設費に各店舗と倉庫の距離を加えた金額がかかる。 最小費用と、それを実現する倉庫の元添字を返す。

## API

`warehouse_stall_selection(sites,k)`。位置は符号付き32ビット、建設費は32ビット非負、100万地点以下。同座標の別区画にも対応する。$K+1$ 地点なければ `nullopt`。

~~~cpp
#include "daily/algorithm/WarehouseStallSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::uint32_t>> a{ {0,4},{5,1},{8,2} }; auto z=warehouse_stall_selection(a,2); assert(z && z->total_cost==15 && z->warehouse==1);
}
~~~

## 正当性と計算量

選ぶ地点を固定すると建設費は不変なので、下側の中央値を倉庫にしてよい。候補 $x$ につき左から $\lfloor K/2\rfloor$ 件、右から残りを選ぶ。左の実効費用は $c_i-x_i+x$、右は $c_i+x_i-x$。両側から走査し、最大ヒープに各側の最小所定件数を保てば全候補に対する和が求まる。

候補数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。

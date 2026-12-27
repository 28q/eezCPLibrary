---
title: 一要素を取り除いた後のMEXを毎回支払うとき、袋を空にする最小費用を求める
documentation_of: ../../daily/algorithm/MexRemovalCostPath.hpp
---

非負整数の袋から一つ取り除くたび、取り除いた直後の最小未出現値を費用に足す。全要素を消す。 最小費用と、MEXを厳密に下げるために全て消す種類の順序を返す。

## API

`mex_removal_cost_path(values)`。非負32ビット値100万件以下。返す各種類を全消去したあとの残余は無料で処理できる。

~~~cpp
#include "daily/algorithm/MexRemovalCostPath.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,0,1}; auto z=mex_removal_cost_path(a); assert(z.cost==2 && z.exhausted.back()==0);
}
~~~

## 正当性と計算量

現在のMEXが $x$ のとき、次に先に品切れする種類を $j<x$ と決める。他種の削除はその後に遅らせても高くならない。従って $d(x)=\min_{j<x}((f_j-1)x+j+d(j))$。$d(0)=0$ から、小さい $j$ の直線をLi Chao木へ加えて各 $x$ の最小費用と前駆を得る。

初期MEXを $M$ として時間 $O(N+M\log(M+1))$、空間 $O(N)$。

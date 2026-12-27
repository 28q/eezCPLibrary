---
title: 袋から同じ品揃えを何組も取り出せるように、所定長の品揃えを選ぶ
documentation_of: ../../daily/algorithm/ReplicableExtractionPattern.hpp
---

個々の品に種類が付く。長さ $K$ の品揃えを一度選び、元の袋からその品揃えのコピーを互いに重ならないよう取り出す。 コピー数の最大値と、その回数だけ取り出せる長さ $K$ の品揃えを返す。1組も作れなければ解なし。

## API

`replicable_extraction_pattern(values,k)`。数値は符号付き32ビットの種類ラベル、$K$ は正。

~~~cpp
#include "daily/algorithm/ReplicableExtractionPattern.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,1,1,2,2,2}; auto z=replicable_extraction_pattern(a,2); assert(z && z->copies==3);
}
~~~

## 正当性と計算量

$T$ 組作るとき、出現数 $f$ の種類を品揃えに入れられる個数は $\lfloor f/T\rfloor$。この合計が $K$ 以上なら各種類から上限以内で選んでちょうど $K$ 個にできる。この単調条件を二分探索し最終上限から証人を作る。

種類数 $D$、全件数 $N$ に対して時間 $O(N\log(D+1)+D\log(N/K+1)+K)$、空間 $O(D+K)$。

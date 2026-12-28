---
title: 二つの複製規則で目標の元品数とコピー数を作れるか求める
documentation_of: ../../daily/algorithm/SeededTwoKindCloning.hpp
---

元品一つから開始。元品からは元品一つとコピー一つを増やせ、コピーからはコピー二つを増やせる。元手は消えず、廃棄できない。 到達できる場合に、元品規則とコピー規則を使う回数を返す。

## API

`seeded_two_kind_cloning(originals,copies)`。個数は符号なし64ビット。

~~~cpp
#include "daily/algorithm/SeededTwoKindCloning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=seeded_two_kind_cloning(4,7);assert(z && z->first==3 && z->second==2);
}
~~~

## 正当性と計算量

元品数により第一規則の回数は一意。残るコピー個数は非負偶数で、第二規則を使うには初回に作ったコピーが必要。第一規則を先に実行すれば十分。

時間・空間 $O(1)$。

---
title: 正リテラルが各節高々一個の CNF を満たす最少真変数数
documentation_of: ../../daily/algorithm/SingleMaltedFlavorPreferences.hpp
---

各変数は 0 または 1 を取る。各節は複数の否定リテラルと高々一つの正リテラルを含み、いずれかが真になる必要がある。 全節を満たす真変数数最小の割当を返す。不可能なら解なし。

## API

`minimum_malted_flavors(n,customers)`。通常味は添字列、麦芽希望は省略可。通常・麦芽の両方に同じ味を含んでもよい。

~~~cpp
#include "daily/algorithm/SingleMaltedFlavorPreferences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<FlavorPreferences> p{ { {},0 },{ {0},1 } }; auto r=minimum_malted_flavors(2,p); assert(r && (*r)[0] && (*r)[1]);
}
~~~

## 正当性と計算量

初めは全て通常とする。好きな通常味がすべて消えた客には、その麦芽味を用意することが強制される。こうして強制した集合は任意の解に含まれる。逆引きで各通常味を好む客だけを更新し、矛盾なく処理を終えれば全客が満足する。

味数 $N$・客数 $M$・希望総数 $L$ に対し時間・空間 $O(N+M+L)$。

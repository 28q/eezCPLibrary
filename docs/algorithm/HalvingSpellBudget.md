---
title: 回数制限付き半減変換と定量減算による最少操作数
documentation_of: ../../daily/algorithm/HalvingSpellBudget.hpp
---

HP を $\lfloor h/2\rfloor+c$ に変える術と、$d$ 減らす術にそれぞれ回数上限がある。HP は 0 で停止する。 HP を 0 にできる最少術数、または不可能を求める。

## API

名前空間は `eez::daily`。`minimum_bounded_spells(hp,offset,damage,halves,strikes)`。入力はすべて非負。ダメージ 0 も扱う。 引数はすべて `uint32_t`。

~~~cpp
#include "daily/algorithm/HalvingSpellBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimum_bounded_spells(100,10,10,3,4)==6);
}
~~~

## 正当性と計算量

一定ダメージを半減術より後に移すと最終 HP は増えない。すなわち減算してから半減するより、半減後に全ダメージを与える方が効率的。半減を $t$ 回先行させ、残 HP を打撃の切り上げ回数で倒せるか調べる。半減が HP を減らさなくなれば、それ以降を使う意味はない。

初期 HP $H$ に対して時間 $O(\log H)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。

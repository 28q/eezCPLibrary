---
title: 1・2 要素ずつ削除し過半数のラベルを作らない操作列
documentation_of: ../../daily/algorithm/MajoritySafeEvacuation.hpp
---

各党の人数が与えられる。1 手で 1 人または 2 人を退場させ、各手の直後にどの党も残った全員の半数を超えないようにする。 全員の退場手順を構成するか、不可能と判定する。

## API

`majority_safe_evacuation(counts)` は手ごとの `pair<党ID,optional<党ID>>` の列。一手で同党から 2 人も可能。空は手数 0。合計の64ビット超過は例外。出力量に注意。

~~~cpp
#include "daily/algorithm/MajoritySafeEvacuation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{2,2}; auto p=majority_safe_evacuation(c); assert(p && p->size()==2);
}
~~~

## 正当性と計算量

最大党から 1 人退場させる。ここで過半数の党があれば、その党からもう 1 人を退場させる。元が均衡状態なら、1 人の削除で生じる超過は 1 票分まで（$2m-T\le1$）。過半数の党から除くと均衡が戻る。他党が新たに過半数になることもない。初期状態だけ既に過半数なら、その党から最大 2 人除くのが最も超過を減らせる。不均衡が残る場合は他の第一手も成立しない。

総人数 $T$・党数 $D$ に対し時間 $O(D+T\log(D+2))$、出力込み空間 $O(D+T)$。

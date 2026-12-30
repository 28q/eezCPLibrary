---
title: 候補の容量集合から一集合を選ぶ最小空き容量割当
documentation_of: ../../daily/algorithm/SingleSupplierPackageWaste.hpp
---

荷物はそれぞれ箱 1 個を必要とする。指定した一社だけの箱を使い、その会社の各サイズは何個でも使える。 総空き容量最小の仕入先番号と空き容量を返す。

## API

名前空間は `eez::daily`。`minimum_supplier_waste(packages,catalogs)`。同率なら元の最小番号。対応できる会社がなければ `nullopt`。空荷でも会社を一つ選ぶ。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SingleSupplierPackageWaste.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    std::vector<A> c{A{4,8},A{3,6}}; auto r=minimum_supplier_waste(A{2,5},c); assert(r && r->first==1 && r->second==2);
}
~~~

## 正当性と計算量

会社が固定なら荷物を収められる最小サイズを選ぶのが独立に最適。荷物を整列し累積和を作れば、ある箱サイズで新たに収まる荷物数と総荷量を二分探索でまとめて求められる。各社をこの方法で比較する。

荷物数 $N$、全社の箱サイズ総件数 $B$、会社数 $C$ として時間 $O(C+N\log N+B\log(B+N))$、追加空間 $O(N+B)$。 対数の引数は計算量表記では最低 2 とする。

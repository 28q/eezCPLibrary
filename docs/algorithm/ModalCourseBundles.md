---
title: 履修順を区別せず科目の組合せを集計し、一番人気の組合せに属する人数を求める
documentation_of: ../../daily/algorithm/ModalCourseBundles.hpp
---

各人の選んだ科目リストを与える。科目の順序、同じリスト内の同じ科目の重複は無視して組合せを比較する。 最多の履修人数、その人数で並んだ組合せの一覧、それらに属する人数の合計を返す。

## API

`modal_course_bundles(rosters)`。科目IDは符号付き32ビット。空の履修も一つの組合せとして数える。

~~~cpp
#include "daily/algorithm/ModalCourseBundles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,2},{2,1},{3} }; auto z=modal_course_bundles(a); assert(z.frequency==2 && z.people==2);
}
~~~

## 正当性と計算量

リストごとに整列・重複除去すると集合が一致するちょうどその時に正準列が一致する。正準列を鍵に人数を数え、最大人数の鍵だけを取り出す。

人数 $N$、各リストの最大長 $K$、記載総数 $T$ で時間 $O((N+T)\log(N+1)+T\log(K+1))$、空間 $O(N+T)$。

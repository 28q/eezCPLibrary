---
title: 整数行列のSmith標準形
documentation_of: ../../daily/linear-algebra/SmithNormalForm.hpp
---

整数行列 $A$ に対して、整数の基本変形で得られるSmith標準形の対角成分を求める。

## API

- `smith_normal_form(a,columns,witnesses=false)`：正の非零成分は後続成分を割り切り、零を末尾に置く。
- `witnesses=true` の場合、$UAV=D$ を満たす整数のユニモジュラ行列 `left` と `right` を返す。
- `columns` は空行列の場合も列数を定義する。各行は指定長と一致すること。
- 整数型には正確な四則演算と剰余が必要。中間係数は大きくなり得るため、固定幅で収まらない場合は任意精度整数を使う。

## 計算量

各行・列変形は $O(N+M)$、ピボット探索や割り切りの確認は1回につき $O(NM)$ の整数演算。変形の回数と中間整数のビット長は入力に依存する。証明行列なしで $O(NM)$、ありで $O(NM+N^2+M^2)$ 格納。

~~~cpp
#include "daily/linear-algebra/SmithNormalForm.hpp"
#include <cassert>
int main() {
    std::vector<std::vector<long long>> a(2,std::vector<long long>(2));
    a[0][0]=6;a[1][1]=10;
    auto s=eez::daily::smith_normal_form(a,2,true);
    assert(s.diagonal[0]==2 && s.diagonal[1]==30 && s.left && s.right);
}
~~~

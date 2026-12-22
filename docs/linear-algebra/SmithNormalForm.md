---
title: 整数行列のSmith標準形
documentation_of: ../../daily/linear-algebra/SmithNormalForm.hpp
---

整数の長方形行列に対して、Smith標準形の対角成分と、必要ならその形に変換した行・列の行列を求める。

## API

- `eez::daily::smith_normal_form(a,columns,witnesses=false)`：$N\times M$ 行列を `std::vector<std::vector<Int>>` で渡す。`diagonal` の長さは $\min(N,M)$。非零成分は正で、それ以降の成分を割り切る。零は末尾に置く。
- `witnesses=true` の場合、$UAV=D$ を満たす整数のユニモジュラ行列 `left`（$N\times N$ の $U$）と `right`（$M\times M$ の $V$）を返す。$D$ は `diagonal` を対角に置いた $N\times M$ 行列。省略時は両方 `nullopt`。
- `columns` は空行列の場合も列数を定義する。各行が指定長と一致しなければ `invalid_argument`。行・列のどちらかが0なら `diagonal` は空。
- 整数型には負の値を含む正確な四則演算と剰余が必要。商・余りは $a=qb+r$ かつ $$\lvert r\rvert<\lvert b\rvert$$ を満たすものを使う。係数や変換行列の中間値のあふれは検査しない。固定幅で上限を保証できない場合は任意精度整数を使う。

## 計算量

各行・列変形は $O(N+M)$、ピボット探索や割り切りの確認は1回につき $O(NM)$ の整数演算。変形の回数と中間整数のビット長は入力に依存する。$N,M>0$ の保持領域は、変換行列なしで $O(NM)$、ありで $O(NM+N^2+M^2)$。列数0でも入力の行ベクタの管理領域 $O(N)$ がある。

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

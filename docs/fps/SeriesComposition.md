---
title: FPS 合成・合成逆関数・Power Projection・Lagrange 反転
documentation_of: ../../daily/fps/SeriesComposition.hpp
---

## 問題

形式的冪級数の合成を計算する。また、同じ級数を何乗もしたときの指定係数や、合成して x になる逆関数を求める。

## API

`eez::daily::fps998`、法 998244353。長さ n の入出力は次数 n 未満。入力の不足項は 0 とする。

- `compose(f,g,n)` は $f(g(x))$ の先頭 n 項。内側の g の定数項は 0。
- `power_projection(g,w,n)` は合成の転置。$\\sum_{i=0}^{n-1} w_i [x^i] g(x)^k$ を k=0 から n−1 まで返す。g の定数項は 0。
- `power_coefficients(g,a,d)` は $[x^d]a(x)g(x)^k$ を k=0 から d まで返す。g の定数項は 0。
- `revert(g,n)` は $g(h(x))=x$ を満たす h の先頭 n 項。g の定数項は 0、n が 2 以上なら一次の係数は非零。反転公式と 1 回の Power Projection を使う。
- `lagrange_inversion(f,phi,d)` は $y=x\\phi(y)$ に対する $[x^d]f(y)$。phi の定数項は 0 でもよい。
- `middle_product(a,b)` は空でない b を a 上で滑らせ、完全に重なる各位置の内積を返す。

## 計算量

合成・転置・逆関数は $O(n\\log^2 n)$ 時間。転置と逆関数は $O(n)$、合成は $O(n\\log n)$ 追加領域。n は $2^{20}$ 以下。power_coefficients では n=d+1。
反転公式で 1 係数だけ求める場合は $O(d\\log d)$ 時間、$O(d)$ 追加領域、d は $2^{22}$ 以下。
middle_product は入力長の和を L として $O(L\\log L)$ 時間、$O(L)$ 追加領域、全長積が $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/SeriesComposition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series g{0,1,-1};
    auto h=revert(g,6);
    assert(h==Series({0,1,1,2,5,14}));
    assert(compose(g,h,6)==Series({0,1,0,0,0,0}));
    assert(power_coefficients({0,1,1},{1},3)==Series({0,0,2,1}));
}
~~~

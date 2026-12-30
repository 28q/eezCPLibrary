---
title: 行列係数 FPS の積・逆行列・連立方程式・冪
documentation_of: ../../daily/fps/MatrixSeries.hpp
---

## 問題

各成分が形式的冪級数である行列 A, B が与えられる。積や逆行列、$AX=B$ の解を次数 n 未満で求める。
たとえば遷移時間ごとの重みを並べた行列 W があれば、$(I-W)^{-1}$ の各成分が始点・終点ごとの歩道の母関数になる。

密な多項式行列の積・逆行列や行列式には [NTT を共有する fast 版](https://28q.github.io/eezCPLibrary/fast/fps/MatrixSeries.hpp.html) もあります。

## API

名前空間は `eez::daily::fps998`。法 998244353。
`SeriesMatrix` は行、列の順の二次元 vector。成分は `Series` で、各成分の長さは異なってよい。
入力は少なくとも 1 行 1 列の長方形。省略係数は 0 とし、出力の各成分は長さ n にそろえる。

- `matrix_mul(A,B,n)` は行列積 AB。長方形も可。
- `matrix_inv(A,n)` は正方行列の逆。定数行列の逆を掃き出し法で求め、Newton 法で精度を倍化する。n が正で定数行列が特異なら `std::domain_error`。
- `matrix_solve(A,B,n)` は $AX=B$ の解。A は上の逆行列と同じ条件で、B は複数列でもよい。
- `matrix_pow(A,k,n)` は正方行列の非負 64 ビット整数乗。0 乗は単位行列を返す。

## 計算量

行列の行数・列数の最大値を d とする。積・逆・連立方程式は $O(d^3 n\log n)$ 時間、$O(d^2 n)$ 追加領域。
冪は $O(d^3 n\log n\log k)$ 時間。引数を値渡しする際のコピーは別。
各畳み込みの全長は $2^{23}$ 以下。n が $2^{22}$ 以下ならこの条件を満たす。

## 使用例

~~~cpp
#include "daily/fps/MatrixSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    SeriesMatrix a{ { {1}, {0,-1} }, { {0,-1}, {1} } };
    auto g=matrix_inv(a,5);
    assert(g[0][0]==Series({1,0,1,0,1}));
    assert(g[0][1]==Series({0,1,0,1,0}));
}
~~~

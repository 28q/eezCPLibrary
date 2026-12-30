---
title: 多変数 FPS の変数別打ち切り付き積・逆元・転置
documentation_of: ../../fast/fps/BoxSeries.hpp
---

$$x_i^{d_i}=0$$ とする箱型の打ち切り環で、積・積写像の転置・逆元を求める。次数の総和ではなく、軸ごとに上限を指定する。係数は最初の軸が最速の混合基数順に並ぶ。

## API

`eez::fast::BoxSeries<F,Transform> box(dimensions,transform)`。軸長は正、全係数数 $$N=\prod_i d_i$$ は $$2^{29}$$ 以下。空の軸配列または全軸長 1 はスカラー（$$N=1$$）。以降、$$k$$ は軸長 1 を除いた軸数。

- `size()`: 係数数。`multiply(a,b)`: 各軸の上限以上の項を捨てた積。
- `transpose(a,weights)`: 係数内積について $$\langle a b,w\rangle=\langle b,\texttt{transpose}(a,w)\rangle$$ を満たす。
- `inverse(a,inv_constant)`: 定数項の逆元を渡し、積が 1 となる級数を返す。非単元は不可。それ以外の係数での除算はしない。

型 $$F$$ は厳密な可換環で 0、1、等値、加減乗算が必要。零因子は可。ただし変換の側で必要な条件は別途満たす。`transform(vector, false)` は巡回畳み込みを成分ごとの積へ移す変換、`true` は**正規化済みの逆変換**。長さは 2 冪 $$L=\operatorname{bit\_ceil}(2N-1)$$（逆元計算ではより小さい長さも）で、変換は長さを変更してはならない。例えば NTT なら対応する原始根と長さの逆元が必要。一般の環に必要な原始根が存在するとは限らないので呼び出し側が保証する。実際の上限は選んだ変換とメモリにも依存する。無効な軸長、係数数、定数項の逆元、変換の長さ変更は `std::invalid_argument`、体積上限超過は `std::length_error`。

```cpp
#include "fast/fps/BoxSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main(){
    namespace ntt=eez::daily::ntt998;
    using F=ntt::mint;
    auto transform=[](std::vector<F>& a,bool inverse){
        if(inverse)ntt::detail::transform<true>(a);
        else ntt::detail::transform<false>(a);
    };
    eez::fast::BoxSeries<F,decltype(transform)> box({2,2},transform);
    std::vector<F> a{1,1,1,0};
    auto g=box.inverse(a,F(1));
    assert(g[3]==F(2));
    assert((box.multiply(a,g)==std::vector<F>{1,0,0,0}));
}
```

## 仕組み

桁境界より上の桁を整数として読んだ値を各境界について足し、その $$k$$ による剰余を色 $$\chi(i)$$ とする。フラットな添字の和 $$s=i+j<N$$ について、$$\chi(s)-\chi(i)-\chi(j)$$ は内部境界で生じた繰上がりの数（$$0$$〜$$k-1$$）と合同。色別に変換し周波数ごとに色方向の巡回積を取り、色 $$\chi(s)$$ の出力だけを残すと、繰上がりのない妥当な項だけが残る。

転置は箱を全軸で反転した重みに同じ積を適用し、結果を反転する。$$N-1$$ の全桁は各軸の最大値なので、フラット配列の反転がちょうどこの全軸反転になる。逆元は最後の軸 $$X$$ で既知長 $$h$$ の解 $$g$$ とし、$$ag=1+X^h r$$ を計算する。誤差を消す補正は $$-X^h gr$$ で、目標軸長が $$2h$$ 以下なので二次の残差は消える。軸長 1 になればその軸を落とし再帰する。

有効軸がある場合、変換長 $$L$$、変換時間 $$T(L)$$ に対し、積・転置は $$O(kT(L)+k^2 L)$$ 時間、$$O(kL)$$ 作業領域（変換自身のメモリを除く）。スカラーの場合は各操作とも定数時間・空間。逆元は再帰の各サイズで同様の積が高々二回。サイズが幾何級数で減るため、準線形 NTT なら同じ次数の時間・空間である。特に軸数が多いと、色間の二次積が支配する。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行中央値。形 $$[96,48,32]$$・147,456 係数で積 0.337 秒、パディングした異なる積 1.049 秒、転置 0.323 秒、逆元 0.855 秒（比較バッファ込み約 51 MiB）。$$[24,16,12,8,4]$$ は積 0.533 秒対パディング 2.010 秒、転置 0.551 秒、逆元 1.496 秒、約 110 MiB。独立な積で逆元の全係数を照合し、転置では内積恒等式を確認した。

全軸が 2 の 14 軸では汎用積 0.0916 秒に対してランク付き部分集合畳み込み 0.0080 秒。1 軸 131,072 項では汎用 0.0599 秒に対し通常の 1 変数 NTT 0.0520 秒。小さな箱 $$[3,3,2]$$ も列挙が有利。パディングも変換上限を超えることがあり、係数数だけを見て適用可否を判断しない。

[Library Checker: Multivariate Convolution](https://judge.yosupo.jp/problem/multivariate_convolution) の 17 公式ケースをローカルで照合。公式が検証するのは積のみ。転置・逆元・零因子のある環は独立テストで確認する。

---
title: 素数冪の乗法畳み込みと転置
documentation_of: ../../fast/convolution/ResidueProduct.hpp
---

\(N=p^k\) の剰余を掛け合わせて分類する畳み込み。単元に限らず、0 や \(p\) の倍数も含む。係数の法と添字の法は別であり、係数環に \(p\) を逆元として持つ必要はない。

## API

`eez::fast::ResidueProduct(p,k)`。法の底 \(p\) は素数（実行時に試し割り）、\(k\ge0\)。\(k=0\) は剰余 0 だけの法 1。\(p^k>\texttt{INT_MAX/4}\) は `std::length_error`。不正な底・指数は `std::invalid_argument`。

- `size()`: \(N\)。`multiply(a,b,conv)`: \(c_r=\sum_{ij\equiv r\bmod N}a_i b_j\)。入力配列は長さ \(N\)。
- `transpose(a,w,conv)`: 固定した \(a\) に対し \(v_j=\sum_i a_iw_{ij\bmod N}\)。長さ \(N\) の \(w\) に対して \(\langle b,v\rangle=\langle\texttt{multiply}(a,b),w\rangle\)。
- 係数型 \(F\) は \(F(0)\)、加法・乗法を持つ可換半環。引き算、逆元、除算は不要。\(\texttt{conv}(x,y)\) は同じ型で、長さ \(d\) の二配列の**線形**畳み込みを末尾のゼロを含めて厳密に \(2d-1\) 項返す。入力長や返り値長が違えば `std::invalid_argument`。畳み込みの法・変換長・数値上限は呼び出し側の責任。

```cpp
#include "fast/convolution/ResidueProduct.hpp"
#include <cassert>
int main(){
    using V=std::vector<int>;
    auto conv=[](const V& a,const V& b){
        V r(a.size()+b.size()-1,0);
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)r[i+j]+=a[i]*b[j];
        return r;
    };
    eez::fast::ResidueProduct plan(2,2);
    V a{1,0,2,0},b{0,3,4,0};
    assert((plan.multiply(a,b,conv)==V{15,0,6,0}));
    assert((plan.transpose(a,V{0,0,1,0},conv)==V{0,2,0,2}));
}
```

## 仕組みと計算量

非零添字を \(p^t u\)（\(u\) は \(p^{k-t}\) における単元）に分ける。付値 \(i,j\) の組は \(i+j<k\) なら出力付値 \(t=i+j\)。両単元をその層の法へ射影してから掛ける。\(i+j\ge k\) や入力添字 0 の寄与は、層の総和の接尾辞で出力 0 へ集約する。

奇素数では原始根の指数で単元を巡回群に添字化。\(p-1\) を試し割りで因数分解し、各素因数 \(q\) に対する \(g^{(p-1)/q}\ne1\bmod p\) で候補を検査する。法 \(p^2\) で \(g^{p-1}=1\) となる場合、\((g+p)^{p-1}\) の一次項は \(p^2\) の倍数でないので \(g+p\) に替えられる。\(p^2\) での位数から二項展開で各冪への持ち上げが従う。\(p=2\) では法 2 の単元は一個、法 \(2^h\)（\(h\ge2\)）では \((-1)^s5^e\) と表す（\(h=2\) の指数部分は自明）。指数の巡回畳み込みは線形畳み込みを折り返し、符号成分は XOR で合成する。

転置では指数を反転させた相関と、射影の逆向きの集計を用いる。射影の転置は重みを各持ち上げ元に**コピー**する操作であり、持ち上げ数で割らない。出力 0 に向かう寄与も接尾辞の総和から各入力へ戻す。

初期化は底の素数確認と \(p-1\) の因数分解の試し割り、奇素数の場合は高々 \(p\) 原始根候補（それぞれ高々 \(\omega(p-1)\) 回の \(O(\log p)\) 累乗）、および \(O(N)\) の添字表作成。層 \(t\) の単元数は \(O(N/p^t)\)、そこへ合流する組は \(t+1\)。\(\texttt{conv}\) が長さ \(L\) に対して \(O(L\log(L+1))\) なら、幾何級数より積・転置は \(O(N\log(N+1))\) 時間、\(O(N)\) 空間と畳み込み側の作業領域。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行中央値。法 729×8 では積＋転置 4.99 ms 対全対を列挙する直接法 28.9 ms、法 625×8 は 2.82 ms 対 20.6 ms。法 9×1,000 は 1.43 ms 対直接 0.478 ms で、小さい法は直接法が有利。

密な法 \(3^{10}\) の積／転置は 53.8／47.1 ms、法 \(5^7\) は 43.4／37.3 ms、法 \(2^{16}\) は 79.0／86.4 ms。密入力の 16 係数を直接比較し、全体の内積恒等式も照合。法 \(2^{16}\) で片側に 4 個しか非零項がない入力×2 は積＋転置 0.214 秒に対し直接 3.40 ms で、疎な入力にも専用法が有利。

Library Checker の [Mul Mod P Convolution](https://judge.yosupo.jp/problem/mul_modp_convolution) 40 ケース、[Mul Mod 2^N Convolution](https://judge.yosupo.jp/problem/mul_mod2n_convolution) 47 ケースをローカル照合（計 87、積のみ）。独立検証は 2,200 以上の比較と他の素数冪を含み、転置・非単元・半環も検査する。

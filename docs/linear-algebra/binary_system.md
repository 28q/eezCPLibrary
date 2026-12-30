---
title: 二元体 GF(2) の連立一次方程式・核・逆行列（ビット詰め）
documentation_of: ../../fast/linear-algebra/BinarySystem.hpp
---

二元体上の長方形行列を前処理して、同じ係数行列で右辺を変えた照会に答える。矛盾の証明書、核の基底、正則な場合の逆行列も返す。

## API

`eez::fast::BinarySystem(columns,rows,panel_bits=8)`。行数は入力行配列の長さ、列数は非負。行とベクトルは `Row=std::vector<std::uint64_t>`、0-index 成分 $$j$$ を word $$j/64$$ の下位から $$j\bmod64$$ bit に格納。word 数は必要最小限で、末尾の余りビットを 0 にする。空の行列・0 列も可。パネル幅は 1〜10 bit。寸法、パネル幅、余りビット等が不正なら `std::invalid_argument`、行数が `INT_MAX` を超えれば `std::length_error`。

- `rank()`: 行列の階数。`solve(rhs)`: 行数に対応する右辺を受け取る。`feasible` のとき `solution` が任意解の一つ（自由変数は 0）。不能なら `obstruction` が $$y^TA=0, y^Tb=1$$ の行結合を表す。該当しない側は空。
- `kernel()`: 各自由変数を一つずつ立てた核の基底。
- `inverse()`: 正方かつ正則なら逆行列、そうでなければ `nullopt`。

```cpp
#include "fast/linear-algebra/BinarySystem.hpp"
#include <cassert>
int main(){
    using B=eez::fast::BinarySystem;
    B f(2, { {3},{3} }); // x0+x1 が二行
    auto ok=f.solve({3}), no=f.solve({1});
    assert(f.rank()==1 && ok.feasible && ok.solution[0]==1);
    assert(!no.feasible && no.obstruction[0]==3);
    assert(f.kernel()[0][0]==3 && !f.inverse());
}
```

## 仕組みと計算量

$$[A\mid I]$$ に行基本変形を施して $$[R\mid U]$$ を保持する。$$R=UA$$ は掃き出し済みなので、同じ $$U$$ を各右辺へ作用すればよい。$$R$$ の零行に対応する $$Ub$$ が 1 なら、対応する $$U$$ の行が矛盾証明になる。正則なら $$R=I$$ なので $$U=A^{-1}$$。

パネルは一つの word 内に収める。未処理行はすでに左の列で 0 になっている。小さい bitmask に対する**張る空間への所属**でパネル内の独立行を選び、その独立行だけを通常の掃き出しで単位ピボットにする。対応する単位ピボット列を読めば、任意のパネル内行を消す線形結合が決まる。高々 $$2^p$$ 個の組合せ行を、最下位 bit を一つ落とした組合せから XOR で生成し、各行へ一回の表引き・XOR を行う。すでに確定したピボット列は変わらない。

列数 $$n$$、行数 $$m$$、$$W=\lceil n/64\rceil+\lceil m/64\rceil$$、パネル幅 $$p$$。空でない行列では一パネルに $O((m+p^2+2^p)W)$ word 演算、パネル数は $O(\lceil n/p\rceil)$。保存する行は $O(mW+n)$ words、作業表は $O(2^pW)$。入力の密度にかかわらず $$U$$ はビット詰めの密行列。`solve` は $$O(m\lceil m/64\rceil+n)$$、自由列がある場合の基底出力は $O(n(n-r))$（$r$ は階数）。自由列がない場合は列の走査に $O(n)$、逆行列出力は $$O(n\lceil n/64\rceil)$$。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。4096×4096 の密行列では幅 4／8／10 の前処理が 0.147／0.0920／0.109 秒。通常のビット詰め掃き出し（同じく $$U$$ 保存）は各試行組で 0.418／0.375／0.395 秒。幅 8 の 40 照会は 9.30 ms 対、通常の前処理済み行列 6.32 ms。この実装の主な優位は前処理であり、照会自体の高速化ではない。独立な残差確認に 2.45 ms、比較データ込み約 16 MiB。

3072×6144 の広い密行列は構築 0.0699 秒対 0.253 秒。同サイズで階数 1536、可解と矛盾を 20 件ずつでは 0.0281 秒対 0.106 秒、40 照会 2.45 ms 対 3.75 ms。4096×4096 の疎な階数 2048 の例では 30.7 ms 対 84.1 ms。いずれも解または矛盾証明を直接照合。32 列・31 行を 300 個、一右辺では本実装 5.38 ms＋照会 0.083 ms、専用一右辺掃き出し 2.20 ms。小さい系では表構築が割に合わない。

Library Checker の [System of Linear Equations (Mod 2)](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) と [Inverse Matrix (Mod 2)](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) の計 73 公式ケースをローカル照合。不能の線形結合証明や繰り返し照会は独立テストで確認する。

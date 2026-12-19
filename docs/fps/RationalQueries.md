---
title: 有理母関数の多クエリ Bostan–Mori・等間隔の項の抽出
documentation_of: ../../daily/fps/RationalQueries.hpp
---

## 問題

同じ有理母関数 P/Q から、順不同の巨大な添字の係数をまとめて求める。
同じ下位ビットを持つ添字では分子の畳み込みを共有する。等間隔に抜き出した列も新たな有理母関数として返せる。

## API

法 998244353、名前空間は `eez::daily::fps998`。P と Q は低次順で Q の定数項は非零。分子の次数制限はない。

- `RationalQueries plan(p,q)` は定数項を正規化し、分母から決まる情報を必要な深さまで保存する。
- `plan.batch(indices)` は各添字の係数を入力順で返す。重複可。添字は `std::uint64_t`。一度だけなら `rational_coefficients(p,q,indices)`。
- `plan.nth(k)` は 0 始まりの第 k 項。`plan.window(start,count)` は start から連続した count 項。連続した項には window が向く。
- `plan.section(bits,r)` は $a_{2^b i+r}$ の母関数の分子・分母の組。b は bits で 0 以上 64 以下、$0\\le r<2^b$。b=64 も桁あふれせず使える。
- `recurrence_queries(initial,c)` は初期値と係数が同じ正の長さ d のとき、$a_t=\\sum_{j=0}^{d-1} c_j a_{t-1-j}$ を t が d 以上の範囲で満たす列の計算用オブジェクトを作る。

## 計算量

D は分子・分母の最大長、B は最大添字のビット数、K は照会数、
V は実際に訪れた分岐木の節点数、$M(D)=O(D\\log D)$ とする。
構築は $O(D)$。batch は $O(K(B+1)+V M(D))$ 時間、$O(K+D(B+1))$ 領域。
V は深さごとの異なる下位ビット列の個数の総和以下で、最悪 $O(1+KB)$。すべての照会が高速化される保証はない。
nth と section は対象ビット数 b に対し $O((b+1)M(D))$ 時間。
window は `rational_window` と同じく $O(M(D)\\log(\\mathrm{start}+2)+M(D+\\mathrm{count}))$ 時間。積の全長は各回 $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/RationalQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    auto plan=recurrence_queries({0,1},{1,1});
    std::vector<std::uint64_t> k{10,0,10,7};
    assert(plan.batch(k)==Series({55,0,55,13}));
    auto [p,q]=plan.section(1,1);
    assert(p.div(q,4)==Series({1,2,5,13}));
}
~~~

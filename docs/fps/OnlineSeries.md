---
title: 片側固定の逐次畳み込み・オンライン逆元と指数・グラフ上の畳み込み DP
documentation_of: ../../daily/fps/OnlineSeries.hpp
---

## 問題

係数列が低次から一項ずつ与えられるとき、積・逆元・指数の最新の係数を求める。
また、辺ごとに移動時間別の重みがある有向グラフで、各頂点への到着時刻別の重み総和を求める。

## API

`eez::daily::fps998`、法 998244353。最初の push が時刻 0。

- `SemiRelaxedConvolution s(kernel)` の `s.push(x)` は入力列と固定列の積の現在の係数。kernel[0] も使う。
- `OnlineSquare sq` の `sq.push(x)` は入力級数の二乗の現在の係数。異なるブロック間の積は対称性でまとめる。
- `OnlineInverse inv` と `OnlineExp exp` の `push(x)` は逆元と指数の現在の係数。最初の入力はそれぞれ非零と 0。
- `ConvolutionDP dp(V,T)` は 0 始まりの V 頂点、時刻 0 から T まで。`set(v,t,x)` で初期寄与を上書きする。既定は 0。
- `add_edge(u,v,k)` は遷移時間 d の重み k[d] を設定した辺を追加する。省略項は 0。k[0] は 0 に限る。自己ループ・多重辺・閉路も使える。
- `solve()` は $a_v[t]=b_v[t]+\\sum_{u\\to v}\\sum_{d=1}^{t} k_{uv}[d]a_u[t-d]$ を二次元 vector で返す。初期寄与 b は変化しない。

## 計算量

長さ K の固定列の保存に $O(K)$。逐次演算は N 回合計 $O(N\\log^2 N)$ 時間、入力保存を含め $O(N)$ 追加領域。
頂点数 $V>0$、辺数 $E$、時刻数 $L=T+1$ として $O(VL+EL\log^2 L)$ 時間、辺の重み列の保存を除いて $O(VL)$ 追加領域。
$V=0$ でも構築と `solve()` はそれぞれ $O(L)$ 時間。構築時は長さ $L$ の一時配列を使う。
L は $2^{22}$ 以下。逐次演算も各ブロックの積の全長を $2^{23}$ 以下にする。

## 使用例

~~~cpp
#include "daily/fps/OnlineSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    ConvolutionDP dp(2,4);
    dp.set(0,0,1);
    dp.add_edge(0,1,{0,2});
    dp.add_edge(1,0,{0,3});
    assert(dp.solve()[0][4]==36);
}
~~~

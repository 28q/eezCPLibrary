---
title: 非零項が少ない形式的冪級数の演算
documentation_of: ../../daily/fps/SparseFormalPowerSeries.hpp
---

## 問題

次数と係数の疎な列が与えられる。元の冪級数の逆元・対数・指数・冪・平方根を先頭 \(N\) 項まで求める。

## API

`SparseFormalPowerSeries<F>(terms), inverse(n), logarithm(n), exponential(n), power(k,n), square_root(n,choose)`

項は `std::span<const Term>` で渡す。`Term` は `std::pair<std::size_t,F>`。係数0の項も含めて次数は厳密昇順（違反は `std::invalid_argument`）。検査後に係数0の項は保持しない。出力は密な指定長の列。精度0は空列。
逆元・対数・指数の定数項はそれぞれ単元、1、0 が必要。冪は非負の整数指数を取り、0 乗は 1。
平方根の `choose` は先頭係数の根を `std::optional<F>` で返す。精度内の先頭次数が奇数、根なし、または根の検証に失敗すれば `std::nullopt`。精度内で零なら零列、根の計算を続ける場合は2が単元であること。
逆元自体は添字を割らない。対数・指数・冪・根で係数漸化式を使う場合、その計算精度未満の各正整数と、正規化に使う先頭係数が単元であること。指数と対数の定数項が不正なら `std::invalid_argument`、単元不足は `std::domain_error`。

## 計算量

入力項数 \(S\) に対して構築は \(O(S)\)。\(N>0\) で演算時間は \(O(N(S+1))\)、領域 \(O(N+S)\)。\(S+1\) は疎な入力が空でも長さ \(N\) の出力が必要なため。\(k\ge2\) の冪のスカラー累乗に \(O(\log k)\) 回、逆元・根の選択の費用は別。

## 使用例

~~~cpp
#include "daily/fps/SparseFormalPowerSeries.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    using FPS=eez::daily::SparseFormalPowerSeries<F>;
    const std::vector<FPS::Term> terms{ {0,1},{2,1} };
    const auto g=FPS(terms).power(2,5);
    assert(g==std::vector<F>({1,0,2,0,1}));
}
~~~

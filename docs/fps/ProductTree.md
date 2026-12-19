---
title: 全因子の除外積の指定係数・多項式積の係数に関する偏微分
documentation_of: ../../daily/fps/ProductTree.hpp
---

## 問題

多項式の列から因子を一つずつ除いたとき、残りの積の同じ次数の係数を全因子について求める。
また、積の係数の重み付き和について、各因子の係数ごとの偏微分を返す。因子の逆元は使わないため、零多項式が含まれていてもよい。

## API

名前空間は `eez::daily::fps998`。係数は法 998244353、各因子は低次順の Series。

- `ProductTree plan(factors[,precision])` は因子を入力順に平衡二分木にまとめて部分積を保存する。precision を指定したときは次数 precision 未満だけを使う。空の因子は長さ 1 の零多項式として扱う。
- `plan.product()` は全体の積への参照。指定精度まで零埋めはしない。因子が 0 個なら空積は 1、精度が 0 のときの結果は空列。
- `plan.except_coefficient(k)` は全 i に対して $[x^k]\\prod_{j\\ne i} f_j$ を列挙。指定精度以上の係数は 0 とする。
- `plan.pullback(w)` は積を P としたときの $\\sum_k w_k [x^k] P$ の各入力係数に関する偏微分を二次元で返す。行 i の長さは格納した因子 i の係数数。w の不足分は 0、精度以上は無視する。
- たとえば $f_i=1+a_i x$ とし、w の k 番目だけを 1 にすれば、各行の 1 番目は k 次基本対称式の各 $a_i$ による偏微分になる。

## 計算量

因子数を m、各因子を少なくとも 1 項として数えた総入力長を L とする。
構築、pullback、except_coefficient は各 $O(L\\log L\\log(m+2))$ 時間、積木は $O(L\\log(m+2))$ 領域。product は定数時間。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/ProductTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    std::vector<Series> f{ {1,2}, {1,3}, {1,5} };
    ProductTree tree(f);
    assert(tree.except_coefficient(1)==Series({8,7,5}));
    auto g=tree.pullback({0,0,1});
    assert(g[0]==Series({15,8}));
}
~~~

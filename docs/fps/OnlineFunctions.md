---
title: 逐次入力の FPS 除算・対数・一般化冪・平方根・正弦と余弦
documentation_of: ../../daily/fps/OnlineFunctions.hpp
---

## 問題

入力が 1 係数ずつ確定する計算で、将来の係数を使わずに同じ次数の結果を取り出す。
次の入力が直前の出力に依存する母関数の漸化式にも利用できる。

## API

法 998244353。名前空間は `eez::daily::fps998`。最初の push が定数項、次が一次の項。

- `OnlineDivision d` の `d.push(p,q)` は分子と分母の次の係数を受け取り、P/Q の現在の係数を返す。分母の定数項は非零。
- `OnlineLog l` の `l.push(x)` は対数の現在の係数。入力の定数項は 1。
- `OnlinePower p(alpha)` の `p.push(x)` は一般化冪の現在の係数。定数項は 1、指数は係数型。負の整数や法上の分数も使える。
- `OnlineSqrt s` の `s.push(x)` は平方根の現在の係数。定数項が非零の平方剰余であること。`OnlineSqrt s(true)` で反対の符号を選ぶ。定数項 0 の場合は先の項が必要になるため、全体が分かってから Series の sqrt を使う。
- `OnlineSinCos t` の `t.push(x)` は正弦・余弦の現在の係数の組。入力の定数項は 0。

## 計算量

各演算は N 項合計で $O(N\\log^2 N)$ 時間、$O(N)$ 追加領域。各ブロックの畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/OnlineFunctions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    OnlineDivision cat;
    mint y=cat.push(1,1);
    for (int t=1; t<=5; ++t) y=cat.push(0,-y);
    assert(y==42);
}
~~~

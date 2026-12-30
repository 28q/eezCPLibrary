---
title: 厳密な大小関係の個数を指定した二列の順列対の数
documentation_of: ../../daily/algorithm/CardDuelOutcomeTable.hpp
---

二人がそれぞれ $1$ から $N$ を一枚ずつ持ち、全札を一枚ずつ出す。値が大きい人が勝ち、同値は引分とする。 それぞれが $A,B$ 回勝つ二つの札順の組数と、条件を満たす一例を求める。

## API

`CardDuelOutcomeTable(max_n,mod=1000000007)` の `count(n,a,b), example(n,a,b)`。最大5000枚、任意の正32ビット法。構成例は法と独立し `nullopt` なら不可能。添字でなく札の値1..Nを返す。

~~~cpp
#include "daily/algorithm/CardDuelOutcomeTable.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    CardDuelOutcomeTable t(5); auto p=t.example(3,1,1); assert(t.count(3,1,1)==18 && p && !t.example(3,0,1));
}
~~~

## 正当性と計算量

一人目の順序を固定し、引分以外 $m=A+B$ 個の値を選ぶ。残りは不動点のない置換で上抜け数が $A$ の個数 $D(m,A)$（上下を反転しても同数）。最大の値を既存サイクルに挿す操作を用いる。上抜け辺への挿入なら上抜け数は不変、下抜け辺なら1増える。新しい2サイクルなら相手の値に $m-1$ 通りあり上抜け数が1増える。従って $D(m,a)=aD(m-1,a)+(m-a)D(m-1,a-1)+(m-1)D(m-2,a-1)$。答えは $N!\binom{N}{m}D(m,A)$。構成では $m$ 枚を $A$ だけ循環シフトし、残りを同値にする。

最大枚数 $M$ に対して前計算の時間・空間 $O(M^2)$、計数 $O(1)$、例の出力 $O(N)$。

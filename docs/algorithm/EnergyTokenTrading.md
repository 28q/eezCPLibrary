---
title: 未使用要素の費用消費・価値回収としての選択で得点を最大化
documentation_of: ../../daily/algorithm/EnergyTokenTrading.hpp
---

トークンを表で使うとその値だけ体力を払い 1 点、裏で使うと 1 点を払いその値の体力を得る。体力・得点は負にできない。 初期得点 0 から到達できる最大得点を求める。

## API

名前空間は `eez::daily`。`maximum_token_score(tokens,energy)`。体力は 64 bit。使わないトークンがあってよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EnergyTokenTrading.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_token_score(A{100,200,300,400},200)==2);
}
~~~

## 正当性と計算量

表で使うなら最小値、裏で使うなら最大値に交換して常に有利。最小値を買えるなら先に買ってよい（後で売る予定の 1 枚に到達するための得点も確保できる）。買えないときに継続したいなら売却が必須で、過程中の最大点を保存すればよい。

枚数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。

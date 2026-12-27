---
title: 交互の横移動・縦移動で読める異なる数字列を数える
documentation_of: ../../daily/algorithm/AlternatingRookDigitWords.hpp
---

任意のマスから始め、同じ行の好きなマスに移動して数字を読み、次に同じ列で同様に読む。これを N 回行って得られる異なる数字列の個数を求める。同じマスに留まってもよい。

## API

`alternating_rook_digit_words(board,rounds,mod)`。各辺12以下、数字0–9、正の法。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingRookDigitWords.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(alternating_rook_digit_words({"11","11"},15,17)==1);
}
~~~
{% endraw %}

## 正当性

語の接頭辞を固定すると、次の横移動の出発可能行集合（縦では列集合）が一意に決まる。読んだ数字ごとに可能な到着列集合または到着行集合の和を取り、空集合に至る語は除く。集合が同じ接頭辞は個数を合算し、同じ語の複数経路は数えない。

## 計算量・制約

$B=\max(H,W)$、前計算時間 $O(HW+B2^B)$、遷移時間 $O(N2^B)$、空間 $O(2^B)$（数字10種類）。

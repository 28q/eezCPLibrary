---
title: 電話テンキー上のナイト移動で作る桁列を始点・終点別に数える
documentation_of: ../../daily/algorithm/KnightKeypadWordCounts.hpp
---

電話テンキー上の数字を始点とし、各次桁へチェスのナイトと同じ跳躍をする。長さLの桁列を始点・終点ごとに数え、任意の正の32bit法で返す。

## API

`knight_keypad_word_counts(length,mod)`。lengthは1以上。数字5は長さ1でのみ登場する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightKeypadWordCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=knight_keypad_word_counts(2,1000); assert(z[0][4]==1 && z[5][5]==0);
}
~~~
{% endraw %}

## 正当性

数字同士の合法跳躍を隣接行列にする。L桁の列はL−1回の跳躍なので、行列のL−1乗の各成分が条件に合う列の数。

## 計算量・制約

10キー固定、時間 $O(10^3\log L)$、空間 $O(10^2)$。

---
title: 一斉ダメージと単体追加ダメージで全 HP を尽くす
documentation_of: ../../daily/algorithm/SplashDamageRounds.hpp
---

各ラウンドは全員に $B$ ダメージ、選んだ 1 体には追加で $A$ ダメージを与える。負の HP は 0 と扱う。 全 HP を 0 にする最少ラウンド数を求める。

## API

名前空間は `eez::daily`。`minimum_splash_damage_rounds(hp,base,extra)`。両ダメージ 0 で正の HP がある場合だけ `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SplashDamageRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_splash_damage_rounds(A{8,9},2,3)==3);
}
~~~

## 正当性と計算量

ラウンド数 $r$ が使えるなら、一斉分を差し引いた各残余 $u$ は、その標的選択を $\lceil u/A\rceil$ 回必要とする。必要回数の和が $r$ 以下で必要十分。標的の選択順は無関係なので、不等式を二分探索する。$A=0$ は残余が 0 かだけで判定する。

要素数 $N$、HP 総和 $S$ に対して時間 $O(N\log S)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。

---
title: 交互減算の相手手番省略による指定側の最終減算回数最大化
documentation_of: ../../daily/algorithm/AlternatingHitBudget.hpp
---

各山を独立に、先手が $a$、後手が $b$ ずつ減らす。0 以下になったら終了し、先手が最後なら 1 点。全体で $K$ 回、後手の番を飛ばせる。 獲得できる最大得点を求める。

## API

名前空間は `eez::daily`。`maximum_last_hits(health,a,b,skips)`。各 HP と先手ダメージは正。違反は `invalid_argument`。後手 0 は可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/AlternatingHitBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_last_hits(A{3,4,8},2,3,1)==1);
}
~~~

## 正当性と計算量

1 山に対する先手の手数を $u$、実行された後手番を $v$ とすれば、先手がとどめを刺すのに必要なスキップ数は $u-1-v$。スキップなしの完全な周期 $a+b$ は可能な限り消費してよい。後手攻撃を早く飛ばす必要はなく、後手がとどめになる直前に飛ばす方がそのダメージを先に利用できる。正の最終残量 $r=(h-1)\bmod(a+b)+1$ から必要なスキップは $\lfloor(r-1)/a\rfloor$。各山は独立なので小さい必要数から買う。

山数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。

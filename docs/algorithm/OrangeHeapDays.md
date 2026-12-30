---
title: 1 減算または整除可能な 2・3 での除算による最少全零化回数
documentation_of: ../../daily/algorithm/OrangeHeapDays.hpp
---

1 手で 1 山を選び、1 個食べる、偶数個なら半分を食べる、または 3 の倍数なら 3 分の 2 を食べる。 全山を空にする最小手数を求める。

## API

名前空間は `eez::daily`。`minimum_orange_heap_days(piles)`。空・大きさ 0 の山も可能。山間の移動はない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/OrangeHeapDays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_orange_heap_days(A{10,1})==5);
}
~~~

## 正当性と計算量

次に $k=2,3$ で縮小すると決めたら、直前に 1 個ずつ食べる回数は $n\bmod k$ だけで十分。余分に $k$ 個食べてから割る計画は、先に割ってから 1 個食べる方が安い。従って $1+n\bmod k+f(\lfloor n/k\rfloor)$ の小さい方を使い、$f(0)=0,f(1)=1$。到達する商は $\lfloor n/(2^i3^j)\rfloor$ に限られる。

全入力に対する相異なる商の数 $S$、山数 $N$ として時間 $O((N+S)\log S)$、追加空間 $O(S)$。1 山の状態数は $O(\log^2 n)$。 対数の引数は計算量表記では最低 2 とする。

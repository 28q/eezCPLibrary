---
title: 同値のみの群と全値相異なる群の最大共通サイズ
documentation_of: ../../daily/algorithm/UniformRainbowSquads.hpp
---

一つの多重集合から同じサイズの 2 班を作る。一班の色は全て同一、もう一班は全て相異なる。残りは不採用でよい。 班サイズの最大値を求める。

## API

名前空間は `eez::daily`。`maximum_uniform_rainbow_squads(labels)`。個体は 2 班に重複して入れられない。空班は常に可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniformRainbowSquads.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_uniform_rainbow_squads(A{1,1,1,2,3})==2);
}
~~~

## 正当性と計算量

使う単色が $f$ 個、全種類数が $D$。多色班でその単色を使わないなら上限 $\min(f,D-1)$、両班で使うなら単色 1 個を多色班用に取り置き $\min(f-1,D)$。いずれも達成でき、両方の式は $f$ に関して非減少なので最頻色でよい。

品数 $N$、色数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。

---
title: 接頭辞関数から辞書順最小の列を復元
documentation_of: ../../daily/string/PrefixFunctionReconstruction.hpp
---

## 問題

各接頭辞の真の最大ボーダー長を並べた候補 $\pi$ に対して、これを接頭辞関数に持つ列が指定された記号数で存在するか判定し、存在するなら辞書順最小の列を求める。

## API

- `eez::daily::reconstruct_prefix_function(pi,alphabet_size=64)`：`span<const size_t>` を受け取り、記号 $$0,1,\ldots,\mathrm{alphabet\_size}-1$$ の `vector<unsigned>` を返す。
  実現不能な配列や、記号数が不足する場合は `nullopt`。記号数が64を超える場合は `std::invalid_argument`。
  記号数0では、空入力に限り空の復元結果が得られる。
- $\pi_i>0$ では一致する記号が定まる。 $\pi_i=0$ なら、失敗リンク上で接頭辞を延長する記号を避け、最小のものを選ぶ。

~~~cpp
#include "daily/string/PrefixFunctionReconstruction.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::size_t pi[]{0, 0, 1, 2, 3};
    const auto s = eez::daily::reconstruct_prefix_function(pi, 2);
    assert(s && (*s == std::vector<unsigned>{0, 1, 0, 1, 0}));
}
~~~

## 計算量

長さ $N$ に対して時間・空間ともに $O(N)$。

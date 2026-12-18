---
title: 固定幅の全区間の最小・最大位置
documentation_of: ../../daily/algorithm/SlidingWindowExtrema.hpp
---

数列と正の幅 $W$ に対して、長さ $W$ の各連続区間で最小値または最大値を取る添字を求める。

## API

名前空間は `eez::daily`。

- `sliding_argbest(a, width, better={}, tie=WindowTie::first)`：出力の $l$ 番目は窓 $[l,l+W)$ を代表する**元の列の添字**。
- 既定は最小値かつ同値なら最左。`std::greater<>{}` で最大値、`WindowTie::last` で同値の最右を選ぶ。
- 幅が列長を超える場合は空。幅 $0$ は `std::invalid_argument`。値そのものは戻った添字で入力を引きます。比較関数は狭義弱順序であることが必要です。比較が両方向とも偽となる要素を同着とするので、要素自体が等しくなくても同着になり得ます。

~~~cpp
#include "daily/algorithm/SlidingWindowExtrema.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{4,1,1,3,0};
    assert((sliding_argbest(a,3)==std::vector<std::size_t>{1,1,4}));
    auto r=sliding_argbest(a,3,std::less<>{},WindowTie::last);
    assert((r==std::vector<std::size_t>{2,2,4}));
}
~~~

## 計算量

候補を単調な deque で管理し、期限切れの先頭と、後続要素に負ける末尾を除く。各要素は一度ずつ挿入・削除される。時間 $O(N)$、出力を除く作業領域 $O(W)$。$W>N$ のときは列を走査せず定数時間です。

## 検証

長さ 0〜8 の 3 値列を全列挙し、全窓幅・大小・左優先と右優先の結果を直接走査と照合した。

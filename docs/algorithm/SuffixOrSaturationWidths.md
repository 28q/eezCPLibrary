---
title: 接尾辞の OR が初めて揃う区間幅を全始点で求める
documentation_of: ../../daily/algorithm/SuffixOrSaturationWidths.hpp
---

非負32ビット列に対し、各左端から得られる最大ビット OR に初めて達する非空連続区間の長さを求める。

## API

`eez::daily::suffix_or_saturation_widths(a)`

長さ N の最短幅列を返す。ゼロだけの接尾辞でも幅は1。 入力型は uint32_t。空列は空を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(WN)$ 時間、返り値を除き $O(W)$ 空間（$W=32$）。

## 使用例

~~~cpp
#include "daily/algorithm/SuffixOrSaturationWidths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((suffix_or_saturation_widths({1,0,2})==std::vector<int>{3,2,1}));
}
~~~

## 成立する理由

右から左へ各ビットの直近の立つ位置を保つ。立ち得る全ビットを含むには、これらの最も遠い位置まで伸ばすことが必要十分である。

**関連問題：** [LC2411](https://leetcode.com/problems/smallest-subarrays-with-maximum-bitwise-or/)

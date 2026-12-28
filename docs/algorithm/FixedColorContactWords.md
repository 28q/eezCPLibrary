---
title: 指定色数と指定隣接回数を満たす三色列を数える
documentation_of: ../../daily/algorithm/FixedColorContactWords.hpp
---

3色の出現数 $R,G,B$ と回数 $K$ に対して、赤の直後に緑がちょうど $K$ 回現れる色列の個数を求める。

## API

`eez::daily::fixed_color_contact_words(red,green,blue,count)`

法 998244353 の個数。各色が0個のケースも扱う。 非負整数。可能な場合は $B+\max(R,G)<998244353$。

**計算量：** 固定法で $O(B+\max(R,G))$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedColorContactWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_color_contact_words(2,1,1,1)==6);
}
~~~

## 成立する理由

RG を一つの印に縮約する。青と印の並びの隙間は、別の RG を作らないため必ず緑の列の後に赤の列が続く。隙間への2色の独立な配分と印の置き方を二項係数で掛ける。

**関連問題：** [ABC266G](https://atcoder.jp/contests/abc266/tasks/abc266_g)

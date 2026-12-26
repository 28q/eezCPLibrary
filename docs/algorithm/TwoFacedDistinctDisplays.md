---
title: 二色の面がある全ての札について一面を選び、見える色数を最大化する
documentation_of: ../../daily/algorithm/TwoFacedDistinctDisplays.hpp
---

各札の表と裏に色番号が一つずつ書かれている。札ごとに見せる面を独立に一つ選ぶ。 同時に見える異なる色の最大数を求める。

## API

`two_faced_distinct_displays(cards)` は符号付き64ビットの色番号対を受け取る。両面同色・同型の札の重複も可。

~~~cpp
#include "daily/algorithm/TwoFacedDistinctDisplays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> a{ {1,2},{2,3},{2,2} }; assert(two_faced_distinct_displays(a)==3);
}
~~~

## 正当性と計算量

色を頂点、札を無向辺とする。連結成分の辺数を $E$、頂点数を $V$ とすれば上限は $\min(E,V)$。木は根以外の各頂点に親辺を向ければ $V-1$ 色。サイクルがあれば周上は循環方向を向け、外側へ木を伸ばせば全 $V$ 色になる。自己ループ・二重辺も同様。

札数 $N$ として座標圧縮と成分合算を含め時間 $O(N\log N)$、空間 $O(N)$。

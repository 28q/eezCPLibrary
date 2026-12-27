---
title: 各接頭辞から復元抽出した二値の最大値の期待値を求める
documentation_of: ../../daily/algorithm/PrefixTwoDrawMaximum.hpp
---

整数列の各非空接頭辞について、そこから独立一様に 2 回取り出した値の最大値の期待値を求める。

## API

`eez::daily::prefix_two_draw_maximum(values)`

各接頭辞長順に、期待値を法 998244353 で返す。符号付き入力および値の重複を許す。 $N<998244353$。順序付き・復元抽出であり、同じ添字を 2 回選んでもよい。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixTwoDrawMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=prefix_two_draw_maximum({2,2,2}); assert((q==std::vector<int>{2,2,2}));
}
~~~

## 成立する理由

新しい値 $v$ を含む順序対は、相手が $v$ 以下なら最大が $v$、それ以外なら相手の値になる。値別の個数・和から寄与を加え、各接頭辞長の二乗で割る。

**関連問題：** [ABC276F](https://atcoder.jp/contests/abc276/tasks/abc276_f)

---
title: 最大値と MEX の平均を切り上げて集合に加える
documentation_of: ../../daily/algorithm/MaxMexInsertGrowth.hpp
---

非負整数の袋で毎手、最大値と MEX の平均を切り上げた数を追加する。空袋の最初の追加値は 0 とする。 指定手数後に含まれる値の種類数を求める。

## API

`max_mex_cardinality(values, steps)`。入力重複は無視してよい。値・手数は非負32ビット、返り値は64ビット整数。

~~~cpp
#include "daily/algorithm/MaxMexInsertGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,1,5,5};
    assert(max_mex_cardinality(a,20)==4);
}
~~~

## 正当性と計算量

袋が $0$ から最大値までをすべて含むなら、毎回直後の値を追加して伸び続ける。それ以外なら追加値は MEX より大きく（MEX と最大値が異なる）、最大値以下。最初の手でどちらも変化しないため、2 手目以降は同じ値を追加する。

値の個数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。

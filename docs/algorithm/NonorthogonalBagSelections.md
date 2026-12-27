---
title: 選んだ二本がどれも直交しない平面ベクトルの非空選択を数える
documentation_of: ../../daily/algorithm/NonorthogonalBagSelections.hpp
---

平面上の整数ベクトルが添字付きで与えられる。選んだ異なるどの二本の内積も0であってはならない。 条件を満たす非空の添字集合数を法1,000,000,007で返す。

## API

`nonorthogonal_bag_selections(v)` は絶対値が符号付き64ビットに収まる整数成分の組を受ける。ゼロベクトルを含めてよい。

~~~cpp
#include "daily/algorithm/NonorthogonalBagSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> a{ {1,0},{0,2},{0,0} }; assert(nonorthogonal_bag_selections(a)==3);
}
~~~

## 正当性と計算量

非零ベクトルは同一直線方向にまとめる。各方向クラスに直交する方向はただ一つなので、直交クラス対のサイズが $a,b$ のとき選択は片側だけに限り $2^a+2^b-1$ 通り。互いに独立な対を掛け、空選択を除く。零ベクトルを使うときは一本のみなので零の個数を足す。

時間 $O(N(\log(N+2)+\log(C+2)))$、空間 $O(N)$。$C$ は最大絶対成分。

---
title: 同色ペアは無料、異色ペアは値の差を払うときの全員のペア分けを最小費用にする
documentation_of: ../../daily/algorithm/ThreeColorPairDistance.hpp
---

偶数個の品に三色のいずれかと数値が付く。全品を二個組にし、同色なら費用0、異色なら値の絶対差を払う。 全ペアの最小合計費用を返す。

## API

`three_color_pair_distance(items)`。各要素は色番号0..2と符号付き64ビット値。空列の費用は0。

~~~cpp
#include "daily/algorithm/ThreeColorPairDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,std::int64_t>> a{ {0,1},{1,10},{2,2},{2,9} }; assert(three_color_pair_distance(a)==2);
}
~~~

## 正当性と計算量

奇数個の色は0または2色。後者をA,B、残りをCとする。AB辺を使うなら最小AB差にでき、残りは同色。使わないならAC辺とBC辺を少なくとも一つずつ必要とする。両最小辺が別のC要素なら同時に使える。同一なら三角不等式よりそのA,Bを直接組にした方が高くない。各二色の最小距離はソート列の二本ポインタで計算する。

時間 $O(N\log N)$、空間 $O(N)$。

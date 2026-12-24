---
title: 各追加直後の MEX を指定通りにする
documentation_of: ../../daily/algorithm/PrefixMexAppendConstruction.hpp
---

空列に非負整数を一つずつ追加する。各回の MEX が与えられた列 Q に等しくなる追加値を求める。 代入する値の列。

## API

`eez::daily::prefix_mex_append_construction(q)`

MEX は集合にない最小の非負整数。不能なら std::nullopt。N<INT_MAX−1。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixMexAppendConstruction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> q{1,1,3};
    auto a=prefix_mex_append_construction(q);
    assert(a && (*a)[0]==0 && (*a)[2]==1);
}
~~~

## 成立する理由

MEX が上がる回は直前の MEX を置くほかない。動かない回に、いつか MEX として必要な値を先に埋めることはできない。他の値のうち小さいものから埋めれば、将来の上昇で飛び越える必要がある小さい穴を最も早く消せる。残りで新たな MEX が未指定値を通り越すかは実際に更新して確認する。

---
title: 偶数長区間の右半分を左半分に複写してそろえる
documentation_of: ../../daily/algorithm/RightHalfCopyUniform.hpp
---

P の偶数長の連続区間について右半分を左半分に上書きし、全要素を指定値にする。 最小手数の区間列。

## API

`eez::daily::right_half_copy_uniform(p,value)`

戻り値 {left,half} は [left+half,left+2half) を [left,left+half) にコピー。末尾を変えられない場合は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightHalfCopyUniform.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,1,2};
    auto s=right_half_copy_uniform(p,2);
    assert(s && s->size()==2 && s->back().left==0);
}
~~~

## 成立する理由

右端の不一致 r を直す手の半幅は $N-1-r$ 以下。したがって一手では r からその幅以上左にある点を同時に直せない。右側のそろった部分を可能な限り複写し、次に残った右端不一致に移る。各回が選ぶ不一致の組は同じ一手で直せないためこの回数が下界にもなる。

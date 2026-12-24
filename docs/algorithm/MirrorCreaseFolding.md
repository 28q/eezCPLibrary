---
title: 重なる数字が全て一致するように帯の端を折る
documentation_of: ../../daily/algorithm/MirrorCreaseFolding.hpp
---

帯の左または右の一部を折り、鏡写しで対面する数値が全て同じときだけ折った側をたたむ。残る列を Q にする。 最少回の折り方（元区間、側、幅）。

## API

`eez::daily::mirror_crease_folding(p,q,limit)`

折る幅は正、残す側を超える長さは不可。既定 N≤300、最大 1000、超過は std::length_error。不能は std::nullopt。

**計算量：** $O(N^3)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MirrorCreaseFolding.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,2,1},q{2,1};
    auto a=mirror_crease_folding(p,q);
    assert(a && a->size()==1 && a->front().from_left);
}
~~~

## 成立する理由

見える値が一致する折りしか許さないので、状態は元の帯のうちまだ見えている一区間で決まる。各折り目で等しい鏡像の半径を前計算すれば幅の可否は定数時間。初期区間から幅の許される両端折りを幅優先でたどれば、最初に Q と一致した区間までの手数が最小。

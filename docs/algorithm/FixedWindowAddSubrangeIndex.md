---
title: 指定区間の内側だけで固定幅加算して目標に合わせる
documentation_of: ../../daily/algorithm/FixedWindowAddSubrangeIndex.hpp
---

二列 $P,Q$ と窓幅 $K$ を固定する。問い合わせ区間に含まれる長さ $K$ の窓だけに任意の整数を加えて区間内を一致させられるか求める。

## API

`eez::daily::FixedWindowAddSubrangeIndex(p,q,k).reachable(l,r)`

静的な列に対する半開区間 `[l,r)` の到達可否。 $K>0$。添字不正は `out_of_range`。窓が入らない短い区間では同一列の場合だけ成功。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 前処理 $O(N)$ 時間・空間、判定 $O(\min(K,r-l))$ 時間・追加 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedWindowAddSubrangeIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FixedWindowAddSubrangeIndex ix({0,0,0},{1,2,1},2);
    assert(ix.reachable(0,3) && !ix.reachable(0,2));
}
~~~

## 成立する理由

幅 $K$ の窓には各剰余類が1回ずつ現れるため、差の剰余類別総和は全部等しい必要がある。逆に、左から窓を足して各点を処理すると最後の $K-1$ 点だけが残る。剰余類別総和の等しさは保たれ、残りのない剰余があるため残差はすべて0。短い区間では欠けた剰余の和0も考慮する。

**関連問題：** [ABC288 D](https://atcoder.jp/contests/abc288/tasks/abc288_d)

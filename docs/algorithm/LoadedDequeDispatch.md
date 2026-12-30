---
title: Deque の両端削除による指定順列の取得
documentation_of: ../../daily/algorithm/LoadedDequeDispatch.hpp
---

## 問題

両端からしか取り出せない列 $P$ が与えられる。左右いずれかから1個ずつ取り出して列 $Q$ を作れるか求める。値の重複を許す。

## API

`loaded_deque_dispatch(p,q)` は可否・左右の選択列を返す。

全品が最初から入っており、途中の追加はできない。L/R はその時点での左端/右端。両端の値が同じでも片側を固定せず調べる。長さや内容が一致しなければ nullopt。

## 計算量

$N$ は入力要素数。 時間 $O(N^2)$、領域 $O(N^2)$。

## なぜ正しいか

k 個を取り出した時点で左を i 回使ったとする。残りは P[i,N-k+i) と一意に決まる。次の目標と左右の端を比較して遷移し、成功状態から直前の操作を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LoadedDequeDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,1,3}, q{3,1,1,2};
    auto s=loaded_deque_dispatch(p,q); assert(s && s->size()==4);
}
~~~
{% endraw %}

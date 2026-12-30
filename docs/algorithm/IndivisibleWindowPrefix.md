---
title: 指定区間内の各点への不可分な加算を選ぶ目標列の初到達時刻
documentation_of: ../../daily/algorithm/IndivisibleWindowPrefix.hpp
---

値列と時系列の指定区間・加算量の組が与えられる。各更新で区間内の各位置について指定量を加えるか何もしないかを選ぶ。目標列に厳密一致できる最短の更新接頭辞長を求める。 全位置で厳密一致できる最短の先頭クエリ数。

## API

`eez::daily::indivisible_window_prefix(p,q,grants,word_budget)`

各操作の量は非負。中間量だけの付与は不可。初回から一致なら 0。長さ違い・不正・不能は `std::nullopt`。bitset の 64 ビット語数合計が指定予算（既定 2,000,000）を超えた場合は `std::length_error`。

**計算量：** 最大不足量 $D$、処理窓の延べ長 $W$、付与数 $M$ として $O(N+M+(N+W)(1+D/64))$ 時間。空間は各不足量分のビット列と $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IndivisibleWindowPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0},q{5};
    std::vector<IndivisibleWindowGrant> g{ {0,1,2},{0,1,4},{0,1,3} };
    assert(indivisible_window_prefix(p,q,g)==3);
}
~~~

## 成立する理由

同じ窓を使っても各位置の選択は独立なので、位置ごとに 0/1 部分和の集合を持つ。量 $a$ が届くとビット集合 $S$ を $S\cup(S+a)$ に更新する。語を上位から走査して同一クエリの複数回利用を防ぐ。各位置が目標を最初に作れるようになった後は続きの配布を無視できる。全部が初めて成功した時刻が答え。

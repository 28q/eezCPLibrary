---
title: 完全二分木の根葉パスに選択数下限を課す最小重み選択
documentation_of: ../../daily/algorithm/BracketPathAttendancePurchases.hpp
---

## 問題

完全二分トーナメントの試合価格と、各参加者の許容欠席数が与えられる。どの勝敗でも各参加者の試合欠席枠を満たすよう試合券を前もって買う最小費用を求める。

## API

`minimum(miss, price)`。`miss` は左から並べた葉（チーム）の欠席上限、チーム数 $N$ は二の冪。`price` は二分ヒープ番号 $1,\ldots,N-1$ の試合価格をこの順で詰めた配列。$N=1$ なら価格列は空。

## 計算量

時間 $O(N\log N)$、空間 $O(N\log N)$。

## なぜ正しいか

どのチームも自分の葉から根まで勝ち上がる可能性がある。したがって全葉についてその根経路の未購入試合数が上限以内であればよい。各頂点で「既に祖先で欠席した数」を状態とし、現在の試合を買えばそのまま子へ、買わなければ欠席数を一つ増やして子へ渡す。子部分木の費用は独立に足せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BracketPathAttendancePurchases.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> miss{1,1,0,1};std::vector<std::uint32_t> price{1,1,1};
    assert(BracketPathAttendancePurchases::minimum(miss,price)==2);
}
~~~
{% endraw %}

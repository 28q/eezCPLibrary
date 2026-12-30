---
title: 全項同値の指定区間で半数未満のビットを反転する列変換
documentation_of: ../../daily/algorithm/ScheduledMinorityRewrites.hpp
---

指定順に二値列の区間を処理し、処理前に全て同色であれば半数未満を書き換えて目標列にする。 到達判定と、各操作直前の一様ビット。

## API

`eez::daily::scheduled_minority_rewrites(p,q,windows)`

各 [left,right) は非空の範囲内の区間。0 個だけ変えてもよい。不正入力・到達不能は `std::nullopt`。各時点で変えた位置を列挙する API ではない。 $N>\lfloor \mathrm{INT\_MAX}/4\rfloor$ は `std::length_error`。

**計算量：** 窓数を $M$ として $O(N+M\log(N+1))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ScheduledMinorityRewrites.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,1},q{1,0,1};
    std::vector<BinaryRewriteInterval> w{ {0,3} };
    assert(scheduled_minority_rewrites(p,q,w)->front()==1);
}
~~~

## 成立する理由

操作後の指定区間には、変更前の一様ビットが必ず厳密過半数残る。逆順に多数決し、同数なら失敗、そうでなければ全区間をそのビットで埋め戻す。最後に P と一致することが必要十分。逆の復元列を逆順にたどれば合法な順方向操作を再現できる。区間代入と区間和を遅延セグメント木で行う。

**関連問題：** [CF 1477B: Nezzar and Binary String](https://codeforces.com/problemset/problem/1477/B)

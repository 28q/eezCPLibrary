---
title: 離席時間付き最小番号の空き処理器への逐次割当
documentation_of: ../../daily/algorithm/ReturningWorkerDispatch.hpp
---

## 問題

荷の到着時刻・数量・受取人の離席時間の列が与えられる。
荷が到着したら、その時点で空いている最小番号の作業者1人に渡す。
受取人は指定時間だけ離席して復帰する。空いている人がいなければその荷を渡さない。
各作業者が受け取る数量を求める。

## API

`returning_worker_dispatch(workers,requests)` は作業者ごとの受領合計 `received` と
各荷の受取人 `recipient` を返す。渡せなかった荷の受取人は −1。

- 作業者番号は0始まり。全員初めは空いている。
- 荷は時刻非降順。同一時刻では入力順に処理する。
- 復帰は同時刻の荷の受領より先。離席時間0も可。
- 時刻・数量は非負64ビット。将来の復帰時刻が64ビット域を越えた人は以後の入力では復帰しない。
- 受領合計が64ビット域を超えると `overflow_error`。

## 計算量

作業者数を $N$、荷の数を $M$ とする。
時間 $O(N+M\log(N+2))$、領域 $O(N+M)$。

## なぜ正しいか

空いている作業者の最小番号と、離席中の最早復帰時刻を2個のヒープで管理する。
各到着時刻までの復帰を全て処理すれば、空いている集合はその時刻の実際の集合に一致する。
そこで最小番号を選び、次の復帰を登録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReturningWorkerDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<ReturningWorkerRequest> r{ {0,3,2},{1,4,1},{2,5,0} };
    auto p=returning_worker_dispatch(2,r);
    assert(p.received==std::vector<std::uint64_t>({8,4}));
    assert(p.recipient==std::vector<int>({0,1,0}));
}
~~~
{% endraw %}

---
title: 2 人が同じ本を共有せず全冊を読む最短日程
documentation_of: ../../daily/algorithm/TwoReadersBookSchedule.hpp
---

一冊ずつしかない本の所要時間 $a_i$ が与えられる。2 人が各本を 1 回ずつ最初から最後まで読み、同じ人の 2 冊または同じ本の 2 人の読書時間が重ならないようにする。全てを読み終える最短時刻と実際の日程を求める。

## API

`eez::daily::schedule_two_readers(duration)` は `finish` と、各人・各本の開始時刻 `start[r][i]` を返す。読書区間は半開。長さ 0 の本は一瞬で処理でき、空の入力の終了時刻は 0。所要時間は `uint32_t`、終了・開始時刻は `uint64_t`。冊数が $2^{32}-1$ を超えると `length_error`。[CSES 1631: Reading Books](https://cses.fi/problemset/task/1631) の最短時間に加え、元の添字で復元する。

~~~cpp
#include "daily/algorithm/TwoReadersBookSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint32_t> t{7, 1, 2};
    auto p = eez::daily::schedule_two_readers(t);
    assert(p.finish == 14);
    assert(p.start[0][0] == 0 && p.start[1][0] == 7);
}
~~~

## 正当性と計算量

全冊の所要時間の和を $S$、最長の一冊の所要時間を $L$ とする。各人は少なくとも $S$、最長本を 2 人が順に読むには少なくとも $2L$ の時間が必要である。

1 人目は最長本を先に、2 人目は残りの本を先に読む。残りの本は両者とも同じ順で読み、各本の 2 人の開始時刻の差は $L$ なので重ならない。2 人目が最長本を始めるのは、自分が他の本を読み終え、かつ 1 人目が最長本を返した時刻 $\max(S-L,L)$。これで下界 $\max(S,2L)$ を達成する。

冊数 $N$ として時間 $O(N)$、返却する日程 $O(N)$、それ以外の追加空間 $O(1)$。

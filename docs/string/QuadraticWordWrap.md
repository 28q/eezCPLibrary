---
title: 行の余り幅の二乗和を最小にする改行
documentation_of: ../../daily/string/QuadraticWordWrap.hpp
---

## 問題

語の幅の列、語間の空き幅、行の最大幅に対して、語を分割せず順番に行へ並べる。
各行の余り幅の二乗和が最小になる改行位置を求める。最後の行だけ費用から除くこともできる。

## API

- `eez::daily::quadratic_word_wrap(words,width,gap=1,last_line_free=true)`：`uint32_t` の語幅列、行幅、語間幅を渡す。余り幅は行幅から語幅の和と語間幅の和を引いた値。
- `cost` は最小費用、`boundaries` は0始まりの境界列（0と語数を含む）。隣り合う境界から行の半開区間を得る。
- 行幅に収まらない語があれば `nullopt`。空入力は費用0、境界は0のみ。幅0の語も許す。
- 行幅・語間幅の上限は $2\times10^6$、語数の上限は $2\times10^6$。前者の超過は `invalid_argument`、後者は `length_error`。

~~~cpp
#include "daily/string/QuadraticWordWrap.hpp"
#include <cassert>
int main() {
    const std::uint32_t w[]{3,2,3};
    const auto r=eez::daily::quadratic_word_wrap(w,6);
    assert(r && r->cost==0 && r->boundaries[1]==2);
}
~~~

## 計算量

行末候補の位置に対して、同じ二次項を持つ費用関数を、幅に収まる区間だけ Li Chao 木へ登録する。
各行末で最小費用を選び、前の境界を記録する。

語数 $N$ に対して時間 $O(N\log^2 N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

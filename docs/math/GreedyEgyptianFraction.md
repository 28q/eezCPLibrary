---
title: 貪欲エジプト分数分解
documentation_of: ../../daily/math/GreedyEgyptianFraction.hpp
---

## 問題

非負の有理数 $$p/q$$ と項数の上限 $$K$$ が与えられる。
整数部を取り除いた後、残りを超えない最大の単位分数 $$1/d$$ を順に引き、
得られた分母列と残りを求める。

分母は狭義単調増加する。項数上限か整数型の範囲で止まった場合も、
整数部・採用済みの項・残りの和は入力に等しい。

## API

- `greedy_egyptian_fraction(p,q,K=64)`:
  $$p,q$$ は `uint64_t`、$$q>0$$。ゼロ分母は `std::invalid_argument`。
- 結果の `integer_part` は整数部、`denominators` は分母列。
  残りは既約の `remainder_numerator / remainder_denominator`。
- `status` は `complete`（残りゼロ）、`term_limit`（項数上限）、または
  `denominator_overflow`（次の項を引いた後の既約分母が $$2^{64}-1$$ を超える）。
  最後の場合、その項は採用しない。$$K=0$$ でも整数部は返す。
- 残りが既約の $$a/b$$ なら $$d=\lceil b/a\rceil$$。
  $$b$$ を $$a$$ で割った余りから次の分子を求め、積 $$bd$$ を作る前に約分する。
  この貪欲規則での分解を返し、項数最小の分解は求めない。

## 計算量

検査した貪欲ステップ数を $$T$$、64 ビット整数の最大値を $$U$$ とすると、
初期化と各ステップはそれぞれ $O(\log U)$、出力を除く追加領域は $O(1)$。
停止前に残りがゼロになるか、次のステップで止まるため $$T\le K$$。

## 使用例

~~~cpp
#include "daily/math/GreedyEgyptianFraction.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    auto r=eez::daily::greedy_egyptian_fraction(13,7);
    assert(r.integer_part==1 && (r.denominators==std::vector<std::uint64_t>{2,3,42}));
    assert(r.status==eez::daily::GreedyEgyptianFraction::Status::complete);
}
~~~

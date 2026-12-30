---
title: 個別下限を満たす比例配分の K 要素選択最小費用
documentation_of: ../../daily/algorithm/ProportionalWageSelection.hpp
---

各人は正の品質 $q_i$ と最低額 $w_i$ を持つ。選んだ全員の配分は品質に比例し、各人の最低額以上とする。 ちょうど $K$ 人の総配分の最小値を既約分数で返す。

## API

名前空間は `eez::daily`。`minimum_proportional_pay(quality,wage,k)`。$K>N$ は `nullopt`、不正な品質・長さは `invalid_argument`。全品質和と最大最低額の積を 64 bit 内に制限（超過は `length_error`）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ProportionalWageSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=minimum_proportional_pay(A{10,20,5},A{70,50,30},2); assert(r && r->first==105 && r->second==1);
}
~~~

## 正当性と計算量

候補者を要求比率 $w_i/q_i$ の昇順に処理する。現在比率を上限に選べる人の中で、品質和が最小となる $K$ 人を最大ヒープで持つ。ある最適集合で最大要求比率となる人を処理した時点では、その集合も候補に含まれ、品質和はそれ以下。一方で計算した比例配分は後から緩めなくても最低額を満たす。分数比較は整数商と剰余積を比べ、浮動小数を使用しない。

人数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。

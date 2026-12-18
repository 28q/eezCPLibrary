---
title: 乗法分割の個数・順位
documentation_of: ../../daily/math/MultiplicativePartitionIndex.hpp
---

## 問題

正整数 \\(N\\) に対して、積が \\(N\\) になる 2 以上の因子の非減少列を数える。
因子の並べ替えは同じ分割として扱い、辞書順の順位と k 番目の分割も求める。
\\(N=1\\) では空列を一通りと数える。

## API

- `MultiplicativePartitionIndex(N, cap, max_states, max_trial)`:
  $N$ は正の `uint64_t`。必要な試し割り候補が `max_trial`（既定 $10^6$）を超えたら `std::length_error`。
  これは $N$ や素因数そのものの上限ではなく、試す除数の上限。試し割りが不要なら `max_trial=0` でも構築できる。
  `from_prime_factors(primes, cap, max_states)` なら既知の素因数列から構築できる。
  因子は順不同で、重複は指数を表す。空列は $N=1$。2未満は `std::invalid_argument`。
  各因子の素数性は検査しないため、素数であることは呼び出し側の前提。積の範囲外は std::overflow_error。
- `number()` は分割する元の整数を返す。`count()`: value は \\(\min(\text{実際の個数},\mathrm{cap})\\)。
  truncated は実際の個数が cap を厳密に超えるときだけ真。
- `kth(k)` / `rank_of(parts)`: 0-indexed の辞書順順位で相互に変換する。
  未存在・不正な分割・順位が cap 以上の場合は std::nullopt。
- `N` と `cap` は正で、0は `std::invalid_argument`。`cap` の既定値は `UINT64_MAX`。
  `max_states`（既定250000）の検査は必要な部分問題の登録時に行い、予算を超えると `std::length_error`。
  構築の成功だけでは全照会が通るとは限らない。照会はメモを更新し、同一インスタンスに対する並行照会には同期が必要。

## 計算量

約数数を \\(D\\)、探索した状態数を \\(S\\)、素因数列の長さを \\(F\\) とする。
試し割りを除く構築は \\(O(F\log(F+1)+D\log(D+1))\\)、計数は最悪
\\(O(SD\log(S+1))\\)、保存は \\(O(D+S)\\)。
順位変換では必要に応じて未計算の部分問題を追加し、各因子につき高々 \\(D\\) 候補を調べる。

状態は残りの積と最後に使った因子。次の因子が残りの積の平方根以下なら再帰し、
残りの積そのものを末尾の一因子とする場合を加える。因子の非減少性で重複をなくす。

## 使用例

~~~cpp
#include "daily/math/MultiplicativePartitionIndex.hpp"
#include <cassert>
int main() {
    eez::daily::MultiplicativePartitionIndex index(12);
    assert(index.count().value==4);
    const auto x=index.kth(1);
    assert(x&&(x.value()==std::vector<std::uint64_t>{2,6}));
    assert(index.rank_of(std::vector<std::uint64_t>{3,4})==2);
}
~~~

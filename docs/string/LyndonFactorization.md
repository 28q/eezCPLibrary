---
title: Lyndon 分解と辞書順最小の巡回シフト
documentation_of: ../../daily/string/LyndonFactorization.hpp
---

## 問題

全順序のある列 $S$ を、辞書順で非増加に並ぶ Lyndon 語に分解する。
Lyndon 語は、自身より短い空でない接尾辞すべてより辞書順で小さい語。
また、$S$ の巡回シフトのうち辞書順最小のものが始まる位置を求める。

## API

名前空間は `eez::daily`。

- `lyndon_factor_boundaries(s, less={})`：分解の境界を昇順に返す。隣り合う境界で各因子の半開区間が決まる。最初は0、最後は $$\lvert S\rvert$$。空列の結果は `{0}`（因子は0個）。
- `minimal_cyclic_rotation(s, less={})`：最小シフトの開始位置 `start` と、元の列を変えない最小の正の巡回シフト幅 `period` を返す。周期がなければ `period` は $$\lvert S\rvert$$。最小シフトが複数なら最小添字を返す。`start` は0始まりで、回転した列自体は返さない。空列では両方 $$0$$。
- 空でない列では、最小シフトを与える位置は `start` に `period` の倍数を加えて得られる範囲内の全位置。
- 入力は `size()` と添字アクセスを備え、`less` は狭義弱順序。同値性は、どちらの方向でも `less` が偽と定義し、分解・最小シフト・周期はいずれもその順序で求める。巡回シフトでは $$2\lvert S\rvert$$ が `size_t` に収まること。

~~~cpp
#include "daily/string/LyndonFactorization.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    auto cuts = eez::daily::lyndon_factor_boundaries("abab"sv);
    assert((cuts == std::vector<std::size_t>{0, 2, 4}));
    auto [start, period] = eez::daily::minimal_cyclic_rotation("baba"sv);
    assert(start == 1 && period == 2);
}
~~~

## 計算量

Duval 法を用い、いずれも時間 $O(|S|)$、出力を除く空間 $O(1)$。
巡回シフトでは列を 2 回連結した場合の要素を直接参照し、コピーは作らない。

## 検証

[Library Checker: Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization)

---
title: 最大周期区間（runs）と最長 Lyndon 接頭辞
documentation_of: ../../daily/string/Runs.hpp
---

列 $S$ に対して、区間の最小周期を $p$ としたとき、長さが $2p$ 以上で、その周期を保ったまま左右どちらにも1要素延ばせない区間を列挙する。区間長が $p$ の倍数である必要はない。
例えば列全体が同じ文字だけで長さ 2 以上なら、その全体が周期 1 の
一つの run になります。

```cpp
#include "daily/string/Runs.hpp"

int main() {
    auto runs = eez::daily::enumerate_runs("ababa");
    // ab の繰り返しを保つ最大区間は [0, 5)、最小周期は 2。
    return runs.size() != 1 || runs[0] != eez::daily::Run{2, 0, 5};
}
```

## API

- `eez::daily::enumerate_runs(text)`: `std::string_view` または
  整数型を要素とする `std::span` を受け取ります。`Run` のフィールドは
  `period, left, right` で、周期は最小周期、区間は半開 `[left,right)` です。
  結果は重複なしで `(period,left,right)` の順に整列した `std::vector<Run>`。`left` と `right` は0始まりの境界。列長が `INT_MAX` 以上なら `std::length_error`。
  空の列や一要素の列には run がありません。
- `eez::daily::lyndon_prefix_lengths(const SuffixIndex& index)`:
  各位置から始まる最長 Lyndon 語の長さを返します。
  Lyndon 語は非空で、自身の任意の真の非空接尾辞より辞書順で小さい語です。
  文字順は渡した `SuffixIndex` の順序に従います。

文字列は符号なしバイト列。NUL があれば、長さを明示した `std::string_view` を渡す。
整数列の比較は値の順序に従います。二つの文字順を使いますが、
列挙される周期区間そのものは順序に依存しません。

[Bannai et al. の L-root の性質](https://arxiv.org/abs/1406.0263)を用い、
通常・逆順それぞれの文字順で最長 Lyndon 語を調べます。
直後と比較し、周期を保てる限界まで左右それぞれに延ばします。
長さが周期の 2 倍以上なら出力候補です。
候補内の Lyndon 語は同じ周期長を持ち、真の接頭辞と接尾辞が一致しないため、
候補の周期より短い周期を持つことはありません。
左右へ伸ばせる限り伸ばしたため、得られた区間は極大です。

`lyndon_prefix_lengths` は単調スタックで O(N) 時間・領域です。
`enumerate_runs` は `SuffixIndex` を用いて O(N log N) 時間、
O(N + (N/64) log(N/64+1)) 領域です。空列・1要素の runs の列挙は定数時間。C++20・SIMD 不要です。

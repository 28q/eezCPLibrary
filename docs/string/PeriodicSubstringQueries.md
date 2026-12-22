---
title: 連続区間の短い最小周期を一括検索 (PeriodicSubstringQueries)
documentation_of: ../../daily/string/PeriodicSubstringQueries.hpp
---

## 問題

固定列とその複数の半開区間に対して、最小周期 $p$ が区間長の半分以下なら、その周期と同じ周期で延長できる最大の区間（run）を求める。問い合わせ区間自身が run の場合もある。
区間長が周期の整数倍である必要はありません。

## API

- `eez::daily::periodic_substring_queries(int n, span<const Run> runs, span<const pair<int,int>> queries)`:
  元の列の長さ n、元の列の真の最大周期区間をすべて含む列挙結果、問い合わせ `[l,r)` を渡します。
  run の順序は任意です。各 `Run` は `period, left, right` を持ちます。
  $n<0$、または `Run` が $0\le l\le r\le n$、$1\le p\le\lfloor(r-l)/2\rfloor$ を満たさない場合は `std::invalid_argument`。元の列に対する正しさと列挙漏れがないことは呼び出し側が保証します。
- `eez::daily::periodic_substring_queries(std::string_view text, span<const pair<int,int>> queries)`:
  バイト列から run の列挙も行います。長さが `INT_MAX` 以上なら `std::length_error`。
  整数列では先に `enumerate_runs(span)` を呼び、上の API に渡せます。

戻り値は入力と同じ順序の `std::vector<std::optional<Run>>` です。
該当する `Run` は問い合わせ区間を含み、その `period` が問い合わせの
最小周期です。該当しなければ `std::nullopt` です。
長さ 0・1 も `std::nullopt` です。位置は 0 始まりで、
範囲外または逆向きの問い合わせは `std::out_of_range` になります。

例えば文字列 `abababa` の区間 `[1,6)` の答えは
周期 2 と、それを含む run `[0,7)` です。
`[0,3)` は周期 2 が長さの半分を超えるので該当しません。
同梱の独自実行例 `tests/periodic_substring_queries_example.cpp` では、
入力を `文字列 Q` と Q 個の区間とし、`p l r` または `-1` を出力します。

短い最小周期を持つ区間は、その最小周期を保った最大周期区間に
延ばせます。そのため、問い合わせを含む run の最小周期を調べれば十分です。
左端の昇順に走査し、右端を逆向きに圧縮した Fenwick 木で
右端が問い合わせを覆う run の最小値を求めます。
参考: [Bannai et al., The Runs Theorem §5](https://arxiv.org/abs/1406.0263)。

run 数 R、問い合わせ数 Q に対し、事前列挙版は
$R+Q\ge2$ で時間 $O((R+Q)\log(R+Q))$、追加領域 $O(R+Q)$。$R+Q\le1$ なら定数時間・領域。
文字列を直接渡す版には run の列挙時間と領域が別にかかります。

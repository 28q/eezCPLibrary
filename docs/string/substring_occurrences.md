---
title: 部分文字列の窓内出現検索
documentation_of: ../../daily/string/substring_occurrences.hpp
---

固定した文字列の一部分をパターンとし、指定区間に完全に収まる
出現の個数や、開始位置順で何番目かを求める。重なりも数える。

## API

```cpp
#include "daily/string/substring_occurrences.hpp"
using eez::daily::SubstringOccurrences;
```

- `SubstringOccurrences(s)`：`std::string_view` を受け取る。
  前処理後は元の文字列を保持しなくてよい。
- `count(a,b,l,r)`：パターン `s[a:b]` の窓 `s[l:r]` 内での出現個数。
- `kth(a,b,l,r,k)`：開始位置の昇順で 0 始まりの第 `k` 番目を
  `std::optional<int>` で返す。該当なしや負の `k` は `std::nullopt`。

範囲はすべて 0 始まりの半開区間。パターンは非空、窓は空でもよい。
範囲が不正なら `std::invalid_argument` を投げる。文字列長は `INT_MAX` 未満。
添字は文字ではなくバイト単位。NUL を含め、任意のバイトを扱う。
外部パターンを渡す API ではない。

```cpp
SubstringOccurrences q("ababa");
auto c = q.count(0, 3, 0, 5);       // 2 (位置 0 と 2)
auto p = q.kth(0, 3, 0, 5, 1);      // 2
auto z = q.count(0, 3, 1, 4);       // 0
```

### 原理と計算量

接尾辞配列と LCP から、指定したパターンを接頭辞に持つ接尾辞の
連続区間を求める。その区間の接尾辞開始位置を、
窓に収まる範囲に絞って wavelet matrix で数える・選ぶ。

長さを $n$ として前処理の時間・空間は $O(n\log n)$、
各クエリは $O(\log n)$（$n\ge2$）。$n\le1$ では前処理・照会は定数時間。各ビット段で `int` の累積個数を
保存するので、大きな入力ではメモリ制限に注意。

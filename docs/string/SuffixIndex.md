---
title: 接尾辞配列・最長共通接頭辞の索引 (SuffixIndex)
documentation_of: ../../daily/string/SuffixIndex.hpp
---

接尾辞の辞書順や、二つの位置から何文字一致するかを、
ハッシュを使わずに調べる索引です。
半開区間で指定した部分列同士も定数時間で比較できます。

```cpp
#include "daily/string/SuffixIndex.hpp"

int main() {
    eez::daily::SuffixIndex a("banana");
    if (a.lce(1, 3) != 3) return 1;              // 共通接頭辞は ana
    return a.compare(1, 4, 3, 6) != 0;        // どちらも ana
}
```

## API

`eez::daily::SuffixIndex(s, descending=false)` に
`std::string_view` または整数型を要素とする `std::span` を渡します。
文字列は符号なしバイトの列として扱い、途中の NUL も有効です。
整数列は元の値を直接比較するので、負の値や整数型の最小値も扱えます。
`descending=true` なら文字・整数の大小順だけを反転します。
どちらの順序でも、一方が他方の接頭辞なら短い方を前に置きます。

- `size() const`: 元の列の長さ N。
- `suffix_array() const`: 空でない接尾辞の開始位置を辞書順に並べた列。
- `inverse_ranks() const` / `rank(i) const`: 開始位置 i の辞書順順位。
  空の接尾辞 `rank(N)` は −1 で、配列には含めません。
- `adjacent_lcp() const`: 隣り合う接尾辞の最長共通接頭辞長。
  添字 i は接尾辞配列の i と i+1 に対応します。
- `lce(i, j) const`: 開始位置 i と j の接尾辞が一致する長さ。
  どちらかが N なら 0 です。
- `compare(l, r, a, b) const`: 半開区間 `[l,r)` と `[a,b)`
  を比較し、前・同じ・後ろをそれぞれ −1・0・+1 で返します。

位置や順位は 0 始まりです。空の列も扱えます。
長さは `INT_MAX` 未満とし、長すぎる入力には `std::length_error` を送出します。
返された span は索引が保持する配列を参照します。索引の破棄・変更後は使用できません。
範囲外の位置や逆向きの区間は `std::out_of_range` を送出します。

構築は基数ソートを使うダブリングで O(N log(N+1))、
LCP の構築は O(N) 時間です。LCP の区間最小値を求めるために
64 要素のブロック内では単調スタックのビットマスクを、
ブロックをまたぐ場合はブロック最小値の疎テーブルを使います。
構築後の各問い合わせは O(1) 時間です。
領域は O(N + (N/64) log(N/64+1)) です（固定長 64 のブロック）。
C++20・SIMD 不要で、入力列そのものへの参照は保持しません。

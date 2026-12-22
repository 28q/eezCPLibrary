---
title: 部分列の前後探索と埋め込み
documentation_of: ../../daily/string/SubsequenceIndex.hpp
---

## 問題

固定列 $S$ に対して、指定値の次・前の出現位置を求める。
区間 $[l,r)$ とパターン列 $P$ が与えられた場合は、$P$ と等しい部分列を構成する位置列を求める。
各位置は昇順で、連続している必要はない。

## API

名前空間は `eez::daily`。

- `SubsequenceIndex(s, less={})`：値ごとの出現位置を前処理する。元の列は保持しない。`less` は狭義弱順序で、両方向で偽となる値を同一視する。`size()` は元の列長。
- `next(from, x)` / `prev(before, x)`：最小の $i\ge\mathrm{from}$ / 最大の $i<\mathrm{before}$ で、値が `x` の位置。なければ `nullopt`。
- `earliest(pattern, l, r)` / `latest(pattern, l, r)`：$[l,r)$ 内で辞書順最小・最大の位置列を返す。埋め込めなければ `nullopt`、空パターンなら空の位置列。
- 位置・境界は0始まり。`from` と `before` は両方とも $$[0,\lvert S\rvert]$$、埋め込みは $$0\le l\le r\le \lvert S\rvert$$ が前提（例外で返す API ではなく、デバッグ時に assert）。`next(|S|,x)` も `prev(0,x)` も該当なし。

~~~cpp
#include "daily/string/SubsequenceIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const eez::daily::SubsequenceIndex index("ababa"sv);
    assert(index.next(2, 'b') == 3 && index.prev(4, 'a') == 2);
    assert((*index.earliest("aa"sv, 0, 5) == std::vector<std::size_t>{0, 2}));
    assert((*index.latest("aa"sv, 0, 5) == std::vector<std::size_t>{2, 4}));
}
~~~

## 計算量

値の種類数を $\sigma$、値 x の総出現数を $f_x$ とする。
長さ $$N=\lvert S\rvert$$ の列に対し、構築時間は $\sigma\ge2$ で $O(N\log\sigma)$、1種類なら $O(N)$。空列は定数時間、空間は $O(N)$。
前後探索は $\sigma+f_x\ge2$ で $O(\log(\sigma+f_x))$、それ以外は定数時間。埋め込みは、パターン長が区間長以下なら各要素につき探索を高々1回、長さが区間を超えるなら定数時間。

---
title: fast FPS 逆元の内部実装
documentation_of: ../../fast/fps/detail/fps998_inv.hpp
---

## API

このヘッダは [fast FPS の逆元](https://28q.github.io/eezCPLibrary/fast/fps/fps998.hpp.html) の内部実装。
利用側は `fast/fps/fps998.hpp` を include し、`eez::fps998::inv(f,n)` または
`inv_to(f,out,workspace)` を呼ぶ。内部の `detail::inv_to_impl` は公開 API の入力検査を前提とするため、
直接呼ばない。`detail::inv_workspace` ではなく公開の `workspace` を再利用する。

## 計算量

公開 API では結果長 $$n\ge2$$ に対し時間 $$O(n\log n)$$、領域 $$O(n)$$。
結果長の上限や CPU 条件、入力と出力が重ならないことは公開ページを参照。

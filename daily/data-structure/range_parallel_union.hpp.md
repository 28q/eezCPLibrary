---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/range_parallel_union.cpp
    title: tests/range_parallel_union.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
    title: verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/range_parallel_union.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/range_parallel_union.hpp
  bundledCode: "#line 2 \"daily/data-structure/range_parallel_union.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/range_parallel_union.hpp.html\n\
    #include <bit>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nclass RangeParallelUnion {\n    int n_;\n    std::vector<std::vector<int>>\
    \ parent_;\n\n    static int root(std::vector<int>& p, int x) {\n        while\
    \ (p[x] >= 0) {\n            const int y = p[x];\n            if (p[y] >= 0) p[x]\
    \ = p[y];\n            x = y;\n        }\n        return x;\n    }\n\n    template<class\
    \ Hook>\n    int unite_block(int a, int b, int level, Hook& on_merge) {\n    \
    \    auto& p = parent_[level];\n        int x = root(p, a), y = root(p, b);\n\
    \        if (x == y) return 0;\n        if (p[x] > p[y]) std::swap(x, y);\n  \
    \      p[x] += p[y];\n        p[y] = x;\n        if (!level) {\n            on_merge(x,\
    \ y);\n            return 1;\n        }\n        const int half = 1 << (level\
    \ - 1);\n        const int left = unite_block(a, b, level - 1, on_merge);\n  \
    \      return left + unite_block(a + half, b + half, level - 1, on_merge);\n \
    \   }\n\npublic:\n    explicit RangeParallelUnion(int n) : n_(n) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative vertex count\");\n        for\
    \ (int len = 1; len <= n;) {\n            parent_.emplace_back(n - len + 1, -1);\n\
    \            if (len > n / 2) break;\n            len *= 2;\n        }\n    }\n\
    \n    int leader(int i) {\n        if (i < 0 || i >= n_) throw std::out_of_range(\"\
    vertex index\");\n        return root(parent_[0], i);\n    }\n\n    bool same(int\
    \ a, int b) { return leader(a) == leader(b); }\n    int size(int i) {\n      \
    \  const int r = leader(i);\n        return -parent_[0][r];\n    }\n\n    // Merge\
    \ a+i with b+i for 0 <= i < len; return the number of new vertex unions.\n   \
    \ // on_merge(winner, loser) runs after each new vertex union. It must not throw\n\
    \    // or call merge on this structure. Old component data can be kept externally.\n\
    \    template<class Hook>\n    int merge(int a, int b, int len, Hook&& on_merge)\
    \ {\n        if (len < 0 || len > n_ || a < 0 || b < 0 || a > n_ - len || b >\
    \ n_ - len)\n            throw std::out_of_range(\"range or length\");\n     \
    \   if (!len || a == b) return 0;\n        const int level = std::bit_width(static_cast<unsigned>(len))\
    \ - 1;\n        const int tail = len - (1 << level);\n        const int first\
    \ = unite_block(a, b, level, on_merge);\n        return first + (tail ? unite_block(a\
    \ + tail, b + tail, level, on_merge) : 0);\n    }\n\n    int merge(int a, int\
    \ b, int len) {\n        return merge(a, b, len, [](int, int) {});\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/range_parallel_union.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/range_parallel_union.hpp.html\n\
    #include <bit>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nclass RangeParallelUnion {\n    int n_;\n    std::vector<std::vector<int>>\
    \ parent_;\n\n    static int root(std::vector<int>& p, int x) {\n        while\
    \ (p[x] >= 0) {\n            const int y = p[x];\n            if (p[y] >= 0) p[x]\
    \ = p[y];\n            x = y;\n        }\n        return x;\n    }\n\n    template<class\
    \ Hook>\n    int unite_block(int a, int b, int level, Hook& on_merge) {\n    \
    \    auto& p = parent_[level];\n        int x = root(p, a), y = root(p, b);\n\
    \        if (x == y) return 0;\n        if (p[x] > p[y]) std::swap(x, y);\n  \
    \      p[x] += p[y];\n        p[y] = x;\n        if (!level) {\n            on_merge(x,\
    \ y);\n            return 1;\n        }\n        const int half = 1 << (level\
    \ - 1);\n        const int left = unite_block(a, b, level - 1, on_merge);\n  \
    \      return left + unite_block(a + half, b + half, level - 1, on_merge);\n \
    \   }\n\npublic:\n    explicit RangeParallelUnion(int n) : n_(n) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative vertex count\");\n        for\
    \ (int len = 1; len <= n;) {\n            parent_.emplace_back(n - len + 1, -1);\n\
    \            if (len > n / 2) break;\n            len *= 2;\n        }\n    }\n\
    \n    int leader(int i) {\n        if (i < 0 || i >= n_) throw std::out_of_range(\"\
    vertex index\");\n        return root(parent_[0], i);\n    }\n\n    bool same(int\
    \ a, int b) { return leader(a) == leader(b); }\n    int size(int i) {\n      \
    \  const int r = leader(i);\n        return -parent_[0][r];\n    }\n\n    // Merge\
    \ a+i with b+i for 0 <= i < len; return the number of new vertex unions.\n   \
    \ // on_merge(winner, loser) runs after each new vertex union. It must not throw\n\
    \    // or call merge on this structure. Old component data can be kept externally.\n\
    \    template<class Hook>\n    int merge(int a, int b, int len, Hook&& on_merge)\
    \ {\n        if (len < 0 || len > n_ || a < 0 || b < 0 || a > n_ - len || b >\
    \ n_ - len)\n            throw std::out_of_range(\"range or length\");\n     \
    \   if (!len || a == b) return 0;\n        const int level = std::bit_width(static_cast<unsigned>(len))\
    \ - 1;\n        const int tail = len - (1 << level);\n        const int first\
    \ = unite_block(a, b, level, on_merge);\n        return first + (tail ? unite_block(a\
    \ + tail, b + tail, level, on_merge) : 0);\n    }\n\n    int merge(int a, int\
    \ b, int len) {\n        return merge(a, b, len, [](int, int) {});\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/range_parallel_union.hpp
  requiredBy:
  - tests/range_parallel_union.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
documentation_of: daily/data-structure/range_parallel_union.hpp
layout: document
title: "\u533A\u9593\u306E\u5BFE\u5FDC\u4F4D\u7F6E\u3092\u4E00\u62EC\u7D50\u5408"
---

二つの同じ長さの区間について、対応する位置を一括で結合する。
区間は重なってよく、結合済みの組を含んでもよい。
成功した結合ごとに、連結成分の集約値を更新するコールバックを渡せる。

## API

- `RangeParallelUnion uf(n)`：0 始まりの `n` 頂点を用意する。
- `uf.merge(a,b,len)`：各 `0 <= i < len` について `a+i` と `b+i` を結合し、
  頂点の連結成分が実際に併合された回数を返す。二つの対応位置が既に同じ成分なら数えない。
- `uf.merge(a,b,len,hook)`：成功した結合ごとに `hook(winner,loser)` が
  1 回呼ばれる。引数は結合直前の代表で、
  呼び出し時点では `winner` が新しい代表になっている。
  上位の区間用 Union-Find の内部結合では呼ばない。代表の選ばれ方や呼び出し順に依存しないこと。
  コールバックから同じ構造の merge を呼ばず、例外を投げないこと。
- `uf.leader(i)`、`uf.same(i,j)`、`uf.size(i)`：代表、同一成分か、成分の大きさ。

区間は半開区間。両方とも `[0,n)` 内に収まること。
長さ 0 のときは何も変えず 0 を返し、開始位置として `n` も指定できる。
正しい範囲で同じ開始位置の区間を結合する場合も何も変更しない。空構造での有効な結合は `merge(0,0,0)` のみ。

```cpp
#include "daily/data-structure/range_parallel_union.hpp"

int main() {
    eez::daily::RangeParallelUnion uf(6);
    std::vector<int> sums{1, 2, 3, 4, 5, 6};
    uf.merge(0, 2, 3, [&](int winner, int loser) {
        sums[winner] += sums[loser];
    });
    // 0、2、4 が同じ成分になる。
    return sums[uf.leader(0)] == 9 ? 0 : 1;
}
```

### 原理と計算量

各段 $j$ に、長さ $2^j$ の区間の開始位置を扱う Union-Find を置く。
同じ段で初めて結合した区間だけを二分して下の段へ伝える。
任意の長さは、左右の端から取った最大の 2 冪長の区間 2 本で覆える。

$n\ge2$ とする。前処理と空間は $O(n\log n)$。
$q$ 回の `merge` の合計時間は
$O((q+n\log n)\,\alpha(n))$（コールバックの費用は別）。$n\le1$ では構築・領域と各操作はいずれも定数。
1 回の結合で多数の成分がまとまることはある。
代表・同一成分・サイズの照会は償却 $O(\alpha(n))$。

負の頂点数は `std::invalid_argument`、範囲外の区間や頂点は
`std::out_of_range` を投げる。

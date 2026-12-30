---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/online_substrings.cpp
    title: tests/online_substrings.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
    title: verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-online-number-of-substrings.test.cpp
    title: verify/verify-yosupo-string/yosupo-online-number-of-substrings.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/OnlineSubstrings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/OnlineSubstrings.hpp
  bundledCode: "#line 2 \"fast/string/OnlineSubstrings.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/OnlineSubstrings.hpp.html\n\
    #include <climits>\n#include <deque>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::fast {\n// Append-only\
    \ byte string. End-position counts live on the suffix-link tree;\n// the auxiliary\
    \ trees store root-to-state paths with no orientation changes.\nclass OnlineSubstrings\
    \ {\n    struct State {\n        std::uint64_t mass = 0;\n        int child[2]{},\
    \ parent = 0, span = 0, count = 0, pending = 0;\n        int link = 0, length\
    \ = 0, end = 0, head = -1;\n    };\n    struct Arc { int to, next; unsigned char\
    \ ch; };\n    std::deque<State> s = std::deque<State>(2); // 0 null, 1 empty string\n\
    \    std::deque<Arc> arcs;\n    std::vector<int> path;\n    int last = 1;\n  \
    \  std::uint64_t kinds = 0;\n    __uint128_t pairs = 0;\n\n    int edge(int v,\
    \ unsigned char c) const {\n        for (int i = s[v].head; i >= 0; i = arcs[i].next)\n\
    \            if (arcs[i].ch == c) return i;\n        return -1;\n    }\n    void\
    \ add_edge(int v, unsigned char c, int to) {\n        arcs.push_back({to,s[v].head,c});\n\
    \        s[v].head = int(arcs.size())-1;\n    }\n    bool root(int v) const {\n\
    \        const auto& p = s[s[v].parent];\n        return p.child[0] != v && p.child[1]\
    \ != v;\n    }\n    void apply(int v, int delta) {\n        if (!v) return;\n\
    \        auto& x = s[v];\n        x.count += delta;\n        x.pending += delta;\n\
    \        x.mass += std::uint64_t(x.span)*delta;\n    }\n    void push(int v) {\n\
    \        auto& x = s[v];\n        if (!x.pending) return;\n        for (int w\
    \ : x.child) apply(w,x.pending);\n        x.pending = 0;\n    }\n    void pull(int\
    \ v) {\n        auto& x = s[v];\n        int own = x.length-s[x.link].length;\n\
    \        x.span = own;\n        x.mass = std::uint64_t(own)*x.count;\n       \
    \ for (int w : x.child) {\n            x.span += s[w].span;\n            x.mass\
    \ += s[w].mass;\n        }\n    }\n    void rotate(int v) {\n        int p = s[v].parent,\
    \ g = s[p].parent;\n        int d = s[p].child[1] == v;\n        int mid = s[v].child[1-d];\n\
    \        if (!root(p)) s[g].child[s[g].child[1] == p] = v;\n        s[v].parent\
    \ = g;\n        s[v].child[1-d] = p;\n        s[p].parent = v;\n        s[p].child[d]\
    \ = mid;\n        if (mid) s[mid].parent = p;\n        pull(p);\n        pull(v);\n\
    \    }\n    void splay(int v) {\n        path.clear();\n        for (int x = v;;\
    \ x = s[x].parent) {\n            path.push_back(x);\n            if (root(x))\
    \ break;\n        }\n        for (auto it = path.rbegin(); it != path.rend();\
    \ ++it) push(*it);\n        while (!root(v)) {\n            int p = s[v].parent,\
    \ g = s[p].parent;\n            if (!root(p)) {\n                bool zig = (s[g].child[1]\
    \ == p) == (s[p].child[1] == v);\n                rotate(zig ? p : v);\n     \
    \       }\n            rotate(v);\n        }\n    }\n    void expose(int v) {\n\
    \        int tail = 0;\n        for (int x = v; x; x = s[x].parent) {\n      \
    \      splay(x);\n            s[x].child[1] = tail;\n            pull(x);\n  \
    \          tail = x;\n        }\n        splay(v);\n    }\n    int split(int q,\
    \ int length) {\n        expose(q);\n        // All older end positions of q belong\
    \ to the clone too. Detach\n        // the ancestors before changing the span\
    \ carried by q.\n        int ancestors = s[q].child[0], p = s[q].link, v = int(s.size());\n\
    \        s[ancestors].parent = 0;\n        s[q].child[0] = 0;\n        s.emplace_back();\n\
    \        s[v].length = length;\n        s[v].end = s[q].end;\n        s[v].count\
    \ = s[q].count;\n        s[v].parent = s[v].link = p;\n        s[q].parent = s[q].link\
    \ = v;\n        pull(q);\n        pull(v);\n        for (int e = s[q].head; e\
    \ >= 0; e = arcs[e].next)\n            add_edge(v,arcs[e].ch,arcs[e].to);\n  \
    \      return v;\n    }\npublic:\n    struct Match { int count, first; };\n  \
    \  struct Common { int text, other, length; };\n\n    int size() const { return\
    \ s[last].length; }\n    std::uint64_t distinct() const { return kinds; }\n  \
    \  __uint128_t equal_pairs() const { return pairs; }\n\n    void append(unsigned\
    \ char ch) {\n        if (size() >= INT_MAX/4) throw std::length_error(\"text\
    \ length\");\n        int v = int(s.size()), p = last;\n        s.emplace_back();\n\
    \        s[v].end = s[v].length = size()+1;\n        int e = -1;\n        while\
    \ (p && (e = edge(p,ch)) < 0) {\n            add_edge(p,ch,v);\n            p\
    \ = s[p].link;\n        }\n        int parent = 1;\n        if (p) {\n       \
    \     int q = arcs[e].to;\n            parent = q;\n            if (s[p].length+1\
    \ < s[q].length) {\n                parent = split(q,s[p].length+1);\n       \
    \         while (p) {\n                    int i = edge(p,ch);\n             \
    \       if (i < 0 || arcs[i].to != q) break;\n                    arcs[i].to =\
    \ parent;\n                    p = s[p].link;\n                }\n           \
    \ }\n        }\n        s[v].parent = s[v].link = parent;\n        pull(v);\n\
    \        kinds += s[v].span;\n        expose(v);\n        // A new suffix with\
    \ t previous occurrences creates exactly t pairs.\n        pairs += s[v].mass;\n\
    \        apply(v,1);\n        last = v;\n    }\n\n    // The empty pattern occurs\
    \ at every boundary, but does not contribute\n    // to distinct() or equal_pairs().\n\
    \    Match find(std::string_view pattern) {\n        if (pattern.empty()) return\
    \ {size()+1,0};\n        if (pattern.size() > std::size_t(size())) return {0,-1};\n\
    \        int v = 1;\n        for (unsigned char c : pattern) {\n            int\
    \ e = edge(v,c);\n            if (e < 0) return {0,-1};\n            v = arcs[e].to;\n\
    \        }\n        expose(v);\n        return {s[v].count,s[v].end-int(pattern.size())};\n\
    \    }\n\n    // Longest common substring. Break ties by other start, then text\
    \ start.\n    Common longest_common(std::string_view other) const {\n        if\
    \ (other.size() > INT_MAX) throw std::length_error(\"other text length\");\n \
    \       Common best{0,0,0};\n        int v = 1, length = 0;\n        for (int\
    \ j = 0; j < int(other.size()); ++j) {\n            unsigned char c = other[j];\n\
    \            int e;\n            while ((e = edge(v,c)) < 0 && v != 1) {\n   \
    \             v = s[v].link;\n                length = s[v].length;\n        \
    \    }\n            if (e < 0) continue;\n            v = arcs[e].to;\n      \
    \      ++length;\n            if (length > best.length)\n                best\
    \ = {s[v].end-length,j+1-length,length};\n        }\n        return best;\n  \
    \  }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/OnlineSubstrings.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/string/OnlineSubstrings.hpp.html\n\
    #include <climits>\n#include <deque>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::fast {\n// Append-only\
    \ byte string. End-position counts live on the suffix-link tree;\n// the auxiliary\
    \ trees store root-to-state paths with no orientation changes.\nclass OnlineSubstrings\
    \ {\n    struct State {\n        std::uint64_t mass = 0;\n        int child[2]{},\
    \ parent = 0, span = 0, count = 0, pending = 0;\n        int link = 0, length\
    \ = 0, end = 0, head = -1;\n    };\n    struct Arc { int to, next; unsigned char\
    \ ch; };\n    std::deque<State> s = std::deque<State>(2); // 0 null, 1 empty string\n\
    \    std::deque<Arc> arcs;\n    std::vector<int> path;\n    int last = 1;\n  \
    \  std::uint64_t kinds = 0;\n    __uint128_t pairs = 0;\n\n    int edge(int v,\
    \ unsigned char c) const {\n        for (int i = s[v].head; i >= 0; i = arcs[i].next)\n\
    \            if (arcs[i].ch == c) return i;\n        return -1;\n    }\n    void\
    \ add_edge(int v, unsigned char c, int to) {\n        arcs.push_back({to,s[v].head,c});\n\
    \        s[v].head = int(arcs.size())-1;\n    }\n    bool root(int v) const {\n\
    \        const auto& p = s[s[v].parent];\n        return p.child[0] != v && p.child[1]\
    \ != v;\n    }\n    void apply(int v, int delta) {\n        if (!v) return;\n\
    \        auto& x = s[v];\n        x.count += delta;\n        x.pending += delta;\n\
    \        x.mass += std::uint64_t(x.span)*delta;\n    }\n    void push(int v) {\n\
    \        auto& x = s[v];\n        if (!x.pending) return;\n        for (int w\
    \ : x.child) apply(w,x.pending);\n        x.pending = 0;\n    }\n    void pull(int\
    \ v) {\n        auto& x = s[v];\n        int own = x.length-s[x.link].length;\n\
    \        x.span = own;\n        x.mass = std::uint64_t(own)*x.count;\n       \
    \ for (int w : x.child) {\n            x.span += s[w].span;\n            x.mass\
    \ += s[w].mass;\n        }\n    }\n    void rotate(int v) {\n        int p = s[v].parent,\
    \ g = s[p].parent;\n        int d = s[p].child[1] == v;\n        int mid = s[v].child[1-d];\n\
    \        if (!root(p)) s[g].child[s[g].child[1] == p] = v;\n        s[v].parent\
    \ = g;\n        s[v].child[1-d] = p;\n        s[p].parent = v;\n        s[p].child[d]\
    \ = mid;\n        if (mid) s[mid].parent = p;\n        pull(p);\n        pull(v);\n\
    \    }\n    void splay(int v) {\n        path.clear();\n        for (int x = v;;\
    \ x = s[x].parent) {\n            path.push_back(x);\n            if (root(x))\
    \ break;\n        }\n        for (auto it = path.rbegin(); it != path.rend();\
    \ ++it) push(*it);\n        while (!root(v)) {\n            int p = s[v].parent,\
    \ g = s[p].parent;\n            if (!root(p)) {\n                bool zig = (s[g].child[1]\
    \ == p) == (s[p].child[1] == v);\n                rotate(zig ? p : v);\n     \
    \       }\n            rotate(v);\n        }\n    }\n    void expose(int v) {\n\
    \        int tail = 0;\n        for (int x = v; x; x = s[x].parent) {\n      \
    \      splay(x);\n            s[x].child[1] = tail;\n            pull(x);\n  \
    \          tail = x;\n        }\n        splay(v);\n    }\n    int split(int q,\
    \ int length) {\n        expose(q);\n        // All older end positions of q belong\
    \ to the clone too. Detach\n        // the ancestors before changing the span\
    \ carried by q.\n        int ancestors = s[q].child[0], p = s[q].link, v = int(s.size());\n\
    \        s[ancestors].parent = 0;\n        s[q].child[0] = 0;\n        s.emplace_back();\n\
    \        s[v].length = length;\n        s[v].end = s[q].end;\n        s[v].count\
    \ = s[q].count;\n        s[v].parent = s[v].link = p;\n        s[q].parent = s[q].link\
    \ = v;\n        pull(q);\n        pull(v);\n        for (int e = s[q].head; e\
    \ >= 0; e = arcs[e].next)\n            add_edge(v,arcs[e].ch,arcs[e].to);\n  \
    \      return v;\n    }\npublic:\n    struct Match { int count, first; };\n  \
    \  struct Common { int text, other, length; };\n\n    int size() const { return\
    \ s[last].length; }\n    std::uint64_t distinct() const { return kinds; }\n  \
    \  __uint128_t equal_pairs() const { return pairs; }\n\n    void append(unsigned\
    \ char ch) {\n        if (size() >= INT_MAX/4) throw std::length_error(\"text\
    \ length\");\n        int v = int(s.size()), p = last;\n        s.emplace_back();\n\
    \        s[v].end = s[v].length = size()+1;\n        int e = -1;\n        while\
    \ (p && (e = edge(p,ch)) < 0) {\n            add_edge(p,ch,v);\n            p\
    \ = s[p].link;\n        }\n        int parent = 1;\n        if (p) {\n       \
    \     int q = arcs[e].to;\n            parent = q;\n            if (s[p].length+1\
    \ < s[q].length) {\n                parent = split(q,s[p].length+1);\n       \
    \         while (p) {\n                    int i = edge(p,ch);\n             \
    \       if (i < 0 || arcs[i].to != q) break;\n                    arcs[i].to =\
    \ parent;\n                    p = s[p].link;\n                }\n           \
    \ }\n        }\n        s[v].parent = s[v].link = parent;\n        pull(v);\n\
    \        kinds += s[v].span;\n        expose(v);\n        // A new suffix with\
    \ t previous occurrences creates exactly t pairs.\n        pairs += s[v].mass;\n\
    \        apply(v,1);\n        last = v;\n    }\n\n    // The empty pattern occurs\
    \ at every boundary, but does not contribute\n    // to distinct() or equal_pairs().\n\
    \    Match find(std::string_view pattern) {\n        if (pattern.empty()) return\
    \ {size()+1,0};\n        if (pattern.size() > std::size_t(size())) return {0,-1};\n\
    \        int v = 1;\n        for (unsigned char c : pattern) {\n            int\
    \ e = edge(v,c);\n            if (e < 0) return {0,-1};\n            v = arcs[e].to;\n\
    \        }\n        expose(v);\n        return {s[v].count,s[v].end-int(pattern.size())};\n\
    \    }\n\n    // Longest common substring. Break ties by other start, then text\
    \ start.\n    Common longest_common(std::string_view other) const {\n        if\
    \ (other.size() > INT_MAX) throw std::length_error(\"other text length\");\n \
    \       Common best{0,0,0};\n        int v = 1, length = 0;\n        for (int\
    \ j = 0; j < int(other.size()); ++j) {\n            unsigned char c = other[j];\n\
    \            int e;\n            while ((e = edge(v,c)) < 0 && v != 1) {\n   \
    \             v = s[v].link;\n                length = s[v].length;\n        \
    \    }\n            if (e < 0) continue;\n            v = arcs[e].to;\n      \
    \      ++length;\n            if (length > best.length)\n                best\
    \ = {s[v].end-length,j+1-length,length};\n        }\n        return best;\n  \
    \  }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/string/OnlineSubstrings.hpp
  requiredBy:
  - tests/online_substrings.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-online-number-of-substrings.test.cpp
  - verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
documentation_of: fast/string/OnlineSubstrings.hpp
layout: document
title: "\u672B\u5C3E\u8FFD\u52A0\u4ED8\u304D\u7570\u306A\u308B\u90E8\u5206\u6587\u5B57\
  \u5217\u6570\u3068\u30D1\u30BF\u30FC\u30F3\u691C\u7D22\uFF08SAM\uFF09"
---

バイト列を末尾から伸ばしながら、出現回数・異なる部分文字列数・同一内容の出現ペア数を取得する。固定文字列向けの接尾辞配列とは異なり、追加ごとに索引を再構築しない。削除・中間置換・復元はない。

## API

`eez::fast::OnlineSubstrings` の初期状態は空。位置は 0 始まりで、NUL や 0xff も通常のバイトとして使える。

| 操作 | 内容 |
| --- | --- |
| `append(unsigned char c)` | 末尾に 1 バイト追加 |
| `size()` | 現在の長さ |
| `distinct()` | 非空部分文字列の内容の種類数（`std::uint64_t`） |
| `equal_pairs()` | 同じ非空部分文字列を表す異なる出現位置の**順序なし**ペアの総数（`__uint128_t`）。重なりも数える |
| `find(std::string_view pattern)` | `Match{count,first}`。最初の開始位置は不在なら −1。空パターンは各境界に出現し `{n+1,0}` |
| `longest_common(std::string_view other) const` | 共通**部分文字列**を `Common{text,other,length}` で返す。最長の中で `other` 側の開始位置、次に現在の文字列側の位置が最小。非空の共通部分がなければ全て 0 |

`find` は内部の補助木を更新するため非 const。追加後の長さが `INT_MAX/4` を超える場合と、LCS の相手の長さが `INT_MAX` を超える場合は `std::length_error`。これは表現上の上限で、実用上はメモリが先に制約になる。

実際に現れるバイト種類数を σ（最大 256）とすると、追加は償却 $O(σ+\log n)$、成功する検索は償却 $$O(σ\lvert pattern\rvert+\log n)$$、LCS は $$O(σ\lvert other\rvert)$$、3 つの統計の取得は $$O(1)$$。空など探索不要な場合はさらに短い。補助木は splay なので単発操作の対数時間を保証しない。SAM の状態・遷移、補助木、反復処理の作業領域は合計 $$O(n)$$。

```cpp
#include "fast/string/OnlineSubstrings.hpp"
#include <cassert>
#include <string_view>

int main() {
    eez::fast::OnlineSubstrings text;
    for (unsigned char c : std::string_view("ababa")) text.append(c);
    const auto m = text.find("aba");
    assert(m.count == 2 && m.first == 0); // [0,3) と [2,5)
    assert(text.distinct() == 9 && text.equal_pairs() == 7);
    const auto p = text.longest_common("zzabab");
    assert(p.text == 0 && p.other == 2 && p.length == 4);
}
```

## 原理

接尾辞オートマトン（SAM）の状態は終了位置集合を共有する。状態 `v` の長さと接尾辞リンク先の長さの差を span とすると、その状態が表す異なる非空部分文字列は span 個。各状態の最初の終了位置から最初の開始位置を得る。LCS は相手を左から走査し、遷移がなければ接尾辞リンクをたどる。最長値を初めて更新した時点が相手側の最左で、その状態の最初の終了位置を使う。

追加により新しい終了位置を持つのは、新文字列の接尾辞、すなわち新しい状態から根へのパス上の状態。各状態の既存出現回数を `count` とすると、増えるペアは `span * count` 個。リンク・カット木でこの積和を読んだ後、そのパスの `count` に一括で 1 を足す。クローンは生成時点で元と同じ過去の終了位置を持つので回数と最初の終了位置を継承し、元の span を 2 状態へ分けるだけ。新しい種類はクローンからでなく新たな状態の span から増える。

長さ $n$ でのペア数は最大 $n(n-1)(n+1)/6$（単一バイト反復で等号）。5,000,000 バイトの反復では 20,833,333,333,332,500,000 となり 64 ビット符号なしでも足りない。

## 検証・計測

Library Checker の Number of Substrings 24 件、Longest Common Substring 28 件をローカルで照合。対象は最終時点の種類数・LCS のみ。途中の統計、検索、最左条件、バイナリ入力、重なりは独立な直接計算と照合した。オンライン提出ではない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 回の中央値。4 種類・各 1,200 バイトの文字列 3 本で、各追加後の種類数・ペア数・検索を処理すると約 10.2 ms、毎回独立に静的 SAM を再構築して検索も走査すると約 525 ms。一方、8 バイト×1,000 本の検索だけなら直接走査 0.31 ms、索引検索 0.84 ms（追加処理は別に 1.77 ms）。

50 万バイトの単一バイト反復・4 種類ランダム・256 種類ランダムでは追加が約 0.121 / 1.61 / 3.32 s、別計測した索引単体のピーク RSS は約 32 / 56 / 42 MiB。大規模ケースの検索は 50 サンプルを直接照合、最終統計は独立 SAM（単一バイトは閉形式）と照合した。最終時点だけなら同じランダム入力の静的 SAM が約 0.71 / 0.73 s で有利。

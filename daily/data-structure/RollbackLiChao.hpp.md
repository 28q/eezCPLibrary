---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rollback_li_chao.cpp
    title: tests/rollback_li_chao.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
    title: verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLiChao.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackLiChao.hpp
  bundledCode: "#line 2 \"daily/data-structure/RollbackLiChao.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLiChao.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Lines over a fixed discrete domain. Ties prefer the smallest line ID.\n\
    class RollbackLiChao {\npublic:\n    using Coord=std::int64_t;\n    using Wide=__int128_t;\n\
    \    struct Line { Coord slope,intercept,id; };\n    struct Answer { Wide value;\
    \ Coord id; };\n\nprivate:\n    using Index=std::size_t;\n    struct Edit { Index\
    \ node; std::optional<Line> old; };\n    std::vector<Coord> x;\n    std::vector<std::optional<Line>>\
    \ tree;\n    std::vector<Edit> history;\n    bool maximize;\n\n    static Answer\
    \ evaluate(Line line,Coord x) {\n        return {Wide(line.slope)*x+line.intercept,line.id};\n\
    \    }\n    bool better(Answer a,Answer b) const {\n        if(a.value==b.value)\
    \ return a.id<b.id;\n        return maximize ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,Coord at) const {\n        return better(evaluate(a,at),evaluate(b,at));\n\
    \    }\n    void write(Index node,Line line) {\n        history.push_back({node,tree[node]});\n\
    \        tree[node]=line;\n    }\n    void insert(Index node,Index l,Index r,Line\
    \ line) {\n        if(!tree[node]) { write(node,line); return; }\n        const\
    \ Index m=l+(r-l)/2;\n        Line current=*tree[node];\n        if(better(line,current,x[m]))\
    \ {\n            write(node,line);\n            std::swap(line,current);\n   \
    \     }\n        if(r-l==1) return;\n        // The midpoint loser can only improve\
    \ on one side.\n        if(better(line,current,x[l])) insert(2*node,l,m,line);\n\
    \        else if(better(line,current,x[r-1])) insert(2*node+1,m,r,line);\n   \
    \ }\n    void segment(Index node,Index l,Index r,Index ql,Index qr,Line line)\
    \ {\n        if(qr<=l || r<=ql) return;\n        if(ql<=l && r<=qr) { insert(node,l,r,line);\
    \ return; }\n        const Index m=l+(r-l)/2;\n        segment(2*node,l,m,ql,qr,line);\n\
    \        segment(2*node+1,m,r,ql,qr,line);\n    }\n    Index rank(Coord v) const\
    \ {\n        return Index(std::lower_bound(x.begin(),x.end(),v)-x.begin());\n\
    \    }\n\npublic:\n    explicit RollbackLiChao(std::vector<Coord> coordinates,bool\
    \ maximum=false)\n        : x(std::move(coordinates)),maximize(maximum) {\n  \
    \      std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        std::vector<Coord>(x).swap(x);\n        if(x.size()>tree.max_size()/4)\
    \ throw std::length_error(\"Li Chao coordinate count\");\n        tree.resize(4*x.size());\n\
    \    }\n    std::size_t snapshot() const { return history.size(); }\n\n    void\
    \ rollback(std::size_t token) {\n        if(token>history.size()) throw std::out_of_range(\"\
    invalid Li Chao rollback depth\");\n        while(history.size()>token) {\n  \
    \          auto [node,old]=history.back();\n            tree[node]=old;\n    \
    \        history.pop_back();\n        }\n    }\n    void commit() { history.clear();\
    \ }\n\n    void add_line(Line line) { if(!x.empty()) insert(1,0,x.size(),line);\
    \ }\n    void add_segment(Coord l,Coord r,Line line) {\n        if(l>r) throw\
    \ std::invalid_argument(\"inverted Li Chao segment\");\n        const auto ql=rank(l),qr=rank(r);\n\
    \        if(ql<qr) segment(1,0,x.size(),ql,qr,line);\n    }\n\n    std::optional<Answer>\
    \ query(Coord at) const {\n        const Index i=rank(at);\n        if(i==x.size()\
    \ || x[i]!=at) throw std::out_of_range(\"unregistered Li Chao coordinate\");\n\
    \        std::optional<Answer> best;\n        for(Index node=1,l=0,r=x.size();;)\
    \ {\n            if(tree[node]) {\n                Answer a=evaluate(*tree[node],at);\n\
    \                if(!best || better(a,*best)) best=a;\n            }\n       \
    \     if(r-l==1) break;\n            const Index m=l+(r-l)/2;\n            if(i<m)\
    \ {node*=2;r=m;}\n            else {node=2*node+1;l=m;}\n        }\n        return\
    \ best;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackLiChao.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLiChao.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Lines over a fixed discrete domain. Ties prefer the smallest line ID.\n\
    class RollbackLiChao {\npublic:\n    using Coord=std::int64_t;\n    using Wide=__int128_t;\n\
    \    struct Line { Coord slope,intercept,id; };\n    struct Answer { Wide value;\
    \ Coord id; };\n\nprivate:\n    using Index=std::size_t;\n    struct Edit { Index\
    \ node; std::optional<Line> old; };\n    std::vector<Coord> x;\n    std::vector<std::optional<Line>>\
    \ tree;\n    std::vector<Edit> history;\n    bool maximize;\n\n    static Answer\
    \ evaluate(Line line,Coord x) {\n        return {Wide(line.slope)*x+line.intercept,line.id};\n\
    \    }\n    bool better(Answer a,Answer b) const {\n        if(a.value==b.value)\
    \ return a.id<b.id;\n        return maximize ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,Coord at) const {\n        return better(evaluate(a,at),evaluate(b,at));\n\
    \    }\n    void write(Index node,Line line) {\n        history.push_back({node,tree[node]});\n\
    \        tree[node]=line;\n    }\n    void insert(Index node,Index l,Index r,Line\
    \ line) {\n        if(!tree[node]) { write(node,line); return; }\n        const\
    \ Index m=l+(r-l)/2;\n        Line current=*tree[node];\n        if(better(line,current,x[m]))\
    \ {\n            write(node,line);\n            std::swap(line,current);\n   \
    \     }\n        if(r-l==1) return;\n        // The midpoint loser can only improve\
    \ on one side.\n        if(better(line,current,x[l])) insert(2*node,l,m,line);\n\
    \        else if(better(line,current,x[r-1])) insert(2*node+1,m,r,line);\n   \
    \ }\n    void segment(Index node,Index l,Index r,Index ql,Index qr,Line line)\
    \ {\n        if(qr<=l || r<=ql) return;\n        if(ql<=l && r<=qr) { insert(node,l,r,line);\
    \ return; }\n        const Index m=l+(r-l)/2;\n        segment(2*node,l,m,ql,qr,line);\n\
    \        segment(2*node+1,m,r,ql,qr,line);\n    }\n    Index rank(Coord v) const\
    \ {\n        return Index(std::lower_bound(x.begin(),x.end(),v)-x.begin());\n\
    \    }\n\npublic:\n    explicit RollbackLiChao(std::vector<Coord> coordinates,bool\
    \ maximum=false)\n        : x(std::move(coordinates)),maximize(maximum) {\n  \
    \      std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        std::vector<Coord>(x).swap(x);\n        if(x.size()>tree.max_size()/4)\
    \ throw std::length_error(\"Li Chao coordinate count\");\n        tree.resize(4*x.size());\n\
    \    }\n    std::size_t snapshot() const { return history.size(); }\n\n    void\
    \ rollback(std::size_t token) {\n        if(token>history.size()) throw std::out_of_range(\"\
    invalid Li Chao rollback depth\");\n        while(history.size()>token) {\n  \
    \          auto [node,old]=history.back();\n            tree[node]=old;\n    \
    \        history.pop_back();\n        }\n    }\n    void commit() { history.clear();\
    \ }\n\n    void add_line(Line line) { if(!x.empty()) insert(1,0,x.size(),line);\
    \ }\n    void add_segment(Coord l,Coord r,Line line) {\n        if(l>r) throw\
    \ std::invalid_argument(\"inverted Li Chao segment\");\n        const auto ql=rank(l),qr=rank(r);\n\
    \        if(ql<qr) segment(1,0,x.size(),ql,qr,line);\n    }\n\n    std::optional<Answer>\
    \ query(Coord at) const {\n        const Index i=rank(at);\n        if(i==x.size()\
    \ || x[i]!=at) throw std::out_of_range(\"unregistered Li Chao coordinate\");\n\
    \        std::optional<Answer> best;\n        for(Index node=1,l=0,r=x.size();;)\
    \ {\n            if(tree[node]) {\n                Answer a=evaluate(*tree[node],at);\n\
    \                if(!best || better(a,*best)) best=a;\n            }\n       \
    \     if(r-l==1) break;\n            const Index m=l+(r-l)/2;\n            if(i<m)\
    \ {node*=2;r=m;}\n            else {node=2*node+1;l=m;}\n        }\n        return\
    \ best;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RollbackLiChao.hpp
  requiredBy:
  - tests/rollback_li_chao.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
documentation_of: daily/data-structure/RollbackLiChao.hpp
layout: document
title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u4ED8\u304D Li Chao \u6728 (RollbackLiChao)"
---

照会座標の集合と、直線・半開区間付きの一次式の追加、巻き戻し、照会が与えられる。
指定座標に適用される一次式の最小値または最大値とその ID を求める。
現在の履歴を祖先まで巻き戻せるが、任意の一本だけの削除や破棄済み分岐への移動はできない。

```cpp
#include "daily/data-structure/RollbackLiChao.hpp"

int main() {
    eez::daily::RollbackLiChao tree({0, 1, 2});
    tree.add_line({2, 1, 7}); // y = 2x + 1
    auto old = tree.snapshot();
    tree.add_segment(1, 2, {0, 0, 8});
    if (tree.query(1)->id != 8 || tree.query(2)->id != 7) return 1;
    tree.rollback(old);
    return tree.query(1)->value != 3;
}
```

## API

`eez::daily::RollbackLiChao(std::vector<Coord> coordinates, bool maximum=false)`。
問い合わせに使う座標だけを最初に登録します。
順不同・重複を許し、`maximum=true` で最大値を求めます。
`Coord` は符号付き 64 bit 整数です。

- `add_line(Line)`: すべての登録座標に式 `slope*x+intercept` を追加します。
- `add_segment(l,r,Line)`: 同じ式を登録座標のうち `[l,r)` のみに追加します。
  境界座標は未登録でもよい。空区間や登録座標を一つも含まない区間は何もしない。逆向きの区間には `std::invalid_argument` を送出します。
- `query(x) const`: `value,id` の組を `std::optional<Answer>` で返します。
  同値では小さい ID を採用し、候補がなければ `std::nullopt` です。
  未登録座標には `std::out_of_range` を送出します。
- `snapshot() const`: 現在の上書き履歴の深さを返す。追加した直線の本数ではなく、追加によって履歴が増えないこともある。
- `rollback(token)`: 現在の履歴に残っている深さまで戻します。
  深さが現在より大きければ `std::out_of_range` です。
- `commit()`: 木の現在状態を変えず上書き履歴だけを破棄します。

`Line` は `slope, intercept, id` の順で、すべて 64 bit です。
スナップショットは同じ履歴の現在の祖先に対してだけ使えます。
数値が同じでも、破棄された分岐や `commit` 前のトークンは再利用しないでください。
`value` は符号付き 128 bit で、全 64 bit 範囲の座標・係数を正確に比較します。

重複込みの入力座標数を $M$、登録された異なる座標数を $N$ とする。構築は $O(M\log M)$。$M\le1$ の構築は定数時間。
一点照会は最悪 $O(\log(N+2))$。履歴記録の配列拡張を含め、全体追加は償却 $O(\log(N+2))$、区間追加は償却 $O(\log^2(N+2))$。
空の登録集合に直線を追加しても何も起きず、有効な問い合わせ座標はない。履歴を $K$ 件取り消す巻き戻しは $O(K)$。その件数が $0$ の場合は定数時間。
木は $O(N)$ 領域を使い、これに上書き履歴の確保済み容量が加わる。
`commit` 後も履歴の確保済み容量は再利用します。
GCC / Clang の 128 bit 整数を使いますが、SIMD は不要です。

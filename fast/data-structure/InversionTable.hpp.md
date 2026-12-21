---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/inversion_table.cpp
    title: tests/inversion_table.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
    title: verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/InversionTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/InversionTable.hpp
  bundledCode: "#line 2 \"fast/data-structure/InversionTable.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/InversionTable.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <functional>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Static, arbitrary query order. For i<j with key[j]<key[i], add\n// left[i]*right[j]\
    \ in this order. Multiplication need not commute.\ntemplate<class F>\nclass InversionTable\
    \ {\n    int n_, width_;\n    std::vector<int> rank_, ordered_;\n    std::vector<F>\
    \ left_, right_;\n    std::vector<std::vector<F>> table_;\n\n    int end(int base)\
    \ const { return base+std::min(width_,n_-base); }\n    // Each interval lies within\
    \ one sorted block.\n    F fringe(int l, int r, int a, int b) const {\n      \
    \  F sum(0), result(0);\n        if (l==r || a==b) return result;\n        int\
    \ first=l/width_*width_, last=end(first);\n        int p=a/width_*width_, stop=end(p);\n\
    \        for (int i=first;i<last;++i) {\n            int x=ordered_[i];\n    \
    \        if (x<l || x>=r) continue;\n            while (p<stop && rank_[ordered_[p]]<rank_[x])\
    \ {\n                int y=ordered_[p++];\n                if (a<=y && y<b) sum=sum+right_[y];\n\
    \            }\n            result=result+left_[x]*sum;\n        }\n        return\
    \ result;\n    }\n\npublic:\n    template<class Key, class Compare = std::less<>>\n\
    \    InversionTable(const std::vector<Key>& key,const std::vector<F>& left,\n\
    \                   const std::vector<F>& right,int block=512,\n             \
    \      std::size_t cell_budget=32'000'000,Compare less={}) {\n        if (block<=0\
    \ || left.size()!=key.size() || right.size()!=key.size())\n            throw std::invalid_argument(\"\
    inversion dimensions\");\n        if (key.size()>INT_MAX/2) throw std::length_error(\"\
    inversion size\");\n        n_=int(key.size());\n        width_=block;\n     \
    \   int m=n_ ? (n_-1)/width_+1 : 0;\n        if (std::size_t(m+1)>cell_budget/std::size_t(n_+1))\n\
    \            throw std::length_error(\"inversion table budget\");\n        left_=left;\n\
    \        right_=right;\n        rank_.resize(n_);\n        ordered_.resize(n_);\n\
    \        table_.resize(m+1);\n        for (auto& row:table_) row.assign(n_+1,F(0));\n\
    \        std::vector<int> order(n_), cursor(m);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){return less(key[i],key[j]);});\n\
    \        for (int t=0;t<m;++t) cursor[t]=t*width_;\n        int classes=0, prev=-1;\n\
    \        for (int i:order) {\n            if (prev<0 || less(key[prev],key[i]))\
    \ ++classes;\n            rank_[i]=classes;\n            ordered_[cursor[i/width_]++]=i;\n\
    \            prev=i;\n        }\n\n        // table_[t][i] is the inversion sum\
    \ between boundary t and i,\n        // always taken in increasing index order.\
    \ Initialize within blocks.\n        std::vector<F> bit(classes+1,F(0));\n   \
    \     auto prefix=[&](int p){\n            F x(0);\n            for (;p;p-=p&-p)\
    \ x=x+bit[p];\n            return x;\n        };\n        auto insert=[&](int\
    \ p,const F& x){\n            for (;p<=classes;p+=p&-p) bit[p]=bit[p]+x;\n   \
    \     };\n        auto clear=[&](int a,int b) {\n            for (int i=a;i<b;++i)\n\
    \                for (int p=rank_[i];p<=classes;p+=p&-p) bit[p]=F(0);\n      \
    \  };\n        for (int t=0;t<m;++t) {\n            int a=t*width_, b=end(a);\n\
    \            F sum(0);\n            for (int i=a;i<b;++i) {\n                table_[t][i+1]=table_[t][i]+(sum-prefix(rank_[i]))*right_[i];\n\
    \                insert(rank_[i],left_[i]);\n                sum=sum+left_[i];\n\
    \            }\n            clear(a,b);\n            for (int i=b-1;i>=a;--i)\
    \ {\n                table_[t+1][i]=table_[t+1][i+1]+left_[i]*prefix(rank_[i]-1);\n\
    \                insert(rank_[i],right_[i]);\n            }\n            clear(a,b);\n\
    \        }\n\n        // Extend every interval by one whole block. A sweep through\
    \ all\n        // keys gives its cross contributions with no search per element.\n\
    \        std::vector<F> delta(n_,F(0));\n        for (int t=1;t<m;++t) {\n   \
    \         int a=t*width_, b=end(a), j=a;\n            F sum(0), total=table_[t][b];\n\
    \            for (int i:order) if (i<a) {\n                while (j<b && rank_[ordered_[j]]<rank_[i])\
    \ sum=sum+right_[ordered_[j++]];\n                delta[i]=left_[i]*sum;\n   \
    \         }\n            for (int i=a-1;i>=0;--i) {\n                total=total+delta[i];\n\
    \                table_[t+1][i]=table_[t][i]+total;\n            }\n        }\n\
    \        for (int t=m-2;t>=0;--t) {\n            int a=t*width_, b=end(a), j=b;\n\
    \            F sum(0), total=table_[t][b];\n            for (int q=n_-1;q>=0;--q)\
    \ {\n                int i=order[q];\n                if (i<b) continue;\n   \
    \             while (j>a && rank_[ordered_[j-1]]>rank_[i]) sum=sum+left_[ordered_[--j]];\n\
    \                delta[i]=sum*right_[i];\n            }\n            for (int\
    \ i=b;i<n_;++i) {\n                total=total+delta[i];\n                table_[t][i+1]=table_[t+1][i+1]+total;\n\
    \            }\n        }\n    }\n\n    F query(int l,int r) const {\n       \
    \ if (l<0 || l>r || r>n_) throw std::out_of_range(\"inversion interval\");\n \
    \       if (r-l<2) return F(0);\n        int a=l/width_, b=(r-1)/width_;\n   \
    \     if (a==b) {\n            int low=a*width_, high=end(low);\n            return\
    \ table_[a+1][l]+table_[a][r]-table_[a][high]+fringe(low,l,r,high);\n        }\n\
    \        int p=(a+1)*width_, q=b*width_;\n        return table_[b][l]+table_[a+1][r]-table_[b][p]+fringe(l,p,q,r);\n\
    \    }\n    F cross(int a,int b,int c,int d) const {\n        if (a<0 || a>b ||\
    \ b>c || c>d || d>n_)\n            throw std::out_of_range(\"ordered disjoint\
    \ inversion intervals\");\n        return query(a,d)-query(a,c)-query(b,d)+query(b,c);\n\
    \    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/InversionTable.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/InversionTable.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <functional>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Static, arbitrary query order. For i<j with key[j]<key[i], add\n// left[i]*right[j]\
    \ in this order. Multiplication need not commute.\ntemplate<class F>\nclass InversionTable\
    \ {\n    int n_, width_;\n    std::vector<int> rank_, ordered_;\n    std::vector<F>\
    \ left_, right_;\n    std::vector<std::vector<F>> table_;\n\n    int end(int base)\
    \ const { return base+std::min(width_,n_-base); }\n    // Each interval lies within\
    \ one sorted block.\n    F fringe(int l, int r, int a, int b) const {\n      \
    \  F sum(0), result(0);\n        if (l==r || a==b) return result;\n        int\
    \ first=l/width_*width_, last=end(first);\n        int p=a/width_*width_, stop=end(p);\n\
    \        for (int i=first;i<last;++i) {\n            int x=ordered_[i];\n    \
    \        if (x<l || x>=r) continue;\n            while (p<stop && rank_[ordered_[p]]<rank_[x])\
    \ {\n                int y=ordered_[p++];\n                if (a<=y && y<b) sum=sum+right_[y];\n\
    \            }\n            result=result+left_[x]*sum;\n        }\n        return\
    \ result;\n    }\n\npublic:\n    template<class Key, class Compare = std::less<>>\n\
    \    InversionTable(const std::vector<Key>& key,const std::vector<F>& left,\n\
    \                   const std::vector<F>& right,int block=512,\n             \
    \      std::size_t cell_budget=32'000'000,Compare less={}) {\n        if (block<=0\
    \ || left.size()!=key.size() || right.size()!=key.size())\n            throw std::invalid_argument(\"\
    inversion dimensions\");\n        if (key.size()>INT_MAX/2) throw std::length_error(\"\
    inversion size\");\n        n_=int(key.size());\n        width_=block;\n     \
    \   int m=n_ ? (n_-1)/width_+1 : 0;\n        if (std::size_t(m+1)>cell_budget/std::size_t(n_+1))\n\
    \            throw std::length_error(\"inversion table budget\");\n        left_=left;\n\
    \        right_=right;\n        rank_.resize(n_);\n        ordered_.resize(n_);\n\
    \        table_.resize(m+1);\n        for (auto& row:table_) row.assign(n_+1,F(0));\n\
    \        std::vector<int> order(n_), cursor(m);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){return less(key[i],key[j]);});\n\
    \        for (int t=0;t<m;++t) cursor[t]=t*width_;\n        int classes=0, prev=-1;\n\
    \        for (int i:order) {\n            if (prev<0 || less(key[prev],key[i]))\
    \ ++classes;\n            rank_[i]=classes;\n            ordered_[cursor[i/width_]++]=i;\n\
    \            prev=i;\n        }\n\n        // table_[t][i] is the inversion sum\
    \ between boundary t and i,\n        // always taken in increasing index order.\
    \ Initialize within blocks.\n        std::vector<F> bit(classes+1,F(0));\n   \
    \     auto prefix=[&](int p){\n            F x(0);\n            for (;p;p-=p&-p)\
    \ x=x+bit[p];\n            return x;\n        };\n        auto insert=[&](int\
    \ p,const F& x){\n            for (;p<=classes;p+=p&-p) bit[p]=bit[p]+x;\n   \
    \     };\n        auto clear=[&](int a,int b) {\n            for (int i=a;i<b;++i)\n\
    \                for (int p=rank_[i];p<=classes;p+=p&-p) bit[p]=F(0);\n      \
    \  };\n        for (int t=0;t<m;++t) {\n            int a=t*width_, b=end(a);\n\
    \            F sum(0);\n            for (int i=a;i<b;++i) {\n                table_[t][i+1]=table_[t][i]+(sum-prefix(rank_[i]))*right_[i];\n\
    \                insert(rank_[i],left_[i]);\n                sum=sum+left_[i];\n\
    \            }\n            clear(a,b);\n            for (int i=b-1;i>=a;--i)\
    \ {\n                table_[t+1][i]=table_[t+1][i+1]+left_[i]*prefix(rank_[i]-1);\n\
    \                insert(rank_[i],right_[i]);\n            }\n            clear(a,b);\n\
    \        }\n\n        // Extend every interval by one whole block. A sweep through\
    \ all\n        // keys gives its cross contributions with no search per element.\n\
    \        std::vector<F> delta(n_,F(0));\n        for (int t=1;t<m;++t) {\n   \
    \         int a=t*width_, b=end(a), j=a;\n            F sum(0), total=table_[t][b];\n\
    \            for (int i:order) if (i<a) {\n                while (j<b && rank_[ordered_[j]]<rank_[i])\
    \ sum=sum+right_[ordered_[j++]];\n                delta[i]=left_[i]*sum;\n   \
    \         }\n            for (int i=a-1;i>=0;--i) {\n                total=total+delta[i];\n\
    \                table_[t+1][i]=table_[t][i]+total;\n            }\n        }\n\
    \        for (int t=m-2;t>=0;--t) {\n            int a=t*width_, b=end(a), j=b;\n\
    \            F sum(0), total=table_[t][b];\n            for (int q=n_-1;q>=0;--q)\
    \ {\n                int i=order[q];\n                if (i<b) continue;\n   \
    \             while (j>a && rank_[ordered_[j-1]]>rank_[i]) sum=sum+left_[ordered_[--j]];\n\
    \                delta[i]=sum*right_[i];\n            }\n            for (int\
    \ i=b;i<n_;++i) {\n                total=total+delta[i];\n                table_[t][i+1]=table_[t+1][i+1]+total;\n\
    \            }\n        }\n    }\n\n    F query(int l,int r) const {\n       \
    \ if (l<0 || l>r || r>n_) throw std::out_of_range(\"inversion interval\");\n \
    \       if (r-l<2) return F(0);\n        int a=l/width_, b=(r-1)/width_;\n   \
    \     if (a==b) {\n            int low=a*width_, high=end(low);\n            return\
    \ table_[a+1][l]+table_[a][r]-table_[a][high]+fringe(low,l,r,high);\n        }\n\
    \        int p=(a+1)*width_, q=b*width_;\n        return table_[b][l]+table_[a+1][r]-table_[b][p]+fringe(l,p,q,r);\n\
    \    }\n    F cross(int a,int b,int c,int d) const {\n        if (a<0 || a>b ||\
    \ b>c || c>d || d>n_)\n            throw std::out_of_range(\"ordered disjoint\
    \ inversion intervals\");\n        return query(a,d)-query(a,c)-query(b,d)+query(b,c);\n\
    \    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/InversionTable.hpp
  requiredBy:
  - tests/inversion_table.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-static-range-inversions-query.test.cpp
documentation_of: fast/data-structure/InversionTable.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\u8EE2\u5012\u548C"
---

固定列の区間を任意の順序で受け取り、キーの**狭義**の転倒に重みを掛けて合計する。クエリの事前登録は不要。キーと重みは変更できない。重みの積の左右は固定で、行列のように積が非可換の環も扱う。

## API

- `eez::fast::InversionTable<F>(key, left, right, block=512, cell_budget=32'000'000, less={})`：各配列は同じ長さの `std::vector`。 `less` はキーの狭義弱順序で、既定は `std::less<>`。両方向とも偽になるキー同士は同順位で、転倒として数えない。呼び出し後に入力を保持する必要はない。
- `query(l,r)`：半開区間 $[l,r)$ の $i<j$ かつ `less(key[j], key[i])` の組について `left[i] * right[j]` の和。空または長さ 1 は 0。
- `cross(a,b,c,d)`：$0\le a\le b\le c\le d\le n$ に対し $i\in[a,b),j\in[c,d)$ の転倒和。同じ積順。空区間なら 0。接していてもよいが、逆順・重複は不可。
- 負座標、区間条件違反は `std::out_of_range`。配列長の不一致や非正のブロック幅は `std::invalid_argument`。 $n>\texttt{INT_MAX}/2$ またはセル予算超過は `std::length_error`。
- `F` は 0 で構築・コピーでき、正確な加算・減算・乗算を備える環。加法は可換、積は非可換でもよい。比較・除算は不要。機械整数を使う場合は途中の表や包除も含めて収まる型を選ぶ。

ブロック幅を $B$、個数を $m=\lceil n/B\rceil$ とする。前処理 $O(n\log n+nm)$、各クエリ $O(\min(B,n))$、領域 $O(nm)$。予算が制限するのは `F` の表セルちょうど $(n+1)(m+1)$ 個（空でも 1 個）。ブロック幅 512、10 万要素で表だけで 19,700,197 セル、64 ビットなら約 150 MiB。ソート、重み、配列ヘッダ、環要素が所有する領域などは別。 空列の照会は定数時間。

```cpp
#include "fast/data-structure/InversionTable.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> key{3, 3, 1, 2};
    std::vector<long long> left{2, 5, 0, 0}, right{0, 0, 7, 11};
    eez::fast::InversionTable<long long> index(key, left, right, 2);
    assert(index.query(0, 4) == 126);
    assert(index.cross(1, 2, 2, 4) == 90);
}
```

## 原理

ブロック境界を片端に持つ全区間の転倒和を表にする。同一ブロックの境界から伸ばす初期値はキー順位上の Fenwick 木で求める。新しい丸ごとのブロックと他の点の交差分は、全点と追加ブロックを同じキー順に掃引して 1 点ずつ計算し、累積する。毎回ソートし直さず $O(n)$ で表の 1 行を埋める。

両端が別ブロックなら、区間を左端の端数 $L$、中央 $M$、右端の端数 $R$ に分ける。表から `inv(LM)+inv(MR)-inv(M)` を求め、漏れた $L$ と $R$ の交差だけキー順に掃引する。同一ブロックの場合は逆に外側の前後片に対して包除し、両者の交差を足し戻す。 `cross` も 4 区間の包除。いずれも部分和を掛ける際は左位置の `left` を先、右位置の `right` を後に置き、係数を交換しない。

## 検証・計測

Library Checker の Static Range Inversions Query 13 件をローカルで照合（重みを両方 1 にした通常の転倒数のみ）。一般の重み、非可換積、別区間の交差は独立な全組列挙などで確認。オンライン提出ではない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、符号付き 64 ビット重み、3 シード中央値。ランダムな広い区間の $n=q=10^5$ では B=512 の前処理 0.311 s＋オンライン集計 0.476 s、ピーク約 162 MiB。B=1024 は 0.113 s＋0.990 s、約 87 MiB。メモリ値には比較用入力・検証も含む。同じ全クエリを受け取れる重み付きオフライン Mo＋Fenwick は約 0.82 s。幅 100 以下の区間・64 種類のキーなら B=512 合計 0.657 s 対 Mo 0.049 s。12 要素・10 クエリを 1,000 セットでは索引約 1.88 ms 対直接列挙約 0.55 ms。短い区間中心やオフライン可能なら別法も選択肢。

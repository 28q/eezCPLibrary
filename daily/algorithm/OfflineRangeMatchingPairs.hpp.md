---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_range_matching_pairs.cpp
    title: tests/daily_offline_range_matching_pairs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeMatchingPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeMatchingPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeMatchingPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeMatchingPairs.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RangeMatchingPairQuery {\
    \ std::size_t a_l,a_r,b_l,b_r; };\n\n// Sum wa[i]*wb[j] over cross pairs with\
    \ comparator-equivalent keys.\n// Vacant weight spans denote unit weights. Product\
    \ order is A then B.\ntemplate<class Key,class Ring=std::uint64_t,class Less=std::less<Key>>\n\
    std::vector<Ring> offline_range_matching_pairs(\n    std::span<const Key> a,std::span<const\
    \ Key> b,std::span<const RangeMatchingPairQuery> queries,\n    std::span<const\
    \ Ring> wa={},std::span<const Ring> wb={},Less less=Less{}) {\n    using I=std::size_t;\n\
    \    const auto n=a.size(),m=b.size();\n    if (n>std::numeric_limits<std::uint32_t>::max()\
    \ || m>std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    range matching array length\");\n    if ((!wa.empty() && wa.size()!=n) || (!wb.empty()\
    \ && wb.size()!=m))\n        throw std::invalid_argument(\"range matching weight\
    \ lengths\");\n    for (const auto& q:queries)\n        if (q.a_l>q.a_r || q.a_r>n\
    \ || q.b_l>q.b_r || q.b_r>m) throw std::out_of_range(\"range matching interval\"\
    );\n    std::vector<Ring> result(queries.size());\n    if (queries.empty() ||\
    \ !n || !m) return result;\n\n    struct Corner { I a,b,bucket,query; bool plus;\
    \ };\n    std::vector<Corner> corners;\n    if (queries.size()>corners.max_size()/4)\
    \ throw std::length_error(\"range matching corner count\");\n    corners.reserve(4*queries.size());\n\
    \    const long double guess=std::sqrt(static_cast<long double>(n)*m/(4.0L*queries.size()));\n\
    \    const auto block=static_cast<I>(std::min<long double>(n,std::max<long double>(1,guess)));\n\
    \    auto add=[&](I x,I y,I query,bool plus) {\n        if (x && y) corners.push_back({x,y,x/block,query,plus});\n\
    \    };\n    for (I i=0;i<queries.size();++i) {\n        const auto [l,r,u,v]=queries[i];\n\
    \        if (l==r || u==v) continue;\n        add(r,v,i,true); add(l,u,i,true);\n\
    \        add(l,v,i,false); add(r,u,i,false);\n    }\n    if (corners.empty())\
    \ return result;\n    std::sort(corners.begin(),corners.end(),[](const auto& x,const\
    \ auto& y) {\n        if (x.bucket!=y.bucket) return x.bucket<y.bucket;\n    \
    \    return x.bucket%2?x.b>y.b:x.b<y.b;\n    });\n    std::vector<Key> keys;\n\
    \    if (n>keys.max_size() || m>keys.max_size()-n) throw std::length_error(\"\
    range matching key count\");\n    keys.reserve(n+m);\n    keys.insert(keys.end(),a.begin(),a.end());\n\
    \    keys.insert(keys.end(),b.begin(),b.end());\n    std::sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const auto& x,const auto&\
    \ y) {\n        return !less(x,y) && !less(y,x);\n    }),keys.end());\n    auto\
    \ rank=[&](std::span<const Key> values) {\n        std::vector<I> id;\n      \
    \  id.reserve(values.size());\n        for (const auto& x:values) id.push_back(static_cast<I>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin()));\n\
    \        return id;\n    };\n    const auto ra=rank(a),rb=rank(b);\n    std::vector<Ring>\
    \ fa(keys.size()),fb(keys.size());\n    const Ring unit{1};\n    Ring dot{};\n\
    \    auto move_a=[&](I i,bool on) {\n        auto key=ra[i];\n        const auto&\
    \ w=wa.empty()?unit:wa[i];\n        if (on) { dot=dot+w*fb[key]; fa[key]=fa[key]+w;\
    \ }\n        else { dot=dot-w*fb[key]; fa[key]=fa[key]-w; }\n    };\n    auto\
    \ move_b=[&](I i,bool on) {\n        auto key=rb[i];\n        const auto& w=wb.empty()?unit:wb[i];\n\
    \        if (on) { dot=dot+fa[key]*w; fb[key]=fb[key]+w; }\n        else { dot=dot-fa[key]*w;\
    \ fb[key]=fb[key]-w; }\n    };\n    I x=0,y=0;\n    for (const auto& c:corners)\
    \ {\n        while (x<c.a) move_a(x++,true);\n        while (x>c.a) move_a(--x,false);\n\
    \        while (y<c.b) move_b(y++,true);\n        while (y>c.b) move_b(--y,false);\n\
    \        auto& ans=result[c.query];\n        ans=c.plus?ans+dot:ans-dot;\n   \
    \ }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeMatchingPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeMatchingPairs.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RangeMatchingPairQuery {\
    \ std::size_t a_l,a_r,b_l,b_r; };\n\n// Sum wa[i]*wb[j] over cross pairs with\
    \ comparator-equivalent keys.\n// Vacant weight spans denote unit weights. Product\
    \ order is A then B.\ntemplate<class Key,class Ring=std::uint64_t,class Less=std::less<Key>>\n\
    std::vector<Ring> offline_range_matching_pairs(\n    std::span<const Key> a,std::span<const\
    \ Key> b,std::span<const RangeMatchingPairQuery> queries,\n    std::span<const\
    \ Ring> wa={},std::span<const Ring> wb={},Less less=Less{}) {\n    using I=std::size_t;\n\
    \    const auto n=a.size(),m=b.size();\n    if (n>std::numeric_limits<std::uint32_t>::max()\
    \ || m>std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    range matching array length\");\n    if ((!wa.empty() && wa.size()!=n) || (!wb.empty()\
    \ && wb.size()!=m))\n        throw std::invalid_argument(\"range matching weight\
    \ lengths\");\n    for (const auto& q:queries)\n        if (q.a_l>q.a_r || q.a_r>n\
    \ || q.b_l>q.b_r || q.b_r>m) throw std::out_of_range(\"range matching interval\"\
    );\n    std::vector<Ring> result(queries.size());\n    if (queries.empty() ||\
    \ !n || !m) return result;\n\n    struct Corner { I a,b,bucket,query; bool plus;\
    \ };\n    std::vector<Corner> corners;\n    if (queries.size()>corners.max_size()/4)\
    \ throw std::length_error(\"range matching corner count\");\n    corners.reserve(4*queries.size());\n\
    \    const long double guess=std::sqrt(static_cast<long double>(n)*m/(4.0L*queries.size()));\n\
    \    const auto block=static_cast<I>(std::min<long double>(n,std::max<long double>(1,guess)));\n\
    \    auto add=[&](I x,I y,I query,bool plus) {\n        if (x && y) corners.push_back({x,y,x/block,query,plus});\n\
    \    };\n    for (I i=0;i<queries.size();++i) {\n        const auto [l,r,u,v]=queries[i];\n\
    \        if (l==r || u==v) continue;\n        add(r,v,i,true); add(l,u,i,true);\n\
    \        add(l,v,i,false); add(r,u,i,false);\n    }\n    if (corners.empty())\
    \ return result;\n    std::sort(corners.begin(),corners.end(),[](const auto& x,const\
    \ auto& y) {\n        if (x.bucket!=y.bucket) return x.bucket<y.bucket;\n    \
    \    return x.bucket%2?x.b>y.b:x.b<y.b;\n    });\n    std::vector<Key> keys;\n\
    \    if (n>keys.max_size() || m>keys.max_size()-n) throw std::length_error(\"\
    range matching key count\");\n    keys.reserve(n+m);\n    keys.insert(keys.end(),a.begin(),a.end());\n\
    \    keys.insert(keys.end(),b.begin(),b.end());\n    std::sort(keys.begin(),keys.end(),less);\n\
    \    keys.erase(std::unique(keys.begin(),keys.end(),[&](const auto& x,const auto&\
    \ y) {\n        return !less(x,y) && !less(y,x);\n    }),keys.end());\n    auto\
    \ rank=[&](std::span<const Key> values) {\n        std::vector<I> id;\n      \
    \  id.reserve(values.size());\n        for (const auto& x:values) id.push_back(static_cast<I>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin()));\n\
    \        return id;\n    };\n    const auto ra=rank(a),rb=rank(b);\n    std::vector<Ring>\
    \ fa(keys.size()),fb(keys.size());\n    const Ring unit{1};\n    Ring dot{};\n\
    \    auto move_a=[&](I i,bool on) {\n        auto key=ra[i];\n        const auto&\
    \ w=wa.empty()?unit:wa[i];\n        if (on) { dot=dot+w*fb[key]; fa[key]=fa[key]+w;\
    \ }\n        else { dot=dot-w*fb[key]; fa[key]=fa[key]-w; }\n    };\n    auto\
    \ move_b=[&](I i,bool on) {\n        auto key=rb[i];\n        const auto& w=wb.empty()?unit:wb[i];\n\
    \        if (on) { dot=dot+fa[key]*w; fb[key]=fb[key]+w; }\n        else { dot=dot-fa[key]*w;\
    \ fb[key]=fb[key]-w; }\n    };\n    I x=0,y=0;\n    for (const auto& c:corners)\
    \ {\n        while (x<c.a) move_a(x++,true);\n        while (x>c.a) move_a(--x,false);\n\
    \        while (y<c.b) move_b(y++,true);\n        while (y>c.b) move_b(--y,false);\n\
    \        auto& ans=result[c.query];\n        ans=c.plus?ans+dot:ans-dot;\n   \
    \ }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OfflineRangeMatchingPairs.hpp
  requiredBy:
  - tests/daily_offline_range_matching_pairs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OfflineRangeMatchingPairs.hpp
layout: document
title: "\u4E8C\u3064\u306E\u533A\u9593\u304B\u3089\u7B49\u3057\u3044\u5024\u3092\u9078\
  \u3076\u7D44\u6570"
---

二つの値の列 $A,B$ と、その両方に対する区間照会 $(l,r,u,v)$ が与えられる。
$i\in[l,r)$ と $j\in[u,v)$ を一つずつ選び、$A_i=B_j$ となる位置の組の個数を求める。
位置に重みがある場合は、各組の重みの積を合計する。

## API

- `RangeMatchingPairQuery{a_l,a_r,b_l,b_r}`：二つの半開区間を指定する。
- `offline_range_matching_pairs<Key,Ring>(a,b,queries,wa,wb,less)`：各照会の答えを入力順で返す。
- `wa`、`wb` の空指定（既定）はすべて重み $1$。それ以外は対応する配列と長さをそろえる。片側だけを重み付きにでき、その場合も反対側の重みはすべて $1$。
- 比較器は狭義弱順序で、両方向に先行しないキーを同値と数える。重み付きの場合は積を $w^A_i w^B_j$ の順に計算し、乗法の可換性は不要。

両方の配列に同じ列を渡してもよい。この場合も直積の組を数えるため、区間が重なれば同じ位置との組を含む。
どちらかの範囲が空なら答えは 0。逆順や範囲外は std::out_of_range。空でない重み列の長さが対応する入力と異なれば std::invalid_argument。
照会がない、または区間が空の場合も、入力の長さ・重み列の長さ・照会境界は事前に検査する。ただし全照会で少なくとも片側の区間が空なら、キーの比較や重み付きの演算は行わない。点更新はない。
既定の `uint64_t` は重みなしの組数を厳密に返す（各列長は $2^{32}-1$ 以下）。
独自の重み型では、加減算・分配的な乗算と零・単位元が必要。途中計算が型に収まるか、法での答えが目的であることを確認する。

二つの区間のヒストグラムの内積や、異なる区間の間で等しい値が出現する位置組の個数に使える。
一方の区間が一要素に限られる固定配列の頻度照会では、`RangeOccurrenceIndex` を使うほうが軽い。

## 計算量

配列長 $N,M$、照会数 $Q$ とする。照会なし、または空区間のため全回答が $0$ と決まる場合は $O(Q)$ 時間・領域（キーのコピー・整列はしない）。通常時の以下の上界ではキーの比較・コピーと環の演算を定数時間とする。$Q=0$ の早期終了は定数時間・領域。
時間は座標整理・並べ替えの $O((N+M)\log(N+M)+Q\log Q)$ に加え（整理・整列の対象が $1$ 件以下なら定数時間）、
ブロック幅 $B$ で $O(N+QB+M(1+N/B))$ 回の端の増減。領域は $O(N+M+Q)$。
各照会を高々四つの二次元累積和に分け、それらを Mo の順序で更新する。$B$ は内部で配列長と照会数から選ばれ、API の引数ではない。

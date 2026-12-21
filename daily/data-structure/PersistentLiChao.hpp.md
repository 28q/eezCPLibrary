---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_version_bits_and_intervals.cpp
    title: tests/daily_version_bits_and_intervals.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
    title: verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentLiChao.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentLiChao.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentLiChao.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentLiChao.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentLiChao {\npublic:\n    using I=std::int64_t;\n\
    \    using Version=std::size_t;\n    struct Line {I a,b,id;};\n    struct Result{I\
    \ value,id;};\n\nprivate:\n    using S=std::size_t;\n    struct Node {S left=0,right=0;std::optional<Line>\
    \ line;};\n    std::vector<I> x_;\n    std::vector<Node> nodes_{Node{}};\n   \
    \ std::vector<S> roots_{0};\n    bool max_;\n\n    static Result eval(Line f,I\
    \ x) {\n        constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \        if((x>0&&(f.a<lo/x||f.a>hi/x))||\n           (x<0&&((f.a>0&&x<lo/f.a)||(f.a<0&&f.a<hi/x))))\n\
    \            throw std::overflow_error(\"PersistentLiChao product overflow\");\n\
    \        const I p=f.a*x;\n        if((f.b>0&&p>hi-f.b)||(f.b<0&&p<lo-f.b))\n\
    \            throw std::overflow_error(\"PersistentLiChao add overflow\");\n \
    \       return {p+f.b,f.id};\n    }\n    bool better(Result a,Result b) const\
    \ {\n        return a.value==b.value ? a.id<b.id : max_ ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,S i) const {return better(eval(a,x_[i]),eval(b,x_[i]));}\n\
    \    S save(Node a){nodes_.push_back(a);return nodes_.size()-1;}\n    S insert(S\
    \ p,S l,S r,Line f) {\n        Node a=nodes_[p];\n        if(!a.line){a.line=f;return\
    \ save(a);}\n        const S m=l+(r-l)/2;\n        if(better(f,*a.line,m))std::swap(f,*a.line);\n\
    \        if(r-l>1){\n            if(better(f,*a.line,l))a.left=insert(a.left,l,m,f);\n\
    \            else if(better(f,*a.line,r-1))a.right=insert(a.right,m,r,f);\n  \
    \      }\n        return save(a);\n    }\n    S segment(S p,S l,S r,S a,S b,Line\
    \ f){\n        if(r<=a||b<=l)return p;\n        if(a<=l&&r<=b)return insert(p,l,r,f);\n\
    \        const S m=l+(r-l)/2;\n        Node next=nodes_[p];\n        next.left=segment(next.left,l,m,a,b,f);next.right=segment(next.right,m,r,a,b,f);\n\
    \        return save(next);\n    }\n    S rank(I x) const{return static_cast<S>(std::lower_bound(x_.begin(),x_.end(),x)-x_.begin());}\n\
    \npublic:\n    explicit PersistentLiChao(std::vector<I> xs,bool maximize=false):x_(std::move(xs)),max_(maximize){\n\
    \        std::sort(x_.begin(),x_.end());x_.erase(std::unique(x_.begin(),x_.end()),x_.end());\n\
    \    }\n    S coordinates() const{return x_.size();}\n    S versions() const{return\
    \ roots_.size();}\n    Version add_index_segment(Version v,S l,S r,Line f){\n\
    \        if(l>r||r>x_.size())throw std::out_of_range(\"PersistentLiChao index\
    \ range\");\n        S p=roots_.at(v);\n        if(l<r){\n            eval(f,x_[l]);eval(f,x_[r-1]);\n\
    \            p=segment(p,0,x_.size(),l,r,f);\n        }\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    Version add_line(Version v,Line f){return add_index_segment(v,0,x_.size(),f);}\n\
    \    Version add_segment(Version v,I l,I r,Line f){\n        if(l>r)throw std::out_of_range(\"\
    PersistentLiChao coordinate range\");\n        return add_index_segment(v,rank(l),rank(r),f);\n\
    \    }\n    std::optional<Result> query(Version v,I x) const {\n        S i=rank(x);\n\
    \        if(i==x_.size()||x_[i]!=x)throw std::out_of_range(\"PersistentLiChao\
    \ coordinate\");\n        std::optional<Result> ans;\n        for(S p=roots_.at(v),l=0,r=x_.size();p;){\n\
    \            const auto& a=nodes_[p];\n            if(a.line){\n             \
    \   const auto z=eval(*a.line,x);\n                if(!ans||better(z,*ans))ans=z;\n\
    \            }\n            if(r-l==1)break;\n            const S m=l+(r-l)/2;\n\
    \            if(i<m){r=m;p=a.left;}else{l=m;p=a.right;}\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentLiChao.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentLiChao.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentLiChao {\npublic:\n    using I=std::int64_t;\n\
    \    using Version=std::size_t;\n    struct Line {I a,b,id;};\n    struct Result{I\
    \ value,id;};\n\nprivate:\n    using S=std::size_t;\n    struct Node {S left=0,right=0;std::optional<Line>\
    \ line;};\n    std::vector<I> x_;\n    std::vector<Node> nodes_{Node{}};\n   \
    \ std::vector<S> roots_{0};\n    bool max_;\n\n    static Result eval(Line f,I\
    \ x) {\n        constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \        if((x>0&&(f.a<lo/x||f.a>hi/x))||\n           (x<0&&((f.a>0&&x<lo/f.a)||(f.a<0&&f.a<hi/x))))\n\
    \            throw std::overflow_error(\"PersistentLiChao product overflow\");\n\
    \        const I p=f.a*x;\n        if((f.b>0&&p>hi-f.b)||(f.b<0&&p<lo-f.b))\n\
    \            throw std::overflow_error(\"PersistentLiChao add overflow\");\n \
    \       return {p+f.b,f.id};\n    }\n    bool better(Result a,Result b) const\
    \ {\n        return a.value==b.value ? a.id<b.id : max_ ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,S i) const {return better(eval(a,x_[i]),eval(b,x_[i]));}\n\
    \    S save(Node a){nodes_.push_back(a);return nodes_.size()-1;}\n    S insert(S\
    \ p,S l,S r,Line f) {\n        Node a=nodes_[p];\n        if(!a.line){a.line=f;return\
    \ save(a);}\n        const S m=l+(r-l)/2;\n        if(better(f,*a.line,m))std::swap(f,*a.line);\n\
    \        if(r-l>1){\n            if(better(f,*a.line,l))a.left=insert(a.left,l,m,f);\n\
    \            else if(better(f,*a.line,r-1))a.right=insert(a.right,m,r,f);\n  \
    \      }\n        return save(a);\n    }\n    S segment(S p,S l,S r,S a,S b,Line\
    \ f){\n        if(r<=a||b<=l)return p;\n        if(a<=l&&r<=b)return insert(p,l,r,f);\n\
    \        const S m=l+(r-l)/2;\n        Node next=nodes_[p];\n        next.left=segment(next.left,l,m,a,b,f);next.right=segment(next.right,m,r,a,b,f);\n\
    \        return save(next);\n    }\n    S rank(I x) const{return static_cast<S>(std::lower_bound(x_.begin(),x_.end(),x)-x_.begin());}\n\
    \npublic:\n    explicit PersistentLiChao(std::vector<I> xs,bool maximize=false):x_(std::move(xs)),max_(maximize){\n\
    \        std::sort(x_.begin(),x_.end());x_.erase(std::unique(x_.begin(),x_.end()),x_.end());\n\
    \    }\n    S coordinates() const{return x_.size();}\n    S versions() const{return\
    \ roots_.size();}\n    Version add_index_segment(Version v,S l,S r,Line f){\n\
    \        if(l>r||r>x_.size())throw std::out_of_range(\"PersistentLiChao index\
    \ range\");\n        S p=roots_.at(v);\n        if(l<r){\n            eval(f,x_[l]);eval(f,x_[r-1]);\n\
    \            p=segment(p,0,x_.size(),l,r,f);\n        }\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    Version add_line(Version v,Line f){return add_index_segment(v,0,x_.size(),f);}\n\
    \    Version add_segment(Version v,I l,I r,Line f){\n        if(l>r)throw std::out_of_range(\"\
    PersistentLiChao coordinate range\");\n        return add_index_segment(v,rank(l),rank(r),f);\n\
    \    }\n    std::optional<Result> query(Version v,I x) const {\n        S i=rank(x);\n\
    \        if(i==x_.size()||x_[i]!=x)throw std::out_of_range(\"PersistentLiChao\
    \ coordinate\");\n        std::optional<Result> ans;\n        for(S p=roots_.at(v),l=0,r=x_.size();p;){\n\
    \            const auto& a=nodes_[p];\n            if(a.line){\n             \
    \   const auto z=eval(*a.line,x);\n                if(!ans||better(z,*ans))ans=z;\n\
    \            }\n            if(r-l==1)break;\n            const S m=l+(r-l)/2;\n\
    \            if(i<m){r=m;p=a.left;}else{l=m;p=a.right;}\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentLiChao.hpp
  requiredBy:
  - tests/daily_version_bits_and_intervals.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
documentation_of: daily/data-structure/PersistentLiChao.hpp
layout: document
title: "\u904E\u53BB\u306E\u7248\u304B\u3089\u5206\u5C90\u3067\u304D\u308B\u76F4\u7DDA\
  \u30FB\u7DDA\u5206\u6700\u5C0F\u5024"
---

照会座標が事前に与えられる。任意の過去版に直線や横座標区間を制限した線分を加えて新しい版を作り、指定版の指定座標で値を最小または最大にする直線を求める。

## API

- `PersistentLiChao(xs,maximize=false)`：全照会座標を登録。重複は一つにまとめます。直線のない初期版の番号は $0$。各追加が新しい連番を返し、元の版や他の分岐は変えない。
  `coordinates()` は重複除去後の座標数。`versions()` は初期版を含む版数。
- `add_line(v,f)`：版 $v$ に `Line{a,b,id}` を追加し、新しい版を発行する。
- `add_segment(v,l,r,f)`：新しい版の $x\in[l,r)$ にだけ線を追加。`add_index_segment(v,l,r,f)` は整列・重複除去後の座標の半開添字範囲 $[l,r)$ を使います。
  座標端点自体は未登録でよく、対象座標が一つもなくても版を発行します。
- `query(v,x)`：登録済み座標で `{value,id}`。該当線なしは `nullopt`、同値は小さい ID を優先。

追加対象となる登録座標のうち最小・最大の座標で、積 $ax$ と和 $ax+b$ の両方が符号付き 64 ビットに収まること。
最終値だけが範囲内でも積があふれれば `std::overflow_error`。対象座標がなければ、この検査は行いません。
未登録の照会座標、存在しない版、逆転した区間や範囲外の添字区間は `std::out_of_range`。
座標区間の右端は排他的なので、`INT64_MAX` の登録座標まで線分を適用するには `add_index_segment` を使う。

## 計算量

重複を除いた登録座標数を $N$、$L=1+\log(N+1)$ とする。照会 $O(L)$、直線追加は償却 $O(L)$、線分追加は償却 $O(L^2)$。
空の添字区間への追加はノードを複製せず、版を発行するだけなので償却 $O(1)$。空の座標区間では端点の二分探索が別に必要。
各追加のノード数も同じ上界で、版の管理には別に 1 版あたり $O(1)$ が必要です。構築は重複込みの入力座標数に対する整列時間を要します。

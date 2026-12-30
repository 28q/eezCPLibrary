---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_02.cpp
    title: tests/sequence_transforms/range_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledMinorityRewrites.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledMinorityRewrites.hpp
  bundledCode: "#line 2 \"daily/algorithm/ScheduledMinorityRewrites.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledMinorityRewrites.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BinaryRewriteInterval {std::size_t left,right;};\
    \ // [left,right)\n// In the prescribed order, each interval must be uniform beforehand.\
    \ Flip any\n// strictly smaller-than-half subset of its positions (possibly empty).\n\
    inline std::optional<std::vector<int>> scheduled_minority_rewrites(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const BinaryRewriteInterval> windows){\n\
    \    if(p.size()!=q.size())return std::nullopt;\n    const auto n=p.size();\n\
    \    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw std::length_error(\"\
    sequence too long\");\n    for(std::size_t i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1))return std::nullopt;\n    for(auto [l,r]:windows)if(l>=r || r>n)return\
    \ std::nullopt;\n    if(!n)return std::vector<int>{};\n    std::vector<int> sum(4*n),tag(4*n,-1);\n\
    \    auto build=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r)->void{\n\
    \        if(r-l==1){sum[v]=q[l];return;}\n        const auto m=(l+r)/2;self(self,2*v,l,m);self(self,2*v+1,m,r);sum[v]=sum[2*v]+sum[2*v+1];\n\
    \    };\n    auto apply=[&](std::size_t v,std::size_t len,int bit){tag[v]=bit;sum[v]=bit?int(len):0;};\n\
    \    // val==-1 reads the count, val>=0 also overwrites the requested interval.\n\
    \    auto visit=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,std::size_t\
    \ a,std::size_t b,int val)->int{\n        if(r<=a || b<=l)return 0;\n        if(a<=l\
    \ && r<=b){auto old=sum[v];if(val>=0)apply(v,r-l,val);return old;}\n        const\
    \ auto m=(l+r)/2;\n        if(tag[v]>=0){apply(2*v,m-l,tag[v]);apply(2*v+1,r-m,tag[v]);tag[v]=-1;}\n\
    \        const int x=self(self,2*v,l,m,a,b,val)+self(self,2*v+1,m,r,a,b,val);\n\
    \        sum[v]=sum[2*v]+sum[2*v+1];return x;\n    };\n    build(build,1,0,n);std::vector<int>\
    \ bits(windows.size());\n    for(std::size_t t=windows.size();t--;){\n       \
    \ const auto [l,r]=windows[t];const auto ones=std::size_t(visit(visit,1,0,n,l,r,-1));\n\
    \        if(ones==r-l-ones)return std::nullopt;\n        bits[t]=ones>r-l-ones;visit(visit,1,0,n,l,r,bits[t]);\n\
    \    }\n    auto matches=[&](auto&& self,std::size_t v,std::size_t l,std::size_t\
    \ r,int inherited)->bool{\n        const int bit=inherited!=-1?inherited:tag[v];\n\
    \        if(r-l==1)return (bit==-1?sum[v]:bit)==p[l];\n        const auto m=(l+r)/2;\n\
    \        return self(self,2*v,l,m,bit)&&self(self,2*v+1,m,r,bit);\n    };\n  \
    \  return matches(matches,1,0,n,-1)?std::optional{bits}:std::nullopt;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledMinorityRewrites.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledMinorityRewrites.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BinaryRewriteInterval {std::size_t left,right;};\
    \ // [left,right)\n// In the prescribed order, each interval must be uniform beforehand.\
    \ Flip any\n// strictly smaller-than-half subset of its positions (possibly empty).\n\
    inline std::optional<std::vector<int>> scheduled_minority_rewrites(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const BinaryRewriteInterval> windows){\n\
    \    if(p.size()!=q.size())return std::nullopt;\n    const auto n=p.size();\n\
    \    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw std::length_error(\"\
    sequence too long\");\n    for(std::size_t i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0\
    \ && q[i]!=1))return std::nullopt;\n    for(auto [l,r]:windows)if(l>=r || r>n)return\
    \ std::nullopt;\n    if(!n)return std::vector<int>{};\n    std::vector<int> sum(4*n),tag(4*n,-1);\n\
    \    auto build=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r)->void{\n\
    \        if(r-l==1){sum[v]=q[l];return;}\n        const auto m=(l+r)/2;self(self,2*v,l,m);self(self,2*v+1,m,r);sum[v]=sum[2*v]+sum[2*v+1];\n\
    \    };\n    auto apply=[&](std::size_t v,std::size_t len,int bit){tag[v]=bit;sum[v]=bit?int(len):0;};\n\
    \    // val==-1 reads the count, val>=0 also overwrites the requested interval.\n\
    \    auto visit=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,std::size_t\
    \ a,std::size_t b,int val)->int{\n        if(r<=a || b<=l)return 0;\n        if(a<=l\
    \ && r<=b){auto old=sum[v];if(val>=0)apply(v,r-l,val);return old;}\n        const\
    \ auto m=(l+r)/2;\n        if(tag[v]>=0){apply(2*v,m-l,tag[v]);apply(2*v+1,r-m,tag[v]);tag[v]=-1;}\n\
    \        const int x=self(self,2*v,l,m,a,b,val)+self(self,2*v+1,m,r,a,b,val);\n\
    \        sum[v]=sum[2*v]+sum[2*v+1];return x;\n    };\n    build(build,1,0,n);std::vector<int>\
    \ bits(windows.size());\n    for(std::size_t t=windows.size();t--;){\n       \
    \ const auto [l,r]=windows[t];const auto ones=std::size_t(visit(visit,1,0,n,l,r,-1));\n\
    \        if(ones==r-l-ones)return std::nullopt;\n        bits[t]=ones>r-l-ones;visit(visit,1,0,n,l,r,bits[t]);\n\
    \    }\n    auto matches=[&](auto&& self,std::size_t v,std::size_t l,std::size_t\
    \ r,int inherited)->bool{\n        const int bit=inherited!=-1?inherited:tag[v];\n\
    \        if(r-l==1)return (bit==-1?sum[v]:bit)==p[l];\n        const auto m=(l+r)/2;\n\
    \        return self(self,2*v,l,m,bit)&&self(self,2*v+1,m,r,bit);\n    };\n  \
    \  return matches(matches,1,0,n,-1)?std::optional{bits}:std::nullopt;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScheduledMinorityRewrites.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScheduledMinorityRewrites.hpp
layout: document
title: "\u5168\u9805\u540C\u5024\u306E\u6307\u5B9A\u533A\u9593\u3067\u534A\u6570\u672A\
  \u6E80\u306E\u30D3\u30C3\u30C8\u3092\u53CD\u8EE2\u3059\u308B\u5217\u5909\u63DB"
---

指定順に二値列の区間を処理し、処理前に全て同色であれば半数未満を書き換えて目標列にする。 到達判定と、各操作直前の一様ビット。

## API

`eez::daily::scheduled_minority_rewrites(p,q,windows)`

各 [left,right) は非空の範囲内の区間。0 個だけ変えてもよい。不正入力・到達不能は `std::nullopt`。各時点で変えた位置を列挙する API ではない。 $N>\lfloor \mathrm{INT\_MAX}/4\rfloor$ は `std::length_error`。

**計算量：** 窓数を $M$ として $O(N+M\log(N+1))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ScheduledMinorityRewrites.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,1},q{1,0,1};
    std::vector<BinaryRewriteInterval> w{ {0,3} };
    assert(scheduled_minority_rewrites(p,q,w)->front()==1);
}
~~~

## 成立する理由

操作後の指定区間には、変更前の一様ビットが必ず厳密過半数残る。逆順に多数決し、同数なら失敗、そうでなければ全区間をそのビットで埋め戻す。最後に P と一致することが必要十分。逆の復元列を逆順にたどれば合法な順方向操作を再現できる。区間代入と区間和を遅延セグメント木で行う。

**関連問題：** [CF 1477B: Nezzar and Binary String](https://codeforces.com/problemset/problem/1477/B)

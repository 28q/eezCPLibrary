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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MexPointPermutationRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexPointPermutationRepair.hpp
  bundledCode: "#line 2 \"daily/algorithm/MexPointPermutationRepair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MexPointPermutationRepair.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MexPointWrite{std::size_t index;int value;};\n// Replace one entry by the\
    \ current least missing nonnegative integer.\n// P values lie in [0,N]; Q is an\
    \ arbitrary requested permutation of [0,N).\ninline std::optional<std::vector<MexPointWrite>>\
    \ mex_point_permutation_repair(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n  \
    \  if(n>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::vector<int>a(p.begin(),p.end()),count(n+1),target(n,-1);\n\
    \    std::set<int> missing;std::set<std::size_t> wrong;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<0 || std::size_t(p[i])>n || q[i]<0 || std::size_t(q[i])>=n ||\
    \ target[q[i]]!=-1)return std::nullopt;\n        target[q[i]]=int(i);++count[p[i]];if(p[i]!=q[i])wrong.insert(i);\n\
    \    }\n    for(std::size_t i=0;i<=n;++i)if(!count[i])missing.insert(int(i));\n\
    \    std::vector<MexPointWrite> ans;\n    while(!wrong.empty()){\n        const\
    \ int x=*missing.begin();\n        const auto i=std::size_t(x)==n?*wrong.begin():std::size_t(target[x]);\n\
    \        if(--count[a[i]]==0)missing.insert(a[i]);\n        a[i]=x;++count[x];missing.erase(x);ans.push_back({i,x});\n\
    \        if(x==q[i])wrong.erase(i);\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexPointPermutationRepair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MexPointPermutationRepair.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MexPointWrite{std::size_t index;int value;};\n// Replace one entry by the\
    \ current least missing nonnegative integer.\n// P values lie in [0,N]; Q is an\
    \ arbitrary requested permutation of [0,N).\ninline std::optional<std::vector<MexPointWrite>>\
    \ mex_point_permutation_repair(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    const auto n=p.size();if(q.size()!=n)return std::nullopt;\n  \
    \  if(n>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error(\"\
    sequence too long\");\n    std::vector<int>a(p.begin(),p.end()),count(n+1),target(n,-1);\n\
    \    std::set<int> missing;std::set<std::size_t> wrong;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<0 || std::size_t(p[i])>n || q[i]<0 || std::size_t(q[i])>=n ||\
    \ target[q[i]]!=-1)return std::nullopt;\n        target[q[i]]=int(i);++count[p[i]];if(p[i]!=q[i])wrong.insert(i);\n\
    \    }\n    for(std::size_t i=0;i<=n;++i)if(!count[i])missing.insert(int(i));\n\
    \    std::vector<MexPointWrite> ans;\n    while(!wrong.empty()){\n        const\
    \ int x=*missing.begin();\n        const auto i=std::size_t(x)==n?*wrong.begin():std::size_t(target[x]);\n\
    \        if(--count[a[i]]==0)missing.insert(a[i]);\n        a[i]=x;++count[x];missing.erase(x);ans.push_back({i,x});\n\
    \        if(x==q[i])wrong.erase(i);\n    }\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MexPointPermutationRepair.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MexPointPermutationRepair.hpp
layout: document
title: "\u73FE\u5728\u306E MEX \u3092\u4E00\u70B9\u306B\u4EE3\u5165\u3057\u3066\u9806\
  \u5217\u3092\u4F5C\u308B"
---

現在の列にない最小の非負整数を一点に代入し、指定した順列に一致させる。 2N 手以下の構成。最小回数は保証しない。

## API

`eez::daily::mex_point_permutation_repair(p,q)`

P の値域は 0～N。Q は 0～N−1 の順列であること。不正入力は `std::nullopt`。各手 (index,value) は代入前の MEX を含む。 $N\ge\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MexPointPermutationRepair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,2}, q{0,1,2};
    auto a=mex_point_permutation_repair(p,q);
    assert(a && a->size()<=6 && a->front().value==3);
}
~~~

## 成立する理由

MEX が $N$ 未満なら、その値の目標位置を埋める。正しく置いた位置を以降崩す必要はない。MEX が $N$ なら現在も順列であり、不一致位置に $N$ を置くと元の値が欠ける。その値の正しい位置が次に必ず確定するので、補助手数は確定手数以下。出現回数と欠けた値、不一致位置の集合で更新する。

**関連問題：** [CF 1375D: Replace by MEX](https://codeforces.com/problemset/problem/1375/D)（昇順を目標とする場合）

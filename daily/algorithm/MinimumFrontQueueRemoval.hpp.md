---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_08.cpp
    title: tests/sequence_transforms/range_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrontQueueRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFrontQueueRemoval.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumFrontQueueRemoval.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrontQueueRemoval.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct MinFrontQueueStep{int rotations,original_index;};\nstruct\
    \ MinFrontQueuePlan{std::uint64_t moves;std::vector<MinFrontQueueStep> removals;};\n\
    // Pop if the front equals the live minimum, otherwise rotate it to the back.\n\
    inline MinFrontQueuePlan minimum_front_queue_removal(std::span<const int> p){\n\
    \    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw std::length_error(\"\
    queue length\");\n    const int n=int(p.size());std::map<int,std::vector<int>>\
    \ groups;std::vector<int> bit(n+1);\n    for(int i=0;i<n;++i){groups[p[i]].push_back(i);bit[i+1]=(i+1)&-(i+1);}\n\
    \    auto sum=[&](int x){int s=0;for(;x;x-=x&-x)s+=bit[x];return s;};\n    MinFrontQueuePlan\
    \ out{0,{}};int start=0;\n    for(auto& [value,ids]:groups){\n        (void)value;const\
    \ auto first=std::lower_bound(ids.begin(),ids.end(),start);\n        auto erase=[&](int\
    \ i){\n            int c=sum(i+1)-sum(start);if(i<start)c+=sum(n);\n         \
    \   out.moves+=std::uint64_t(c);out.removals.push_back({c-1,i});\n           \
    \ for(int j=i+1;j<=n;j+=j&-j)--bit[j];\n            start=i+1;if(start==n)start=0;\n\
    \        };\n        for(auto it=first;it!=ids.end();++it)erase(*it);\n      \
    \  for(auto it=ids.begin();it!=first;++it)erase(*it);\n    }return out;\n}\n}\
    \  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFrontQueueRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFrontQueueRemoval.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct MinFrontQueueStep{int rotations,original_index;};\nstruct\
    \ MinFrontQueuePlan{std::uint64_t moves;std::vector<MinFrontQueueStep> removals;};\n\
    // Pop if the front equals the live minimum, otherwise rotate it to the back.\n\
    inline MinFrontQueuePlan minimum_front_queue_removal(std::span<const int> p){\n\
    \    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw std::length_error(\"\
    queue length\");\n    const int n=int(p.size());std::map<int,std::vector<int>>\
    \ groups;std::vector<int> bit(n+1);\n    for(int i=0;i<n;++i){groups[p[i]].push_back(i);bit[i+1]=(i+1)&-(i+1);}\n\
    \    auto sum=[&](int x){int s=0;for(;x;x-=x&-x)s+=bit[x];return s;};\n    MinFrontQueuePlan\
    \ out{0,{}};int start=0;\n    for(auto& [value,ids]:groups){\n        (void)value;const\
    \ auto first=std::lower_bound(ids.begin(),ids.end(),start);\n        auto erase=[&](int\
    \ i){\n            int c=sum(i+1)-sum(start);if(i<start)c+=sum(n);\n         \
    \   out.moves+=std::uint64_t(c);out.removals.push_back({c-1,i});\n           \
    \ for(int j=i+1;j<=n;j+=j&-j)--bit[j];\n            start=i+1;if(start==n)start=0;\n\
    \        };\n        for(auto it=first;it!=ids.end();++it)erase(*it);\n      \
    \  for(auto it=ids.begin();it!=first;++it)erase(*it);\n    }return out;\n}\n}\
    \  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumFrontQueueRemoval.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumFrontQueueRemoval.hpp
layout: document
title: "\u5148\u982D\u6700\u5C0F\u5024\u306E\u524A\u9664\u3068\u305D\u306E\u4ED6\u306E\
  \u672B\u5C3E\u79FB\u52D5\u306B\u3088\u308B\u7A7A\u5217\u5316\u306E\u64CD\u4F5C\u6570"
---

現在の先頭がキューの最小値なら削除し、違えば先頭を末尾へ移す。空になるまでの操作数を求める。 総操作回数と、各削除直前の回転数・削除する元添字。

## API

`eez::daily::minimum_front_queue_removal(p)`

同値最小は先に遭遇したものから消す。回転は一方向のみ。N≤INT_MAX/2。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumFrontQueueRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,1};
    auto a=minimum_front_queue_removal(p);
    assert(a.moves==4 && a.removals[0].rotations==1);
}
~~~

## 成立する理由

値の小さい順に全要素が消える。同値内では現在の先頭からの円環順なので、元添字が昇順の同値グループを先頭位置で二分して二周に分ける。次の削除までに通過する生存点数を Fenwick 木の区間和で数え、一点だけ削除して進める。

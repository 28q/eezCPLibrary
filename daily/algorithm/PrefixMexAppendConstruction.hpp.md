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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMexAppendConstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMexAppendConstruction.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixMexAppendConstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMexAppendConstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Append nonnegative integers so that the MEX after every append equals\
    \ the requested entry.\ninline std::optional<std::vector<int>> prefix_mex_append_construction(std::span<const\
    \ int> q){\n    if(q.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw\
    \ std::length_error(\"mex append length\");\n    const int n=int(q.size());std::vector<char>\
    \ reserved(n+2),seen(n+2);reserved[0]=1;\n    int prev=0;\n    for(int i=0;i<n;++i){if(q[i]<prev\
    \ || q[i]>i+1)return std::nullopt;reserved[q[i]]=1;prev=q[i];}\n    std::vector<int>\
    \ ans;ans.reserve(n);int mex=0,fresh=0;\n    for(int z:q){int x=mex;\n       \
    \ if(z==mex){while(fresh<=n && reserved[fresh])++fresh;x=fresh;if(fresh<=n)++fresh;}\n\
    \        seen[x]=1;while(seen[mex])++mex;if(z!=mex)return std::nullopt;ans.push_back(x);\n\
    \    }return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMexAppendConstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMexAppendConstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Append nonnegative integers so that the MEX after every append equals\
    \ the requested entry.\ninline std::optional<std::vector<int>> prefix_mex_append_construction(std::span<const\
    \ int> q){\n    if(q.size()>=std::size_t(std::numeric_limits<int>::max()-1))throw\
    \ std::length_error(\"mex append length\");\n    const int n=int(q.size());std::vector<char>\
    \ reserved(n+2),seen(n+2);reserved[0]=1;\n    int prev=0;\n    for(int i=0;i<n;++i){if(q[i]<prev\
    \ || q[i]>i+1)return std::nullopt;reserved[q[i]]=1;prev=q[i];}\n    std::vector<int>\
    \ ans;ans.reserve(n);int mex=0,fresh=0;\n    for(int z:q){int x=mex;\n       \
    \ if(z==mex){while(fresh<=n && reserved[fresh])++fresh;x=fresh;if(fresh<=n)++fresh;}\n\
    \        seen[x]=1;while(seen[mex])++mex;if(z!=mex)return std::nullopt;ans.push_back(x);\n\
    \    }return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixMexAppendConstruction.hpp
  requiredBy:
  - tests/sequence_transforms/range_08.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixMexAppendConstruction.hpp
layout: document
title: "\u5404\u8FFD\u52A0\u76F4\u5F8C\u306E MEX \u3092\u6307\u5B9A\u901A\u308A\u306B\
  \u3059\u308B"
---

空列に非負整数を一つずつ追加する。各回の MEX が与えられた列 Q に等しくなる追加値を求める。 代入する値の列。

## API

`eez::daily::prefix_mex_append_construction(q)`

MEX は集合にない最小の非負整数。不能なら std::nullopt。N<INT_MAX−1。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixMexAppendConstruction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> q{1,1,3};
    auto a=prefix_mex_append_construction(q);
    assert(a && (*a)[0]==0 && (*a)[2]==1);
}
~~~

## 成立する理由

MEX が上がる回は直前の MEX を置くほかない。動かない回に、いつか MEX として必要な値を先に埋めることはできない。他の値のうち小さいものから埋めれば、将来の上昇で飛び越える必要がある小さい穴を最も早く消せる。残りで新たな MEX が未指定値を通り越すかは実際に更新して確認する。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDescentErosion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelDescentErosion.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelDescentErosion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDescentErosion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n// In each synchronous round erase every non-first entry\
    \ below its current predecessor.\nstruct DescentErosion{std::size_t rounds;std::vector<std::size_t>\
    \ death;};\ninline DescentErosion parallel_descent_erosion(std::span<const int>\
    \ p){\n    DescentErosion out{0,std::vector<std::size_t>(p.size())};std::vector<std::size_t>\
    \ st;\n    for(std::size_t i=0;i<p.size();++i){\n        std::size_t wait=0;\n\
    \        while(!st.empty() && p[st.back()]<=p[i]){\n            wait=std::max(wait,out.death[st.back()]);st.pop_back();\n\
    \        }\n        if(!st.empty())out.death[i]=wait+1;\n        out.rounds=std::max(out.rounds,out.death[i]);st.push_back(i);\n\
    \    }return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelDescentErosion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDescentErosion.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n// In each synchronous round erase every non-first entry\
    \ below its current predecessor.\nstruct DescentErosion{std::size_t rounds;std::vector<std::size_t>\
    \ death;};\ninline DescentErosion parallel_descent_erosion(std::span<const int>\
    \ p){\n    DescentErosion out{0,std::vector<std::size_t>(p.size())};std::vector<std::size_t>\
    \ st;\n    for(std::size_t i=0;i<p.size();++i){\n        std::size_t wait=0;\n\
    \        while(!st.empty() && p[st.back()]<=p[i]){\n            wait=std::max(wait,out.death[st.back()]);st.pop_back();\n\
    \        }\n        if(!st.empty())out.death[i]=wait+1;\n        out.rounds=std::max(out.rounds,out.death[i]);st.push_back(i);\n\
    \    }return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelDescentErosion.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelDescentErosion.hpp
layout: document
title: "\u6B8B\u5B58\u5DE6\u96A3\u3088\u308A\u5C0F\u3055\u3044\u8981\u7D20\u3092\u4E00\
  \u6589\u524A\u9664\u3059\u308B\u5B89\u5B9A\u5316\u56DE\u6570\u3068\u5404\u524A\u9664\
  \u6642\u523B"
---

各操作の直前に、残存左隣より小さい全要素を同時に削除する。各要素が削除される操作番号または最後まで残るかを求める。 安定までのラウンド数と元添字別の消滅時刻。

## API

`eez::daily::parallel_descent_erosion(p)`

death[i]=0 は生存。時刻 t の列は death[i]==0 または death[i]>t の位置を順に読む。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelDescentErosion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{5,1,2,3};
    auto a=parallel_descent_erosion(p);
    assert(a.rounds==3 && (a.death==std::vector<std::size_t>{0,1,2,3}));
}
~~~

## 成立する理由

左側で自分以下の値は自分を直接消せない。そのような候補を単調スタックから取り除くと、自分より大きい最も近い候補、またはスタックの空が残る。前者では取り除いた候補が最後に消えた次のラウンドに自分が消え、後者では常に生き残る。各位置は一度だけスタックに入って出る。

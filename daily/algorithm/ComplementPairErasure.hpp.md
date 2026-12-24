---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementPairErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementPairErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/ComplementPairErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementPairErasure.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// Delete adjacent pairs whose values sum\
    \ to h. Returned pairs are original IDs.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ complement_pair_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q,std::int64_t h){\n    if(q.size()>p.size() || (p.size()-q.size())%2)return\
    \ std::nullopt;\n    std::map<std::pair<std::size_t,int>,std::size_t> trie;\n\
    \    std::vector<std::pair<std::size_t,int>> node(1);\n    auto next=[&](std::size_t\
    \ s,int x){\n        if(s && std::int64_t(node[s].second)+x==h)return node[s].first;\n\
    \        auto key=std::pair{s,x};auto [it,fresh]=trie.emplace(key,node.size());\n\
    \        if(fresh)node.push_back(key);\n        return it->second;\n    };\n \
    \   std::vector<std::size_t> before(p.size()+1);\n    for(std::size_t i=0;i<p.size();++i)before[i+1]=next(before[i],p[i]);\n\
    \    std::vector<bool> keep(p.size());std::size_t pos=0,state=0;\n    for(int\
    \ x:q){\n        while(pos<p.size() && (p[pos]!=x || before[pos]!=state))++pos;\n\
    \        if(pos==p.size())return std::nullopt;\n        keep[pos++]=true;state=next(state,x);\n\
    \    }\n    if(before.back()!=state)return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ ans;\n    std::vector<std::size_t> stack;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        if(keep[i]){stack.clear();continue;}\n        if(!stack.empty() && std::int64_t(p[stack.back()])+p[i]==h){\n\
    \            ans.emplace_back(stack.back(),i);stack.pop_back();\n        }else\
    \ stack.push_back(i);\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementPairErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementPairErasure.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// Delete adjacent pairs whose values sum\
    \ to h. Returned pairs are original IDs.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ complement_pair_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q,std::int64_t h){\n    if(q.size()>p.size() || (p.size()-q.size())%2)return\
    \ std::nullopt;\n    std::map<std::pair<std::size_t,int>,std::size_t> trie;\n\
    \    std::vector<std::pair<std::size_t,int>> node(1);\n    auto next=[&](std::size_t\
    \ s,int x){\n        if(s && std::int64_t(node[s].second)+x==h)return node[s].first;\n\
    \        auto key=std::pair{s,x};auto [it,fresh]=trie.emplace(key,node.size());\n\
    \        if(fresh)node.push_back(key);\n        return it->second;\n    };\n \
    \   std::vector<std::size_t> before(p.size()+1);\n    for(std::size_t i=0;i<p.size();++i)before[i+1]=next(before[i],p[i]);\n\
    \    std::vector<bool> keep(p.size());std::size_t pos=0,state=0;\n    for(int\
    \ x:q){\n        while(pos<p.size() && (p[pos]!=x || before[pos]!=state))++pos;\n\
    \        if(pos==p.size())return std::nullopt;\n        keep[pos++]=true;state=next(state,x);\n\
    \    }\n    if(before.back()!=state)return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ ans;\n    std::vector<std::size_t> stack;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        if(keep[i]){stack.clear();continue;}\n        if(!stack.empty() && std::int64_t(p[stack.back()])+p[i]==h){\n\
    \            ans.emplace_back(stack.back(),i);stack.pop_back();\n        }else\
    \ stack.push_back(i);\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ComplementPairErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComplementPairErasure.hpp
layout: document
title: "\u548C\u304C\u4E00\u5B9A\u306E\u96A3\u63A5\u4E8C\u8981\u7D20\u3092\u6D88\u3059"
---

和が H になる隣接した二点を同時に削除し、残る列を Q にする。 削除すべき元添字のペアを実行順で返す。

## API

`eez::daily::complement_pair_erasure(p,q,h)`

負数や同値の対も可。不能なら `std::nullopt`。成功時は $(N-M)/2$ 手に固定。

**計算量：** $O((N+M)\log(N+M+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ComplementPairErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,1,3,2,5},q{5};
    auto a=complement_pair_erasure(p,q,4);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

左から値をスタックに入れ、頂との和が H のときだけ相殺する。任意の隣接相殺はスタックの終状態を変えない。各値 x の遷移は補数 H−x の遷移で取り消せるので、二つの接頭辞のスタックが等しいことは、その間の部分列を空にできることと同値（既約な非空部分列は木上で後戻りしない道）。同じスタックを親と値で一意に番号づけし、残す各要素の前で Q 側の状態に合う最左出現を取る。後続は同じ状態から始まるため早めても損せず、各隙間を別々に相殺できる。

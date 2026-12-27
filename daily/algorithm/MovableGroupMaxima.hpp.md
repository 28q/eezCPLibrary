---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MovableGroupMaxima.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableGroupMaxima.hpp
  bundledCode: "#line 2 \"daily/algorithm/MovableGroupMaxima.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableGroupMaxima.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class MovableGroupMaxima{\n    using V=std::int32_t;using Member=std::pair<std::size_t,V>;std::vector<Member>\
    \ people_;std::vector<std::multiset<V>> groups_;std::multiset<V> reps_;\n    void\
    \ unlist(std::size_t g){if(!groups_[g].empty())reps_.erase(reps_.find(*groups_[g].rbegin()));}\n\
    \    void list(std::size_t g){if(!groups_[g].empty())reps_.insert(*groups_[g].rbegin());}\n\
    public:\n    MovableGroupMaxima(std::size_t groups,std::span<const Member> members):people_(members.begin(),members.end()),groups_(groups){\n\
    \        for(auto [g,v]:people_){if(g>=groups)throw std::out_of_range(\"group\"\
    );groups_[g].insert(v);}for(std::size_t g=0;g<groups;++g)list(g);}\n    std::optional<V>\
    \ floor()const{if(reps_.empty())return std::nullopt;return *reps_.begin();}\n\
    \    std::optional<V> move(std::size_t person,std::size_t to){if(person>=people_.size()||to>=groups_.size())throw\
    \ std::out_of_range(\"member or group\");auto&[from,v]=people_[person];\n    \
    \    if(from!=to){unlist(from);unlist(to);groups_[from].erase(groups_[from].find(v));groups_[to].insert(v);list(from);list(to);from=to;}return\
    \ floor();}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableGroupMaxima.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MovableGroupMaxima.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class MovableGroupMaxima{\n    using V=std::int32_t;using Member=std::pair<std::size_t,V>;std::vector<Member>\
    \ people_;std::vector<std::multiset<V>> groups_;std::multiset<V> reps_;\n    void\
    \ unlist(std::size_t g){if(!groups_[g].empty())reps_.erase(reps_.find(*groups_[g].rbegin()));}\n\
    \    void list(std::size_t g){if(!groups_[g].empty())reps_.insert(*groups_[g].rbegin());}\n\
    public:\n    MovableGroupMaxima(std::size_t groups,std::span<const Member> members):people_(members.begin(),members.end()),groups_(groups){\n\
    \        for(auto [g,v]:people_){if(g>=groups)throw std::out_of_range(\"group\"\
    );groups_[g].insert(v);}for(std::size_t g=0;g<groups;++g)list(g);}\n    std::optional<V>\
    \ floor()const{if(reps_.empty())return std::nullopt;return *reps_.begin();}\n\
    \    std::optional<V> move(std::size_t person,std::size_t to){if(person>=people_.size()||to>=groups_.size())throw\
    \ std::out_of_range(\"member or group\");auto&[from,v]=people_[person];\n    \
    \    if(from!=to){unlist(from);unlist(to);groups_[from].erase(groups_[from].find(v));groups_[to].insert(v);list(from);list(to);from=to;}return\
    \ floor();}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MovableGroupMaxima.hpp
  requiredBy:
  - tests/multiset_expansion_08_samples.cpp
  - tests/multiset_expansion_08.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MovableGroupMaxima.hpp
layout: document
title: "\u6240\u5C5E\u304C\u5909\u308F\u308B\u305F\u3073\u306B\u5404\u7D44\u306E\u6700\
  \u9AD8\u8A55\u4FA1\u306E\u3046\u3061\u6700\u3082\u4F4E\u3044\u5024\u3092\u6C42\u3081\
  \u308B"
---

各人が評価値と所属する組を持つ。指定された人を別の組に移す。 空の組を除き、各組の最高評価の最小値を動的に求める。

## API

`MovableGroupMaxima(groups,members)` は各人の組・符号付き32ビット評価の対（組は0始まり）から構築。`move(person,to)` は所属を更新して `floor()` を返す。全体が空なら `nullopt`。

~~~cpp
#include "daily/algorithm/MovableGroupMaxima.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::int32_t>> a{ {0,7},{0,3},{1,5} }; MovableGroupMaxima g(2,a); assert(g.floor()==5 && g.move(0,1)==3);
}
~~~

## 正当性と計算量

各組で評価を多重集合に保つ。全組から最高評価だけを別の多重集合に一つずつ登録する。移籍元と移籍先の古い寄与を一つずつ取り消し、移籍後に組が非空なら新しい寄与を戻すので、先頭が求める値。

組数 $G$・人数 $N$ として初期化 $O(G+N\log(N+2))$、移籍 $O(\log(N+2))$、照会 $O(1)$、空間 $O(G+N)$。

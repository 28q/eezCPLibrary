---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ToadFrogExchange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToadFrogExchange.hpp
  bundledCode: "#line 2 \"daily/algorithm/ToadFrogExchange.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToadFrogExchange.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToadFrogExchange.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ToadFrogExchange.hpp\"\
    \n#include <optional>\n#include <map>\n#include <string>\nnamespace eez::daily\
    \ {\n// > moves right, < moves left, into the unique hole; jump exactly one opposing\
    \ animal or slide.\ninline std::optional<std::vector<int>> toad_frog_exchange(const\
    \ std::string &p, const std::string &q,\n                                    \
    \                      std::size_t limit = 100000) {\n    using namespace transport_detail;\n\
    \    check(p.size() == q.size() && limit > 0);\n    int n = size(p.size());\n\
    \    if (n > 25)\n        throw std::length_error(\"toad row width\");\n    for\
    \ (auto x : {&p, &q}) {\n        check(std::count(x->begin(), x->end(), '.') ==\
    \ 1);\n        for (char c : *x)\n            check(c == '>' || c == '<' || c\
    \ == '.');\n    }\n    if (std::count(p.begin(), p.end(), '>') != std::count(q.begin(),\
    \ q.end(), '>'))\n        return std::nullopt;\n    std::map<std::string, int>\
    \ seen{{p, 0}};\n    std::vector<std::string> s{p};\n    std::vector<std::pair<int,\
    \ int>> pred{{-1, -1}};\n    for (std::size_t i = 0; i < s.size(); ++i) {\n  \
    \      if (s[i] == q) {\n            std::vector<int> ans;\n            for (int\
    \ j = int(i); pred[j].first >= 0; j = pred[j].first)\n                ans.push_back(pred[j].second);\n\
    \            std::reverse(ans.begin(), ans.end());\n            return ans;\n\
    \        }\n        int h = int(s[i].find('.'));\n        for (int delta : {-2,\
    \ -1, 1, 2}) {\n            int v = h + delta;\n            char mover = delta\
    \ < 0 ? '>' : '<';\n            if (v < 0 || v >= n || s[i][v] != mover ||\n \
    \               (std::abs(delta) == 2 && s[i][(h + v) / 2] == mover))\n      \
    \          continue;\n            auto t = s[i];\n            std::swap(t[h],\
    \ t[v]);\n            if (seen.contains(t))\n                continue;\n     \
    \       if (s.size() >= limit)\n                throw std::length_error(\"toad\
    \ state budget\");\n            seen[t] = size(s.size());\n            s.push_back(std::move(t));\n\
    \            pred.emplace_back(int(i), v);\n        }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToadFrogExchange.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToadFrogExchange.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <map>\n#include\
    \ <string>\nnamespace eez::daily {\n// > moves right, < moves left, into the unique\
    \ hole; jump exactly one opposing animal or slide.\ninline std::optional<std::vector<int>>\
    \ toad_frog_exchange(const std::string &p, const std::string &q,\n           \
    \                                               std::size_t limit = 100000) {\n\
    \    using namespace transport_detail;\n    check(p.size() == q.size() && limit\
    \ > 0);\n    int n = size(p.size());\n    if (n > 25)\n        throw std::length_error(\"\
    toad row width\");\n    for (auto x : {&p, &q}) {\n        check(std::count(x->begin(),\
    \ x->end(), '.') == 1);\n        for (char c : *x)\n            check(c == '>'\
    \ || c == '<' || c == '.');\n    }\n    if (std::count(p.begin(), p.end(), '>')\
    \ != std::count(q.begin(), q.end(), '>'))\n        return std::nullopt;\n    std::map<std::string,\
    \ int> seen{{p, 0}};\n    std::vector<std::string> s{p};\n    std::vector<std::pair<int,\
    \ int>> pred{{-1, -1}};\n    for (std::size_t i = 0; i < s.size(); ++i) {\n  \
    \      if (s[i] == q) {\n            std::vector<int> ans;\n            for (int\
    \ j = int(i); pred[j].first >= 0; j = pred[j].first)\n                ans.push_back(pred[j].second);\n\
    \            std::reverse(ans.begin(), ans.end());\n            return ans;\n\
    \        }\n        int h = int(s[i].find('.'));\n        for (int delta : {-2,\
    \ -1, 1, 2}) {\n            int v = h + delta;\n            char mover = delta\
    \ < 0 ? '>' : '<';\n            if (v < 0 || v >= n || s[i][v] != mover ||\n \
    \               (std::abs(delta) == 2 && s[i][(h + v) / 2] == mover))\n      \
    \          continue;\n            auto t = s[i];\n            std::swap(t[h],\
    \ t[v]);\n            if (seen.contains(t))\n                continue;\n     \
    \       if (s.size() >= limit)\n                throw std::length_error(\"toad\
    \ state budget\");\n            seen[t] = size(s.size());\n            s.push_back(std::move(t));\n\
    \            pred.emplace_back(int(i), v);\n        }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ToadFrogExchange.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ToadFrogExchange.hpp
layout: document
title: "\u552F\u4E00\u7A7A\u304D\u4F4D\u7F6E\u3078\u306E\u65B9\u5411\u4ED8\u304D\u96A3\
  \u63A5\u79FB\u52D5\u30FB\u98DB\u8D8A\u306B\u3088\u308B\u6700\u77ED\u5217\u5909\u63DB"
---

## 問題

唯一の空きマスがある方向付きの列から、前へ1歩または逆向きの1匹を跳び越して指定列にする最短手順を求める。

## API

`toad_frog_exchange(p,q,limit=100000)` は各手で動かす元マス番号列、不能なら `nullopt`を返す。

文字は > と < とピリオド。横幅25以下、状態予算超過は length_error。後退・同じ向きの個体の飛び越しは禁止。

## 計算量

N は幅、S は生成状態数。 時間 $O(SN\log(S+1))$、領域 $O(SN)$。

## なぜ正しいか

空きマスの左右2マス以内を調べれば全合法手を尽くす。実際の配置の幅優先探索と親位置の逆追跡で最短手順が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ToadFrogExchange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=toad_frog_exchange(">.<","<.>"); assert(a && a->size()==3);
}
~~~
{% endraw %}

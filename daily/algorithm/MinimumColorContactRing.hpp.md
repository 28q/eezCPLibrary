---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_36.cpp
    title: tests/multiset_expansion_36.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_36_samples.cpp
    title: tests/multiset_expansion_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumColorContactRing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumColorContactRing.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumColorContactRing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumColorContactRing.hpp.html\n\
    #include <algorithm>\n#include <map>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<unsigned,\
    \ std::vector<int>> minimum_color_contact_ring(std::span<const int> a) {\n   \
    \ if (a.size() > 1000000)\n        throw std::length_error(\"balls\");\n    std::map<int,\
    \ unsigned> m;\n    for (int c : a)\n        ++m[c];\n    std::vector<int> name;\n\
    \    std::vector<unsigned> cnt;\n    for (auto [c, k] : m) {\n        name.push_back(c);\n\
    \        cnt.push_back(k);\n    }\n    unsigned d = static_cast<unsigned>(cnt.size());\n\
    \    if (d < 2)\n        return {0, std::vector<int>(a.begin(), a.end())};\n \
    \   std::vector<int> z;\n    z.reserve(a.size());\n    if (a.size() < 2 * d -\
    \ 2) {\n        for (unsigned i = 0; i < d; ++i)\n            z.insert(z.end(),\
    \ cnt[i], name[i]);\n        return {d, std::move(z)};\n    }\n    unsigned left\
    \ = d - 2;\n    std::vector<unsigned> deg(d, 1), code, leaf;\n    for (unsigned\
    \ i = 0; i < d; ++i) {\n        auto t = std::min(left, cnt[i] - 1);\n       \
    \ left -= t;\n        deg[i] += t;\n        cnt[i] -= deg[i];\n        code.insert(code.end(),\
    \ t, i);\n    }\n    for (unsigned i = 0; i < d; ++i)\n        if (deg[i] == 1)\n\
    \            leaf.push_back(i);\n    std::vector<std::vector<unsigned>> g(d);\n\
    \    auto edge = [&](unsigned i, unsigned j) {\n        g[i].push_back(j);\n \
    \       g[j].push_back(i);\n    };\n    for (unsigned i : code) {\n        auto\
    \ j = leaf.back();\n        leaf.pop_back();\n        edge(i, j);\n        if\
    \ (--deg[i] == 1)\n            leaf.push_back(i);\n    }\n    edge(leaf[0], leaf[1]);\n\
    \    std::vector<std::pair<unsigned, unsigned>> st{{0, d}};\n    std::vector<unsigned>\
    \ pos(d);\n    auto emit = [&](unsigned u) {\n        z.insert(z.end(), cnt[u]\
    \ + 1, name[u]);\n        cnt[u] = 0;\n    };\n    while (!st.empty()) {\n   \
    \     auto [u, p] = st.back();\n        if (pos[u] == g[u].size()) {\n       \
    \     st.pop_back();\n            if (!st.empty())\n                emit(u);\n\
    \            continue;\n        }\n        auto v = g[u][pos[u]++];\n        if\
    \ (v == p)\n            continue;\n        emit(u);\n        st.emplace_back(v,\
    \ u);\n    }\n    return {d - 1, std::move(z)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumColorContactRing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumColorContactRing.hpp.html\n\
    #include <algorithm>\n#include <map>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<unsigned,\
    \ std::vector<int>> minimum_color_contact_ring(std::span<const int> a) {\n   \
    \ if (a.size() > 1000000)\n        throw std::length_error(\"balls\");\n    std::map<int,\
    \ unsigned> m;\n    for (int c : a)\n        ++m[c];\n    std::vector<int> name;\n\
    \    std::vector<unsigned> cnt;\n    for (auto [c, k] : m) {\n        name.push_back(c);\n\
    \        cnt.push_back(k);\n    }\n    unsigned d = static_cast<unsigned>(cnt.size());\n\
    \    if (d < 2)\n        return {0, std::vector<int>(a.begin(), a.end())};\n \
    \   std::vector<int> z;\n    z.reserve(a.size());\n    if (a.size() < 2 * d -\
    \ 2) {\n        for (unsigned i = 0; i < d; ++i)\n            z.insert(z.end(),\
    \ cnt[i], name[i]);\n        return {d, std::move(z)};\n    }\n    unsigned left\
    \ = d - 2;\n    std::vector<unsigned> deg(d, 1), code, leaf;\n    for (unsigned\
    \ i = 0; i < d; ++i) {\n        auto t = std::min(left, cnt[i] - 1);\n       \
    \ left -= t;\n        deg[i] += t;\n        cnt[i] -= deg[i];\n        code.insert(code.end(),\
    \ t, i);\n    }\n    for (unsigned i = 0; i < d; ++i)\n        if (deg[i] == 1)\n\
    \            leaf.push_back(i);\n    std::vector<std::vector<unsigned>> g(d);\n\
    \    auto edge = [&](unsigned i, unsigned j) {\n        g[i].push_back(j);\n \
    \       g[j].push_back(i);\n    };\n    for (unsigned i : code) {\n        auto\
    \ j = leaf.back();\n        leaf.pop_back();\n        edge(i, j);\n        if\
    \ (--deg[i] == 1)\n            leaf.push_back(i);\n    }\n    edge(leaf[0], leaf[1]);\n\
    \    std::vector<std::pair<unsigned, unsigned>> st{{0, d}};\n    std::vector<unsigned>\
    \ pos(d);\n    auto emit = [&](unsigned u) {\n        z.insert(z.end(), cnt[u]\
    \ + 1, name[u]);\n        cnt[u] = 0;\n    };\n    while (!st.empty()) {\n   \
    \     auto [u, p] = st.back();\n        if (pos[u] == g[u].size()) {\n       \
    \     st.pop_back();\n            if (!st.empty())\n                emit(u);\n\
    \            continue;\n        }\n        auto v = g[u][pos[u]++];\n        if\
    \ (v == p)\n            continue;\n        emit(u);\n        st.emplace_back(v,\
    \ u);\n    }\n    return {d - 1, std::move(z)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumColorContactRing.hpp
  requiredBy:
  - tests/multiset_expansion_36_samples.cpp
  - tests/multiset_expansion_36.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumColorContactRing.hpp
layout: document
title: "\u5168\u8272\u5728\u5EAB\u3092\u5186\u306B\u4E26\u3079\u3001\u96A3\u308A\u5408\
  \u3046\u7570\u8272\u306E\u7D44\u306E\u7A2E\u985E\u6570\u3092\u6700\u5C0F\u5316\u3059\
  \u308B"
---

色付き玉が与えられ、各玉を一回使って円周上に配置する。同色の接触は数えず、同じ異色対は何回接しても一種類とする。 異色接触の最少種類数と、それを達成する色列を返す。

## API

`minimum_color_contact_ring(colors)`。色は任意のint、玉100万以下。左右は区別しない。

~~~cpp
#include "daily/algorithm/MinimumColorContactRing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int>a{1,1,2,3};auto z=minimum_color_contact_ring(a);assert(z.first==2 && z.second.size()==4);
}
~~~

## 正当性と計算量

色を頂点にした接触グラフは連結ゆえ、$D$ 色なら少なくとも $D-1$ 辺。木にできるなら閉歩道は各辺を両方向に通るため、その色の玉数は次数以上必要。逆に全頂点に次数1を与え、玉数までの容量から残り $D-2$ を加算できれば、その次数列を持つ木の往復で全辺を通れる。余る同色玉を連続挿入する。容量不足なら各色を塊に並べた $D$ 辺が最適。

時間 $O(N\log D)$、空間 $O(N)$。$D<2$ は線形時間。

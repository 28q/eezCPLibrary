---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/alphabetic_prefix_tree.cpp
    title: benchmarks/alphabetic_prefix_tree.cpp
  - icon: ':warning:'
    path: tests/daily_alphabetic_prefix_tree.cpp
    title: tests/daily_alphabetic_prefix_tree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp
  bundledCode: "#line 2 \"tests/alphabetic_prefix_tree_vector_reference.hpp\"\n//\
    \ Frozen pre-optimization implementation. For compatibility/benchmark tests only.\
    \  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::alphabetic_prefix_test_reference {\n\nclass\
    \ AlphabeticPrefixTree {\npublic:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        struct Item { U weight; Id id; };\n        std::vector<Item>\
    \ items;\n        items.reserve(n);\n        for (Id i=0;i<n;++i) {\n        \
    \    if (weights[i]>max-total) throw std::overflow_error(\"alphabetic prefix tree\
    \ cost overflow\");\n            total+=weights[i];\n            items.push_back({weights[i],i});\n\
    \        }\n        std::vector<std::pair<Id,Id>> aux;\n        aux.reserve(n-1);\n\
    \        // Garsia\u2013Wachs first phase, with implicit +infinity sentinels.\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            const auto x=items[i],y=items[i+1];\n\
    \            const U combined=x.weight+y.weight; // <= total input weight\n  \
    \          if (combined>max-cost_) throw std::overflow_error(\"alphabetic prefix\
    \ tree cost overflow\");\n            cost_+=combined;\n            const Id id=n+aux.size();\n\
    \            aux.emplace_back(x.id,y.id);\n            items.erase(items.begin()+i,items.begin()+i+2);\n\
    \            while (i && items[i-1].weight<combined) --i;\n            items.insert(items.begin()+i,{combined,id});\n\
    \        }\n\n        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0}\
    \ };\n        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n    std::vector<Id>\
    \ depths_;\n};\n\n} // namespace eez::alphabetic_prefix_test_reference\n"
  code: "#pragma once\n// Frozen pre-optimization implementation. For compatibility/benchmark\
    \ tests only.  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::alphabetic_prefix_test_reference {\n\nclass\
    \ AlphabeticPrefixTree {\npublic:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        struct Item { U weight; Id id; };\n        std::vector<Item>\
    \ items;\n        items.reserve(n);\n        for (Id i=0;i<n;++i) {\n        \
    \    if (weights[i]>max-total) throw std::overflow_error(\"alphabetic prefix tree\
    \ cost overflow\");\n            total+=weights[i];\n            items.push_back({weights[i],i});\n\
    \        }\n        std::vector<std::pair<Id,Id>> aux;\n        aux.reserve(n-1);\n\
    \        // Garsia\u2013Wachs first phase, with implicit +infinity sentinels.\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            const auto x=items[i],y=items[i+1];\n\
    \            const U combined=x.weight+y.weight; // <= total input weight\n  \
    \          if (combined>max-cost_) throw std::overflow_error(\"alphabetic prefix\
    \ tree cost overflow\");\n            cost_+=combined;\n            const Id id=n+aux.size();\n\
    \            aux.emplace_back(x.id,y.id);\n            items.erase(items.begin()+i,items.begin()+i+2);\n\
    \            while (i && items[i-1].weight<combined) --i;\n            items.insert(items.begin()+i,{combined,id});\n\
    \        }\n\n        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0}\
    \ };\n        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n    std::vector<Id>\
    \ depths_;\n};\n\n} // namespace eez::alphabetic_prefix_test_reference\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/alphabetic_prefix_tree_vector_reference.hpp
  requiredBy:
  - tests/daily_alphabetic_prefix_tree.cpp
  - benchmarks/alphabetic_prefix_tree.cpp
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/alphabetic_prefix_tree_vector_reference.hpp
layout: document
redirect_from:
- /library/tests/alphabetic_prefix_tree_vector_reference.hpp
- /library/tests/alphabetic_prefix_tree_vector_reference.hpp.html
title: tests/alphabetic_prefix_tree_vector_reference.hpp
---

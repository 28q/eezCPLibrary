---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/permutation_group.cpp
    title: tests/permutation_group.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-permutation-group-order.test.cpp
    title: verify/verify-yosupo-other/yosupo-permutation-group-order.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/math/PermutationGroup.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/math/PermutationGroup.hpp
  bundledCode: "#line 2 \"fast/math/PermutationGroup.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/math/PermutationGroup.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Deterministic stabilizer chain for permutations on [0,n).\n// Composition\
    \ p*q acts as p[q[i]]. Digits refer to the current group,\n// in lexicographic\
    \ order of actual images, not transversal discovery order.\nclass PermutationGroup\
    \ {\npublic:\n    using Permutation = std::vector<int>;\nprivate:\n    struct\
    \ Level {\n        std::vector<Permutation> rep, inverse, generators;\n      \
    \  std::vector<int> orbit;\n    };\n    int n_;\n    bool alternating_ = false;\n\
    \    Permutation identity_;\n    std::vector<Level> levels_;\n\n    void validate(const\
    \ Permutation& p,bool prefix = false) const {\n        if (p.size() > identity_.size()\
    \ || (!prefix && p.size() != identity_.size()))\n            throw std::invalid_argument(\"\
    permutation length\");\n        std::vector<char> used(n_,0);\n        for (int\
    \ x : p) {\n            if (x < 0 || x >= n_ || used[x]) throw std::invalid_argument(\"\
    permutation image\");\n            used[x] = 1;\n        }\n    }\n    static\
    \ Permutation inverse(const Permutation& a) {\n        Permutation v(a.size());\n\
    \        for (int i = 0; i < int(a.size()); ++i) v[a[i]] = i;\n        return\
    \ v;\n    }\n    Permutation product(const Permutation& a,const Permutation& b)\
    \ const {\n        Permutation v(n_);\n        for (int j = 0; j < n_; ++j) v[j]\
    \ = a[b[j]];\n        return v;\n    }\n    static bool odd(const Permutation&\
    \ p) {\n        std::vector<char> used(p.size());\n        bool parity = false;\n\
    \        for (int j = 0; j < int(p.size()); ++j) if (!used[j]) {\n           \
    \ used[j] = true;\n            for (int x = p[j]; x != j; x = p[x]) {\n      \
    \          used[x] = true;\n                parity = !parity;\n            }\n\
    \        }\n        return parity;\n    }\n    // Try a bounded number of Schreier\
    \ generators per level. Only accept\n    // a complete symmetric (or even-only\
    \ alternating) certificate. Otherwise\n    // discard the scratch chain and use\
    \ exhaustive closure as usual.\n    bool dense(const Permutation& g) {\n     \
    \   auto generators = levels_[0].generators;\n        generators.push_back(g);\n\
    \        bool even = true;\n        for (const auto& a : generators) if (odd(a))\
    \ even = false;\n        PermutationGroup trial(n_);\n        unsigned state =\
    \ 713;\n        for (int i = 0; i < n_-2; ++i) {\n            auto& level = trial.levels_[i];\n\
    \            std::vector<Permutation> next;\n            unsigned seen = 0;\n\
    \            for (int j = 0; j < int(level.orbit.size()); ++j) {\n           \
    \     int x = level.orbit[j];\n                for (const auto& h : generators)\
    \ {\n                    int y = h[x];\n                    if (level.rep[y].empty())\
    \ {\n                        level.orbit.push_back(y);\n                     \
    \   level.rep[y] = product(h,level.rep[x]);\n                        level.inverse[y]\
    \ = inverse(level.rep[y]);\n                    } else {\n                   \
    \     unsigned slot = unsigned(next.size());\n                        ++seen;\n\
    \                        if (slot >= 16) {\n                            state\
    \ = 1664525U*state+1013904223U;\n                            slot = (state >>\
    \ 8)%seen;\n                            if (slot >= 16) continue;\n          \
    \              }\n                        auto a = product(h,level.rep[x]);\n\
    \                        if (a == level.rep[y]) continue;\n                  \
    \      for (int t = i; t < n_; ++t) a[t] = level.inverse[y][a[t]];\n         \
    \               if (slot == next.size()) next.push_back(std::move(a));\n     \
    \                   else next[slot] = std::move(a);\n                    }\n \
    \               }\n            }\n            if (int(level.orbit.size()) != n_-i)\
    \ return false;\n            generators.swap(next);\n        }\n        levels_.swap(trial.levels_);\n\
    \        // Distinct products of representatives certify at least n!/2\n     \
    \   // elements. The only index-two subgroup is A_n: transpositions\n        //\
    \ are conjugate and generate S_n. An odd generator thus certifies\n        //\
    \ all of S_n, including the final transposition.\n        alternating_ = true;\n\
    \        if (!even) make_symmetric();\n        return true;\n    }\n    void make_symmetric()\
    \ {\n        auto& row = levels_[n_-2];\n        Permutation t = identity_;\n\
    \        std::swap(t[n_-2],t[n_-1]);\n        row.orbit.push_back(n_-1);\n   \
    \     row.rep[n_-1] = row.inverse[n_-1] = std::move(t);\n        alternating_\
    \ = false;\n    }\n    bool sift(int i,Permutation p) const {\n        for (;\
    \ i < n_; ++i) {\n            if (p[i] == i) continue;\n            const auto&\
    \ q = levels_[i].inverse[p[i]];\n            if (q.empty()) return false;\n  \
    \          for (int j = i; j < n_; ++j) p[j] = q[p[j]];\n        }\n        return\
    \ true;\n    }\n    // Incrementally close the i-th transversal under all generators.\n\
    \    // New orbit points need all old generators, old points only the new one.\n\
    \    bool extend(int i,const Permutation& p) {\n        if (sift(i,p)) return\
    \ false;\n        auto& level = levels_[i];\n        const int old = int(level.orbit.size());\n\
    \        level.generators.push_back(p);\n        for (int j = 0; j < int(level.orbit.size());\
    \ ++j) {\n            int x = level.orbit[j];\n            int last = int(level.generators.size())-1;\n\
    \            for (int k = j < old ? last : 0; k <= last; ++k) {\n            \
    \    auto a = product(level.generators[k],level.rep[x]);\n                int\
    \ y = a[i];\n                if (level.rep[y].empty()) {\n                   \
    \ level.orbit.push_back(y);\n                    level.inverse[y] = inverse(a);\n\
    \                    level.rep[y] = std::move(a);\n                } else {\n\
    \                    // rep[y]^{-1} * a fixes all positions through i.\n     \
    \               const auto& q = level.inverse[y];\n                    for (int\
    \ t = i; t < n_; ++t) a[t] = q[a[t]];\n                    extend(i+1,a);\n  \
    \              }\n            }\n        }\n        return true;\n    }\n\n  \
    \  // After the prefix, all possibilities are m * H_i. Thus legal images\n   \
    \ // at i are m[x] for x in the current orbit. Missing positions take the\n  \
    \  // smallest such image. Optional output records the image's rank.\n    std::optional<Permutation>\
    \ match(const Permutation& prefix,Permutation* out) const {\n        Permutation\
    \ m = identity_;\n        for (int i = 0; i < n_; ++i) {\n            const auto&\
    \ row = levels_[i];\n            int target = i < int(prefix.size()) ? prefix[i]\
    \ : n_;\n            if (target == n_)\n                for (int x : row.orbit)\
    \ target = std::min(target,m[x]);\n            int y = -1, digit = 0;\n      \
    \      for (int x : row.orbit) {\n                if (m[x] == target) y = x;\n\
    \                digit += m[x] < target;\n            }\n            if (y < 0)\
    \ return std::nullopt;\n            if (out) out->push_back(digit);\n        \
    \    m = product(m,row.rep[y]);\n        }\n        return m;\n    }\n\npublic:\n\
    \    explicit PermutationGroup(int n,const std::vector<Permutation>& generators\
    \ = {})\n        : n_(n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative degree\");\n        if (n > 256) throw std::length_error(\"degree exceeds\
    \ 256\");\n        identity_.resize(n_);\n        std::iota(identity_.begin(),identity_.end(),0);\n\
    \        levels_.resize(n_);\n        for (int i = 0; i < n_; ++i) {\n       \
    \     auto& row = levels_[i];\n            row.rep.resize(n_);\n            row.inverse.resize(n_);\n\
    \            row.rep[i] = row.inverse[i] = identity_;\n            row.orbit.push_back(i);\n\
    \        }\n        for (const auto& g : generators) insert(g);\n    }\n\n   \
    \ bool insert(const Permutation& g) {\n        validate(g);\n        if (sift(0,g))\
    \ return false;\n        if (alternating_) {\n            // One odd permutation\
    \ together with A_n generates S_n.\n            make_symmetric();\n          \
    \  return true;\n        }\n        if (n_ >= 16 && !levels_[0].generators.empty()\
    \ &&\n            levels_[0].generators.size() <= 6 && dense(g)) return true;\n\
    \        return extend(0,g);\n    }\n    bool contains(const Permutation& p) const\
    \ {\n        validate(p);\n        return sift(0,p);\n    }\n    std::vector<int>\
    \ radices() const {\n        std::vector<int> r;\n        for (const auto& row\
    \ : levels_) r.push_back(int(row.orbit.size()));\n        return r;\n    }\n \
    \   long long order_mod(long long q) const {\n        if (q <= 0) throw std::invalid_argument(\"\
    order modulus\");\n        long long ans = 1%q;\n        for (const auto& row\
    \ : levels_) ans = static_cast<long long>(\n            __int128_t(ans)*int(row.orbit.size())%q);\n\
    \        return ans;\n    }\n    std::optional<Permutation> complete(const Permutation&\
    \ prefix) const {\n        validate(prefix,true);\n        return match(prefix,nullptr);\n\
    \    }\n    std::optional<Permutation> digits(const Permutation& p) const {\n\
    \        validate(p);\n        Permutation out;\n        if (!match(p,&out)) return\
    \ std::nullopt;\n        return out;\n    }\n    Permutation at(const std::vector<int>&\
    \ digits) const {\n        if (digits.size() != identity_.size()) throw std::invalid_argument(\"\
    digit length\");\n        Permutation m = identity_;\n        std::vector<int>\
    \ by_image(n_);\n        for (int i = 0; i < n_; ++i) {\n            const auto&\
    \ row = levels_[i];\n            int d = digits[i];\n            if (d < 0 ||\
    \ d >= int(row.orbit.size())) throw std::invalid_argument(\"digit\");\n      \
    \      std::fill(by_image.begin(),by_image.end(),-1);\n            for (int x\
    \ : row.orbit) by_image[m[x]] = x;\n            for (int y : by_image) if (y >=\
    \ 0 && d-- == 0) {\n                m = product(m,row.rep[y]);\n             \
    \   break;\n            }\n        }\n        return m;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/PermutationGroup.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/math/PermutationGroup.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// Deterministic stabilizer chain for permutations on [0,n).\n// Composition\
    \ p*q acts as p[q[i]]. Digits refer to the current group,\n// in lexicographic\
    \ order of actual images, not transversal discovery order.\nclass PermutationGroup\
    \ {\npublic:\n    using Permutation = std::vector<int>;\nprivate:\n    struct\
    \ Level {\n        std::vector<Permutation> rep, inverse, generators;\n      \
    \  std::vector<int> orbit;\n    };\n    int n_;\n    bool alternating_ = false;\n\
    \    Permutation identity_;\n    std::vector<Level> levels_;\n\n    void validate(const\
    \ Permutation& p,bool prefix = false) const {\n        if (p.size() > identity_.size()\
    \ || (!prefix && p.size() != identity_.size()))\n            throw std::invalid_argument(\"\
    permutation length\");\n        std::vector<char> used(n_,0);\n        for (int\
    \ x : p) {\n            if (x < 0 || x >= n_ || used[x]) throw std::invalid_argument(\"\
    permutation image\");\n            used[x] = 1;\n        }\n    }\n    static\
    \ Permutation inverse(const Permutation& a) {\n        Permutation v(a.size());\n\
    \        for (int i = 0; i < int(a.size()); ++i) v[a[i]] = i;\n        return\
    \ v;\n    }\n    Permutation product(const Permutation& a,const Permutation& b)\
    \ const {\n        Permutation v(n_);\n        for (int j = 0; j < n_; ++j) v[j]\
    \ = a[b[j]];\n        return v;\n    }\n    static bool odd(const Permutation&\
    \ p) {\n        std::vector<char> used(p.size());\n        bool parity = false;\n\
    \        for (int j = 0; j < int(p.size()); ++j) if (!used[j]) {\n           \
    \ used[j] = true;\n            for (int x = p[j]; x != j; x = p[x]) {\n      \
    \          used[x] = true;\n                parity = !parity;\n            }\n\
    \        }\n        return parity;\n    }\n    // Try a bounded number of Schreier\
    \ generators per level. Only accept\n    // a complete symmetric (or even-only\
    \ alternating) certificate. Otherwise\n    // discard the scratch chain and use\
    \ exhaustive closure as usual.\n    bool dense(const Permutation& g) {\n     \
    \   auto generators = levels_[0].generators;\n        generators.push_back(g);\n\
    \        bool even = true;\n        for (const auto& a : generators) if (odd(a))\
    \ even = false;\n        PermutationGroup trial(n_);\n        unsigned state =\
    \ 713;\n        for (int i = 0; i < n_-2; ++i) {\n            auto& level = trial.levels_[i];\n\
    \            std::vector<Permutation> next;\n            unsigned seen = 0;\n\
    \            for (int j = 0; j < int(level.orbit.size()); ++j) {\n           \
    \     int x = level.orbit[j];\n                for (const auto& h : generators)\
    \ {\n                    int y = h[x];\n                    if (level.rep[y].empty())\
    \ {\n                        level.orbit.push_back(y);\n                     \
    \   level.rep[y] = product(h,level.rep[x]);\n                        level.inverse[y]\
    \ = inverse(level.rep[y]);\n                    } else {\n                   \
    \     unsigned slot = unsigned(next.size());\n                        ++seen;\n\
    \                        if (slot >= 16) {\n                            state\
    \ = 1664525U*state+1013904223U;\n                            slot = (state >>\
    \ 8)%seen;\n                            if (slot >= 16) continue;\n          \
    \              }\n                        auto a = product(h,level.rep[x]);\n\
    \                        if (a == level.rep[y]) continue;\n                  \
    \      for (int t = i; t < n_; ++t) a[t] = level.inverse[y][a[t]];\n         \
    \               if (slot == next.size()) next.push_back(std::move(a));\n     \
    \                   else next[slot] = std::move(a);\n                    }\n \
    \               }\n            }\n            if (int(level.orbit.size()) != n_-i)\
    \ return false;\n            generators.swap(next);\n        }\n        levels_.swap(trial.levels_);\n\
    \        // Distinct products of representatives certify at least n!/2\n     \
    \   // elements. The only index-two subgroup is A_n: transpositions\n        //\
    \ are conjugate and generate S_n. An odd generator thus certifies\n        //\
    \ all of S_n, including the final transposition.\n        alternating_ = true;\n\
    \        if (!even) make_symmetric();\n        return true;\n    }\n    void make_symmetric()\
    \ {\n        auto& row = levels_[n_-2];\n        Permutation t = identity_;\n\
    \        std::swap(t[n_-2],t[n_-1]);\n        row.orbit.push_back(n_-1);\n   \
    \     row.rep[n_-1] = row.inverse[n_-1] = std::move(t);\n        alternating_\
    \ = false;\n    }\n    bool sift(int i,Permutation p) const {\n        for (;\
    \ i < n_; ++i) {\n            if (p[i] == i) continue;\n            const auto&\
    \ q = levels_[i].inverse[p[i]];\n            if (q.empty()) return false;\n  \
    \          for (int j = i; j < n_; ++j) p[j] = q[p[j]];\n        }\n        return\
    \ true;\n    }\n    // Incrementally close the i-th transversal under all generators.\n\
    \    // New orbit points need all old generators, old points only the new one.\n\
    \    bool extend(int i,const Permutation& p) {\n        if (sift(i,p)) return\
    \ false;\n        auto& level = levels_[i];\n        const int old = int(level.orbit.size());\n\
    \        level.generators.push_back(p);\n        for (int j = 0; j < int(level.orbit.size());\
    \ ++j) {\n            int x = level.orbit[j];\n            int last = int(level.generators.size())-1;\n\
    \            for (int k = j < old ? last : 0; k <= last; ++k) {\n            \
    \    auto a = product(level.generators[k],level.rep[x]);\n                int\
    \ y = a[i];\n                if (level.rep[y].empty()) {\n                   \
    \ level.orbit.push_back(y);\n                    level.inverse[y] = inverse(a);\n\
    \                    level.rep[y] = std::move(a);\n                } else {\n\
    \                    // rep[y]^{-1} * a fixes all positions through i.\n     \
    \               const auto& q = level.inverse[y];\n                    for (int\
    \ t = i; t < n_; ++t) a[t] = q[a[t]];\n                    extend(i+1,a);\n  \
    \              }\n            }\n        }\n        return true;\n    }\n\n  \
    \  // After the prefix, all possibilities are m * H_i. Thus legal images\n   \
    \ // at i are m[x] for x in the current orbit. Missing positions take the\n  \
    \  // smallest such image. Optional output records the image's rank.\n    std::optional<Permutation>\
    \ match(const Permutation& prefix,Permutation* out) const {\n        Permutation\
    \ m = identity_;\n        for (int i = 0; i < n_; ++i) {\n            const auto&\
    \ row = levels_[i];\n            int target = i < int(prefix.size()) ? prefix[i]\
    \ : n_;\n            if (target == n_)\n                for (int x : row.orbit)\
    \ target = std::min(target,m[x]);\n            int y = -1, digit = 0;\n      \
    \      for (int x : row.orbit) {\n                if (m[x] == target) y = x;\n\
    \                digit += m[x] < target;\n            }\n            if (y < 0)\
    \ return std::nullopt;\n            if (out) out->push_back(digit);\n        \
    \    m = product(m,row.rep[y]);\n        }\n        return m;\n    }\n\npublic:\n\
    \    explicit PermutationGroup(int n,const std::vector<Permutation>& generators\
    \ = {})\n        : n_(n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative degree\");\n        if (n > 256) throw std::length_error(\"degree exceeds\
    \ 256\");\n        identity_.resize(n_);\n        std::iota(identity_.begin(),identity_.end(),0);\n\
    \        levels_.resize(n_);\n        for (int i = 0; i < n_; ++i) {\n       \
    \     auto& row = levels_[i];\n            row.rep.resize(n_);\n            row.inverse.resize(n_);\n\
    \            row.rep[i] = row.inverse[i] = identity_;\n            row.orbit.push_back(i);\n\
    \        }\n        for (const auto& g : generators) insert(g);\n    }\n\n   \
    \ bool insert(const Permutation& g) {\n        validate(g);\n        if (sift(0,g))\
    \ return false;\n        if (alternating_) {\n            // One odd permutation\
    \ together with A_n generates S_n.\n            make_symmetric();\n          \
    \  return true;\n        }\n        if (n_ >= 16 && !levels_[0].generators.empty()\
    \ &&\n            levels_[0].generators.size() <= 6 && dense(g)) return true;\n\
    \        return extend(0,g);\n    }\n    bool contains(const Permutation& p) const\
    \ {\n        validate(p);\n        return sift(0,p);\n    }\n    std::vector<int>\
    \ radices() const {\n        std::vector<int> r;\n        for (const auto& row\
    \ : levels_) r.push_back(int(row.orbit.size()));\n        return r;\n    }\n \
    \   long long order_mod(long long q) const {\n        if (q <= 0) throw std::invalid_argument(\"\
    order modulus\");\n        long long ans = 1%q;\n        for (const auto& row\
    \ : levels_) ans = static_cast<long long>(\n            __int128_t(ans)*int(row.orbit.size())%q);\n\
    \        return ans;\n    }\n    std::optional<Permutation> complete(const Permutation&\
    \ prefix) const {\n        validate(prefix,true);\n        return match(prefix,nullptr);\n\
    \    }\n    std::optional<Permutation> digits(const Permutation& p) const {\n\
    \        validate(p);\n        Permutation out;\n        if (!match(p,&out)) return\
    \ std::nullopt;\n        return out;\n    }\n    Permutation at(const std::vector<int>&\
    \ digits) const {\n        if (digits.size() != identity_.size()) throw std::invalid_argument(\"\
    digit length\");\n        Permutation m = identity_;\n        std::vector<int>\
    \ by_image(n_);\n        for (int i = 0; i < n_; ++i) {\n            const auto&\
    \ row = levels_[i];\n            int d = digits[i];\n            if (d < 0 ||\
    \ d >= int(row.orbit.size())) throw std::invalid_argument(\"digit\");\n      \
    \      std::fill(by_image.begin(),by_image.end(),-1);\n            for (int x\
    \ : row.orbit) by_image[m[x]] = x;\n            for (int y : by_image) if (y >=\
    \ 0 && d-- == 0) {\n                m = product(m,row.rep[y]);\n             \
    \   break;\n            }\n        }\n        return m;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/math/PermutationGroup.hpp
  requiredBy:
  - tests/permutation_group.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-permutation-group-order.test.cpp
documentation_of: fast/math/PermutationGroup.hpp
layout: document
title: "\u7F6E\u63DB\u7FA4\u306E\u6240\u5C5E\u5224\u5B9A\u30FB\u7FA4\u4F4D\u6570\u30FB\
  \u8F9E\u66F8\u9806\u9806\u4F4D\u3068\u9006\u5F15\u304D"
---

生成元から得られる置換群を、全要素を列挙せずに保持する。
生成元を追加でき、所属判定、群位数の剰余、指定した接頭辞の補完、
辞書順の要素の双方向索引を扱う。

## API

`#include "fast/math/PermutationGroup.hpp"`、型は `eez::fast::PermutationGroup`。
置換は長さ `n` の `std::vector<int>` で、値域も `[0,n)`。
積の規約は `(p*q)[i]=p[q[i]]`。

- `PermutationGroup(int n, const std::vector<Permutation>& generators = {})`:
  次数 `0 <= n <= 256`。生成元なしなら恒等置換だけ。
- `insert(g)`: 生成元を追加。今の群の外にあって群が大きくなる場合だけ
  `true`。既に所属するなら `false`。
- `contains(p)`: 置換が群に属するか。
- `order_mod(q)`: 群位数を正の `long long q` で割った余り。
  `radices()` は各桁の基数で、その積が正確な群位数となる。
- `complete(prefix)`: 頭から順に指定した像に一致する群の元のうち、
  辞書順最小の置換。補完できなければ `std::nullopt`。
- `digits(p)` / `at(d)`: 置換と辞書順混合基数の桁列を相互変換。
  非所属の置換に対する `digits` は `nullopt`。
  位取りは `rank = rank * radices()[i] + d[i]` を `i=0` から行い、
  置換ベクトル自体の0始まり辞書順位に等しい。
  順位を固定幅整数で返すAPIではない。群を拡大した後は以前の桁列を再利用しない。

置換長、値域外・重複した像、不正な桁列や法、負の次数は
`std::invalid_argument`、次数256超は `std::length_error`。
次数0は空置換を唯一の元とする。

```cpp
#include "fast/math/PermutationGroup.hpp"
#include <cassert>
#include <vector>

int main() {
    eez::fast::PermutationGroup g(3,{ {1,2,0} });
    assert(g.order_mod(100) == 3);
    const std::vector<int> swap{1,0,2};
    assert(!g.contains(swap) && g.insert(swap));
    assert(g.order_mod(100) == 6);
    const std::vector<int> first_with_two{2,0,1};
    assert(g.complete({2}) == first_with_two);
    assert(g.at(*g.digits(first_with_two)) == first_with_two);
}
```

## 仕組み

位置 `[0,i)` を固定する安定化部分群の鎖を使う。
各層で位置 `i` の軌道と、各像へ移す代表元・その逆元を持つ。
生成元と代表元の積を別の代表元で打ち消すと、位置 `i` まで固定する
Schreier 生成元が得られる。既存の下位鎖に属さないものだけを
再帰的に追加して閉じる。各層の代表元の積は一意で、基数の積が位数。
指定済みの像の後に残る候補は安定化部分群の剰余類となる。
そこで実際の像の昇順で桁を選ぶため、代表元を見つけた順序と無関係に
置換そのものの辞書順と一致する。
背景は Donald E. Knuth,
[Efficient representation of perm groups](https://arxiv.org/abs/math/9201304)。

次数16以上で、試行に渡す生成元が2〜7個のときのみ密な群を先に試す。
各層で最大16個の Schreier 元を決定的なサンプル手順で選ぶ。
最後の2位置に達する前にある軌道が最大でなければ試行を捨て、
すべての必要な生成元を調べる通常の閉包に戻る。
途中の軌道が全て最大なら、異なる代表元の積が少なくとも `n!/2` 個あり、
どれも実際に元の群に属する。全生成元が偶置換なら群は交代群。
奇置換を含む場合、指数2の部分群は交代群のみなので対称群になる。
実際、指数2の商で互いに共役な互換は同じ像を持ち、互換が対称群を
生成するので、その商写像は符号に一致する。
認定済みの交代群へ後から奇置換を入れる場合は、
最後の2位置の互換を鎖に足せばよい。
試行は成功時にも失敗時にも厳密性を変えない。

## 計算量と実測

各層に新しく採用された生成元は部分群を厳密に拡大する。
位数は毎回少なくとも2倍、上限は `n!` なので1層 `O(n log n)` 回。
各生成元について高々 `n` 個の軌道点との積と、
それぞれ `O(n²)` の所属判定（sift）を行う。
生成元の入力・追加を累計 `m` 回として、保守的に総時間
`O(n⁵ log n + m n²)`、領域 `O(n³ log n)`、再帰深さ `O(n)`。
`contains,complete,digits,at` は `O(n²)`、
`order_mod,radices` は `O(n)`。
次数256は入力上限であり、すべての群で短時間を保証しない。

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シード中央値。
時間は生成元2個から構築し、少数の所属・桁往復を確認したもの。

| 生成元・次数 | 本実装 | 試行なしの同じ安定化鎖 |
| --- | ---: | ---: |
| ランダム・128 | 14.9 ms | 782 ms |
| 偶置換に制限したランダム・128 | 11.7 ms | 773 ms |
| 長い巡回＋互換・128 | 188 ms | 277 ms |
| 長い巡回＋互換・256 | 3.02 s（約103 MiB） | 2.90 s |
| 正256角形の回転＋鏡映（二面体群、位数512） | 3.73 ms（約9.6 MiB） | 2.08 ms（約5.6 MiB） |
| ランダム・256 | 69.2 ms（約74 MiB） | 未計測 |
| 偶置換に制限したランダム・256 | 52.1 ms（約74 MiB） | 未計測 |

小さい対称群を明示BFSで列挙する場合と比べると、
次数5の1,000回は本実装2.58 ms対BFS 21.3 ms、
次数8の5回は0.071 ms対147 ms。
長い巡回＋互換の例では試行が高速化を保証せず、全閉包に戻ることがある。
二面体群では最初の軌道は全域だが、点安定化部分群の軌道は高々2なので、
高速試行が途中で失敗し、通常法より余分な時間と領域がかかる。

Library Checker の `permutation_group_order` の公式生成50ケースを
ローカル公式チェッカーで確認した。これは位数だけの検証。
所属・生成元追加・接頭辞・辞書順位は独立に全要素を列挙して検証した。
オンライン提出はしていない。

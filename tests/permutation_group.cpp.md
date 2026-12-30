---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/math/PermutationGroup.hpp
    title: "\u7F6E\u63DB\u7FA4\u306E\u6240\u5C5E\u5224\u5B9A\u30FB\u7FA4\u4F4D\u6570\
      \u30FB\u8F9E\u66F8\u9806\u9806\u4F4D\u3068\u9006\u5F15\u304D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ eez::fast\n#line 2 \"tests/permutation_group.cpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <random>\n#include <set>\n\nusing G = eez::fast::PermutationGroup;\n\
    using V = G::Permutation;\nstatic V identity(int n) {\n    V p(n);\n    std::iota(p.begin(),p.end(),0);\n\
    \    return p;\n}\nstatic std::set<V> explicit_group(int n,const std::vector<V>&\
    \ gens) {\n    V id = identity(n);\n    std::set<V> s{id};\n    std::vector<V>\
    \ q{id};\n    for (std::size_t i = 0; i < q.size(); ++i)\n        for (const auto&\
    \ h : gens) {\n            V y(n);\n            for (int j = 0; j < n; ++j) y[j]\
    \ = h[q[i][j]];\n            if (s.insert(y).second) q.push_back(std::move(y));\n\
    \        }\n    return s;\n}\nstatic bool prefix(const V& p,const V& list) {\n\
    \    return p.size() <= list.size() && std::equal(p.begin(),p.end(),list.begin());\n\
    }\nstatic void check(int n,const std::vector<V>& gens) {\n    G g(n);\n    std::vector<V>\
    \ prev;\n    std::set<V> known{identity(n)};\n    for (const auto& p : gens) {\n\
    \        bool belongs = known.contains(p);\n        assert(g.insert(p) == !belongs);\n\
    \        prev.push_back(p);\n        known = explicit_group(n,prev);\n       \
    \ assert(g.order_mod(LLONG_MAX) == static_cast<long long>(known.size()));\n  \
    \  }\n    auto rad = g.radices();\n    long long rank = 0;\n    for (const auto&\
    \ p : known) {\n        assert(g.contains(p));\n        auto d = g.digits(p);\n\
    \        assert(d && g.at(*d) == p);\n        long long k = 0;\n        for (int\
    \ i = 0; i < n; ++i) k = k*rad[i]+(*d)[i];\n        assert(k == rank++);\n   \
    \     V q;\n        for (int i = 0; i <= n; ++i) {\n            auto x = known.lower_bound(q);\n\
    \            assert(x != known.end() && prefix(q,*x) && g.complete(q) == *x);\n\
    \            if (i == n) break;\n            q.push_back(p[i]);\n        }\n \
    \   }\n    V p = identity(n);\n    do {\n        const bool in = known.contains(p);\n\
    \        assert(g.contains(p) == in && g.digits(p).has_value() == in);\n    }\
    \ while (n <= 6 && std::next_permutation(p.begin(),p.end()));\n}\ntemplate<class\
    \ E,class F> static void rejects(F f) {\n    try { f(); } catch (const E&) { return;\
    \ }\n    assert(false);\n}\nint main() {\n    std::mt19937 rng(145714);\n    check(0,{{}});\n\
    \    for (int t = 0; t < 120; ++t) {\n        int n = 1+int(rng()%6);\n      \
    \  std::vector<V> s;\n        for (unsigned i = 0, k = rng()%5; i < k; ++i) {\n\
    \            V p = identity(n);std::shuffle(p.begin(),p.end(),rng);s.push_back(p);\n\
    \        }\n        check(n,s);\n    }\n    V p = identity(8), q = p;\n    std::swap(p[0],p[1]);std::rotate(q.begin(),q.begin()+1,q.end());\n\
    \    check(8,{p,q});\n    const int n = 40;\n    V a = identity(n),b = a;\n  \
    \  for (auto* v : {&a,&b}) {\n        bool parity = false;\n        for (int i\
    \ = 1; i < n; ++i) {\n            int k = int(rng()%(i+1));\n            if (k\
    \ != i) { std::swap((*v)[i],(*v)[k]); parity = !parity; }\n        }\n       \
    \ if (parity) std::swap((*v)[0],(*v)[1]);\n    }\n    G even(n,{a,b});\n    long\
    \ long exp = 1,mod = 998244353;\n    for (int i = 3; i <= n; ++i) exp = exp*i%mod;\n\
    \    assert(even.order_mod(mod) == exp && even.radices()[n-2] == 1);\n    p =\
    \ identity(n);\n    std::swap(p[0],p[1]);\n    assert(!even.contains(p) && even.insert(p)\
    \ && even.contains(p));\n    assert(even.order_mod(mod) == 2*exp%mod && even.radices()[n-2]\
    \ == 2);\n    G small(3,{{0,2,1}});\n    assert(!small.complete({1}));\n    rejects<std::invalid_argument>([]{G\
    \ bad(-1);});\n    rejects<std::length_error>([]{G bad(257);});\n    rejects<std::invalid_argument>([&]{small.insert({0,0,1});});\n\
    \    rejects<std::invalid_argument>([&]{small.complete({0,0});});\n    rejects<std::invalid_argument>([&]{small.at({1,0,0});});\n\
    \    rejects<std::invalid_argument>([&]{small.order_mod(0);});\n}\n"
  code: "#include \"../fast/math/PermutationGroup.hpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <random>\n#include <set>\n\nusing G = eez::fast::PermutationGroup;\n\
    using V = G::Permutation;\nstatic V identity(int n) {\n    V p(n);\n    std::iota(p.begin(),p.end(),0);\n\
    \    return p;\n}\nstatic std::set<V> explicit_group(int n,const std::vector<V>&\
    \ gens) {\n    V id = identity(n);\n    std::set<V> s{id};\n    std::vector<V>\
    \ q{id};\n    for (std::size_t i = 0; i < q.size(); ++i)\n        for (const auto&\
    \ h : gens) {\n            V y(n);\n            for (int j = 0; j < n; ++j) y[j]\
    \ = h[q[i][j]];\n            if (s.insert(y).second) q.push_back(std::move(y));\n\
    \        }\n    return s;\n}\nstatic bool prefix(const V& p,const V& list) {\n\
    \    return p.size() <= list.size() && std::equal(p.begin(),p.end(),list.begin());\n\
    }\nstatic void check(int n,const std::vector<V>& gens) {\n    G g(n);\n    std::vector<V>\
    \ prev;\n    std::set<V> known{identity(n)};\n    for (const auto& p : gens) {\n\
    \        bool belongs = known.contains(p);\n        assert(g.insert(p) == !belongs);\n\
    \        prev.push_back(p);\n        known = explicit_group(n,prev);\n       \
    \ assert(g.order_mod(LLONG_MAX) == static_cast<long long>(known.size()));\n  \
    \  }\n    auto rad = g.radices();\n    long long rank = 0;\n    for (const auto&\
    \ p : known) {\n        assert(g.contains(p));\n        auto d = g.digits(p);\n\
    \        assert(d && g.at(*d) == p);\n        long long k = 0;\n        for (int\
    \ i = 0; i < n; ++i) k = k*rad[i]+(*d)[i];\n        assert(k == rank++);\n   \
    \     V q;\n        for (int i = 0; i <= n; ++i) {\n            auto x = known.lower_bound(q);\n\
    \            assert(x != known.end() && prefix(q,*x) && g.complete(q) == *x);\n\
    \            if (i == n) break;\n            q.push_back(p[i]);\n        }\n \
    \   }\n    V p = identity(n);\n    do {\n        const bool in = known.contains(p);\n\
    \        assert(g.contains(p) == in && g.digits(p).has_value() == in);\n    }\
    \ while (n <= 6 && std::next_permutation(p.begin(),p.end()));\n}\ntemplate<class\
    \ E,class F> static void rejects(F f) {\n    try { f(); } catch (const E&) { return;\
    \ }\n    assert(false);\n}\nint main() {\n    std::mt19937 rng(145714);\n    check(0,{{}});\n\
    \    for (int t = 0; t < 120; ++t) {\n        int n = 1+int(rng()%6);\n      \
    \  std::vector<V> s;\n        for (unsigned i = 0, k = rng()%5; i < k; ++i) {\n\
    \            V p = identity(n);std::shuffle(p.begin(),p.end(),rng);s.push_back(p);\n\
    \        }\n        check(n,s);\n    }\n    V p = identity(8), q = p;\n    std::swap(p[0],p[1]);std::rotate(q.begin(),q.begin()+1,q.end());\n\
    \    check(8,{p,q});\n    const int n = 40;\n    V a = identity(n),b = a;\n  \
    \  for (auto* v : {&a,&b}) {\n        bool parity = false;\n        for (int i\
    \ = 1; i < n; ++i) {\n            int k = int(rng()%(i+1));\n            if (k\
    \ != i) { std::swap((*v)[i],(*v)[k]); parity = !parity; }\n        }\n       \
    \ if (parity) std::swap((*v)[0],(*v)[1]);\n    }\n    G even(n,{a,b});\n    long\
    \ long exp = 1,mod = 998244353;\n    for (int i = 3; i <= n; ++i) exp = exp*i%mod;\n\
    \    assert(even.order_mod(mod) == exp && even.radices()[n-2] == 1);\n    p =\
    \ identity(n);\n    std::swap(p[0],p[1]);\n    assert(!even.contains(p) && even.insert(p)\
    \ && even.contains(p));\n    assert(even.order_mod(mod) == 2*exp%mod && even.radices()[n-2]\
    \ == 2);\n    G small(3,{{0,2,1}});\n    assert(!small.complete({1}));\n    rejects<std::invalid_argument>([]{G\
    \ bad(-1);});\n    rejects<std::length_error>([]{G bad(257);});\n    rejects<std::invalid_argument>([&]{small.insert({0,0,1});});\n\
    \    rejects<std::invalid_argument>([&]{small.complete({0,0});});\n    rejects<std::invalid_argument>([&]{small.at({1,0,0});});\n\
    \    rejects<std::invalid_argument>([&]{small.order_mod(0);});\n}\n"
  dependsOn:
  - fast/math/PermutationGroup.hpp
  isVerificationFile: false
  path: tests/permutation_group.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/permutation_group.cpp
layout: document
redirect_from:
- /library/tests/permutation_group.cpp
- /library/tests/permutation_group.cpp.html
title: tests/permutation_group.cpp
---

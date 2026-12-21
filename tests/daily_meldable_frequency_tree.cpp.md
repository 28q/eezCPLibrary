---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/MeldableFrequencyTree.hpp
    title: "\u30DE\u30FC\u30B8\u3068\u5206\u5272\u304C\u3067\u304D\u308B\u758E\u306A\
      \u591A\u91CD\u96C6\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/MeldableFrequencyTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableFrequencyTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\n// Sparse segment tree. All bags involved in a meld\
    \ must have the same domain.\nclass MeldableFrequencyTree {\npublic:\n    using\
    \ Count = std::uint64_t;\n    using Key = std::uint64_t;\n    struct Mode { Key\
    \ key; Count count; };\n\nprivate:\n    struct Node {\n        std::unique_ptr<Node>\
    \ left, right;\n        Count mass = 0, peak = 0;\n    };\n    using Ptr = std::unique_ptr<Node>;\n\
    \    Key max_key_;\n    Ptr root_;\n    static constexpr Count cap = std::numeric_limits<Count>::max();\n\
    \n    static Count mass(const Ptr& p) { return p ? p->mass : 0; }\n    static\
    \ Count peak(const Ptr& p) { return p ? p->peak : 0; }\n    static void pull(Ptr&\
    \ p) {\n        p->mass = mass(p->left) + mass(p->right);\n        p->peak = std::max(peak(p->left),peak(p->right));\n\
    \        if (!p->mass) p.reset();\n    }\n    static void assign(Ptr& p, Key l,\
    \ Key r, Key k, Count v) {\n        if (!p) {\n            if (!v) return;\n \
    \           auto next = std::make_unique<Node>();\n            if (l == r) next->mass\
    \ = next->peak = v;\n            else {\n                const auto m = std::midpoint(l,r);\n\
    \                if (k <= m) assign(next->left,l,m,k,v);\n                else\
    \ assign(next->right,m+1,r,k,v);\n                pull(next);\n            }\n\
    \            p = std::move(next);\n        } else if (l == r) {\n            if\
    \ (v) p->mass = p->peak = v;\n            else p.reset();\n        } else {\n\
    \            const auto m = std::midpoint(l,r);\n            if (k <= m) assign(p->left,l,m,k,v);\n\
    \            else assign(p->right,m+1,r,k,v);\n            pull(p);\n        }\n\
    \    }\n    static void meld(Ptr& a, Ptr& b) {\n        if (!a) { a = std::move(b);\
    \ return; }\n        if (!b) return;\n        if (!a->left && !a->right) {\n \
    \           a->mass += b->mass;\n            a->peak = a->mass;\n        } else\
    \ {\n            meld(a->left,b->left);\n            meld(a->right,b->right);\n\
    \            pull(a);\n        }\n        b.reset();\n    }\n    static Ptr split(Ptr&\
    \ p, Count first) {\n        if (!first) return std::move(p);\n        if (first\
    \ == mass(p)) return {};\n        auto upper = std::make_unique<Node>();\n   \
    \     if (!p->left && !p->right) {\n            upper->mass = upper->peak = p->mass-first;\n\
    \            p->mass = p->peak = first;\n        } else {\n            const auto\
    \ left = mass(p->left);\n            if (first < left) {\n                upper->left\
    \ = split(p->left,first);\n                upper->right = std::move(p->right);\n\
    \            } else upper->right = split(p->right,first-left);\n            pull(p);\n\
    \            pull(upper);\n        }\n        return upper;\n    }\n\npublic:\n\
    \    explicit MeldableFrequencyTree(Key max_key = std::numeric_limits<Key>::max())\n\
    \        : max_key_(max_key) {}\n    Key max_key() const { return max_key_; }\n\
    \    Count size() const { return mass(root_); }\n\n    Count count(Key x) const\
    \ { return x > max_key_ ? 0 : count_leq(x)-count_lt(x); }\n    Count count_leq(Key\
    \ x) const {\n        Key l = 0, r = max_key_;\n        Count ans = 0;\n     \
    \   const auto* p = root_.get();\n        while (p) {\n            if (x >= r)\
    \ return ans+p->mass;\n            const auto m = std::midpoint(l,r);\n      \
    \      if (x <= m) { p = p->left.get(); r = m; }\n            else { ans += mass(p->left);\
    \ p = p->right.get(); l = m+1; }\n        }\n        return ans;\n    }\n    Count\
    \ count_lt(Key x) const { return x ? count_leq(x-1) : 0; }\n    Count count_range(Key\
    \ l, Key r) const { return l <= r ? count_leq(r)-count_lt(l) : 0; }\n\n    std::optional<Key>\
    \ kth(Count k) const {\n        if (k >= size()) return std::nullopt;\n      \
    \  Key l = 0, r = max_key_;\n        const auto* p = root_.get();\n        while\
    \ (l < r) {\n            const auto m = std::midpoint(l,r), left = mass(p->left);\n\
    \            if (k < left) { p = p->left.get(); r = m; }\n            else { k\
    \ -= left; p = p->right.get(); l = m+1; }\n        }\n        return l;\n    }\n\
    \    std::optional<Mode> mode() const {\n        if (!root_) return std::nullopt;\n\
    \        Key l = 0, r = max_key_;\n        const auto* p = root_.get();\n    \
    \    while (l < r) {\n            const auto m = std::midpoint(l,r);\n       \
    \     if (peak(p->left) >= peak(p->right)) { p = p->left.get(); r = m; }\n   \
    \         else { p = p->right.get(); l = m+1; }\n        }\n        return Mode{l,p->mass};\n\
    \    }\n    bool set(Key x, Count v) {\n        if (x > max_key_) throw std::out_of_range(\"\
    frequency tree key\");\n        if (v > cap-(size()-count(x))) return false;\n\
    \        assign(root_,0,max_key_,x,v);\n        return true;\n    }\n\n    bool\
    \ merge(MeldableFrequencyTree& other) {\n        if (this == &other || max_key_\
    \ != other.max_key_) return false;\n        if (other.size() > cap-size()) return\
    \ false;\n        meld(root_,other.root_);\n        return true;\n    }\n    MeldableFrequencyTree\
    \ split_off(Count first) {\n        if (first > size()) throw std::out_of_range(\"\
    frequency tree rank\");\n        MeldableFrequencyTree result(max_key_);\n   \
    \     result.root_ = split(root_,first);\n        return result;\n    }\n    MeldableFrequencyTree\
    \ split_at(Key x) { return split_off(count_lt(x)); }\n};\n\n}  // namespace eez::daily\n\
    #line 2 \"tests/daily_meldable_frequency_tree.cpp\"\n\n#line 4 \"tests/daily_meldable_frequency_tree.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 8 \"tests/daily_meldable_frequency_tree.cpp\"\
    \n#include <map>\n#include <random>\n#include <vector>\n\nusing Tree = eez::daily::MeldableFrequencyTree;\n\
    using Key = Tree::Key;\nusing Count = Tree::Count;\nusing Map = std::map<Key,Count>;\n\
    constexpr auto hi = std::numeric_limits<Key>::max();\n\nstatic std::vector<Key>\
    \ check(const Tree& t, const Map& a, const std::vector<Key>& universe) {\n   \
    \ std::vector<Key> expanded;\n    Key mode = 0;\n    Count peak = 0;\n    for\
    \ (auto [x,f] : a) {\n        expanded.insert(expanded.end(),f,x);\n        if\
    \ (f > peak) { peak = f; mode = x; }\n    }\n    assert(t.size() == expanded.size());\n\
    \    assert(t.mode().has_value() == (peak > 0));\n    if (peak) assert(t.mode()->key\
    \ == mode && t.mode()->count == peak);\n    for (std::size_t i = 0; i < expanded.size();\
    \ ++i) assert(t.kth(i) == expanded[i]);\n    assert(!t.kth(expanded.size()) &&\
    \ !t.kth(hi));\n    for (const auto k : universe) {\n        const auto lower\
    \ = std::lower_bound(expanded.begin(),expanded.end(),k);\n        const auto upper\
    \ = std::upper_bound(expanded.begin(),expanded.end(),k);\n        assert(t.count(k)\
    \ == Count(upper-lower));\n        assert(t.count_lt(k) == Count(lower-expanded.begin()));\n\
    \        assert(t.count_leq(k) == Count(upper-expanded.begin()));\n        assert(t.count_range(k,hi)\
    \ == Count(expanded.end()-lower));\n    }\n    return expanded;\n}\nstatic void\
    \ random_test(const std::vector<Key>& keys, Key bound) {\n    std::mt19937_64\
    \ rng(4307831);\n    auto key = [&] { return keys[rng()%keys.size()]; };\n   \
    \ auto bag = [&] { return std::size_t(rng()%6); };\n    std::array<Tree,6> trees{Tree(bound),Tree(bound),Tree(bound),Tree(bound),Tree(bound),Tree(bound)};\n\
    \    std::array<Map,6> naive;\n    for (int step = 0; step < 15000; ++step) {\n\
    \        const auto a = bag(), b = (a+1+rng()%5)%6;\n        auto& t = trees[a];\n\
    \        auto& m = naive[a];\n        switch (rng()%4) {\n        case 0: {\n\
    \            const auto k = key(), count = rng()%8;\n            assert(t.set(k,count));\n\
    \            if (count) m[k] = count;\n            else m.erase(k);\n        \
    \    break;\n        }\n        case 1:\n            assert(t.merge(trees[b])\
    \ && trees[b].size() == 0);\n            for (auto [k,f] : naive[b]) m[k] += f;\n\
    \            naive[b].clear();\n            break;\n        case 2: {\n      \
    \      const auto expanded = check(t,m,keys);\n            const auto cut = rng()%(expanded.size()+1);\n\
    \            trees[b] = t.split_off(cut);\n            m.clear();\n          \
    \  naive[b].clear();\n            for (std::size_t i = 0; i < expanded.size();\
    \ ++i)\n                ++(i<cut ? m : naive[b])[expanded[i]];\n            break;\n\
    \        }\n        default: {\n            const auto x = key();\n          \
    \  trees[b] = t.split_at(x);\n            naive[b].clear();\n            for (auto\
    \ it = m.lower_bound(x); it != m.end();) {\n                naive[b].insert(*it);\n\
    \                it = m.erase(it);\n            }\n            break;\n      \
    \  }\n        }\n        check(t,m,keys);\n        check(trees[b],naive[b],keys);\n\
    \    }\n}\nint main() {\n    const std::vector<Key> keys{0,1,2,3,11,21,100,1000,Key(1)<<63,(Key(1)<<63)+1,hi-1,hi};\n\
    \    random_test(keys,hi);\n    random_test({0,1,2,3,5,10,12,16,31,33},33);\n\
    \    random_test({0},0);\n    Tree t;\n    assert(t.set(hi,hi));\n    assert(t.kth(hi-1)\
    \ == hi && t.count_range(hi,hi) == hi);\n    assert(!t.set(0,1) && t.size() ==\
    \ hi);\n    auto upper = t.split_off(3);\n    assert(t.size() == 3 && upper.size()\
    \ == hi-3 && t.count(hi) == 3);\n    assert(t.merge(upper) && t.size() == hi &&\
    \ upper.size() == 0);\n    assert(upper.set(0,1) && !t.merge(upper) && t.size()\
    \ == hi && upper.size() == 1);\n    assert(!t.merge(t));\n    Tree small(7);\n\
    \    assert(!t.merge(small));\n    bool bad = false;\n    try { small.set(8,1);\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad && small.size()\
    \ == 0);\n    bad = false;\n    try { (void)small.split_off(1); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad && small.count_leq(hi) ==\
    \ 0);\n    Tree a(199999), b(199999);\n    for (Key k = 0; k < 200000; ++k) assert((k%2\
    \ ? a : b).set(k,1));\n    assert(a.merge(b) && a.size() == 200000 && b.size()\
    \ == 0);\n    b = a.split_at(55555);\n    assert(a.size() == 55555 && b.size()\
    \ == 144445);\n    assert(a.kth(55554) == 55554 && b.kth(0) == 55555);\n}\n"
  code: "#include \"../daily/data-structure/MeldableFrequencyTree.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <random>\n#include <vector>\n\nusing Tree\
    \ = eez::daily::MeldableFrequencyTree;\nusing Key = Tree::Key;\nusing Count =\
    \ Tree::Count;\nusing Map = std::map<Key,Count>;\nconstexpr auto hi = std::numeric_limits<Key>::max();\n\
    \nstatic std::vector<Key> check(const Tree& t, const Map& a, const std::vector<Key>&\
    \ universe) {\n    std::vector<Key> expanded;\n    Key mode = 0;\n    Count peak\
    \ = 0;\n    for (auto [x,f] : a) {\n        expanded.insert(expanded.end(),f,x);\n\
    \        if (f > peak) { peak = f; mode = x; }\n    }\n    assert(t.size() ==\
    \ expanded.size());\n    assert(t.mode().has_value() == (peak > 0));\n    if (peak)\
    \ assert(t.mode()->key == mode && t.mode()->count == peak);\n    for (std::size_t\
    \ i = 0; i < expanded.size(); ++i) assert(t.kth(i) == expanded[i]);\n    assert(!t.kth(expanded.size())\
    \ && !t.kth(hi));\n    for (const auto k : universe) {\n        const auto lower\
    \ = std::lower_bound(expanded.begin(),expanded.end(),k);\n        const auto upper\
    \ = std::upper_bound(expanded.begin(),expanded.end(),k);\n        assert(t.count(k)\
    \ == Count(upper-lower));\n        assert(t.count_lt(k) == Count(lower-expanded.begin()));\n\
    \        assert(t.count_leq(k) == Count(upper-expanded.begin()));\n        assert(t.count_range(k,hi)\
    \ == Count(expanded.end()-lower));\n    }\n    return expanded;\n}\nstatic void\
    \ random_test(const std::vector<Key>& keys, Key bound) {\n    std::mt19937_64\
    \ rng(4307831);\n    auto key = [&] { return keys[rng()%keys.size()]; };\n   \
    \ auto bag = [&] { return std::size_t(rng()%6); };\n    std::array<Tree,6> trees{Tree(bound),Tree(bound),Tree(bound),Tree(bound),Tree(bound),Tree(bound)};\n\
    \    std::array<Map,6> naive;\n    for (int step = 0; step < 15000; ++step) {\n\
    \        const auto a = bag(), b = (a+1+rng()%5)%6;\n        auto& t = trees[a];\n\
    \        auto& m = naive[a];\n        switch (rng()%4) {\n        case 0: {\n\
    \            const auto k = key(), count = rng()%8;\n            assert(t.set(k,count));\n\
    \            if (count) m[k] = count;\n            else m.erase(k);\n        \
    \    break;\n        }\n        case 1:\n            assert(t.merge(trees[b])\
    \ && trees[b].size() == 0);\n            for (auto [k,f] : naive[b]) m[k] += f;\n\
    \            naive[b].clear();\n            break;\n        case 2: {\n      \
    \      const auto expanded = check(t,m,keys);\n            const auto cut = rng()%(expanded.size()+1);\n\
    \            trees[b] = t.split_off(cut);\n            m.clear();\n          \
    \  naive[b].clear();\n            for (std::size_t i = 0; i < expanded.size();\
    \ ++i)\n                ++(i<cut ? m : naive[b])[expanded[i]];\n            break;\n\
    \        }\n        default: {\n            const auto x = key();\n          \
    \  trees[b] = t.split_at(x);\n            naive[b].clear();\n            for (auto\
    \ it = m.lower_bound(x); it != m.end();) {\n                naive[b].insert(*it);\n\
    \                it = m.erase(it);\n            }\n            break;\n      \
    \  }\n        }\n        check(t,m,keys);\n        check(trees[b],naive[b],keys);\n\
    \    }\n}\nint main() {\n    const std::vector<Key> keys{0,1,2,3,11,21,100,1000,Key(1)<<63,(Key(1)<<63)+1,hi-1,hi};\n\
    \    random_test(keys,hi);\n    random_test({0,1,2,3,5,10,12,16,31,33},33);\n\
    \    random_test({0},0);\n    Tree t;\n    assert(t.set(hi,hi));\n    assert(t.kth(hi-1)\
    \ == hi && t.count_range(hi,hi) == hi);\n    assert(!t.set(0,1) && t.size() ==\
    \ hi);\n    auto upper = t.split_off(3);\n    assert(t.size() == 3 && upper.size()\
    \ == hi-3 && t.count(hi) == 3);\n    assert(t.merge(upper) && t.size() == hi &&\
    \ upper.size() == 0);\n    assert(upper.set(0,1) && !t.merge(upper) && t.size()\
    \ == hi && upper.size() == 1);\n    assert(!t.merge(t));\n    Tree small(7);\n\
    \    assert(!t.merge(small));\n    bool bad = false;\n    try { small.set(8,1);\
    \ } catch (const std::out_of_range&) { bad = true; }\n    assert(bad && small.size()\
    \ == 0);\n    bad = false;\n    try { (void)small.split_off(1); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad && small.count_leq(hi) ==\
    \ 0);\n    Tree a(199999), b(199999);\n    for (Key k = 0; k < 200000; ++k) assert((k%2\
    \ ? a : b).set(k,1));\n    assert(a.merge(b) && a.size() == 200000 && b.size()\
    \ == 0);\n    b = a.split_at(55555);\n    assert(a.size() == 55555 && b.size()\
    \ == 144445);\n    assert(a.kth(55554) == 55554 && b.kth(0) == 55555);\n}\n"
  dependsOn:
  - daily/data-structure/MeldableFrequencyTree.hpp
  isVerificationFile: false
  path: tests/daily_meldable_frequency_tree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_meldable_frequency_tree.cpp
layout: document
redirect_from:
- /library/tests/daily_meldable_frequency_tree.cpp
- /library/tests/daily_meldable_frequency_tree.cpp.html
title: tests/daily_meldable_frequency_tree.cpp
---

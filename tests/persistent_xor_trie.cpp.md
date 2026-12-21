---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentXorTrie.hpp
    title: "\u5168\u8981\u7D20 XOR \u3068\u9806\u4F4D\u691C\u7D22\u304C\u3067\u304D\
      \u308B\u5B8C\u5168\u6C38\u7D9A\u30C8\u30E9\u30A4"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/PersistentXorTrie.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentXorTrie.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<unsigned\
    \ Width = 64>\nclass PersistentXorTrie {\n    static_assert(1 <= Width && Width\
    \ <= 64);\npublic:\n    using Key = std::uint64_t;\n    using Count = std::uint32_t;\n\
    \n    class Version {\n        friend class PersistentXorTrie;\n        const\
    \ PersistentXorTrie* owner_;\n        Count root_;\n        Key mask_;\n     \
    \   Version(const PersistentXorTrie* owner, Count root, Key mask)\n          \
    \  : owner_(owner), root_(root), mask_(mask) {}\n    };\n\nprivate:\n    struct\
    \ Node { Count child[2]{}, count = 0; };\n    std::vector<Node> nodes_{1};\n \
    \   static constexpr Count max_count = std::numeric_limits<Count>::max();\n  \
    \  static constexpr Key mask_limit = std::numeric_limits<Key>::max() >> (64 -\
    \ Width);\n\n    static void check_key(Key key) {\n        if (key > mask_limit)\
    \ throw std::out_of_range(\"xor trie key outside width\");\n    }\n    void check_version(Version\
    \ v) const {\n        if (v.owner_ != this) throw std::invalid_argument(\"xor\
    \ trie version belongs to another instance\");\n    }\n    static unsigned bit(Key\
    \ key, int i) { return (key >> i) & 1; }\n\n    // Index 0 is immutable; retain\
    \ no references across recursive arena growth.\n    Count replace(Count v, Key\
    \ key, int i, Count amount, bool erase) {\n        Node node = nodes_[v];\n  \
    \      node.count = erase ? node.count - amount : node.count + amount;\n     \
    \   if (!node.count) return 0;\n        if (i >= 0) {\n            const unsigned\
    \ b = bit(key, i);\n            node.child[b] = replace(node.child[b], key, i\
    \ - 1, amount, erase);\n        }\n        if (nodes_.size() > max_count) throw\
    \ std::length_error(\"too many xor trie arena nodes\");\n        nodes_.push_back(node);\n\
    \        return static_cast<Count>(nodes_.size() - 1);\n    }\n\n    Version update(Version\
    \ v, Key key, Count amount, bool erase) {\n        check_version(v);\n       \
    \ check_key(key);\n        if (!amount) return v;\n        if (erase ? amount\
    \ > count(v, key) : amount > max_count - nodes_[v.root_].count) {\n          \
    \  if (erase) throw std::invalid_argument(\"xor trie erase exceeds key multiplicity\"\
    );\n            throw std::overflow_error(\"xor trie multiplicity limit exceeded\"\
    );\n        }\n        if (erase && amount == nodes_[v.root_].count) return empty();\n\
    \        const auto saved = nodes_.size();\n        try {\n            v.root_\
    \ = replace(v.root_, key ^ v.mask_, static_cast<int>(Width) - 1, amount, erase);\n\
    \        } catch (...) {\n            nodes_.resize(saved);\n            throw;\n\
    \        }\n        return v;\n    }\n\npublic:\n    // reserve_nodes excludes\
    \ the sentinel and is only a capacity hint.\n    explicit PersistentXorTrie(std::size_t\
    \ reserve_nodes = 0) {\n        if (reserve_nodes >= nodes_.max_size() || reserve_nodes\
    \ > max_count)\n            throw std::length_error(\"too many xor trie arena\
    \ nodes\");\n        nodes_.reserve(reserve_nodes + 1);\n    }\n    PersistentXorTrie(const\
    \ PersistentXorTrie&) = delete;\n    PersistentXorTrie& operator=(const PersistentXorTrie&)\
    \ = delete;\n\n    Version empty() const { return Version(this, 0, 0); }\n   \
    \ std::size_t storage_nodes() const { return nodes_.size() - 1; }\n    Count size(Version\
    \ v) const { check_version(v); return nodes_[v.root_].count; }\n\n    Version\
    \ insert(Version v, Key key, Count amount = 1) {\n        return update(v, key,\
    \ amount, false);\n    }\n    Version erase(Version v, Key key, Count amount =\
    \ 1) {\n        return update(v, key, amount, true);\n    }\n    Version xor_all(Version\
    \ v, Key mask) const {\n        check_version(v);\n        check_key(mask);\n\
    \        v.mask_ ^= mask;\n        return v;\n    }\n\n    Count count(Version\
    \ v, Key key) const {\n        check_version(v);\n        check_key(key);\n  \
    \      key ^= v.mask_;\n        Count t = v.root_;\n        for (int i = static_cast<int>(Width)\
    \ - 1; i >= 0 && t; --i)\n            t = nodes_[t].child[bit(key, i)];\n    \
    \    return nodes_[t].count;\n    }\n\n    std::optional<Key> kth(Version v, Count\
    \ k, Key xor_order = 0) const {\n        check_version(v);\n        check_key(xor_order);\n\
    \        Count t = v.root_;\n        if (k >= nodes_[t].count) return std::nullopt;\n\
    \        Key logical = 0;\n        // A score bit is zero when the raw key agrees\
    \ with raw_order.\n        const Key raw_order = xor_order ^ v.mask_;\n      \
    \  for (int i = static_cast<int>(Width) - 1; i >= 0; --i) {\n            unsigned\
    \ b = bit(raw_order, i);\n            const Count same = nodes_[nodes_[t].child[b]].count;\n\
    \            if (k >= same) { k -= same; b ^= 1; }\n            t = nodes_[t].child[b];\n\
    \            logical |= Key(b ^ bit(v.mask_, i)) << i;\n        }\n        return\
    \ logical;\n    }\n\n    Count count_below(Version v, Key bound, Key xor_order\
    \ = 0) const {\n        check_version(v);\n        check_key(xor_order);\n   \
    \     Count t = v.root_, result = 0;\n        if (bound > mask_limit) return nodes_[t].count;\n\
    \        // A score bit is zero when the raw key agrees with raw_order.\n    \
    \    const Key raw_order = xor_order ^ v.mask_;\n        for (int i = static_cast<int>(Width)\
    \ - 1; i >= 0 && t; --i) {\n            const unsigned b = bit(raw_order, i),\
    \ h = bit(bound, i);\n            if (h) result += nodes_[nodes_[t].child[b]].count;\n\
    \            t = nodes_[t].child[b ^ h];\n        }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/persistent_xor_trie.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 6 \"tests/persistent_xor_trie.cpp\"\
    \n#include <random>\n#line 9 \"tests/persistent_xor_trie.cpp\"\n\nusing eez::daily::PersistentXorTrie;\n\
    \nint main() {\n    std::mt19937_64 rng(3087);\n    for (int batch = 0; batch\
    \ < 700; ++batch) {\n        using Trie = PersistentXorTrie<6>;\n        Trie\
    \ trie;\n        std::vector<Trie::Version> versions{trie.empty()};\n        std::vector<std::vector<std::uint64_t>>\
    \ sets(1);\n        for (int t = 0; t < 300; ++t) {\n            const auto at\
    \ = t % 2 ? versions.size() - 1 : rng() % versions.size();\n            auto v\
    \ = versions[at];\n            auto s = sets[at];\n            const auto old\
    \ = trie.storage_nodes();\n            auto x = rng() % 64;\n            if (rng()\
    \ % 3 == 0) {\n                v = trie.xor_all(v, x);\n                for (auto&\
    \ y : s) y ^= x;\n                assert(old == trie.storage_nodes());\n     \
    \       } else if (!s.empty() && rng() % 3 == 0) {\n                x = s[rng()\
    \ % s.size()];\n                const auto amount = 1 + rng() % std::count(s.begin(),\
    \ s.end(), x);\n                v = trie.erase(v, x, amount);\n              \
    \  for (std::uint64_t i = 0; i < amount; ++i)\n                    s.erase(std::find(s.begin(),\
    \ s.end(), x));\n            } else {\n                const auto amount = rng()\
    \ % 5;\n                v = trie.insert(v, x, amount);\n                s.insert(s.end(),\
    \ amount, x);\n            }\n            assert(trie.storage_nodes() - old <=\
    \ 7);\n            versions.push_back(v);\n            sets.push_back(s);\n  \
    \          for (auto id : {versions.size() - 1, rng() % versions.size()}) {\n\
    \                auto a = sets[id];\n                const auto mask = rng() %\
    \ 64, bound = rng() % 81;\n                auto w = versions[id];\n          \
    \      assert(trie.size(w) == a.size());\n                assert(trie.count(w,\
    \ x) == std::count(a.begin(), a.end(), x));\n                const auto less =\
    \ std::count_if(a.begin(), a.end(), [=](auto y) {\n                    return\
    \ (y ^ mask) < bound;\n                });\n                assert(trie.count_below(w,\
    \ bound, mask) == less);\n                std::sort(a.begin(), a.end(), [=](auto\
    \ l, auto r) { return (l ^ mask) < (r ^ mask); });\n                const auto\
    \ rank = a.empty() ? 0 : rng() % a.size();\n                if (!a.empty()) assert(trie.kth(w,\
    \ rank, mask) == a[rank]);\n                assert(!trie.kth(w, a.size(), mask));\n\
    \            }\n        }\n    }\n    {\n        using Trie = PersistentXorTrie<>;\n\
    \        Trie trie, foreign;\n        constexpr auto M = std::numeric_limits<Trie::Key>::max();\n\
    \        constexpr auto N = std::numeric_limits<Trie::Count>::max();\n       \
    \ auto a = trie.insert(trie.empty(), M, N);\n        auto b = trie.xor_all(a,\
    \ M);\n        assert(trie.kth(a, N - 1) == M && trie.kth(b, N - 1) == 0);\n \
    \       assert(trie.count_below(a, M) == 0 && trie.count_below(a, M, M) == N);\n\
    \        assert(trie.count(b, 0) == N && trie.count(a, 0) == 0);\n        auto\
    \ c = trie.erase(b, 0, N - 1);\n        assert(trie.size(c) == 1 && trie.kth(c,\
    \ 0) == 0);\n        const auto old = trie.storage_nodes();\n        auto d =\
    \ trie.erase(c, 0);\n        assert(!trie.kth(d, 0) && old == trie.storage_nodes());\n\
    \        bool threw = false;\n        try { (void)trie.insert(a, 1); } catch (const\
    \ std::overflow_error&) { threw = true; }\n        assert(threw && old == trie.storage_nodes());\n\
    \        threw = false;\n        try { (void)trie.erase(a, 0); } catch (const\
    \ std::invalid_argument&) { threw = true; }\n        assert(threw && old == trie.storage_nodes());\n\
    \        threw = false;\n        try { (void)foreign.size(a); } catch (const std::invalid_argument&)\
    \ { threw = true; }\n        assert(threw);\n    }\n    {\n        PersistentXorTrie<1>\
    \ trie;\n        auto v = trie.insert(trie.empty(), 1);\n        assert(trie.count_below(v,\
    \ 2) == 1 && trie.kth(v, 0, 1) == 1);\n        bool threw = false;\n        try\
    \ { (void)trie.xor_all(v, 2); } catch (const std::out_of_range&) { threw = true;\
    \ }\n        assert(threw);\n    }\n    {\n        using Trie = PersistentXorTrie<30>;\n\
    \        Trie trie(100000 * 31);\n        auto v = trie.empty();\n        std::vector<Trie::Version>\
    \ history{v};\n        for (std::uint64_t i = 0; i < 100000; ++i) {\n        \
    \    v = trie.insert(v, i);\n            history.push_back(v);\n        }\n  \
    \      assert(trie.storage_nodes() == 100000 * 31);\n        for (std::size_t\
    \ i = 1; i <= 100000; i += 113) {\n            auto w = trie.xor_all(history[i],\
    \ (1U << 30) - 1);\n            assert(trie.size(w) == i && trie.kth(history[i],\
    \ i - 1) == i - 1);\n            assert(trie.kth(w, i - 1) == (1U << 30) - 1);\n\
    \        }\n    }\n}\n"
  code: "#include \"../daily/data-structure/PersistentXorTrie.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include <vector>\n\nusing eez::daily::PersistentXorTrie;\n\
    \nint main() {\n    std::mt19937_64 rng(3087);\n    for (int batch = 0; batch\
    \ < 700; ++batch) {\n        using Trie = PersistentXorTrie<6>;\n        Trie\
    \ trie;\n        std::vector<Trie::Version> versions{trie.empty()};\n        std::vector<std::vector<std::uint64_t>>\
    \ sets(1);\n        for (int t = 0; t < 300; ++t) {\n            const auto at\
    \ = t % 2 ? versions.size() - 1 : rng() % versions.size();\n            auto v\
    \ = versions[at];\n            auto s = sets[at];\n            const auto old\
    \ = trie.storage_nodes();\n            auto x = rng() % 64;\n            if (rng()\
    \ % 3 == 0) {\n                v = trie.xor_all(v, x);\n                for (auto&\
    \ y : s) y ^= x;\n                assert(old == trie.storage_nodes());\n     \
    \       } else if (!s.empty() && rng() % 3 == 0) {\n                x = s[rng()\
    \ % s.size()];\n                const auto amount = 1 + rng() % std::count(s.begin(),\
    \ s.end(), x);\n                v = trie.erase(v, x, amount);\n              \
    \  for (std::uint64_t i = 0; i < amount; ++i)\n                    s.erase(std::find(s.begin(),\
    \ s.end(), x));\n            } else {\n                const auto amount = rng()\
    \ % 5;\n                v = trie.insert(v, x, amount);\n                s.insert(s.end(),\
    \ amount, x);\n            }\n            assert(trie.storage_nodes() - old <=\
    \ 7);\n            versions.push_back(v);\n            sets.push_back(s);\n  \
    \          for (auto id : {versions.size() - 1, rng() % versions.size()}) {\n\
    \                auto a = sets[id];\n                const auto mask = rng() %\
    \ 64, bound = rng() % 81;\n                auto w = versions[id];\n          \
    \      assert(trie.size(w) == a.size());\n                assert(trie.count(w,\
    \ x) == std::count(a.begin(), a.end(), x));\n                const auto less =\
    \ std::count_if(a.begin(), a.end(), [=](auto y) {\n                    return\
    \ (y ^ mask) < bound;\n                });\n                assert(trie.count_below(w,\
    \ bound, mask) == less);\n                std::sort(a.begin(), a.end(), [=](auto\
    \ l, auto r) { return (l ^ mask) < (r ^ mask); });\n                const auto\
    \ rank = a.empty() ? 0 : rng() % a.size();\n                if (!a.empty()) assert(trie.kth(w,\
    \ rank, mask) == a[rank]);\n                assert(!trie.kth(w, a.size(), mask));\n\
    \            }\n        }\n    }\n    {\n        using Trie = PersistentXorTrie<>;\n\
    \        Trie trie, foreign;\n        constexpr auto M = std::numeric_limits<Trie::Key>::max();\n\
    \        constexpr auto N = std::numeric_limits<Trie::Count>::max();\n       \
    \ auto a = trie.insert(trie.empty(), M, N);\n        auto b = trie.xor_all(a,\
    \ M);\n        assert(trie.kth(a, N - 1) == M && trie.kth(b, N - 1) == 0);\n \
    \       assert(trie.count_below(a, M) == 0 && trie.count_below(a, M, M) == N);\n\
    \        assert(trie.count(b, 0) == N && trie.count(a, 0) == 0);\n        auto\
    \ c = trie.erase(b, 0, N - 1);\n        assert(trie.size(c) == 1 && trie.kth(c,\
    \ 0) == 0);\n        const auto old = trie.storage_nodes();\n        auto d =\
    \ trie.erase(c, 0);\n        assert(!trie.kth(d, 0) && old == trie.storage_nodes());\n\
    \        bool threw = false;\n        try { (void)trie.insert(a, 1); } catch (const\
    \ std::overflow_error&) { threw = true; }\n        assert(threw && old == trie.storage_nodes());\n\
    \        threw = false;\n        try { (void)trie.erase(a, 0); } catch (const\
    \ std::invalid_argument&) { threw = true; }\n        assert(threw && old == trie.storage_nodes());\n\
    \        threw = false;\n        try { (void)foreign.size(a); } catch (const std::invalid_argument&)\
    \ { threw = true; }\n        assert(threw);\n    }\n    {\n        PersistentXorTrie<1>\
    \ trie;\n        auto v = trie.insert(trie.empty(), 1);\n        assert(trie.count_below(v,\
    \ 2) == 1 && trie.kth(v, 0, 1) == 1);\n        bool threw = false;\n        try\
    \ { (void)trie.xor_all(v, 2); } catch (const std::out_of_range&) { threw = true;\
    \ }\n        assert(threw);\n    }\n    {\n        using Trie = PersistentXorTrie<30>;\n\
    \        Trie trie(100000 * 31);\n        auto v = trie.empty();\n        std::vector<Trie::Version>\
    \ history{v};\n        for (std::uint64_t i = 0; i < 100000; ++i) {\n        \
    \    v = trie.insert(v, i);\n            history.push_back(v);\n        }\n  \
    \      assert(trie.storage_nodes() == 100000 * 31);\n        for (std::size_t\
    \ i = 1; i <= 100000; i += 113) {\n            auto w = trie.xor_all(history[i],\
    \ (1U << 30) - 1);\n            assert(trie.size(w) == i && trie.kth(history[i],\
    \ i - 1) == i - 1);\n            assert(trie.kth(w, i - 1) == (1U << 30) - 1);\n\
    \        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PersistentXorTrie.hpp
  isVerificationFile: false
  path: tests/persistent_xor_trie.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/persistent_xor_trie.cpp
layout: document
redirect_from:
- /library/tests/persistent_xor_trie.cpp
- /library/tests/persistent_xor_trie.cpp.html
title: tests/persistent_xor_trie.cpp
---

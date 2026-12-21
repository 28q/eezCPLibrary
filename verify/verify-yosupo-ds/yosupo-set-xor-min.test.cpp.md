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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/set_xor_min
    links:
    - https://judge.yosupo.jp/problem/set_xor_min
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n#line 2 \"daily/data-structure/PersistentXorTrie.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentXorTrie.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin >> q)) return 0;\n\
    \    eez::daily::PersistentXorTrie<30> trie(static_cast<std::size_t>(q) * 31);\n\
    \    auto v = trie.empty();\n    while (q--) {\n        int type;\n        std::uint64_t\
    \ x;\n        std::cin >> type >> x;\n        if (type == 0) { if (!trie.count(v,\
    \ x)) v = trie.insert(v, x); }\n        else if (type == 1) { if (trie.count(v,\
    \ x)) v = trie.erase(v, x); }\n        else std::cout << (*trie.kth(v, 0, x) ^\
    \ x) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n#include\
    \ \"../../daily/data-structure/PersistentXorTrie.hpp\"\n#include <iostream>\n\n\
    int main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int q;\n    if (!(std::cin >> q)) return 0;\n    eez::daily::PersistentXorTrie<30>\
    \ trie(static_cast<std::size_t>(q) * 31);\n    auto v = trie.empty();\n    while\
    \ (q--) {\n        int type;\n        std::uint64_t x;\n        std::cin >> type\
    \ >> x;\n        if (type == 0) { if (!trie.count(v, x)) v = trie.insert(v, x);\
    \ }\n        else if (type == 1) { if (trie.count(v, x)) v = trie.erase(v, x);\
    \ }\n        else std::cout << (*trie.kth(v, 0, x) ^ x) << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PersistentXorTrie.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
---

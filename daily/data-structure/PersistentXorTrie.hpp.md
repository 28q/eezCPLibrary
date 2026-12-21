---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/persistent_xor_trie.cpp
    title: tests/persistent_xor_trie.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
    title: verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentXorTrie.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentXorTrie.hpp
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
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentXorTrie.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentXorTrie.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentXorTrie.hpp
  requiredBy:
  - tests/persistent_xor_trie.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-set-xor-min.test.cpp
documentation_of: daily/data-structure/PersistentXorTrie.hpp
layout: document
title: "\u5168\u8981\u7D20 XOR \u3068\u9806\u4F4D\u691C\u7D22\u304C\u3067\u304D\u308B\
  \u5B8C\u5168\u6C38\u7D9A\u30C8\u30E9\u30A4"
---

固定ビット幅の整数多重集合に対して、過去の任意の版から挿入・削除・全要素 XOR 後の版を作り、指定した版で値の個数と順位を求める。重複は出現数分だけ数える。

## API

`eez::daily::PersistentXorTrie<Width>` のビット幅は 1〜64（既定64）です。
値と XOR マスクには `uint64_t`、個数と順位には `uint32_t` を使います。コンストラクタの省略可能な引数は確保するノード数の目安です。

- `empty()`：空の版。版は値としてコピー可能ですが、生成元オブジェクトの生存中、そのオブジェクトでだけ使えます。別のオブジェクトの版は `std::invalid_argument`。
- `insert(v, key, amount=1)` / `erase(v, key, amount=1)`：指定個数を追加・削除した新しい版。
  `amount=0` でも版の所有元とキー幅を検査し、内容は変わりません。存在数を超える削除は `std::invalid_argument`。全要素を取り除く削除は、ノードを追加せず空の版を返します。
- `xor_all(v, mask)`：全ての値に XOR を適用した版。ノードは追加しません。
- `count(v, key)` / `size(v)`：値の個数 / 多重集合の総要素数。
- `kth(v, k, xor_order=0)`：各値を `key ^ xor_order` の順に並べた、0-index の第 k 要素。
  戻り値は XOR 後のスコアではなく、版 v における元の値です。範囲外は `std::nullopt`。
  最小 XOR スコアは `kth(v, 0, x)` が返した値に、もう一度 x を XOR して得ます。
- `count_below(v, bound, xor_order=0)`：`key ^ xor_order < bound` の個数。
  ビット幅を超える閾値は全要素を数えます。各キーと XOR マスクの幅超過は `std::out_of_range`。
  幅 $64$ で `bound=UINT64_MAX` は全件を意味せず、最大スコアの要素を数えません。全件には `size(v)` を使います。
- `storage_nodes()`：このオブジェクトに保持されたノード数（空の番兵は除外）。

1 版の総要素数および全版で保持するノード数の上限は、それぞれ $2^{32}-1$。総要素数あふれは `std::overflow_error`、ノード番号の上限は `std::length_error`。過去版が使う可能性のあるノードは解放しません。
挿入・削除は O(Width) 償却時間で、高々 Width+1 ノードを追加します。照会は O(Width)、
`empty`・`size`・`xor_all` は O(1) です。
版に持たせた XOR マスクで論理値から物理キーへ変換し、順位検索では各ビットで先に探索する枝を切り替えます。

```cpp
#include "daily/data-structure/PersistentXorTrie.hpp"
#include <cassert>

int main() {
    eez::daily::PersistentXorTrie<30> trie;
    const auto a = trie.insert(trie.insert(trie.empty(), 3, 2), 8);
    const auto b = trie.xor_all(a, 7); // 4, 4, 15
    assert(trie.count(a, 3) == 2 && trie.count_below(b, 5) == 2);
    assert(trie.kth(b, 0, 12) == 15); // 15 ^ 12 = 3
    assert(trie.size(trie.erase(b, 4)) == 2 && trie.size(b) == 3);
}
```

検証：[Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min)（現在版・重複なしへの特殊化）。

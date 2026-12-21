#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentXorTrie.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentXorTrie.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<unsigned Width = 64>
class PersistentXorTrie {
    static_assert(1 <= Width && Width <= 64);
public:
    using Key = std::uint64_t;
    using Count = std::uint32_t;

    class Version {
        friend class PersistentXorTrie;
        const PersistentXorTrie* owner_;
        Count root_;
        Key mask_;
        Version(const PersistentXorTrie* owner, Count root, Key mask)
            : owner_(owner), root_(root), mask_(mask) {}
    };

private:
    struct Node { Count child[2]{}, count = 0; };
    std::vector<Node> nodes_{1};
    static constexpr Count max_count = std::numeric_limits<Count>::max();
    static constexpr Key mask_limit = std::numeric_limits<Key>::max() >> (64 - Width);

    static void check_key(Key key) {
        if (key > mask_limit) throw std::out_of_range("xor trie key outside width");
    }
    void check_version(Version v) const {
        if (v.owner_ != this) throw std::invalid_argument("xor trie version belongs to another instance");
    }
    static unsigned bit(Key key, int i) { return (key >> i) & 1; }

    // Index 0 is immutable; retain no references across recursive arena growth.
    Count replace(Count v, Key key, int i, Count amount, bool erase) {
        Node node = nodes_[v];
        node.count = erase ? node.count - amount : node.count + amount;
        if (!node.count) return 0;
        if (i >= 0) {
            const unsigned b = bit(key, i);
            node.child[b] = replace(node.child[b], key, i - 1, amount, erase);
        }
        if (nodes_.size() > max_count) throw std::length_error("too many xor trie arena nodes");
        nodes_.push_back(node);
        return static_cast<Count>(nodes_.size() - 1);
    }

    Version update(Version v, Key key, Count amount, bool erase) {
        check_version(v);
        check_key(key);
        if (!amount) return v;
        if (erase ? amount > count(v, key) : amount > max_count - nodes_[v.root_].count) {
            if (erase) throw std::invalid_argument("xor trie erase exceeds key multiplicity");
            throw std::overflow_error("xor trie multiplicity limit exceeded");
        }
        if (erase && amount == nodes_[v.root_].count) return empty();
        const auto saved = nodes_.size();
        try {
            v.root_ = replace(v.root_, key ^ v.mask_, static_cast<int>(Width) - 1, amount, erase);
        } catch (...) {
            nodes_.resize(saved);
            throw;
        }
        return v;
    }

public:
    // reserve_nodes excludes the sentinel and is only a capacity hint.
    explicit PersistentXorTrie(std::size_t reserve_nodes = 0) {
        if (reserve_nodes >= nodes_.max_size() || reserve_nodes > max_count)
            throw std::length_error("too many xor trie arena nodes");
        nodes_.reserve(reserve_nodes + 1);
    }
    PersistentXorTrie(const PersistentXorTrie&) = delete;
    PersistentXorTrie& operator=(const PersistentXorTrie&) = delete;

    Version empty() const { return Version(this, 0, 0); }
    std::size_t storage_nodes() const { return nodes_.size() - 1; }
    Count size(Version v) const { check_version(v); return nodes_[v.root_].count; }

    Version insert(Version v, Key key, Count amount = 1) {
        return update(v, key, amount, false);
    }
    Version erase(Version v, Key key, Count amount = 1) {
        return update(v, key, amount, true);
    }
    Version xor_all(Version v, Key mask) const {
        check_version(v);
        check_key(mask);
        v.mask_ ^= mask;
        return v;
    }

    Count count(Version v, Key key) const {
        check_version(v);
        check_key(key);
        key ^= v.mask_;
        Count t = v.root_;
        for (int i = static_cast<int>(Width) - 1; i >= 0 && t; --i)
            t = nodes_[t].child[bit(key, i)];
        return nodes_[t].count;
    }

    std::optional<Key> kth(Version v, Count k, Key xor_order = 0) const {
        check_version(v);
        check_key(xor_order);
        Count t = v.root_;
        if (k >= nodes_[t].count) return std::nullopt;
        Key logical = 0;
        // A score bit is zero when the raw key agrees with raw_order.
        const Key raw_order = xor_order ^ v.mask_;
        for (int i = static_cast<int>(Width) - 1; i >= 0; --i) {
            unsigned b = bit(raw_order, i);
            const Count same = nodes_[nodes_[t].child[b]].count;
            if (k >= same) { k -= same; b ^= 1; }
            t = nodes_[t].child[b];
            logical |= Key(b ^ bit(v.mask_, i)) << i;
        }
        return logical;
    }

    Count count_below(Version v, Key bound, Key xor_order = 0) const {
        check_version(v);
        check_key(xor_order);
        Count t = v.root_, result = 0;
        if (bound > mask_limit) return nodes_[t].count;
        // A score bit is zero when the raw key agrees with raw_order.
        const Key raw_order = xor_order ^ v.mask_;
        for (int i = static_cast<int>(Width) - 1; i >= 0 && t; --i) {
            const unsigned b = bit(raw_order, i), h = bit(bound, i);
            if (h) result += nodes_[nodes_[t].child[b]].count;
            t = nodes_[t].child[b ^ h];
        }
        return result;
    }
};

} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BinaryXorMultiset.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/BinaryXorMultiset.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<unsigned Width = 64>
class BinaryXorMultiset {
    static_assert(1 <= Width && Width <= 64);
    using Key = std::uint64_t;
    using Count = std::uint64_t;
    struct Node { std::size_t child[2]{}; Count count=0; };
    std::vector<Node> nodes_{2}; // zero is missing, one is the root
    std::size_t free_ = 0;
    static constexpr Key max_key = std::numeric_limits<Key>::max() >> (64-Width);

    static unsigned bit(Key x,int i) { return (x>>i)&1; }
    static void check(Key x) {
        if (x>max_key) throw std::out_of_range("key exceeds binary trie width");
    }

    std::size_t allocate() {
        if (free_) {
            auto i=free_;
            free_=nodes_[i].child[0];
            nodes_[i]=Node{};
            return i;
        }
        nodes_.emplace_back();
        return nodes_.size()-1;
    }

    bool remove(std::size_t i,Key x,int b) { // known to exist
        if (b>=0) {
            auto k=bit(x,b);
            if (remove(nodes_[i].child[k],x,b-1)) nodes_[i].child[k]=0;
        }
        if (--nodes_[i].count || i==1) return false;
        nodes_[i].child[0]=free_;
        free_=i;
        return true;
    }

    std::optional<Key> best(Key x,bool maximize) const {
        check(x);
        if (!size()) return std::nullopt;
        Key answer=0;
        std::size_t i=1;
        for (int b=Width-1;b>=0;--b) {
            auto k=bit(x,b)^unsigned(maximize);
            if (!nodes_[nodes_[i].child[k]].count) k^=1;
            answer|=Key(k)<<b;
            i=nodes_[i].child[k];
        }
        return answer;
    }

public:
    Count size() const { return nodes_[1].count; }
    std::size_t storage_nodes() const { return nodes_.size()-1; }
    Count count(Key x) const {
        check(x);
        std::size_t i=1;
        for (int b=Width-1;b>=0 && i;--b) i=nodes_[i].child[bit(x,b)];
        return nodes_[i].count;
    }

    void insert(Key x) {
        check(x);
        if (size()==std::numeric_limits<Count>::max()) throw std::overflow_error("too many trie keys");
        // Build the path before adjusting counts. Ordinary growth remains amortized.
        std::size_t path[Width+1]{1};
        std::size_t i=1;
        for (int b=Width-1;b>=0;--b) {
            auto k=bit(x,b);
            if (!nodes_[i].child[k]) nodes_[i].child[k]=allocate();
            i=nodes_[i].child[k];
            path[Width-b]=i;
        }
        for (auto v:path) ++nodes_[v].count;
    }

    bool erase_one(Key x) {
        if (!count(x)) return false;
        remove(1,x,Width-1);
        return true;
    }

    std::optional<Key> min_xor_key(Key x) const { return best(x,false); }
    std::optional<Key> max_xor_key(Key x) const { return best(x,true); }
};

} // namespace eez::daily

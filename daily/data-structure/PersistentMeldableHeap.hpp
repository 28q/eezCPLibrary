#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentMeldableHeap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentMeldableHeap.hpp.html
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T,class Compare=std::less<T>>
class PersistentMeldableHeap {
    using ID=std::size_t;
    struct Node { T value; ID left=0,right=0; unsigned rank=1; };
    struct Arena {
        Compare cmp;
        std::vector<Node> nodes;
        explicit Arena(Compare c):cmp(std::move(c)) {}
        unsigned rank(ID id) const { return id?get(id).rank:0; }
        const Node& get(ID id) const { return nodes[id-1]; }
        ID add(Node n) { nodes.push_back(std::move(n)); return nodes.size(); }
        ID join(ID a,ID b) {
            if (!a || !b) return a?a:b;
            if (cmp(get(b).value,get(a).value)) std::swap(a,b);
            auto copy=get(a);
            copy.right=join(copy.right,b);
            if (rank(copy.left)<rank(copy.right)) std::swap(copy.left,copy.right);
            copy.rank=rank(copy.right)+1;
            return add(std::move(copy));
        }
    };
    std::shared_ptr<Arena> arena_;
    ID root_=0;
    std::size_t size_=0;
    PersistentMeldableHeap(std::shared_ptr<Arena> a,ID root,std::size_t n)
        :arena_(std::move(a)),root_(root),size_(n) {}
public:
    explicit PersistentMeldableHeap(Compare cmp=Compare{}):arena_(std::make_shared<Arena>(std::move(cmp))) {}
    bool empty() const { return !size_; }
    std::size_t size() const { return size_; }
    std::size_t allocated_nodes() const { return arena_->nodes.size(); }
    PersistentMeldableHeap empty_version() const { return PersistentMeldableHeap(arena_,0,0); }
    T top() const {
        if (empty()) throw std::out_of_range("empty heap");
        return arena_->get(root_).value;
    }
    PersistentMeldableHeap push(const T& value) const {
        if (size_==std::numeric_limits<std::size_t>::max()) throw std::overflow_error("heap size");
        auto p=arena_->add(Node{value});
        return PersistentMeldableHeap(arena_,arena_->join(root_,p),size_+1);
    }
    PersistentMeldableHeap pop() const {
        if (empty()) throw std::out_of_range("empty heap");
        const auto left=arena_->get(root_).left,right=arena_->get(root_).right;
        return PersistentMeldableHeap(arena_,arena_->join(left,right),size_-1);
    }
    // Multiset sum, even when two branches share physical nodes.
    PersistentMeldableHeap meld(const PersistentMeldableHeap& other) const {
        if (arena_!=other.arena_) throw std::invalid_argument("different heap arenas");
        if (other.size_>std::numeric_limits<std::size_t>::max()-size_) throw std::overflow_error("heap size");
        return PersistentMeldableHeap(arena_,arena_->join(root_,other.root_),size_+other.size_);
    }
};

} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SmallAlphabetRangePairs.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangePairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class SmallAlphabetRangePairs {
    using U = std::uint64_t;
public:
    class Summary {
        friend class SmallAlphabetRangePairs;
        unsigned k_;
        std::vector<U> counts_, pairs_;
        explicit Summary(unsigned k) : k_(k), counts_(k), pairs_(static_cast<std::size_t>(k)*k) {}

        void clear() {
            std::fill(counts_.begin(), counts_.end(), 0);
            std::fill(pairs_.begin(), pairs_.end(), 0);
        }

        void append(unsigned x) {
            for (unsigned a = 0; a < k_; ++a) pairs_[a*k_+x] += counts_[a];
            ++counts_[x];
        }

        void append(const Summary& rhs) {
            for (unsigned a = 0; a < k_; ++a)
                for (unsigned b = 0; b < k_; ++b)
                    pairs_[a*k_+b] += rhs.pairs_[a*k_+b] + counts_[a] * rhs.counts_[b];
            for (unsigned a = 0; a < k_; ++a) counts_[a] += rhs.counts_[a];
        }
    public:
        const std::vector<U>& counts() const & { return counts_; }
        std::vector<U> counts() && { return counts_; }
        U pairs(unsigned first, unsigned second) const {
            if (first >= k_ || second >= k_) throw std::out_of_range("SmallAlphabetRangePairs symbol");
            return pairs_[first*k_+second];
        }
        U inversions() const {
            U answer = 0;
            for (unsigned a = 0; a < k_; ++a)
                for (unsigned b = 0; b < a; ++b) answer += pairs_[a*k_+b];
            return answer;
        }
    };

    explicit SmallAlphabetRangePairs(unsigned alphabet, std::vector<unsigned> values,
                                     std::size_t block_size = 32)
        : k_(check_alphabet(alphabet)), a_(std::move(values)), scratch_(k_) {
        if (!block_size) throw std::invalid_argument("SmallAlphabetRangePairs block");
        if (size() > std::numeric_limits<std::uint32_t>::max())
            throw std::length_error("SmallAlphabetRangePairs size");
        for (auto x : a_) check_symbol(x);
        width_ = std::min(block_size, std::max<std::size_t>(1, size()));
        const std::size_t blocks = size() / width_ + (size() % width_ != 0);
        while (base_ < blocks) {
            if (base_ > nodes_.max_size() / 4) throw std::length_error("SmallAlphabetRangePairs tree");
            base_ *= 2;
        }
        nodes_.reserve(2 * base_);
        for (std::size_t i = 0; i < 2 * base_; ++i) nodes_.emplace_back(k_);
        for (std::size_t i = 0; i < blocks; ++i) rebuild(base_+i, edge(i), edge(i+1));
        for (std::size_t i = base_ - 1; i != 0; --i) pull(i);
    }

    std::size_t size() const { return a_.size(); }
    unsigned alphabet_size() const { return k_; }

    void relabel(std::size_t l, std::size_t r, const std::vector<unsigned>& mapping) {
        check_range(l, r);
        if (mapping.size() != k_) throw std::invalid_argument("SmallAlphabetRangePairs map length");
        bool changed = false;
        for (unsigned i = 0; i < k_; ++i) {
            check_symbol(mapping[i]);
            changed |= i != mapping[i];
        }
        if (l != r && changed) update(1, 0, base_, l, r, mapping);
    }

    void fill(std::size_t l, std::size_t r, unsigned x) {
        check_symbol(x);
        relabel(l,r,std::vector<unsigned>(k_,x));
    }

    Summary query(std::size_t l, std::size_t r) {
        check_range(l, r);
        Summary answer(k_);
        if (l != r) visit(1,0,base_,l,r,answer);
        return answer;
    }

private:
    struct Node {
        explicit Node(unsigned k) : sum(k), tag(k) {
            for (unsigned i = 0; i < k; ++i) tag[i] = i;
        }
        Summary sum;
        std::vector<unsigned> tag;
        bool pending = false;
    };
    unsigned k_;
    std::vector<unsigned> a_;
    Summary scratch_;
    std::size_t width_ = 1, base_ = 1;
    std::vector<Node> nodes_;

    static unsigned check_alphabet(unsigned k) {
        if (!k || k > 64) throw std::invalid_argument("SmallAlphabetRangePairs alphabet");
        return k;
    }

    void check_symbol(unsigned x) const {
        if (x >= k_) throw std::out_of_range("SmallAlphabetRangePairs symbol");
    }

    void check_range(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("SmallAlphabetRangePairs range");
    }

    std::size_t edge(std::size_t block) const {
        return block > size() / width_ ? size() : block * width_;
    }

    void rebuild(std::size_t p, std::size_t start, std::size_t stop) {
        auto& sum = nodes_[p].sum;
        sum.clear();
        for (std::size_t i = start; i < stop; ++i) sum.append(a_[i]);
    }

    void pull(std::size_t p) {
        nodes_[p].sum = nodes_[2*p].sum;
        nodes_[p].sum.append(nodes_[2*p+1].sum);
    }

    void apply(std::size_t p, const std::vector<unsigned>& mapping) {
        auto& node = nodes_[p];
        scratch_.clear();
        for (unsigned a = 0; a < k_; ++a) {
            scratch_.counts_[mapping[a]] += node.sum.counts_[a];
            for (unsigned b = 0; b < k_; ++b)
                scratch_.pairs_[mapping[a]*k_+mapping[b]] += node.sum.pairs_[a*k_+b];
        }
        std::swap(scratch_, node.sum);
        for (unsigned i = 0; i < k_; ++i) node.tag[i] = mapping[node.tag[i]];
        node.pending = true;
    }

    void push(std::size_t p, std::size_t start, std::size_t stop) {
        auto& node = nodes_[p];
        if (!node.pending) return;
        if (p < base_) {
            apply(2*p, node.tag);
            apply(2*p+1, node.tag);
        } else {
            for (std::size_t i = start; i < stop; ++i) a_[i] = node.tag[a_[i]];
        }
        for (unsigned i = 0; i < k_; ++i) node.tag[i] = i;
        node.pending = false;
    }

    void update(std::size_t p, std::size_t a, std::size_t b, std::size_t l, std::size_t r,
                const std::vector<unsigned>& mapping) {
        const auto start = edge(a), stop = edge(b);
        if (stop <= l || r <= start) return;
        if (l <= start && stop <= r) {
            apply(p,mapping);
            return;
        }
        push(p,start,stop);
        if (p >= base_) {
            for (auto i = std::max(start,l); i < std::min(stop,r); ++i) a_[i] = mapping[a_[i]];
            rebuild(p,start,stop);
        } else {
            const auto m = a + (b-a)/2;
            update(2*p,a,m,l,r,mapping);
            update(2*p+1,m,b,l,r,mapping);
            pull(p);
        }
    }

    void visit(std::size_t p, std::size_t a, std::size_t b, std::size_t l, std::size_t r,
               Summary& answer) {
        const auto start = edge(a), stop = edge(b);
        if (stop <= l || r <= start) return;
        if (l <= start && stop <= r) {
            answer.append(nodes_[p].sum);
            return;
        }
        push(p,start,stop);
        if (p >= base_) {
            for (auto i = std::max(start,l); i < std::min(stop,r); ++i) answer.append(a_[i]);
        } else {
            const auto m = a + (b-a)/2;
            visit(2*p,a,m,l,r,answer);
            visit(2*p+1,m,b,l,r,answer);
        }
    }
};

} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/HypergraphPotts.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/HypergraphPotts.hpp.html
#include "../convolution/SetPartitions.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// A nonempty hyperedge (mask,w) multiplies a coloring's weight by
// 1+w when it is monochromatic, and by 1 otherwise.
template<class T>
class HypergraphPotts {
    using Mask = std::size_t;
    int n_;
    std::vector<T> block_;
public:
    explicit HypergraphPotts(int n,const std::vector<std::pair<Mask,T>>& interactions)
        : n_(n) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        if (n > 24) throw std::length_error("too many vertices");
        const Mask size = Mask(1)<<n;
        for (const auto& e : interactions) if (e.first == 0 || e.first >= size)
            throw std::invalid_argument("invalid hyperedge");
        block_.assign(size,T(1));
        for (const auto& [edge,w] : interactions) {
            T multiplier(1);
            multiplier += w;
            block_[edge] = block_[edge]*multiplier;
        }
        // Multiplicative subset zeta: internal interactions of one class.
        for (Mask bit = 1; bit < size; bit *= 2)
            for (Mask s = 0; s < size; ++s) if (s&bit)
                block_[s] = block_[s]*block_[s^bit];
        block_[0] = T(0);
    }

    // Return ascending monomial coefficients of the q-color partition
    // function. Graph edges with w=-1 give the chromatic polynomial.
    std::vector<T> polynomial() const {
        std::vector<T> full(block_.size(),T(0));
        full.back() = T(1);
        const auto weight = set_partitions::project(block_,full);
        std::vector<T> ans(n_+1,T(0)), falling(n_+1,T(0));
        falling[0] = T(1);
        for (int k = 0; k <= n_; ++k) {
            // Distinct colors on k unordered nonempty blocks: (q)_k.
            for (int j = 0; j <= k; ++j) ans[j] += weight[k]*falling[j];
            if (k == n_) break;
            for (int j = k+1; j > 0; --j) {
                T c = falling[j-1];
                c -= T(k)*falling[j];
                falling[j] = c;
            }
            falling[0] = T(0);
        }
        return ans;
    }

    // Table[E] sums the weights of colorings making E monochromatic.
    // Empty and singleton queries are vacuously true. Adding (E,w)
    // to the original input changes the total to table[0]+w*table[E].
    std::vector<T> monochromatic(T q) const {
        if (!n_) return {T(1)};
        std::vector<T> c;
        T falling(1);
        for (int k = 0; k <= n_; ++k) {
            falling = falling*q;
            c.push_back(falling);
            q -= T(1);
        }
        // Distinguish one block S. Each partition of its complement with
        // k blocks receives (q)_{k+1} colorings including S.
        const auto rest = set_partitions::transform(block_,c);
        const Mask size = block_.size();
        std::vector<T> table(size,T(0));
        for (Mask s = 1; s < size; ++s) table[s] = block_[s]*rest[size-1-s];
        // A nonempty E lies in exactly one color class if monochromatic.
        for (Mask bit = 1; bit < size; bit *= 2)
            for (Mask s = 0; s < size; ++s)
                if (s && !(s&bit)) table[s] += table[s|bit];
        table[0] = table[1];
        return table;
    }
};
} // namespace eez::fast

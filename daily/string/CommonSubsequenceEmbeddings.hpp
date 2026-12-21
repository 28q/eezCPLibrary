#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CommonSubsequenceEmbeddings.hpp
// https://28q.github.io/eezCPLibrary/daily/string/CommonSubsequenceEmbeddings.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct CommonSubsequenceEmbeddingFold {
    T total;                       // Includes the empty embedding pair.
    std::vector<T> ending_at;      // Nonempty pairs by their last index in the right sequence.
};

// add is a commutative monoid with identity zero; each extend(_,i,j) is additive
// and preserves zero. empty is the contribution of the empty embedding pair.
template<class T, class Add, class Extend>
CommonSubsequenceEmbeddingFold<T>
fold_common_subsequence_embeddings(std::size_t n, std::size_t m, T zero, T empty,
                                   Add add, Extend extend) {
    std::vector<T> ending(m, zero);
    if (m != 0) for (std::size_t i = 0; i < n; ++i) {
        T before = empty;
        for (std::size_t j = 0; j < m; ++j) {
            const T old = ending[j];
            ending[j] = add(old, extend(std::as_const(before), i, j));
            before = add(before, old);
        }
    }
    T total = empty;
    for (std::size_t j = 0; j < m; ++j) {
        const T value = ending[j];
        total = add(total, value);
    }
    return {std::move(total), std::move(ending)};
}

template<class A, class B, class Equal = std::equal_to<>>
CommonSubsequenceEmbeddingFold<std::uint64_t>
common_subsequence_embedding_counts(const A& a, const B& b, std::uint64_t mod,
                                    Equal eq = {}) {
    using U = std::uint64_t;
    if (!mod) throw std::invalid_argument("common subsequence modulus must be nonzero");
    return fold_common_subsequence_embeddings(
        a.size(), b.size(), U(0), U(1) % mod,
        [mod](U x, U y) { return x >= mod - y ? x - (mod - y) : x + y; },
        [&](U prefix, std::size_t i, std::size_t j) { return eq(a[i], b[j]) ? prefix : U(0); });
}

} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/IncreasingTreeLabelings.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/IncreasingTreeLabelings.hpp.html
#include "HeavyLightDecomposition.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// ways[r] counts bijective vertex labelings increasing away from root r.
inline std::vector<std::uint32_t> increasing_tree_labelings(
    int n,std::span<const std::pair<int,int>> edges,std::uint32_t modulus) {
    using U = std::uint32_t;
    using W = std::uint64_t;
    if (!modulus) throw std::invalid_argument("increasing tree labelings: zero modulus");
    const HeavyLightDecomposition tree(n,edges);
    std::vector<U> result(n);
    if (!n || modulus == 1) return result;
    auto mul = [&](U x,U y) { return static_cast<U>((W{x}*y)%modulus); };
    auto power = [&](U x,U e) {
        U y = 1;
        while (e) {
            if (e&1) y = mul(y,x);
            x = mul(x,x); e >>= 1;
        }
        return y;
    };
    std::vector<U> primes;
    U remaining = modulus, phi = modulus;
    for (U p = 2; W{p}*p <= remaining; ++p) if (remaining%p == 0) {
        primes.push_back(p);
        phi -= phi/p;
        do { remaining /= p; } while (remaining%p == 0);
    }
    if (remaining > 1) { primes.push_back(remaining); phi -= phi/remaining; }
    const auto size = static_cast<std::size_t>(n)+1;
    std::vector<U> unit(size,1), prod(size,1), inverse(size,1);
    std::vector<std::vector<unsigned char>> valuation(primes.size(),std::vector<unsigned char>(size));
    std::vector<std::vector<U>> powers(primes.size());
    std::vector<int> exp(primes.size());
    for (std::size_t i = 1; i < size; ++i) {
        U x = static_cast<U>(i);
        for (std::size_t j = 0; j < primes.size(); ++j) {
            unsigned char e = 0;
            while (x%primes[j] == 0) { x /= primes[j]; ++e; }
            valuation[j][i] = e;
            exp[j] += e;
        }
        unit[i] = x%modulus;
        prod[i] = mul(prod[i-1],unit[i]);
    }
    for (std::size_t j = 0; j < primes.size(); ++j) {
        powers[j].assign(static_cast<std::size_t>(exp[j])+1,1);
        for (std::size_t k = 1; k < powers[j].size(); ++k)
            powers[j][k] = mul(powers[j][k-1],primes[j]);
    }
    // All stripped units are coprime to the modulus; invert all by one exponentiation.
    U inverse_prefix = power(prod[n],phi-1);
    for (int i = n; i > 0; --i) {
        inverse[i] = mul(inverse_prefix,prod[i-1]);
        inverse_prefix = mul(inverse_prefix,unit[i]);
    }
    U value = prod[n];
    std::vector<int> subtree(n);
    for (int v = 0; v < n; ++v) {
        const auto [l,r] = tree.subtree(v);
        const int s = subtree[v] = r-l;
        value = mul(value,inverse[s]);
        for (std::size_t j = 0; j < primes.size(); ++j) exp[j] -= valuation[j][s];
    }
    auto shift = [&](int numerator,int denominator) {
        value = mul(mul(value,unit[numerator]),inverse[denominator]);
        for (std::size_t j = 0; j < primes.size(); ++j)
            exp[j] += static_cast<int>(valuation[j][numerator])-valuation[j][denominator];
    };
    auto evaluated = [&] {
        U ans = value;
        for (std::size_t j = 0; j < primes.size(); ++j) ans = mul(ans,powers[j][exp[j]]);
        return ans;
    };
    int current = 0;
    result[0] = evaluated();
    for (int i = 1; i < n; ++i) {
        const int v = tree.vertex_at(i), p = tree.parent(v);
        // Preorder enters an unvisited child after ascending out of prior subtrees.
        while (current != p) {
            shift(n-subtree[current],subtree[current]);
            current = tree.parent(current);
        }
        shift(subtree[v],n-subtree[v]);
        result[v] = evaluated();
        current = v;
    }
    return result;
}

} // namespace eez::daily

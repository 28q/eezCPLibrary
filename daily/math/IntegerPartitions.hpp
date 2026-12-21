#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerPartitions.hpp
// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitions.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Result[s] is the number of partitions of s with each part <= max_part.
template<class T>
std::vector<T> integer_partitions(std::size_t n, std::size_t max_part,
                                  const T& zero, const T& one) {
    if (n == std::numeric_limits<std::size_t>::max())
        throw std::length_error("partition table size overflows");
    std::vector<T> p(n+1, zero);
    p[0] = one;
    for (std::size_t part=1; part<=std::min(n, max_part); ++part)
        for (std::size_t s=part; s<=n; ++s)
            p[s] = p[s]+p[s-part];
    return p;
}

// Result[s] is the unrestricted partition count p(s), using Euler's
// pentagonal recurrence. Unlike the bounded version, requires subtraction.
template<class T>
std::vector<T> partition_numbers(std::size_t n, const T& zero, const T& one) {
    if (n == std::numeric_limits<std::size_t>::max())
        throw std::length_error("partition table size overflows");
    std::vector<T> p(n+1, zero);
    p[0] = one;
    std::vector<std::size_t> offsets;
    for (std::size_t k=1, x=1; x<=n; ++k) {
        offsets.push_back(x);
        if (k<=n-x) offsets.push_back(x+k);
        if (k>(n-x)/3 || 3*k==n-x) break;
        x+=3*k+1;
    }
    for (std::size_t s=1; s<=n; ++s) {
        T value=zero;
        for (std::size_t i=0; i<offsets.size() && offsets[i]<=s; ++i) {
            if (i%4<2) value=value+p[s-offsets[i]];
            else value=value-p[s-offsets[i]];
        }
        p[s]=value;
    }
    return p;
}

// Result[k] is the number of partitions of n with exactly k positive parts.
template<class T>
std::vector<T> integer_partitions_by_count(std::size_t n, std::size_t max_count,
                                          const T& zero, const T& one) {
    if (n == std::numeric_limits<std::size_t>::max())
        throw std::length_error("partition table size overflows");
    const std::size_t kmax = std::min(n, max_count);
    std::vector<T> result(kmax+1, zero), p(n+1, zero);
    p[0] = one;
    result[0] = p[n];
    // Removing one from each of k positive parts leaves a partition of n-k
    // with at most k parts. Conjugation exchanges part count and largest part.
    for (std::size_t k=1; k<=kmax; ++k) {
        for (std::size_t s=k; s<=n-k; ++s) p[s] = p[s]+p[s-k];
        result[k] = p[n-k];
    }
    return result;
}

} // namespace eez::daily

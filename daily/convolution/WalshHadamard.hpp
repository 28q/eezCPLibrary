#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/WalshHadamard.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html

#include <bit>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Unnormalised transform (its square is N times the identity).
template<class T>
void walsh_hadamard(std::vector<T>& a) {
    const auto n = a.size();
    if (!n) return;
    if (!std::has_single_bit(n)) throw std::invalid_argument("WHT size must be a power of two");
    for (std::size_t k = 1; k < n; k <<= 1) {
        for (std::size_t i = 0; i < n; i += 2 * k) for (std::size_t j = 0; j < k; ++j) {
            const T x = a[i + j], y = a[i + k + j];
            a[i + j] = x + y;
            a[i + k + j] = x - y;
        }
    }
}

template<class T>
void inverse_walsh_hadamard(std::vector<T>& a) {
    if (a.empty()) return;
    walsh_hadamard(a);
    const auto n = static_cast<T>(a.size());
    if constexpr (requires { n.inv(); }) {
        const auto scale = n.inv();
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] * scale;
    } else {
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] / n;
    }
}

template<class T>
std::vector<T> xor_convolution(std::vector<T> a, std::vector<T> b) {
    if (a.size() != b.size()) throw std::invalid_argument("XOR convolution size mismatch");
    if (a.empty()) return a;
    walsh_hadamard(a);
    walsh_hadamard(b);
    for (std::size_t i = 0; i < a.size(); ++i) a[i] = a[i] * b[i];
    inverse_walsh_hadamard(a);
    return a;
}

}  // namespace eez::daily

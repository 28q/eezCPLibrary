#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RingCharacteristicPolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RingCharacteristicPolynomial.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Coefficients of det(xI-A), low degree first. Addition, subtraction and
// multiplication in a commutative ring suffice; no division or pivoting.
template<class T>
std::vector<T> ring_characteristic_polynomial(std::size_t n, std::span<const T> a,
                                               const T& zero, const T& one) {
    if ((n && n > std::numeric_limits<std::size_t>::max()/n) || a.size() != n*n)
        throw std::invalid_argument("matrix must be square and row-major");
    std::vector<T> q{one}; // Descending until the final return.
    for (std::size_t i = n; i-- > 0;) {
        const std::size_t first = i+1, m = n-first;
        std::vector<T> moments(m, zero), v(m, zero), w(m, zero);
        for (std::size_t j=0; j<m; ++j) v[j] = a[(first+j)*n+i];
        for (std::size_t k=0; k<m; ++k) {
            for (std::size_t j=0; j<m; ++j)
                moments[k] = moments[k] + a[i*n+first+j]*v[j];
            if (k+1 == m) break;
            for (std::size_t j=0; j<m; ++j) {
                w[j] = zero;
                for (std::size_t l=0; l<m; ++l)
                    w[j] = w[j] + a[(first+j)*n+first+l]*v[l];
            }
            v.swap(w);
        }
        std::vector<T> p(m+2, zero);
        p[0] = q[0];
        for (std::size_t j=1; j<p.size(); ++j) {
            if (j<q.size()) p[j] = q[j];
            p[j] = p[j] - a[i*n+i]*q[j-1];
            for (std::size_t k=0; k+2<=j; ++k)
                p[j] = p[j] - moments[k]*q[j-k-2];
        }
        q.swap(p);
    }
    return std::vector<T>(q.rbegin(), q.rend());
}

} // namespace eez::daily

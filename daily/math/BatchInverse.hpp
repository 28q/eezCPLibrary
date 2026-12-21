#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BatchInverse.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html

#include <cstddef>
#include <vector>

namespace eez::daily {

namespace batch_inverse_detail {
template<class T>
T inverse_of(const T& x) {
    if constexpr (requires { x.inv(); }) return x.inv();
    else return T{1} / x;
}
}  // namespace batch_inverse_detail

// Entries equal to zero stay zero. The other entries must be units.
template<class Seq>
auto batch_inverse(const Seq& a) {
    using T = typename Seq::value_type;
    const std::size_t n = a.size();
    std::vector<T> out(n);
    T product{1};
    for (std::size_t i = 0; i < n; ++i) {
        if (a[i] == T{}) continue;
        out[i] = product;
        product = product * a[i];
    }
    product = batch_inverse_detail::inverse_of(product);
    for (std::size_t i = n; i > 0; --i) {
        const auto j = i - 1;
        if (a[j] == T{}) continue;
        out[j] = out[j] * product;
        product = product * a[j];
    }
    return out;
}

}  // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DifferenceProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html
#include "../convolution/ntt998.hpp"
#include "PolynomialPointTree.hpp"
#include <span>
#include <type_traits>
#include <utility>

namespace eez::daily {

// Product of (points[i] - points[j]) for i < j, in the original order.
template<class T, class Convolve>
T difference_product(std::type_identity_t<std::span<const T>> points,
                     T zero, T one, Convolve convolve) {
    if (points.size() <= polynomial_point_tree_detail::direct_pair_cutoff)
        return polynomial_point_tree_detail::difference_product_naive(points, std::move(one));
    return PolynomialPointTree<T, Convolve>(points, std::move(zero), std::move(one),
                                           std::move(convolve)).difference_product();
}

inline ntt998::mint difference_product(std::span<const ntt998::mint> points) {
    return difference_product(points, ntt998::mint(0), ntt998::mint(1), ntt998::convolution);
}

} // namespace eez::daily

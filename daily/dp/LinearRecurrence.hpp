#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/LinearRecurrence.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/LinearRecurrence.hpp.html

#include <cstddef>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// c[j] multiplies f(k - d + j), i.e. oldest first.
template<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>
T linear_recurrence_nth(const std::vector<T>& initial, const std::vector<T>& c, std::uint64_t n,
                        T zero = T{}, T one = T{1}, Add add = {}, Mul mul = {}) {
    const auto d = c.size();
    if (!d || initial.size() != d) throw std::invalid_argument("linear recurrence size mismatch");
    if (n < d) return initial[static_cast<std::size_t>(n)];
    auto product = [&](const std::vector<T>& a, const std::vector<T>& b) {
        std::vector<T> p;
        if (d > p.max_size() / 2 + p.max_size() % 2) throw std::length_error("recurrence too large");
        p.assign(d + (d - 1), zero);
        for (std::size_t i = 0; i < d; ++i)
            for (std::size_t j = 0; j < d; ++j) p[i + j] = add(p[i + j], mul(a[i], b[j]));
        for (std::size_t h = p.size(); h > d; --h) {
            const auto i = h - 1;
            for (std::size_t j = 0; j < d; ++j) p[i - d + j] = add(p[i - d + j], mul(p[i], c[j]));
        }
        p.resize(d, zero);
        return p;
    };
    std::vector<T> a(d, zero), r(d, zero);
    r[0] = one;
    if (d == 1) a[0] = c[0]; else a[1] = one;
    for (; n; n >>= 1) {
        if (n & 1) r = product(r, a);
        if (n > 1) a = product(a, a);
    }
    T answer = zero;
    for (std::size_t i = 0; i < d; ++i) answer = add(answer, mul(r[i], initial[i]));
    return answer;
}

}  // namespace eez::daily

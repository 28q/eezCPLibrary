#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultiplicativeIndexTriples.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MultiplicativeIndexTriples.hpp.html
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t multiplicative_index_triples(std::span<const std::uint32_t> a) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("triple count input");
    std::map<std::uint32_t, U> f;
    for (auto v : a)
        ++f[v];
    auto c2 = [](U n) { return n >= 2 ? n * (n - 1) / 2 : 0; };
    auto c3 = [](U n) { return n >= 3 ? n * (n - 1) * (n - 2) / 6 : 0; };
    U z = f[0], o = f[1], ans = c3(z) + c2(z) * (a.size() - z) + c3(o);
    f.erase(0);
    f.erase(1);
    if (f.empty())
        return ans;
    auto largest = f.rbegin()->first;
    for (auto x = f.begin(); x != f.end(); ++x) {
        ans += o * c2(x->second);
        for (auto y = x; y != f.end(); ++y) {
            U prod = U(x->first) * y->first;
            if (prod > largest)
                break;
            auto t = f.find(static_cast<std::uint32_t>(prod));
            if (t != f.end())
                ans += (x == y ? c2(x->second) : x->second * y->second) * t->second;
        }
    }
    return ans;
}
} // namespace eez::daily

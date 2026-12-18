#define PROBLEM "https://judge.yosupo.jp/problem/montmort_number_mod"
#include "../../daily/math/RencontresNumbers.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>

struct Residue {
    static inline std::uint64_t mod = 1;
    std::uint32_t value;
    explicit Residue(std::size_t x) : value(static_cast<std::uint32_t>(x % mod)) {}
    friend Residue operator+(Residue a, Residue b) {
        a.value = static_cast<std::uint32_t>((std::uint64_t{a.value} + b.value) % mod);
        return a;
    }
    friend Residue operator*(Residue a, Residue b) {
        a.value = static_cast<std::uint32_t>((std::uint64_t{a.value} * b.value) % mod);
        return a;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n >> Residue::mod)) return 0;
    const auto d = eez::daily::derangement_numbers<Residue>(n);
    for (std::size_t i = 1; i <= n; ++i) {
        if (i != 1) std::cout << ' ';
        std::cout << d[i].value;
    }
    std::cout << '\n';
}

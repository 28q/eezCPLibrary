#include "../../daily/math/FareyIndex.hpp"
#include <cstdint>
#include <iostream>
#include <stdexcept>

static void print(__uint128_t value) {
    char digits[40];
    int n = 0;
    do { digits[n++] = '0' + value % 10; value /= 10; } while (value);
    while (n) std::cout << digits[--n];
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using eez::daily::FareyIndex;
    std::uint64_t n;
    int queries;
    while (std::cin >> n >> queries) {
        const FareyIndex index(n);
        while (queries--) {
            char kind;
            std::cin >> kind;
            try {
                std::uint64_t a, b;
                if (kind == 'S') {
                    std::cout << index.size() << '\n';
                } else if (kind == 'K') {
                    std::cin >> a;
                    const auto f = index.kth(a);
                    std::cout << f.numerator << ' ' << f.denominator << '\n';
                } else {
                    std::cin >> a >> b;
                    if (kind == 'R') std::cout << index.count_leq(a,b) << '\n';
                    else if (kind == 'P') print(index.primitive_rectangle(a,b));
                    else throw std::invalid_argument("unknown query");
                }
            } catch (const std::out_of_range&) {
                std::cout << "invalid\n";
            } catch (const std::invalid_argument&) {
                std::cout << "invalid\n";
            }
        }
    }
}

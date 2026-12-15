#define PROBLEM "https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces"
#include "../../daily/linear-algebra/AffineXorIntersection.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int cases;
    if (!(std::cin >> cases)) return 0;
    while (cases--) {
        int n, m;
        std::cin >> n;
        std::vector<std::uint32_t> u(n);
        for (auto& x : u) std::cin >> x;
        std::cin >> m;
        std::vector<std::uint32_t> v(m);
        for (auto& x : v) std::cin >> x;
        const eez::daily::AffineXorIntersection<std::uint32_t> index(u, v);
        const auto basis = index.directions();
        std::cout << basis.size();
        for (auto x : basis) std::cout << ' ' << x;
        std::cout << '\n';
    }
}

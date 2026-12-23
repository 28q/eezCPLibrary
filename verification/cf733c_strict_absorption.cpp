// Codeforces 733C (local fixture driver, not an online judge verdict).
#include "../daily/algorithm/StrictNeighborAbsorption.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,m;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint64_t> p(n);
    for (auto& x : p) std::cin >> x;
    std::cin >> m;
    std::vector<std::uint64_t> q(m);
    for (auto& x : q) std::cin >> x;
    auto h=eez::daily::strict_neighbor_absorption_plan(p,q);
    if (!h) {std::cout << "NO\n";return 0;}
    std::cout << "YES\n";
    h->for_each_step([](const auto& s) {
        std::cout << s.eater_index+1 << ' ' << s.direction << '\n';
    });
}

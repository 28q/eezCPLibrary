#define PROBLEM "https://judge.yosupo.jp/problem/manhattanmst"
#include "../../daily/geometry/ManhattanMST.hpp"
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<eez::daily::ManhattanPoint> p(n);
    for (auto& e : p) std::cin >> e.x >> e.y;
    const auto mst = eez::daily::manhattan_mst(p);
    // This problem's input bounds guarantee that the weight fits in uint64_t.
    std::cout << static_cast<std::uint64_t>(mst.weight) << '\n';
    for (const auto& e : mst.edges) std::cout << e.from << ' ' << e.to << '\n';
}

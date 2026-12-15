#include "../../daily/graph/FunctionalGraphFold.hpp"
#include <cstdint>
#include <functional>
#include <iostream>
#include <span>
#include <string_view>
#include <vector>

// Local sample runner: no online judge verification marker.
int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc != 2) return 1;
    int n;
    std::uint64_t k;
    if (!(std::cin >> n >> k)) return 0;
    std::vector<int> successor(n);
    std::vector<std::uint64_t> a(n);
    const std::string_view task = argv[1];
    if (task == "jump") for (auto& x : successor) { std::cin >> x; --x; }
    for (auto& x : a) std::cin >> x;
    const auto f = std::span<const int>(successor);
    const auto values = std::span<const std::uint64_t>(a);
    if (task == "jump") {
        const std::vector<std::uint64_t> zero(n);
        const eez::daily::FunctionalGraphFold graph(f, std::span<const std::uint64_t>(zero),
                                                    std::uint64_t(0), std::plus<>());
        for (int i = 0; i < n; ++i) std::cout << a[graph.jump(i, k)] << (i + 1 == n ? '\n' : ' ');
    } else if (task == "sum") {
        for (int i = 0; i < n; ++i) successor[i] = (i + a[i]) % n;
        const eez::daily::FunctionalGraphFold graph(f, values, std::uint64_t(0), std::plus<>());
        std::cout << graph.fold(0, k) << '\n';
    } else return 1;
}

#define PROBLEM "https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/GeometricPolynomial.hpp"
#include <iostream>
#include <optional>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using namespace eez::daily;
    using ntt998::mint;
    int n, a, r, val;
    int m;
    if (!(std::cin >> n >> m >> a >> r)) return 0;
    std::vector<mint> input(n);
    for (auto& x : input) { std::cin >> val; x = val; }
    const auto inverse = [](mint x) -> std::optional<mint> {
        if (x == 0) return std::nullopt;
        return x.inv();
    };
    const auto result = geometric_evaluate<mint>(input, a, r, m, 0, 1, ntt998::convolution, inverse);
    for (std::size_t i = 0; i < result.size(); ++i)
        std::cout << result[i].val() << (i + 1 == result.size() ? '\n' : ' ');
}

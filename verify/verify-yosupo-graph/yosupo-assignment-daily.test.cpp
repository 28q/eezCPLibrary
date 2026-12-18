#define PROBLEM "https://judge.yosupo.jp/problem/assignment"
#include "../../daily/optimization/RectangularAssignment.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<std::int64_t>> a(n,std::vector<std::int64_t>(n));
    for (auto& row : a) for (auto& x : row) std::cin >> x;
    const auto result = eez::daily::rectangular_assignment(a);
    std::cout << result.cost << '\n';
    for (int i=0;i<n;++i) std::cout << result.column[i] << " \n"[i+1==n];
}

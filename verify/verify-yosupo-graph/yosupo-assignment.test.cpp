#define PROBLEM "https://judge.yosupo.jp/problem/assignment"

#include "../../fast/optimization/AssignmentSensitivity.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    using A = eez::fast::AssignmentSensitivity;
    A::Matrix cost(n, std::vector<A::Entry>(n));
    for (auto& row : cost) for (auto& entry : row) {
        long long value;
        std::cin >> value;
        entry = value;
    }
    const A answer(cost);
    // The dense judge instance is feasible, with its total fitting long long.
    std::cout << static_cast<long long>(*answer.optimum()) << '\n';
    const auto matching = answer.assignment();
    for (int i = 0; i < n; ++i)
        std::cout << (*matching)[i] << (i + 1 == n ? '\n' : ' ');
}

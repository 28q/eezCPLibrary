#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det"

#include "../../daily/convolution/ntt998.hpp"
#include "../../fast/linear-algebra/RankOneMatrix.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    using F = eez::daily::ntt998::mint;
    using A = eez::fast::RankOneMatrix<F>;
    A::Matrix matrix(n, A::Row(n));
    for (auto& row : matrix) for (auto& entry : row) {
        int value;
        std::cin >> value;
        entry = value;
    }
    std::cout << A(matrix).determinant().val() << '\n';
}

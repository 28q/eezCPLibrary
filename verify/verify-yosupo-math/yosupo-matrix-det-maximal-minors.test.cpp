#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det"

#include "../../daily/graph/arborescence_weights.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>

int main() {
    using eez::daily::ntt998::mint;
    int n;
    std::cin >> n;
    // Make M the principal minor of the out-Laplacian obtained by deleting n.
    std::vector<std::tuple<int, int, mint>> edges;
    for (int i = 0; i < n; ++i) {
        mint sum = 0;
        for (int j = 0; j < n; ++j) {
            int x;
            std::cin >> x;
            sum += x;
            if (i != j && x) edges.emplace_back(i, j, -mint(x));
        }
        edges.emplace_back(i, n, sum);
    }
    std::cout << eez::daily::arborescence_weights(n + 1, edges).back().val() << '\n';
}

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "../../daily/optimization/SubsetParetoIndex.hpp"

using Index = eez::daily::SubsetParetoIndex;

std::string decimal(Index::Wide x) {
    std::string s;
    const bool negative = x < 0;
    if (negative) x = -x; // A sum of at most 64 signed 64-bit item values.
    do {
        s += char('0' + x % 10);
        x /= 10;
    } while (x);
    if (negative) s += '-';
    std::reverse(s.begin(), s.end());
    return s;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    std::int64_t capacity;
    if (!(std::cin >> n >> capacity) || n > 40) return 1;
    std::vector<Index::Item> items(n);
    for (auto& x : items)
        if (!(std::cin >> x.value >> x.weight)) return 1;
    const auto best = Index(items, 1U << 20).best(capacity);
    std::cout << (best ? decimal(best->value) : "NONE") << '\n';
}

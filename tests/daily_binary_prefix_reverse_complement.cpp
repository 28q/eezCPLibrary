#include "../daily/string/BinaryPrefixReverseComplement.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

static std::string binary(int n, int v) {
    std::string s(n, '0');
    for (int i = 0; i < n; ++i) s[i] = char('0' + (v >> i & 1));
    return s;
}
static void replay_flip(std::string& s, std::size_t k) {
    assert(1 <= k && k <= s.size());
    std::reverse(s.begin(), s.begin() + k);
    for (std::size_t i = 0; i < k; ++i) s[i] = s[i] == '0' ? '1' : '0';
}
int main() {
    using eez::daily::binary_prefix_reverse_complement_plan;
    std::uint64_t checked = 0;
    for (int n = 0; n <= 9; ++n) {
        for (int a = 0; a < (1 << n); ++a) for (int b = 0; b < (1 << n); ++b) {
            auto board = binary(n, a);
            auto dst = binary(n, b);
            const auto p = binary_prefix_reverse_complement_plan(board, dst);
            assert(p && p->size() <= static_cast<std::size_t>(n == 0 ? 0 : 2*n - 1));
            if (a == b) assert(p->empty());
            for (auto k : *p) replay_flip(board, k);
            assert(board == dst);
            ++checked;
        }
    }
    assert(checked == 349525);
    assert(!binary_prefix_reverse_complement_plan("", "0"));
    assert(!binary_prefix_reverse_complement_plan("a", "a"));
    assert(!binary_prefix_reverse_complement_plan("0", "2"));
    std::string s = "001";
    const auto p = binary_prefix_reverse_complement_plan(s, "000");
    assert(p && p->size() == 4);
    replay_flip(s, 2); replay_flip(s, 3);
    assert(s == "000");
    constexpr std::size_t n = 200000;
    auto big = binary_prefix_reverse_complement_plan(std::string(n,'0'), std::string(n,'1'));
    assert(big && *big == std::vector<std::size_t>{n});
    std::cout << checked << " literal replays and operation-count bounds passed\n";
}

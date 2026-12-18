#include "../daily/string/CanonicalPrefixCode.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

int main() {
    using eez::daily::CanonicalPrefixCode;
    std::mt19937 g(108203);
    for (int t = 0; t < 8900; ++t) {
        std::vector<unsigned> length(g() % 65);
        if (t % 2) for (auto& k : length) k = g() % 13;
        else {
            // A multiset of valid leaf lengths via splitting and then discarding leaves.
            std::vector<unsigned> leaves{1, 1};
            while (leaves.size() < length.size()) {
                const auto j = g() % leaves.size();
                if (leaves[j] == 12) continue;
                ++leaves[j];
                leaves.push_back(leaves[j]);
            }
            for (std::size_t j = 0; j < length.size(); ++j) if (g() % 4) length[j] = leaves[j];
            std::shuffle(length.begin(), length.end(), g);
        }
        std::vector<std::size_t> active;
        unsigned sum = 0;
        for (std::size_t i = 0; i < length.size(); ++i) if (length[i]) {
            sum += 1u << (12 - length[i]);
            active.push_back(i);
        }
        try {
            const CanonicalPrefixCode code(length);
            assert(sum <= (1u << 12));
            std::stable_sort(active.begin(), active.end(), [&](auto a, auto b) { return length[a] < length[b]; });
            unsigned point = 0;
            for (auto i : active) {
                const auto c = code.code(i);
                assert(c && c->length == length[i] && c->value == (point >> (12 - length[i])));
                point += 1u << (12 - length[i]);
            }
            std::vector<std::size_t> message;
            if (!active.empty()) for (unsigned j = 0, n = g() % 80; j < n; ++j)
                message.push_back(active[g() % active.size()]);
            const auto bits = code.encode(message);
            assert(code.decode(bits.bytes, bits.bits) == message);
            if (bits.bits > 0 && message.size() == 1 && length[message[0]] > 1)
                assert(!code.decode(bits.bytes, bits.bits - 1));
        } catch (const std::invalid_argument&) {
            assert(sum > (1u << 12));
        }
    }
    {
        const unsigned a[]{63, 1, 0};
        const CanonicalPrefixCode code(a);
        auto c = code.code(0);
        assert(c && c->length == 63 && c->value == (std::uint64_t{1} << 62));
        assert(!code.code(2));
        const std::size_t v[]{1, 0, 1, 0, 0};
        const auto data = code.encode(v);
        assert(code.decode(data.bytes, data.bits) == (std::vector<std::size_t>{1, 0, 1, 0, 0}));
        const std::uint8_t bad[]{0b11000000};
        assert(!code.decode(bad, 2) && !code.decode(bad, 9));
    }
}

#include "../daily/data-structure/PersistentXorTrie.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::PersistentXorTrie;

int main() {
    std::mt19937_64 rng(3087);
    for (int batch = 0; batch < 700; ++batch) {
        using Trie = PersistentXorTrie<6>;
        Trie trie;
        std::vector<Trie::Version> versions{trie.empty()};
        std::vector<std::vector<std::uint64_t>> sets(1);
        for (int t = 0; t < 300; ++t) {
            const auto at = t % 2 ? versions.size() - 1 : rng() % versions.size();
            auto v = versions[at];
            auto s = sets[at];
            const auto old = trie.storage_nodes();
            auto x = rng() % 64;
            if (rng() % 3 == 0) {
                v = trie.xor_all(v, x);
                for (auto& y : s) y ^= x;
                assert(old == trie.storage_nodes());
            } else if (!s.empty() && rng() % 3 == 0) {
                x = s[rng() % s.size()];
                const auto amount = 1 + rng() % std::count(s.begin(), s.end(), x);
                v = trie.erase(v, x, amount);
                for (std::uint64_t i = 0; i < amount; ++i)
                    s.erase(std::find(s.begin(), s.end(), x));
            } else {
                const auto amount = rng() % 5;
                v = trie.insert(v, x, amount);
                s.insert(s.end(), amount, x);
            }
            assert(trie.storage_nodes() - old <= 7);
            versions.push_back(v);
            sets.push_back(s);
            for (auto id : {versions.size() - 1, rng() % versions.size()}) {
                auto a = sets[id];
                const auto mask = rng() % 64, bound = rng() % 81;
                auto w = versions[id];
                assert(trie.size(w) == a.size());
                assert(trie.count(w, x) == std::count(a.begin(), a.end(), x));
                const auto less = std::count_if(a.begin(), a.end(), [=](auto y) {
                    return (y ^ mask) < bound;
                });
                assert(trie.count_below(w, bound, mask) == less);
                std::sort(a.begin(), a.end(), [=](auto l, auto r) { return (l ^ mask) < (r ^ mask); });
                const auto rank = a.empty() ? 0 : rng() % a.size();
                if (!a.empty()) assert(trie.kth(w, rank, mask) == a[rank]);
                assert(!trie.kth(w, a.size(), mask));
            }
        }
    }
    {
        using Trie = PersistentXorTrie<>;
        Trie trie, foreign;
        constexpr auto M = std::numeric_limits<Trie::Key>::max();
        constexpr auto N = std::numeric_limits<Trie::Count>::max();
        auto a = trie.insert(trie.empty(), M, N);
        auto b = trie.xor_all(a, M);
        assert(trie.kth(a, N - 1) == M && trie.kth(b, N - 1) == 0);
        assert(trie.count_below(a, M) == 0 && trie.count_below(a, M, M) == N);
        assert(trie.count(b, 0) == N && trie.count(a, 0) == 0);
        auto c = trie.erase(b, 0, N - 1);
        assert(trie.size(c) == 1 && trie.kth(c, 0) == 0);
        const auto old = trie.storage_nodes();
        auto d = trie.erase(c, 0);
        assert(!trie.kth(d, 0) && old == trie.storage_nodes());
        bool threw = false;
        try { (void)trie.insert(a, 1); } catch (const std::overflow_error&) { threw = true; }
        assert(threw && old == trie.storage_nodes());
        threw = false;
        try { (void)trie.erase(a, 0); } catch (const std::invalid_argument&) { threw = true; }
        assert(threw && old == trie.storage_nodes());
        threw = false;
        try { (void)foreign.size(a); } catch (const std::invalid_argument&) { threw = true; }
        assert(threw);
    }
    {
        PersistentXorTrie<1> trie;
        auto v = trie.insert(trie.empty(), 1);
        assert(trie.count_below(v, 2) == 1 && trie.kth(v, 0, 1) == 1);
        bool threw = false;
        try { (void)trie.xor_all(v, 2); } catch (const std::out_of_range&) { threw = true; }
        assert(threw);
    }
    {
        using Trie = PersistentXorTrie<30>;
        Trie trie(100000 * 31);
        auto v = trie.empty();
        std::vector<Trie::Version> history{v};
        for (std::uint64_t i = 0; i < 100000; ++i) {
            v = trie.insert(v, i);
            history.push_back(v);
        }
        assert(trie.storage_nodes() == 100000 * 31);
        for (std::size_t i = 1; i <= 100000; i += 113) {
            auto w = trie.xor_all(history[i], (1U << 30) - 1);
            assert(trie.size(w) == i && trie.kth(history[i], i - 1) == i - 1);
            assert(trie.kth(w, i - 1) == (1U << 30) - 1);
        }
    }
}

#include "../daily/string/ShortestCommonSupersequenceIndex.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string_view>

using namespace eez::daily;
using Word = std::vector<int>;

static bool embeds(const Word& text, const Word& pattern) {
    auto cursor = pattern.begin();
    for (int v : text)
        if (cursor != pattern.end() && *cursor == v) ++cursor;
    return cursor == pattern.end();
}

static std::vector<Word> enumeration(const Word& a, const Word& b, int alphabet) {
    std::vector<Word> good;
    for (std::size_t len = std::max(a.size(), b.size()); good.empty(); ++len) {
        Word word(len);
        const auto generate = [&](auto&& self, std::size_t i) -> void {
            if (i == len) {
                if (embeds(word, a) && embeds(word, b)) good.push_back(word);
                return;
            }
            for (int c = 0; c < alphabet; ++c) {
                word[i] = c;
                self(self, i + 1);
            }
        };
        generate(generate, 0);
    }
    return good;
}

static void verify(const Word& a, const Word& b, int alphabet, bool reverse) {
    const auto cmp = [=](int x, int y) { return reverse ? x > y : x < y; };
    const ShortestCommonSupersequenceIndex index(a, b, cmp);
    for (auto i = a.begin(); i <= a.end(); ++i) {
        for (auto j = b.begin(); j <= b.end(); ++j) {
            auto good = enumeration(Word(i, a.end()), Word(j, b.end()), alphabet);
            if (reverse) std::reverse(good.begin(), good.end());
            const auto x = i - a.begin(), y = j - b.begin();
            assert(index.length(x, y) == good.front().size());
            const auto count = index.count(x, y);
            assert(!count.saturated && count.value == good.size());
            for (std::size_t k = 0; k < good.size(); ++k)
                assert(index.kth(k, x, y) == good[k]);
            assert(!index.kth(good.size(), x, y));
            if (j == b.end()) break;
        }
        if (i == a.end()) break;
    }
}

static Word text(std::string_view s) { return Word(s.begin(), s.end()); }

int main() {
    for (int x = 1; x < 32; ++x) {
        Word a;
        for (int t = x; t > 1; t >>= 1) a.push_back(t & 1);
        for (int y = 1; y < 32; ++y) {
            Word b;
            for (int t = y; t > 1; t >>= 1) b.push_back(t & 1);
            verify(a, b, 2, (x + y) % 2);
        }
    }
    std::mt19937 rng(441092);
    for (int t = 0; t < 2100; ++t) {
        Word a(rng() % 5), b(rng() % 5);
        for (int& c : a) c = rng() % 3;
        for (int& c : b) c = rng() % 3;
        verify(a, b, 3, t % 2);
    }
    const ShortestCommonSupersequenceIndex sample1(text("abac"), text("cab"));
    assert(sample1.length() == 5 && sample1.kth(0) == text("cabac"));
    const ShortestCommonSupersequenceIndex sample2(text("aaaaaaaa"), text("aaaaaaaa"));
    assert(sample2.count().value == 1 && sample2.kth(0) == text("aaaaaaaa"));
    const ShortestCommonSupersequenceIndex eq(Word{11, 22}, Word{13, 25},
        [](int a, int b) { return a / 10 < b / 10; });
    assert((eq.kth(0) == Word{11, 22}));
    bool caught = false;
    try { (void) eq.count(3); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);

    const ShortestCommonSupersequenceIndex wide(Word(34, 0), Word(34, 1));
    constexpr auto max = std::numeric_limits<std::uint64_t>::max();
    assert(wide.length() == 68 && wide.count().saturated && wide.count().value == max);
    assert(wide.count(1, 0).value == 14226520737620288370ULL && !wide.count(1, 0).saturated);
    const auto u = wide.kth(max), v = wide.kth(max - 1);
    assert(u && v && *u > *v);
    assert(u->front() == 1 && std::count(u->begin(), u->end(), 0) == 34);
    assert(!wide.kth(wide.count(1, 0).value, 1, 0));

    const ShortestCommonSupersequenceIndex stress(Word(1000, 4), Word(1100, 3));
    assert(stress.length() == 2100 && stress.count().saturated);
    const auto first = stress.kth(0);
    assert(first && std::is_sorted(first->begin(), first->end()));
}

#include "../daily/string/SuffixPrefixOverlapIndex.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
using Row = std::vector<std::size_t>;

static std::size_t brute(std::string_view a, std::string_view b) {
    for (auto k = std::min(a.size(), b.size()); k > 0; --k)
        if (a.substr(a.size()-k) == b.substr(0,k)) return k;
    return 0;
}

static void verify(const std::vector<std::string>& dict, const std::string& target) {
    const std::vector<std::string_view> words(dict.begin(),dict.end());
    const SuffixPrefixOverlapIndex idx(words);
    assert(idx.size() == words.size());
    const auto oracle = [&](std::string_view x) {
        Row r;
        for (const auto y : words) r.push_back(brute(x,y));
        return r;
    };
    for (std::size_t i = 0; i < words.size(); ++i) {
        const auto want = oracle(words[i]);
        assert(idx.overlaps(i) == want && idx.overlaps(words[i]) == want);
    }
    assert(idx.overlaps(target) == oracle(target));
    assert(idx.overlaps("") == Row(words.size()));
    bool caught = false;
    try { (void) idx.overlaps(words.size()); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);
}

int main() {
    verify({}, "");
    verify({ "", "aba", "abaab", "aba", "baa", "bb", "" }, "bababaab");
    verify({ std::string("\0\xff\x80",3), std::string("\xff\x80",2), "" },
           std::string("hello\0\xff\x80",8));
    std::mt19937 rng(470905);
    for (int t = 0; t < 4800; ++t) {
        std::vector<std::string> dict;
        const unsigned size = rng() % 22;
        const unsigned alphabet = 1 + rng() % 9;
        const auto word = [&](unsigned max) {
            std::string s(rng() % (max + 1), '\0');
            for (char& c : s)
                c = static_cast<char>(t % 3 ? rng() % alphabet : rng() % 256);
            return s;
        };
        for (unsigned i = 0; i < size; ++i) {
            if (i && t % 4 == 0) dict.push_back(dict[rng() % i]);
            else if (i && t % 4 == 1) dict.push_back(dict[rng() % i] + word(6));
            else dict.push_back(word(25));
        }
        verify(dict, word(100));
    }
    const std::string deep(100000, 'x');
    std::vector<std::string_view> tails;
    tails.reserve(4500);
    for (std::size_t i = 0; i < 4500; ++i)
        tails.emplace_back(deep.data(), i % 64);
    SuffixPrefixOverlapIndex shallow(tails);
    const auto row = shallow.overlaps(deep);
    for (std::size_t i = 0; i < tails.size(); ++i)
        assert(row[i] == tails[i].size());
    const std::string_view single[]{deep};
    const SuffixPrefixOverlapIndex large(single);
    assert(large.overlaps(std::size_t(0)) == Row{deep.size()});
    assert(large.overlaps(deep + 'y') == Row{0});
}

#include "../daily/string/DynamicDictionaryOccurrences.hpp"
#include "../daily/string/LexicographicConcatenationView.hpp"
#include "../daily/string/MinimumUniqueAbbreviation.hpp"
#include "../daily/string/ShortestAbsentSubstring.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::string word(std::mt19937& g, unsigned n, unsigned k, unsigned base = 0) {
    std::string s(n, '\0');
    for (auto& c : s) c = char(base + g() % k);
    return s;
}

static std::uint64_t count(std::string_view text, const std::map<std::string, std::size_t>& active) {
    std::uint64_t out = 0;
    for (const auto& [word, k] : active)
        for (std::size_t i = 0; i + word.size() <= text.size(); ++i)
            if (text.substr(i, word.size()) == word) out += k;
    return out;
}

static std::optional<std::string> missing(std::string_view text, std::string alpha) {
    const auto unsigned_less = [](unsigned char a, unsigned char b) { return a < b; };
    std::sort(alpha.begin(), alpha.end(), unsigned_less);
    alpha.erase(std::unique(alpha.begin(), alpha.end()), alpha.end());
    if (alpha.empty()) return std::nullopt;
    std::vector<std::string> q{""};
    for (std::size_t j = 0; j < q.size(); ++j) {
        if (text.find(q[j]) == std::string_view::npos) return q[j];
        const auto w = q[j];
        for (char c : alpha) q.push_back(w + c);
    }
    return std::nullopt;
}

static std::string stringify(std::string_view target, std::uint32_t keep) {
    std::string out;
    for (std::size_t j = 0; j < target.size();) {
        if (keep >> j & 1) out += target[j++];
        else {
            const auto start = j++;
            while (j < target.size() && !(keep >> j & 1)) ++j;
            out += std::to_string(j - start);
        }
    }
    return out;
}

static std::optional<UniqueAbbreviation> abbrev_oracle(std::string_view text,
                                                       std::span<const std::string_view> words) {
    std::optional<UniqueAbbreviation> best;
    for (std::uint32_t keep = 0; keep < (1u << text.size()); ++keep) {
        bool works = true;
        for (auto w : words) if (w.size() == text.size()) {
            bool distinct = false;
            for (std::size_t j = 0; j < text.size(); ++j)
                if ((keep >> j & 1) && text[j] != w[j]) distinct = true;
            if (!distinct) { works = false; break; }
        }
        if (works) {
            auto w = stringify(text, keep);
            if (!best || w.size() < best->text.size()) best = UniqueAbbreviation{keep, std::move(w)};
        }
    }
    return best;
}

int main() {
    std::mt19937 g(381902);
    for (int t = 0; t < 780; ++t) {
        const unsigned offset = t % 2 ? 250 : 0;
        ByteDynamicDictionaryOccurrences dict;
        std::map<std::string, std::size_t> active;
        for (int step = 0; step < 122; ++step) {
            auto w = word(g, 1 + g() % 5, 3, offset);
            if (g() % 3 == 0) {
                const auto it = active.find(w);
                assert(dict.erase(w) == (it != active.end()));
                if (it != active.end() && !--it->second) active.erase(it);
            } else {
                dict.insert(w);
                ++active[w];
            }
            if (step % 29 == 0) dict.compact();
            const auto text = word(g, g() % 27, 3, offset);
            assert(dict.count(text) == count(text, active));
        }
    }
    {
        DynamicDictionaryOccurrences dict;
        const std::string text(100000, 'a');
        for (int k = 0; k < 20000; ++k) dict.insert("aaaa");
        assert(dict.count(text) == 1999940000);
        for (int k = 0; k < 19999; ++k) assert(dict.erase("aaaa"));
        assert(dict.count(text) == 99997);
        dict.compact();
        assert(dict.count(text) == 99997);
    }
    for (int t = 0; t < 14500; ++t) {
        const unsigned base = t % 2 ? 249 : 0;
        const auto s = word(g, g() % 30, g() % 6 + 1, base), a = word(g, g() % 9, g() % 6 + 1, base);
        assert(shortest_absent_substring(s, a) == missing(s, a));
    }
    for (int t = 0; t < 4200; ++t) {
        const auto target = word(g, g() % 10, 4, t % 2 ? '0' : 250);
        std::vector<std::string> words(g() % 11);
        std::vector<std::string_view> view;
        for (auto& w : words) {
            w = word(g, g() % 3 ? target.size() : g() % 11, 4, t % 2 ? '0' : 250);
            view.emplace_back(w);
        }
        const auto actual = minimum_unique_abbreviation(target, view), expected = abbrev_oracle(target, view);
        assert(actual.has_value() == expected.has_value());
        if (actual) assert(actual->keep_mask == expected->keep_mask && actual->text == expected->text);
    }
    {
        const std::string target(22, 'a'), different = "b" + target.substr(1);
        const std::string_view words[]{different};
        const auto best = minimum_unique_abbreviation(target, words);
        assert(best && best->keep_mask == 1 && best->text == "a21");
    }
    for (int t = 0; t < 2600; ++t) {
        std::vector<std::string> words(g() % 8);
        std::vector<std::string_view> view;
        for (auto& w : words) { w = word(g, g() % 7, 4, t % 2 ? 250 : 0); view.emplace_back(w); }
        std::vector<std::size_t> p(words.size());
        std::iota(p.begin(), p.end(), 0);
        std::optional<std::string> low, high;
        do {
            std::string s;
            for (auto i : p) s += words[i];
            if (!low || s < *low) low = s;
            if (!high || s > *high) high = s;
        } while (std::next_permutation(p.begin(), p.end()));
        for (const bool descending : {false, true}) {
            const LexicographicConcatenationView index(view, descending);
            const auto& s = descending ? *high : *low;
            assert(index.size() == s.size() && index.slice(0, index.size()) == s);
            for (std::size_t i = 0; i < s.size(); ++i) assert(index.at(i) == static_cast<unsigned char>(s[i]));
            for (int j = 0; j < 10; ++j) {
                auto a = g() % (s.size() + 1), b = g() % (s.size() + 1);
                if (a > b) std::swap(a, b);
                assert(index.slice(a, b) == s.substr(a, b - a));
            }
            const auto order = index.order();
            std::size_t end = 0;
            for (const auto& [l, r] : index.groups()) {
                assert(l == end && l < r && r <= order.size());
                for (std::size_t j = l + 1; j < r; ++j) {
                    const auto a = order[j - 1], b = order[j];
                    assert(a < b && words[a] + words[b] == words[b] + words[a]);
                    assert(words[a].empty() == words[b].empty());
                }
                end = r;
            }
            assert(end == words.size());
        }
    }
    {
        const std::string s(240000, char(250));
        const auto absent = shortest_absent_substring(s, s.substr(0, 1));
        assert(absent && absent->size() == 240001);
        const std::string_view alpha[]{s, s};
        const LexicographicConcatenationView concat(alpha);
        assert(concat.size() == 480000 && concat.slice(239999, 240002) == s.substr(0, 3));
    }
}

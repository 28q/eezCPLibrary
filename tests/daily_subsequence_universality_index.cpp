#include "../daily/string/SubsequenceUniversalityIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <string>
#include <string_view>
#include <vector>

static bool subsequence(std::string_view text, std::string_view p) {
    std::size_t n = 0;
    for (char c : text) if (n < p.size() && p[n] == c) ++n;
    return n == p.size();
}
static std::size_t brute(std::string_view text, std::string_view alpha) {
    std::vector<std::string> q{""};
    for (std::size_t j = 0; j < q.size(); ++j) {
        const auto p = q[j];
        if (!subsequence(text, p)) return p.size() - 1;
        for (char c : alpha) q.push_back(p + c);
    }
    return 0;
}
int main() {
    std::mt19937 g(16822);
    for (int t = 0; t < 9000; ++t) {
        const unsigned base = t % 2 ? 250 : 0;
        std::string alphabet;
        for (unsigned i = 0, n = 1 + g() % 4; i < n; ++i) alphabet.push_back(char(base + i));
        std::string s(g() % 19, '\0');
        for (auto& x : s) x = char(base + g() % 5);
        const eez::daily::SubsequenceUniversalityIndex index(s, alphabet + alphabet);
        for (int rep = 0; rep < 15; ++rep) {
            auto l = g() % (s.size() + 1), r = g() % (s.size() + 1);
            if (l > r) std::swap(l, r);
            const auto text = std::string_view(s).substr(l, r - l);
            const auto count = brute(text, alphabet);
            const auto witness = index.witness(l, r);
            assert(index.query(l, r) == count && witness.size() == count + 1 && !subsequence(text, witness));
            for (char c : witness) assert(alphabet.find(c) != alphabet.npos);
        }
    }
    {
        bool bad = false;
        try { (void)eez::daily::SubsequenceUniversalityIndex("ab", ""); }
        catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
        std::string s;
        for (int i = 0; i < 140000; ++i) s += "abc";
        const eez::daily::SubsequenceUniversalityIndex index(s, "cba");
        assert(index.query(0, s.size()) == 140000);
        assert(index.query(1, s.size()) == 139999);
        assert(index.witness(0, s.size()) == std::string(140000, 'c') + "a");
    }
}

#include "../daily/algorithm/SingleSequenceSplice.hpp"
#include <cassert>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace eez::daily;
using Bounds = std::optional<std::pair<std::size_t,std::size_t>>;

static std::vector<std::string> words(int base, int max_len) {
    std::vector<std::string> all{""};
    for (std::size_t i = 0; i < all.size(); ++i) {
        const auto w = all[i];
        if (static_cast<int>(w.size()) < max_len)
            for (int x = 0; x < base; ++x) all.push_back(w + char('a' + x));
    }
    return all;
}
static void oracle(const std::string& p, const std::string& q) {
    Bounds gaps;
    if (q.size() <= p.size()) {
        const auto d = p.size() - q.size();
        for (std::size_t g = 0; g <= q.size(); ++g) {
            auto edit = p;
            edit.erase(g,d);
            if (edit == q) {
                if (!gaps) gaps = std::pair{g,g};
                else { assert(g == gaps->second + 1); gaps->second = g; }
            }
        }
    }
    assert(single_block_deletion_positions(p,q) == gaps);
    assert(single_block_insertion_positions(q,p) == gaps);
    if (gaps) for (auto g = gaps->first; g <= gaps->second; ++g) {
        auto edit = q;
        edit.insert(g,p,g,p.size()-q.size());
        assert(edit == p);
    }
    const auto boxes = single_element_moves(p,q);
    if (p != q) assert(boxes.size() <= 2);
    if (p.size() != q.size()) { assert(boxes.empty()); return; }
    const auto n = p.size();
    std::vector<int> expected(n*n), got(n*n);
    for (std::size_t i = 0; i < n; ++i) for (std::size_t j = 0; j < n; ++j) {
        auto edit = p;
        char x = edit[i];
        edit.erase(i,1);
        edit.insert(j,1,x);
        expected[i*n+j] = edit == q;
    }
    for (auto b : boxes) {
        assert(b.removed_first <= b.removed_last && b.removed_last < n);
        assert(b.final_first <= b.final_last && b.final_last < n);
        for (auto i = b.removed_first; i <= b.removed_last; ++i)
            for (auto j = b.final_first; j <= b.final_last; ++j) ++got[i*n+j];
    }
    assert(got == expected);  // includes disjointness
}
int main() {
    std::size_t cases = 0;
    for (auto [alphabet,depth] : {std::pair{2,7}, std::pair{3,5}}) {
        const auto seqs = words(alphabet, depth);
        for (const auto& p : seqs) for (const auto& q : seqs) { oracle(p,q); ++cases; }
    }
    // Many duplicate witnesses are retained compactly without N^2 output.
    std::string p(200000,'a'), q = p;
    p[99999] = q[100000] = 'b';
    auto boxes = single_element_moves(p,q);
    assert(boxes.size() == 2);
    auto a = boxes[0], b = boxes[1];
    assert(a.removed_first == 99999 && a.removed_last == 99999 &&
           a.final_first == 100000 && a.final_last == 100000);
    assert(b.removed_first == 100000 && b.removed_last == p.size()-1 &&
           b.final_first == 0 && b.final_last == 99999);
    q[100000] = 'a'; q[150000] = 'b';
    assert(single_element_moves(p,q).size() == 1);
    std::cout << cases << " source/target pairs\n";
}

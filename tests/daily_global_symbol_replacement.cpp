#include "../daily/string/GlobalSymbolReplacementPlan.hpp"
#include <algorithm>
#include <cstdint>
#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

static int encode(const std::vector<int>& a, int k) {
    int t = 0;
    for (int x : a) t = t*k+x;
    return t;
}
static void check(std::uint64_t& cases, int k, int len, bool canonical) {
    int states = 1;
    for (int i = 0; i < len; ++i) states *= k;
    std::vector<std::vector<int>> s(states, std::vector<int>(len)), edge(states);
    for (int v = 0; v < states; ++v) {
        int q = v;
        for (int j = len; j-- > 0;) { s[v][j] = q % k; q /= k; }
        // Literal operation, independent of any functional graph or schedule.
        for (int x = 0; x < k; ++x) for (int y = 0; y < k; ++y) if (x != y) {
            auto tmp = s[v]; std::replace(tmp.begin(), tmp.end(), x, y);
            const int next = encode(tmp,k);
            if (next != v) edge[v].push_back(next);
        }
    }
    std::vector<int> initial(len);
    for (int i = 0; i < len; ++i) initial[i] = i;
    for (int v = 0; v < states; ++v) {
        if (canonical && s[v] != initial) continue;
        std::vector<int> dist(states, -1);
        dist[v] = 0;
        std::queue<int> queue;
        queue.push(v);
        while (!queue.empty()) {
            int x = queue.front(); queue.pop();
            for (int y : edge[x]) if (dist[y] < 0) {
                dist[y] = dist[x]+1;
                queue.push(y);
            }
        }
        for (int y = 0; y < states; ++y) {
            const auto p = eez::daily::global_symbol_replacement_plan(s[v], s[y], k);
            assert(p.has_value() == (dist[y] >= 0));
            if (p) {
                assert(static_cast<int>(p->size()) == dist[y]);
                auto tmp = s[v];
                for (auto [a,b] : *p) {
                    assert(0 <= a && a < k && 0 <= b && b < k && a != b);
                    assert(std::find(tmp.begin(), tmp.end(), a) != tmp.end());
                    std::replace(tmp.begin(), tmp.end(), a, b);
                }
                assert(tmp == s[y]);
            }
            ++cases;
        }
    }
}
int main() {
    using eez::daily::global_symbol_replacement_plan;
    std::uint64_t cases = 0;
    for (int k = 1; k <= 4; ++k) for (int n = 0; n <= 4; ++n)
        check(cases, k, n, false);
    // Every mapping from s distinct source symbols into an alphabet of size 5.
    for (int s = 0; s <= 5; ++s) check(cases, 5, s, true);
    assert(!global_symbol_replacement_plan("a", "b", "abbb"));
    assert(!global_symbol_replacement_plan("a", "c", "ab"));
    assert(!global_symbol_replacement_plan("aa", "ab", "abc"));
    assert(!global_symbol_replacement_plan("a", "ab", "ab"));
    assert(!global_symbol_replacement_plan("ab", "ba", "ab"));
    assert(global_symbol_replacement_plan("", "", "")->empty());
    std::string bytes("\0\xFF",2), target(bytes.rbegin(), bytes.rend()), alphabet = bytes+"x";
    const auto p = global_symbol_replacement_plan(bytes, target, alphabet);
    assert(p && p->size() == 3);
    for (auto [a,b] : *p) std::replace(bytes.begin(), bytes.end(), a, b);
    assert(bytes == target);
    const std::vector<int> empty, bad{-1}, too_big{3};
    assert(!global_symbol_replacement_plan(empty,empty,-1));
    assert(!global_symbol_replacement_plan(bad,bad,3));
    assert(!global_symbol_replacement_plan(too_big,too_big,3));
    // No initially empty label. First solve a branch entering cycle (0,1)
    // and its chain; the vacated leaf is then recycled for two pure cycles.
    std::string s = "abcdefgh", t = "baacfehg";
    const auto mixed = global_symbol_replacement_plan(s,t,s);
    assert(mixed && mixed->size()==10);
    for (auto [a,b] : *mixed) std::replace(s.begin(), s.end(), a, b);
    assert(s == t);
    constexpr int n = 100000;
    std::vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) { a[i] = i; b[i] = std::min(n-1,i+1); }
    const auto chain = global_symbol_replacement_plan(a,b,n);
    assert(chain && chain->size() == n-1);
    for (int i = 0; i < n-1; ++i) {
        assert((*chain)[i].first == n-2-i && (*chain)[i].second == n-1-i);
    }
    std::cout << cases << " explicit BFS pairs; all reachable shortest schedules replayed\n";
}

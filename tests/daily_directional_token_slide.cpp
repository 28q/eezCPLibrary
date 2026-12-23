#include "../daily/string/DirectionalTokenSlide.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

namespace {
int code(const std::string& s) {
    int v = 0;
    for (char c : s) v = v * 3 + (c == '_' ? 0 : (c == 'L' ? 1 : 2));
    return v;
}
void replay(std::string cur, const std::string& dst, const eez::daily::DirectionalTokenSlidePlan& p) {
    std::uint64_t units = 0;
    std::vector<int> ids(cur.size());
    std::vector<bool> used(cur.size());
    for (int i = 0; i < int(cur.size()); ++i) ids[i] = i;
    for (auto [pos,to] : p.runs) {
        assert(pos < cur.size() && to < cur.size() && pos != to);
        assert(!used[ids[pos]]);
        used[ids[pos]] = true;
        while (pos != to) {
            auto next = pos < to ? pos + 1 : pos - 1;
            assert(cur[next] == '_' && cur[pos] == (pos < to ? 'R' : 'L'));
            std::swap(cur[pos], cur[next]);
            std::swap(ids[pos], ids[next]);
            pos = next;
            ++units;
        }
    }
    assert(cur == dst && units == p.moves);
}
}
int main() {
    using namespace eez::daily;
    std::uint64_t checked = 0;
    for (int n = 0, count = 1; n <= 6; ++n, count *= 3) {
        std::vector<std::string> s(count, std::string(n, '_'));
        std::vector<std::vector<int>> edges(count);
        for (int v = 0; v < count; ++v) {
            int t = v;
            for (int j = n; j-- > 0;) {
                s[v][j] = "_LR"[t % 3];
                t /= 3;
            }
            for (int j = 1; j < n; ++j) {
                std::string tmp = s[v];
                auto adjacent = tmp.substr(j-1, 2);
                if (adjacent != "_L" && adjacent != "R_") continue;
                std::swap(tmp[j-1], tmp[j]);
                edges[v].push_back(code(tmp));
            }
        }
        for (int a = 0; a < count; ++a) {
            std::vector<int> dist(count, -1);
            std::queue<int> q;
            q.push(a);
            dist[a] = 0;
            while (!q.empty()) {
                auto v = q.front(); q.pop();
                for (auto z : edges[v]) if (dist[z] < 0) {
                    dist[z] = dist[v] + 1;
                    q.push(z);
                }
            }
            for (int b = 0; b < count; ++b) {
                const auto d = directional_token_slide_distance(s[a],s[b]);
                const auto p = directional_token_slide_plan(s[a],s[b]);
                assert(d.has_value() == (dist[b] >= 0) && p.has_value() == d.has_value());
                if (d) {
                    assert(*d == static_cast<std::uint64_t>(dist[b]) && p->moves == *d);
                    replay(s[a],s[b],*p);
                }
                ++checked;
            }
        }
    }
    assert(checked == 597871);
    assert(!directional_token_slide_plan("R_", "R"));
    assert(!directional_token_slide_distance("L?", "L?"));
    assert(!directional_token_slide_plan("_", "?"));
    assert(!directional_token_slide_plan("?", "_"));
    // The uncompressed witness would contain ten billion steps.
    std::string r(100000, 'R'), holes(100000, '_');
    const auto large = directional_token_slide_plan(r + holes, holes + r);
    assert(large && large->moves == UINT64_C(10000000000) && large->runs.size() == r.size());
    assert(large->runs.front().from == 99999 && large->runs.front().to == 199999);
    assert(large->runs.back().from == 0 && large->runs.back().to == 100000);
    assert(directional_token_slide_distance(r + holes, holes + r) == large->moves);
    std::cout << checked << " exhaustive source/target pairs, all reachable witnesses replayed\n";
}

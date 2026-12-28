#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumColorContactRing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumColorContactRing.hpp.html
#include <algorithm>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<unsigned, std::vector<int>> minimum_color_contact_ring(std::span<const int> a) {
    if (a.size() > 1000000)
        throw std::length_error("balls");
    std::map<int, unsigned> m;
    for (int c : a)
        ++m[c];
    std::vector<int> name;
    std::vector<unsigned> cnt;
    for (auto [c, k] : m) {
        name.push_back(c);
        cnt.push_back(k);
    }
    unsigned d = static_cast<unsigned>(cnt.size());
    if (d < 2)
        return {0, std::vector<int>(a.begin(), a.end())};
    std::vector<int> z;
    z.reserve(a.size());
    if (a.size() < 2 * d - 2) {
        for (unsigned i = 0; i < d; ++i)
            z.insert(z.end(), cnt[i], name[i]);
        return {d, std::move(z)};
    }
    unsigned left = d - 2;
    std::vector<unsigned> deg(d, 1), code, leaf;
    for (unsigned i = 0; i < d; ++i) {
        auto t = std::min(left, cnt[i] - 1);
        left -= t;
        deg[i] += t;
        cnt[i] -= deg[i];
        code.insert(code.end(), t, i);
    }
    for (unsigned i = 0; i < d; ++i)
        if (deg[i] == 1)
            leaf.push_back(i);
    std::vector<std::vector<unsigned>> g(d);
    auto edge = [&](unsigned i, unsigned j) {
        g[i].push_back(j);
        g[j].push_back(i);
    };
    for (unsigned i : code) {
        auto j = leaf.back();
        leaf.pop_back();
        edge(i, j);
        if (--deg[i] == 1)
            leaf.push_back(i);
    }
    edge(leaf[0], leaf[1]);
    std::vector<std::pair<unsigned, unsigned>> st{{0, d}};
    std::vector<unsigned> pos(d);
    auto emit = [&](unsigned u) {
        z.insert(z.end(), cnt[u] + 1, name[u]);
        cnt[u] = 0;
    };
    while (!st.empty()) {
        auto [u, p] = st.back();
        if (pos[u] == g[u].size()) {
            st.pop_back();
            if (!st.empty())
                emit(u);
            continue;
        }
        auto v = g[u][pos[u]++];
        if (v == p)
            continue;
        emit(u);
        st.emplace_back(v, u);
    }
    return {d - 1, std::move(z)};
}
} // namespace eez::daily

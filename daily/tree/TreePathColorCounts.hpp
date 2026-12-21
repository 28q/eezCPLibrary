#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathColorCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathColorCounts.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// answer[c]: count unoriented paths containing at least one vertex of color c.
inline std::vector<long long> tree_path_color_counts(
    std::span<const int> color,std::span<const std::pair<int,int>> edges,
    int color_count,bool include_singletons = true) {
    if (color_count < 0) throw std::invalid_argument("negative number of colors");
    if (color.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("tree path color counts size");
    const int n = static_cast<int>(color.size());
    for (int c : color) if (c < 0 || c >= color_count)
        throw std::out_of_range("tree path color ID");
    std::vector<std::vector<int>> graph(n);
    for (auto [u,v] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("tree path color endpoint");
        graph[u].push_back(v); graph[v].push_back(u);
    }
    auto pairs = [&](int s) { return 1LL*s*(static_cast<long long>(s)+(include_singletons ? 1 : -1))/2; };
    struct Frame {
        int vertex,parent,size,before,before_child = 0;
        std::size_t next = 0;
    };
    std::vector<Frame> stack;
    std::vector<int> blocked(color_count), touched;
    std::vector<bool> used(n), seen_color(color_count);
    std::vector<long long> answer(color_count);
    auto enter = [&](int u,int p) {
        used[u] = true;
        const int c = color[u];
        if (!seen_color[c]) { seen_color[c] = true; touched.push_back(c); }
        stack.push_back({u,p,1,blocked[c]});
    };
    for (int r = 0; r < n; ++r) if (!used[r]) {
        enter(r,-1);
        int component = 0;
        while (!stack.empty()) {
            auto& f = stack.back();
            const int c = color[f.vertex];
            if (f.next < graph[f.vertex].size()) {
                const int v = graph[f.vertex][f.next++];
                if (v == f.parent) continue;
                if (used[v]) throw std::invalid_argument("expected a forest");
                f.before_child = blocked[c];
                enter(v,f.vertex);
                continue;
            }
            // From above f.vertex, its whole subtree is now blocked for color c.
            const int size = f.size;
            blocked[c] = f.before+size;
            stack.pop_back();
            if (stack.empty()) {
                component = size;
            } else {
                auto& p = stack.back();
                const int pc = color[p.vertex];
                // Only color-pc subtrees first encountered within this child
                // were newly blocked; their complement is one surviving component.
                answer[pc] -= pairs(size-(blocked[pc]-p.before_child));
                p.size += size;
            }
        }
        for (int c : touched) {
            answer[c] += pairs(component)-pairs(component-blocked[c]);
            blocked[c] = 0;
            seen_color[c] = false;
        }
        touched.clear();
    }
    return answer;
}

} // namespace eez::daily

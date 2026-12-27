#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchLitRoomAccess.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchLitRoomAccess.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct LitRoomState {
    std::vector<bool> lit, entered;
    std::vector<int> discovery;
};
inline LitRoomState switch_lit_room_access(const std::vector<std::vector<int>> &walk,
                                           const std::vector<std::vector<int>> &lights,
                                           std::span<const int> on, int start) {
    using namespace transport_detail;
    int n = size(walk.size());
    check(lights.size() == walk.size() && on.size() == walk.size() && 0 <= start && start < n);
    bits(on);
    for (auto *g : {&walk, &lights})
        for (auto &a : *g)
            for (int v : a)
                check(v >= 0 && v < n);
    LitRoomState a{std::vector<bool>(on.begin(), on.end()), std::vector<bool>(n), {}};
    std::vector<bool> access(n);
    access[start] = true;
    auto tryadd = [&](int v) {
        if (access[v] && a.lit[v] && !a.entered[v]) {
            a.entered[v] = true;
            a.discovery.push_back(v);
        }
    };
    tryadd(start);
    for (std::size_t i = 0; i < a.discovery.size(); ++i) {
        int u = a.discovery[i];
        for (int v : lights[u]) {
            a.lit[v] = true;
            tryadd(v);
        }
        for (int v : walk[u]) {
            access[v] = true;
            tryadd(v);
        }
    }
    return a;
}
} // namespace eez::daily

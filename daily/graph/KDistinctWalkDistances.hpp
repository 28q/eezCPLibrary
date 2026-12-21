#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KDistinctWalkDistances.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/KDistinctWalkDistances.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct DistinctWalkArc { int from,to; std::uint64_t length; };

class KDistinctWalkDistances {
    using W = std::uint64_t;
    using Id = std::size_t;
    static constexpr Id absent = std::numeric_limits<Id>::max();
    struct Label { W distance; Id prev,edge; };
    std::vector<std::vector<Id>> accepted;
    std::vector<Label> labels;

    void check(int v) const {
        if (v < 0 || static_cast<Id>(v) >= accepted.size())
            throw std::out_of_range("distinct walk distance vertex");
    }
public:
    KDistinctWalkDistances(int n,std::span<const DistinctWalkArc> arcs,int source,Id k) {
        if (n < 0) throw std::invalid_argument("negative distinct walk graph size");
        accepted.resize(n);
        check(source);
        std::vector<std::vector<Id>> graph(n);
        for (Id e = 0; e < arcs.size(); ++e) {
            const auto [u,v,w] = arcs[e];
            check(u); check(v);
            graph[u].push_back(e);
        }
        if (!k) return;
        struct Candidate { W distance; int vertex; Id prev,edge; };
        auto compare = [](const Candidate& a,const Candidate& b) { return a.distance > b.distance; };
        std::priority_queue<Candidate,std::vector<Candidate>,decltype(compare)> todo(compare);
        todo.push({0,source,absent,absent});
        while (!todo.empty()) {
            const auto [d,u,p,edge] = todo.top(); todo.pop();
            auto& row = accepted[u];
            if (row.size() == k || (!row.empty() && labels[row.back()].distance == d)) continue;
            const Id id = labels.size();
            row.push_back(id);
            labels.push_back({d,p,edge});
            for (Id e : graph[u]) {
                const auto [_,v,w] = arcs[e];
                if (accepted[v].size() < k && w <= std::numeric_limits<W>::max()-d)
                    todo.push({d+w,v,id,e});
            }
        }
    }
    Id count(int v) const { check(v); return accepted[v].size(); }
    std::optional<W> distance(int v,Id rank) const {
        check(v);
        if (rank >= accepted[v].size()) return std::nullopt;
        return labels[accepted[v][rank]].distance;
    }
    std::optional<std::vector<Id>> walk(int v,Id rank) const {
        check(v);
        if (rank >= accepted[v].size()) return std::nullopt;
        std::vector<Id> answer;
        for (Id a = accepted[v][rank]; labels[a].prev != absent; a = labels[a].prev)
            answer.push_back(labels[a].edge);
        std::reverse(answer.begin(),answer.end());
        return answer;
    }
};

} // namespace eez::daily

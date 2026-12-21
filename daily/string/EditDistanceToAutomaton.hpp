#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditDistanceToAutomaton.hpp
// https://28q.github.io/eezCPLibrary/daily/string/EditDistanceToAutomaton.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class EditDistanceToAutomaton {
public:
    enum class Operation { keep, replace, erase, insert };
    struct Edit { Operation operation; unsigned char byte; };
    struct Result { std::size_t cost; std::string accepted; std::vector<Edit> edits; };
private:
    using I = std::size_t;
    static constexpr auto none = std::numeric_limits<I>::max();
    struct Edge { I to; unsigned char byte; };
    std::vector<std::vector<Edge>> edges_;
    std::vector<bool> accept_;
    I start_;
public:
    EditDistanceToAutomaton(std::string_view alphabet, const std::vector<std::vector<int>>& transition,
                            I start, std::span<const I> accepting)
        : edges_(transition.size()), accept_(transition.size()), start_(start) {
        const I n = transition.size();
        if (start >= n) throw std::invalid_argument("automaton start out of range");
        std::array<bool, 256> seen{};
        for (unsigned char c : alphabet) {
            if (seen[c]) throw std::invalid_argument("repeated automaton symbol");
            seen[c] = true;
        }
        for (auto v : accepting) {
            if (v >= n) throw std::invalid_argument("accepting state out of range");
            accept_[v] = true;
        }
        for (I v = 0; v < n; ++v) {
            if (transition[v].size() != alphabet.size()) throw std::invalid_argument("transition shape");
            for (I k = 0; k < alphabet.size(); ++k) {
                const auto w = transition[v][k];
                if (w == -1) continue;
                if (w < 0 || I(w) >= n) throw std::invalid_argument("transition out of range");
                edges_[v].push_back({I(w), static_cast<unsigned char>(alphabet[k])});
            }
        }
    }

    std::optional<Result> query(std::string_view text, bool traceback = true) const {
        struct Previous { I from; Edit edit; };
        const auto n = text.size(), states = edges_.size();
        std::vector<I> distance;
        if (n == none || n + 1 > distance.max_size() / states)
            throw std::length_error("automaton edit product too large");
        const auto size = (n + 1) * states;
        distance.assign(size, none);
        std::vector<Previous> parent;
        if (traceback) parent.resize(size);
        std::deque<std::pair<I, I>> pending;
        distance[start_] = 0;
        pending.emplace_back(start_, 0);
        while (!pending.empty()) {
            const auto [u, d] = pending.front();
            pending.pop_front();
            if (distance[u] != d) continue;
            const I i = u / states, q = u % states;
            if (i == n && accept_[q]) {
                Result answer{d, {}, {}};
                if (!traceback) return answer;
                for (I x = u; x != start_; x = parent[x].from) {
                    const auto a = parent[x].edit;
                    answer.edits.push_back(a);
                    if (a.operation != Operation::erase) answer.accepted.push_back(static_cast<char>(a.byte));
                }
                std::reverse(answer.accepted.begin(), answer.accepted.end());
                std::reverse(answer.edits.begin(), answer.edits.end());
                return answer;
            }
            const auto relax = [&](I to, bool cost, Edit op) {
                if (d + cost >= distance[to]) return;
                distance[to] = d + cost;
                if (traceback) parent[to] = {u, op};
                if (cost) pending.emplace_back(to, d + 1);
                else pending.emplace_front(to, d);
            };
            if (i < n) relax(u + states, true, {Operation::erase, static_cast<unsigned char>(text[i])});
            for (const auto& [to, c] : edges_[q]) {
                relax(i * states + to, true, {Operation::insert, c});
                if (i < n) {
                    const bool match = static_cast<unsigned char>(text[i]) == c;
                    relax((i + 1) * states + to, !match, {match ? Operation::keep : Operation::replace, c});
                }
            }
        }
        return std::nullopt;
    }
};

} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestEventSeasonRankings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestEventSeasonRankings.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
struct SeasonRankingEvent {
    std::uint32_t weight;
    std::vector<std::string> finishers;
};
struct SeasonRankedAthlete {
    std::string name;
    std::uint64_t score;
    std::size_t rank;
};
inline std::vector<SeasonRankedAthlete> best_event_season_rankings(std::span<const std::uint32_t> points,
                                                                   std::span<const SeasonRankingEvent> events,
                                                                   std::size_t m) {
    using U = std::uint64_t;
    std::map<std::string, std::vector<U>> records;
    for (auto const &e : events) {
        if (e.finishers.size() != points.size())
            throw std::invalid_argument("event result length");
        std::set<std::string> seen;
        for (std::size_t j = 0; j < points.size(); ++j) {
            auto const &name = e.finishers[j];
            if (!seen.insert(name).second)
                throw std::invalid_argument("duplicate finisher");
            records[name].push_back(U(e.weight) * points[j]);
        }
    }
    std::vector<SeasonRankedAthlete> out;
    for (auto &[name, v] : records) {
        std::sort(v.rbegin(), v.rend());
        U s = 0;
        for (std::size_t j = 0; j < std::min(m, v.size()); ++j) {
            if (v[j] > std::numeric_limits<U>::max() - s)
                throw std::overflow_error("season score");
            s += v[j];
        }
        out.push_back({name, s, 0});
    }
    std::sort(out.begin(), out.end(), [](auto const &a, auto const &b) {
        return a.score == b.score ? a.name < b.name : a.score > b.score;
    });
    for (std::size_t j = 0; j < out.size(); ++j)
        out[j].rank = (j && out[j].score == out[j - 1].score) ? out[j - 1].rank : j + 1;
    return out;
}
} // namespace eez::daily

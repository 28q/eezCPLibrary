#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StageQuotaAdmissions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StageQuotaAdmissions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AdmissionRound {
    std::size_t seats;
    std::vector<std::int64_t> scores;
};
struct StageAdmissionResult {
    std::vector<std::optional<std::size_t>> stage;
    std::vector<std::vector<std::size_t>> by_stage;
};
inline StageAdmissionResult stage_quota_admissions(std::size_t n, std::span<const AdmissionRound> rounds) {
    StageAdmissionResult z;
    z.stage.resize(n);
    for (auto const &q : rounds) {
        if (q.scores.size() != n)
            throw std::invalid_argument("one score per candidate");
        std::vector<std::size_t> ord;
        for (std::size_t i = 0; i < n; ++i)
            if (!z.stage[i])
                ord.push_back(i);
        std::sort(ord.begin(), ord.end(), [&](auto i, auto j) {
            return q.scores[i] == q.scores[j] ? i < j : q.scores[i] > q.scores[j];
        });
        ord.resize(std::min(q.seats, ord.size()));
        for (auto j : ord)
            z.stage[j] = z.by_stage.size();
        z.by_stage.push_back(std::move(ord));
    }
    return z;
}
} // namespace eez::daily

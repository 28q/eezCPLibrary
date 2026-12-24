#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainSpeedEnvelope.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TrainSpeedEnvelope.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// Unit acceleration magnitude, piecewise constant caps, start and finish at rest. Returns 4*maximum
// distance.
inline std::uint64_t train_speed_envelope(std::span<const std::uint32_t> duration,
                                          std::span<const std::uint32_t> cap) {
    using namespace transport_detail;
    check(duration.size() == cap.size());
    int n = size(cap.size());
    std::vector<U> b(std::size_t(n) + 1);
    for (int i = 0; i < n; ++i) {
        check(duration[i] > 0 && duration[i] <= 1000000000u && cap[i] <= 1000000000u);
        if (i)
            b[i] = std::min(cap[i - 1], cap[i]);
    }
    for (int i = 0; i < n; ++i)
        b[i + 1] = std::min(b[i + 1], b[i] + duration[i]);
    for (int i = n; i-- > 0;)
        b[i] = std::min(b[i], b[i + 1] + duration[i]);
    U ans = 0;
    for (int i = 0; i < n; ++i) {
        U h = std::min(2 * U(cap[i]), b[i] + b[i + 1] + duration[i]), up = h - 2 * b[i],
          dn = h - 2 * b[i + 1];
        U eight = 4 * h * duration[i] - up * up - dn * dn;
        ans = add(ans, eight / 2);
    }
    return ans;
}
} // namespace eez::daily

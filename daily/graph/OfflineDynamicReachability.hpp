#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OfflineDynamicReachability.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicReachability.hpp.html
#include "../algorithm/OfflineLifetimes.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct DirectedArcLifetime { int from,to; long long begin,end; };
enum class ReachabilityQueryKind { pair, from_count, total_pairs };
struct TimedReachabilityQuery {
    long long time;
    ReachabilityQueryKind kind;
    int from = 0, to = 0;
};

// Answers include length-zero paths. Arc lifetimes are half-open.
inline std::vector<std::uint64_t> offline_dynamic_reachability(
    int n,std::span<const DirectedArcLifetime> arcs,
    std::span<const TimedReachabilityQuery> queries) {
    using Word = std::uint64_t;
    using Id = std::size_t;
    if (n < 0) throw std::invalid_argument("negative dynamic reachability size");
    if (arcs.size() > static_cast<Id>(std::numeric_limits<int>::max()) ||
        queries.size() > static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("dynamic reachability input too large");
    auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("dynamic reachability vertex");
    };
    std::vector<long long> times;
    times.reserve(queries.size());
    for (const auto [t,kind,u,v] : queries) {
        if (kind == ReachabilityQueryKind::pair) { check(u); check(v); }
        else if (kind == ReachabilityQueryKind::from_count) check(u);
        else if (kind != ReachabilityQueryKind::total_pairs)
            throw std::invalid_argument("unknown dynamic reachability query kind");
        times.push_back(t);
    }
    std::sort(times.begin(),times.end());
    times.erase(std::unique(times.begin(),times.end()),times.end());
    auto rank = [&](long long t) {
        return static_cast<int>(std::lower_bound(times.begin(),times.end(),t)-times.begin());
    };
    std::vector<Lifetime> events;
    for (Id i = 0; i < arcs.size(); ++i) {
        const auto [u,v,l,r] = arcs[i];
        check(u); check(v);
        if (l > r) throw std::invalid_argument("reversed arc lifetime");
        const int a = rank(l), b = rank(r);
        if (u != v && a != b) events.push_back({a,b,static_cast<int>(i)});
    }
    std::vector<Word> output(queries.size());
    if (times.empty()) return output;
    std::vector<std::vector<Id>> by_time(times.size());
    for (Id q = 0; q < queries.size(); ++q) by_time[rank(queries[q].time)].push_back(q);

    struct State {
        struct Change { Id offset; Word bits; };
        int n;
        Id width;
        std::span<const DirectedArcLifetime> arcs;
        std::span<const TimedReachabilityQuery> queries;
        const std::vector<std::vector<Id>>& by_time;
        std::vector<Word>& result;
        std::vector<Word> matrix;
        std::vector<int> count;
        std::vector<Change> history;
        Word total;

        State(int vertices,std::span<const DirectedArcLifetime> e,
              std::span<const TimedReachabilityQuery> q,const std::vector<std::vector<Id>>& at,
              std::vector<Word>& out)
            : n(vertices),width((static_cast<Id>(vertices)+63)/64),arcs(e),queries(q),
              by_time(at),result(out),count(vertices,1),total(vertices) {
            if (width && static_cast<Id>(n) > matrix.max_size()/width)
                throw std::length_error("dynamic reachability bit matrix");
            matrix.resize(static_cast<Id>(n)*width);
            for (int u = 0; u < n; ++u)
                matrix[static_cast<Id>(u)*width+u/64] = bit(u);
        }
        static Word bit(int u) { return Word{1}<<(u%64); }
        bool has(int u,int v) const { return matrix[static_cast<Id>(u)*width+v/64]&bit(v); }
        Id snapshot() const { return history.size(); }
        void apply(int i) {
            const int u = arcs[i].from, v = arcs[i].to;
            if (has(u,v)) return;
            for (int x = 0; x < n; ++x) if (has(x,u)) {
                const Id row = static_cast<Id>(x)*width, src = static_cast<Id>(v)*width;
                int delta = 0;
                for (Id w = 0; w < width; ++w) {
                    const Word added = matrix[src+w]&~matrix[row+w];
                    if (added) {
                        matrix[row+w] |= added;
                        history.push_back({row+w,added});
                        delta += std::popcount(added);
                    }
                }
                count[x] += delta; total += delta;
            }
        }
        void rollback(Id token) {
            while (history.size() > token) {
                auto [i,b] = history.back(); history.pop_back();
                matrix[i] ^= b;
                const int delta = std::popcount(b);
                count[i/width] -= delta; total -= delta;
            }
        }
        void answer(int t) {
            for (Id i : by_time[t]) {
                const auto q = queries[i];
                if (q.kind == ReachabilityQueryKind::pair) result[i] = has(q.from,q.to);
                else if (q.kind == ReachabilityQueryKind::from_count) result[i] = count[q.from];
                else result[i] = total;
            }
        }
    } state(n,arcs,queries,by_time,output);
    run_lifetimes(static_cast<int>(times.size()),events,state);
    return output;
}

} // namespace eez::daily

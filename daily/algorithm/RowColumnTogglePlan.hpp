// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnTogglePlan.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnTogglePlan.hpp
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace eez::daily {

// Only operation: complement one entire row or one entire column of a binary board.
struct RowColumnTogglePlan {
    using Index = std::size_t;
    using Price = std::uint64_t;
    using Board = std::vector<std::string>;
    struct Cell { Index row, col; bool before, after; };
    struct Plan {
        Price cost = 0;
        Index moves = 0;
        std::vector<unsigned char> rows, cols; // selected flags in board order
        bool after(Index i, Index j, bool before) const {
            return before ^ (rows.at(i) != 0) ^ (cols.at(j) != 0);
        }
        Board apply_to(Board p) const {
            if (p.size() != rows.size()) throw std::invalid_argument("row count");
            for (Index i = 0; i < rows.size(); ++i) {
                if (p[i].size() != cols.size()) throw std::invalid_argument("column count");
                for (Index j = 0; j < cols.size(); ++j) {
                    const char x = p[i][j];
                    if (x != '0' && x != '1') throw std::invalid_argument("nonbinary cell");
                    p[i][j] = after(i, j, x == '1') ? '1' : '0';
                }
            }
            return p;
        }
    };

private:
    using Prices = std::span<const Price>;
    struct Score {
        bool overflow = false;
        Price cost = 0;
        Index moves = 0;
        void add(Price value) {
            if (value > std::numeric_limits<Price>::max() - cost) overflow = true;
            else cost += value;
        }
        auto key() const { return std::tuple(overflow, cost, moves); }
    };
    static void shape(Index h, Index w, Prices r, Prices c) {
        if (w > std::numeric_limits<Index>::max() - h) throw std::length_error("too many lines");
        if ((!r.empty() && r.size() != h) || (!c.empty() && c.size() != w))
            throw std::invalid_argument("price count");
    }
    static Index width(const Board& b) {
        const Index w = b.empty() ? 0 : b[0].size();
        for (const auto& row : b) {
            if (row.size() != w) throw std::invalid_argument("ragged board");
            if (row.find_first_not_of("01") != std::string::npos)
                throw std::invalid_argument("nonbinary cell");
        }
        return w;
    }
    static Price price(Prices a, Index i) { return a.empty() ? Price(1) : a[i]; }
    static void tally(Score (&score)[2], unsigned bit, Price p) {
        auto& taking = score[bit ^ 1U]; // alternative 0 uses bit; alternative 1 its complement
        taking.add(p);
        ++taking.moves;
    }
    static unsigned choose(const Score (&score)[2], Score& total) {
        const unsigned flip = score[1].key() < score[0].key();
        total.add(score[flip].cost);
        total.overflow = total.overflow || score[flip].overflow;
        total.moves += score[flip].moves;
        return flip;
    }
    static void finish(Plan& out, const Score& total) {
        if (total.overflow) throw std::overflow_error("minimum toggle cost exceeds uint64_t");
        out.cost = total.cost;
        out.moves = total.moves;
    }

public:
    // Empty prices mean unit costs for that axis. Lexicographically minimize (cost,moves).
    static std::optional<Plan> solve(const Board& p, const Board& q,
                                     Prices row_prices = {}, Prices col_prices = {}) {
        const Index h = p.size(), w = width(p), qw = width(q);
        shape(h, w, row_prices, col_prices);
        if (h != q.size() || w != qw) return std::nullopt;
        Plan out{0, 0, std::vector<unsigned char>(h), std::vector<unsigned char>(w)};
        if (!h || !w) return out;
        for (Index j = 0; j < w; ++j) out.cols[j] = p[0][j] != q[0][j];
        Score scores[2]{}, total{};
        for (Index i = 0; i < h; ++i) {
            out.rows[i] = (p[i][0] != q[i][0]) ^ out.cols[0];
            for (Index j = 0; j < w; ++j)
                if ((out.rows[i] ^ out.cols[j]) != (p[i][j] != q[i][j])) return std::nullopt;
            tally(scores, out.rows[i], price(row_prices, i));
        }
        for (Index j = 0; j < w; ++j) tally(scores, out.cols[j], price(col_prices, j));
        if (choose(scores, total)) {
            for (auto& a : out.rows) a ^= 1U;
            for (auto& b : out.cols) b ^= 1U;
        }
        finish(out, total);
        return out;
    }

    // Only listed before->after cells constrain the output, including their duplicates.
    static std::optional<Plan> solve_observed(Index h, Index w, std::span<const Cell> cells,
                                              Prices row_prices = {}, Prices col_prices = {}) {
        shape(h, w, row_prices, col_prices);
        struct Neighbor { Index other; unsigned char label; };
        const Index n = h + w;
        std::vector<std::vector<Neighbor>> neighbors(n);
        for (const auto& c : cells) {
            if (c.row >= h || c.col >= w) throw std::out_of_range("observed cell");
            const auto d = static_cast<unsigned char>(c.before != c.after);
            neighbors[c.row].push_back({h + c.col, static_cast<unsigned char>((c.before << 1) | d)});
            neighbors[h + c.col].push_back({c.row, d});
        }
        // Multiple readings of one cell must describe the same source board.
        {
            std::vector<Index> seen(w, h);
            std::vector<unsigned char> before(w);
            for (Index i = 0; i < h; ++i) {
                for (auto [v, label] : neighbors[i]) {
                    const Index j = v - h;
                    if (seen[j] == i && before[j] != (label >> 1)) return std::nullopt;
                    seen[j] = i;
                    before[j] = static_cast<unsigned char>(label >> 1);
                }
            }
        }
        std::vector<unsigned char> color(n, 2);
        std::vector<Index> component;
        Plan out{0, 0, std::vector<unsigned char>(h), std::vector<unsigned char>(w)};
        Score total{};
        for (Index start = 0; start < n; ++start) {
            if (color[start] != 2 || neighbors[start].empty()) continue;
            color[start] = 0;
            component.assign(1, start);
            Score scores[2]{};
            for (Index at = 0; at < component.size(); ++at) {
                const Index v = component[at];
                tally(scores, color[v], v < h ? price(row_prices, v) : price(col_prices, v - h));
                for (auto [u, label] : neighbors[v]) {
                    const auto next = static_cast<unsigned char>(color[v] ^ (label & 1U));
                    if (color[u] == 2) { color[u] = next; component.push_back(u); }
                    else if (color[u] != next) return std::nullopt;
                }
            }
            const unsigned flip = choose(scores, total);
            for (Index v : component)
                (v < h ? out.rows[v] : out.cols[v - h]) = static_cast<unsigned char>(color[v] ^ flip);
        }
        finish(out, total);
        return out;
    }
};
} // namespace eez::daily

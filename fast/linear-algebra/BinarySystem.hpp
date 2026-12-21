#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/BinarySystem.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BinarySystem.hpp.html
#include <algorithm>
#include <bit>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Packed matrix over F_2. Bit j of a row lives at word j/64, bit j%64.
// Store U with U*A reduced; a zero row can then certify inconsistency.
class BinarySystem {
public:
    using Row = std::vector<std::uint64_t>;
    struct Answer { bool feasible; Row solution, obstruction; };

private:
    int n_, m_, rank_ = 0, width_;
    std::vector<Row> a_;
    std::vector<int> pivot_;

    static int words(int n) { return n/64 + (n%64 != 0); }
    static void check(const Row& row, int n) {
        if (row.size() != std::size_t(words(n)) ||
            (n%64 && (row.back() >> (n%64)) != 0))
            throw std::invalid_argument("packed binary vector");
    }
    static void set(Row& row, int j) {
        row[j/64] |= std::uint64_t(1) << (j%64);
    }
    static bool get(const Row& row, int j) {
        return ((row[j/64] >> (j%64)) & 1) != 0;
    }
    static void add(Row& a, const Row& b, int start) {
        for (int j = start; j < int(a.size()); ++j) a[j] ^= b[j];
    }
    Row transform(int i) const {
        return {a_[i].begin()+width_, a_[i].end()};
    }

    // At entry, rows rank_..m_ vanish in all preceding columns.
    // A panel never straddles a word. Select a maximal independent
    // set of its short masks before touching the long rows.
    void eliminate(int bits) {
        const int size = 1 << bits, total = width_+words(m_);
        std::vector<int> span(size), index(size);
        std::vector<Row> table;
        for (int col = 0; col < n_ && rank_ < m_;) {
            const int word = col/64, shift = col%64;
            const int b = std::min({bits, n_-col, 64-shift});
            const int limit = 1 << b;
            auto mask = [&](int i) {
                return int((a_[i][word] >> shift) & std::uint64_t(limit-1));
            };
            std::fill_n(index.begin(), limit, -1);
            index[0] = 0;
            int p = 0;
            for (int i = rank_; i < m_ && p < b; ++i) {
                int x = mask(i);
                if (index[x] >= 0) continue;
                int old = 1 << p;
                for (int j = 0; j < old; ++j) {
                    span[old+j] = span[j]^x;
                    index[span[old+j]] = old+j;
                }
                a_[rank_+p].swap(a_[i]);
                ++p;
            }
            if (!p) { col += b; continue; }

            // Only p independent rows need conventional elimination.
            int done = 0, active = 0;
            for (int j = 0; j < b && done < p; ++j) {
                const int bit = 1 << j;
                int i = rank_+done;
                while (i < rank_+p && !(mask(i)&bit)) ++i;
                if (i == rank_+p) continue;
                const int r = rank_+done++;
                a_[r].swap(a_[i]);
                for (int v = rank_; v < rank_+p; ++v)
                    if (v != r && (mask(v)&bit)) add(a_[v], a_[r], word);
                pivot_[col+j] = r;
                active |= bit;
            }

            // The identity submatrix at the active columns gives
            // coefficients in this new basis by direct bit extraction.
            const int rows = 1 << p;
            while (int(table.size()) < rows) table.emplace_back(total, 0);
            for (int h = 1; h < rows; ++h) {
                int j = std::countr_zero(unsigned(h)), prev = h&(h-1);
                span[h] = span[prev] | (mask(rank_+j)&active);
                index[span[h]] = h;
                const auto& y = a_[rank_+j];
                for (int v = word; v < total; ++v)
                    table[h][v] = table[prev][v] ^ y[v];
            }
            for (int i = 0; i < m_; ++i) {
                if (rank_ <= i && i < rank_+p) continue;
                int h = index[mask(i)&active];
                if (h) add(a_[i], table[h], word);
            }
            rank_ += p;
            col += b;
        }
    }

public:
    BinarySystem(int columns, const std::vector<Row>& rows, int panel_bits = 8)
        : n_(columns), m_(0), width_(0) {
        if (n_ < 0 || panel_bits < 1 || panel_bits > 10)
            throw std::invalid_argument("binary matrix shape or panel size");
        if (rows.size() > INT_MAX) throw std::length_error("too many binary equations");
        m_ = int(rows.size());
        width_ = words(n_);
        for (const auto& r : rows) check(r,n_);
        pivot_.assign(n_, -1);
        a_.reserve(m_);
        for (int i = 0; i < m_; ++i) {
            a_.emplace_back(width_+words(m_), 0);
            std::copy(rows[i].begin(), rows[i].end(), a_.back().begin());
            a_.back()[width_+i/64] |= std::uint64_t(1) << (i%64);
        }
        eliminate(panel_bits);
    }
    int rank() const { return rank_; }

    Answer solve(const Row& rhs) const {
        check(rhs, m_);
        std::vector<unsigned char> reduced(rank_);
        for (int i = m_-1; i >= 0; --i) {
            std::uint64_t x = 0;
            for (int j = 0; j < words(m_); ++j)
                x ^= a_[i][width_+j] & rhs[j];
            int bit = std::popcount(x)&1;
            if (i < rank_) reduced[i] = static_cast<unsigned char>(bit);
            else if (bit) return {false, {}, transform(i)};
        }
        Row x(width_, 0);
        for (int j = 0; j < n_; ++j)
            if (pivot_[j] >= 0 && reduced[pivot_[j]]) set(x, j);
        return {true, std::move(x), {}};
    }

    std::vector<Row> kernel() const {
        std::vector<Row> out;
        out.reserve(n_-rank_);
        for (int free = 0; free < n_; ++free) if (pivot_[free] < 0) {
            Row x(width_, 0);
            set(x, free);
            for (int j = 0; j < n_; ++j)
                if (pivot_[j] >= 0 && get(a_[pivot_[j]], free)) set(x, j);
            out.push_back(std::move(x));
        }
        return out;
    }

    std::optional<std::vector<Row>> inverse() const {
        if (rank_ != n_ || m_ != n_) return std::nullopt;
        std::vector<Row> inv;
        inv.reserve(n_);
        for (int i : pivot_) inv.push_back(transform(i));
        return inv;
    }
};
} // namespace eez::fast

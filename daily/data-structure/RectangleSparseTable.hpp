#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RectangleSparseTable.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RectangleSparseTable.hpp.html
#include <bit>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Op is associative, commutative and idempotent.
template<class T, class Op>
class RectangleSparseTable {
    using S = std::size_t;
    struct Layer {
        S width = 0;
        std::vector<T> values;
        T at(S y, S x) const { return values[y * width + x]; }
    };
    S h_, w_, logs_w_;
    [[no_unique_address]] Op op_;
    std::vector<Layer> layers_;
    const Layer& layer(S a, S b) const { return layers_[a * logs_w_ + b]; }

public:
    explicit RectangleSparseTable(const std::vector<std::vector<T>>& grid, Op op)
        : h_(grid.size()), w_(h_ ? grid.front().size() : 0),
          logs_w_(std::bit_width(w_)), op_(std::move(op)) {
        for (const auto& row : grid)
            if (row.size() != w_) throw std::invalid_argument("RectangleSparseTable ragged grid");
        if (!w_) return;
        const S logs_h = std::bit_width(h_);
        layers_.resize(logs_h * logs_w_);
        for (S a = 0; a < logs_h; ++a) for (S b = 0; b < logs_w_; ++b) {
            const S rows = h_ - (S(1) << a) + 1, cols = w_ - (S(1) << b) + 1;
            auto& cur = layers_[a * logs_w_ + b];
            cur.width = cols;
            if (rows > cur.values.max_size() / cols) throw std::length_error("RectangleSparseTable dimensions");
            cur.values.reserve(rows * cols);
            for (S y = 0; y < rows; ++y) for (S x = 0; x < cols; ++x) {
                if (b) {
                    const auto& src = layer(a, b - 1);
                    cur.values.push_back(op_(src.at(y, x), src.at(y, x + (S(1) << (b - 1)))));
                } else if (a) {
                    const auto& src = layer(a - 1, 0);
                    cur.values.push_back(op_(src.at(y, x), src.at(y + (S(1) << (a - 1)), x)));
                } else cur.values.push_back(grid[y][x]);
            }
        }
    }
    S height() const { return h_; }
    S width() const { return w_; }
    std::optional<T> fold(S y0, S x0, S y1, S x1) const {
        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_) throw std::out_of_range("RectangleSparseTable range");
        if (y0 == y1 || x0 == x1) return std::nullopt;
        S a = std::bit_width(y1 - y0) - 1, b = std::bit_width(x1 - x0) - 1;
        const auto& s = layer(a, b);
        const S y = y1 - (S(1) << a), x = x1 - (S(1) << b);
        return op_(op_(s.at(y0, x0), s.at(y0, x)), op_(s.at(y, x0), s.at(y, x)));
    }
};

} // namespace eez::daily

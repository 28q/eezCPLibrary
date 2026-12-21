#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryGridRectangles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryGridRectangles.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

class BinaryGridRectangles {
public:
    struct Box {
        std::size_t top = 0, left = 0, bottom = 0, right = 0;
        std::uint64_t area() const {
            return std::uint64_t(bottom - top) * std::uint64_t(right - left);
        }
        friend bool operator==(const Box&, const Box&) = default;
    };
    struct Profile {
        std::optional<std::uint64_t> rectangle_count = 0, square_count = 0;
        Box largest_rectangle, largest_square;
        friend bool operator==(const Profile&, const Profile&) = default;
    };

private:
    struct Bar { std::size_t left, height; };
    static constexpr auto max_count = std::numeric_limits<std::uint64_t>::max();
    std::size_t rows_ = 0;
    std::vector<std::size_t> heights_, square_;
    std::vector<Bar> stack_;
    Profile total_;

    static void add_count(std::optional<std::uint64_t>& a, std::optional<std::uint64_t> b) {
        if (!a) return;
        if (!b || *b > max_count - *a) a.reset();
        else *a += *b;
    }
    static void take(Box& best, Box b) {
        if (b.area() > best.area() || (b.area() == best.area() &&
            std::tie(b.top,b.left,b.bottom,b.right) <
            std::tie(best.top,best.left,best.bottom,best.right))) best = b;
    }

public:
    explicit BinaryGridRectangles(std::size_t width) : heights_(width), square_(width) {
        stack_.reserve(width);
    }
    std::size_t width() const { return heights_.size(); }
    std::size_t rows() const { return rows_; }
    Profile total() const { return total_; }

    // mask(c) must be a non-throwing test for whether column c is usable.
    template<class Mask>
    Profile append_mask(Mask mask) {
        const auto w = width();
        if (rows_ == std::numeric_limits<std::size_t>::max() ||
            (w != 0 && rows_ >= max_count / w))
            throw std::overflow_error("grid area or row count out of range");
        const auto bottom = ++rows_;
        Profile row;
        std::uint64_t ending = 0;
        std::size_t diag = 0, prev = 0;
        stack_.clear();
        for (std::size_t c = 0; c < w; ++c) {
            const bool good = static_cast<bool>(mask(c));
            const auto above = square_[c];
            prev = square_[c] = good ? 1 + std::min({diag,above,prev}) : 0;
            diag = above;
            if (prev != 0) {
                add_count(row.square_count, prev);
                take(row.largest_square, {bottom-prev,c+1-prev,bottom,c+1});
            }

            const auto h = heights_[c] = good ? heights_[c] + 1 : 0;
            auto left = c;
            while (!stack_.empty() && stack_.back().height >= h) {
                const auto b = stack_.back();
                stack_.pop_back();
                ending -= std::uint64_t(left-b.left) * b.height;
                take(row.largest_rectangle, {bottom-b.height,b.left,bottom,c});
                left = b.left;
            }
            if (h != 0) {
                stack_.push_back({left,h});
                ending += std::uint64_t(c+1-left) * h;
            }
            add_count(row.rectangle_count, ending);
        }
        for (const auto b : stack_)
            take(row.largest_rectangle, {bottom-b.height,b.left,bottom,w});

        add_count(total_.rectangle_count, row.rectangle_count);
        add_count(total_.square_count, row.square_count);
        take(total_.largest_rectangle, row.largest_rectangle);
        take(total_.largest_square, row.largest_square);
        return row;
    }

    template<class Row>
    Profile append_row(const Row& row) {
        if (width() != row.size()) throw std::invalid_argument("grid row width");
        return append_mask([&](std::size_t c) { return static_cast<bool>(row[c]); });
    }
};

}  // namespace eez::daily

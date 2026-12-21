#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneMatrixOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMatrixOrder.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Access, class Less = std::less<>>
class MonotoneMatrixOrder {
    using U = std::uint64_t;
public:
    using Value = std::remove_cvref_t<std::invoke_result_t<const Access&, std::size_t, std::size_t>>;
    struct Cell {
        std::size_t row, column;
    };
    struct Rank {
        U less, equal;
        std::optional<Cell> first_equal;
    };
    struct Selection {
        Value value;
        Rank ranks;
    };

    MonotoneMatrixOrder(std::size_t rows, std::size_t columns, Access access, Less less = {})
        : access_(std::move(access)), less_(std::move(less)),
          h_(std::min(rows,columns)), w_(std::max(rows,columns)), transpose_(rows > columns) {
        if (h_ && w_ > std::numeric_limits<U>::max() / h_)
            throw std::length_error("MonotoneMatrixOrder size");
    }

    U size() const { return static_cast<U>(h_) * w_; }

    U count_less(const Value& bound) const { return cut<false>(bound); }

    U count_band(const Value& low, const Value& high) const {
        if (less_(high,low)) return 0;
        return cut<true>(high) - cut<false>(low);
    }

    Rank rank(const Value& bound) const {
        std::vector<std::size_t> lower(h_), upper(h_);
        const auto a = cut<false>(bound,&lower), b = cut<true>(bound,&upper);
        return summarize(a,b,lower,upper);
    }

    std::optional<Selection> kth(U k) const {
        if (k >= size()) return std::nullopt;
        std::vector<std::size_t> start(h_,0), stop(h_,w_), lower(h_), upper(h_);
        struct Candidate { Value value; U weight; };
        std::vector<Candidate> pivots;
        pivots.reserve(h_);
        while (true) {
            pivots.clear();
            U active = 0;
            for (std::size_t i = 0; i < h_; ++i) if (start[i] < stop[i]) {
                const auto width = stop[i] - start[i];
                pivots.push_back({get(i,start[i]+width/2), static_cast<U>(width)});
                active += width;
            }
            std::sort(pivots.begin(),pivots.end(),[&](const Candidate& a,const Candidate& b) {
                return less_(a.value,b.value);
            });
            U cumulative = 0;
            std::size_t p = 0;
            while ((cumulative += pivots[p].weight) <= active/2) ++p;
            const auto& pivot = pivots[p].value;

            const U a = cut<false>(pivot,&lower), b = cut<true>(pivot,&upper);
            if (k < a) {
                for (std::size_t i = 0; i < h_; ++i) stop[i] = std::max(start[i],std::min(stop[i],lower[i]));
            } else if (k >= b) {
                for (std::size_t i = 0; i < h_; ++i) start[i] = std::min(stop[i],std::max(start[i],upper[i]));
            } else {
                auto ranks = summarize(a,b,lower,upper);
                // Equivalent values under Less need not be identical; return the witness's value.
                const auto witness = *ranks.first_equal;
                return Selection{std::invoke(access_,witness.row,witness.column),ranks};
            }
        }
    }

private:
    Access access_;
    Less less_;
    std::size_t h_, w_;
    bool transpose_;

    decltype(auto) get(std::size_t i, std::size_t j) const {
        return transpose_ ? std::invoke(access_,j,i) : std::invoke(access_,i,j);
    }

    template<bool Inclusive>
    U cut(const Value& value, std::vector<std::size_t>* boundary = nullptr) const {
        if (!h_) return 0;
        const auto before = [&](std::size_t i,std::size_t j) {
            if constexpr (Inclusive) return !less_(value,get(i,j));
            else return less_(get(i,j),value);
        };
        U sum = 0;
        std::size_t reach = w_;
        const bool bisect = static_cast<std::size_t>(std::bit_width(w_)) <= w_/h_;
        for (std::size_t i = 0; i < h_; ++i) {
            if (bisect) {
                std::size_t lo = 0, hi = reach;
                while (lo < hi) {
                    const auto m = lo+(hi-lo)/2;
                    if (before(i,m)) lo = m+1;
                    else hi = m;
                }
                reach = lo;
            } else {
                while (reach && !before(i,reach-1)) --reach;
            }
            if (boundary) (*boundary)[i] = reach;
            sum += reach;
        }
        return sum;
    }

    Rank summarize(U a, U b, const std::vector<std::size_t>& lower,
                   const std::vector<std::size_t>& upper) const {
        Rank answer{a,b-a,std::nullopt};
        for (std::size_t i = 0; i < h_; ++i) if (lower[i] < upper[i]) {
            const Cell c = transpose_ ? Cell{lower[i],i} : Cell{i,lower[i]};
            if (!answer.first_equal || std::pair{c.row,c.column} <
                std::pair{answer.first_equal->row,answer.first_equal->column}) answer.first_equal = c;
        }
        return answer;
    }
};

} // namespace eez::daily

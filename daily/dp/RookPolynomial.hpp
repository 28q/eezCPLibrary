#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/RookPolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/RookPolynomial.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Coefficient k is the total product of weights over placements of k nonattacking rooks.
// Semiring multiplication must be commutative (the board may be transposed).
template<class Weight>
std::vector<Weight> rook_polynomial(std::span<const Weight> board,std::size_t rows,
                                    std::size_t cols,std::size_t max_states=1048576) {
    if (cols&&rows>std::numeric_limits<std::size_t>::max()/cols)
        throw std::length_error("rook board size");
    if (board.size()!=rows*cols) throw std::invalid_argument("rook board shape");
    const auto width=std::min(rows,cols),height=std::max(rows,cols);
    if (!width) return {Weight{1}};
    if (width>=std::numeric_limits<std::size_t>::digits)
        throw std::length_error("rook board mask width");
    const auto states=std::size_t{1}<<width,full=states-1;
    if (states>max_states) throw std::length_error("rook state budget");
    const bool transpose=rows<cols;
    std::vector<Weight> dp(states),row(width);
    dp[0]=Weight{1};
    for (std::size_t r=0;r<height;++r) {
        for (std::size_t c=0;c<width;++c)
            row[c]=transpose?board[c*cols+r]:board[r*cols+c];
        for (std::size_t mask=states;mask-->0;) {
            for (auto free=full^mask;free;free&=free-1) {
                const auto c=std::countr_zero(free);
                const auto next=mask|(std::size_t{1}<<c);
                dp[next]=dp[next]+dp[mask]*row[c];
            }
        }
    }
    std::vector<Weight> out(width+1);
    for (std::size_t mask=0;mask<states;++mask) {
        const auto k=std::popcount(mask);
        out[k]=out[k]+dp[mask];
    }
    return out;
}

// Unweighted Ferrers board: row i contains the prefix [0,row_lengths[i]).
template<class Count>
std::vector<Count> ferrers_rook_polynomial(std::vector<std::size_t> row_lengths) {
    std::sort(row_lengths.begin(),row_lengths.end());
    const auto cap=row_lengths.empty()?0:std::min(row_lengths.size(),row_lengths.back());
    std::vector<Count> dp(cap+1);
    dp[0]=Count{1};
    for (std::size_t i=0;i<row_lengths.size();++i)
        for (auto k=std::min({i+1,cap,row_lengths[i]});k>0;--k)
            dp[k]=dp[k]+dp[k-1]*Count(row_lengths[i]-(k-1));
    return dp;
}

} // namespace eez::daily

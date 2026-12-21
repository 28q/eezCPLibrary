#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PowerOfTwoLinearSystem.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PowerOfTwoLinearSystem.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PowerOfTwoSolution {
    struct Axis {
        std::vector<std::uint64_t> direction;
        unsigned order_log2;
    };
    std::vector<std::uint64_t> particular;
    std::vector<Axis> kernel;
};

// Solve A*x == b (mod 2^bits). Each axis coefficient is in [0,2^order_log2).
inline std::optional<PowerOfTwoSolution> power_of_two_linear_solve(
    unsigned bits,std::size_t cols,std::vector<std::vector<std::uint64_t>> a,
    std::vector<std::uint64_t> b) {
    using U=std::uint64_t;
    if(bits>64 || a.size()!=b.size()) throw std::invalid_argument("invalid congruence dimensions");
    const auto mask=bits==64 ? ~U{0} : (U{1}<<bits)-1;
    for(auto& row:a) {
        if(row.size()!=cols) throw std::invalid_argument("ragged coefficient matrix");
        for(auto& x:row) x&=mask;
    }
    for(auto& x:b) x&=mask;
    PowerOfTwoSolution result{std::vector<U>(cols),{}};
    if(!bits || !cols) {
        for(auto x:b) if(x) return std::nullopt;
        return result;
    }
    std::vector<std::vector<U>> v(cols,std::vector<U>(cols));
    for(std::size_t i=0;i<cols;++i) v[i][i]=1;
    std::vector<unsigned> valuations;
    const auto rows=a.size();
    std::size_t r=0;
    for(;r<std::min(rows,cols);++r) {
        auto p=r,q=r;
        unsigned best=bits;
        for(auto i=r;i<rows && best!=0;++i)
            for(auto j=r;j<cols;++j) {
                const auto s=static_cast<unsigned>(std::countr_zero(a[i][j]));
                if(s<best) { best=s;p=i;q=j; }
                if(!best) break;
            }
        if(best==bits) break;
        std::swap(a[r],a[p]);std::swap(b[r],b[p]);
        for(auto& row:a) std::swap(row[r],row[q]);
        std::swap(v[r],v[q]); // Each row of v stores an entire transformation column.
        const U odd=a[r][r]>>best;
        U inv=1;
        for(int i=0;i<6;++i) inv*=2-odd*inv;
        for(auto j=r;j<cols;++j) a[r][j]=(a[r][j]*inv)&mask;
        b[r]=(b[r]*inv)&mask;
        for(auto i=r+1;i<rows;++i) {
            const auto c=a[i][r]>>best;
            a[i][r]=0;
            if(!c) continue;
            b[i]=(b[i]-c*b[r])&mask;
            for(auto j=r+1;j<cols;++j) a[i][j]=(a[i][j]-c*a[r][j])&mask;
        }
        for(auto j=r+1;j<cols;++j) {
            const auto c=a[r][j]>>best;
            a[r][j]=0;
            if(c) for(std::size_t i=0;i<cols;++i) v[j][i]=(v[j][i]-c*v[r][i])&mask;
        }
        valuations.push_back(best);
    }
    for(auto j=r;j<rows;++j) if(b[j]) return std::nullopt;
    for(std::size_t j=0;j<r;++j) {
        const auto s=valuations[j];
        const auto low=(U{1}<<s)-1;
        if(b[j]&low) return std::nullopt;
        const auto x=b[j]>>s;
        for(std::size_t i=0;i<cols;++i) result.particular[i]=(result.particular[i]+v[j][i]*x)&mask;
        if(s) {
            for(auto& t:v[j]) t=(t<<(bits-s))&mask;
            result.kernel.push_back({std::move(v[j]),s});
        }
    }
    for(auto j=r;j<cols;++j) result.kernel.push_back({std::move(v[j]),bits});
    return result;
}
}  // namespace eez::daily

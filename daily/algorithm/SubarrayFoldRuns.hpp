#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayFoldRuns.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html
#include <cstddef>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Each Run covers consecutive starting indices of suffixes ending at
// the current right boundary. Op is applied in left-to-right order.
template<class T,class Op,class Equal=std::equal_to<T>>
class SubarrayFoldRuns {
public:
    struct Run { std::size_t first,last; T value; };
private:
    [[no_unique_address]] Op op_;
    [[no_unique_address]] Equal equal_;
    std::size_t n_=0;
    std::vector<Run> runs_,scratch_;
public:
    explicit SubarrayFoldRuns(Op op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}
    std::size_t size() const { return n_; }
    std::span<const Run> runs() const & { return runs_; }
    std::span<const Run> runs() const &&=delete;
    void append(T value) {
        if (n_==std::numeric_limits<std::size_t>::max()) throw std::length_error("subarray fold length");
        scratch_.clear();
        auto push=[&](std::size_t l,std::size_t r,T x) {
            if (!scratch_.empty() && equal_(scratch_.back().value,x)) scratch_.back().last=r;
            else scratch_.push_back({l,r,std::move(x)});
        };
        for (const auto& run:runs_) push(run.first,run.last,op_(run.value,value));
        push(n_,n_+1,std::move(value));
        runs_.swap(scratch_);
        ++n_;
    }
    void clear() {
        n_=0;
        runs_.clear();
        scratch_.clear();
    }
};

} // namespace eez::daily

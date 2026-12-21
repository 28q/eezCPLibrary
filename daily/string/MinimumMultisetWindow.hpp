#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumMultisetWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MinimumMultisetWindow.hpp.html
#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <ranges>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Token,class Less=std::less<Token>>
class MinimumMultisetWindow {
public:
    using Window=std::pair<std::size_t,std::size_t>;
private:
    using Z=std::size_t;
    struct Bucket {
        Z need=0,filled=0,head=0;
        std::vector<Z> recent;
    };
    std::map<Token,Bucket,Less> buckets_;
    std::set<Z> frontiers_;
    Z processed_=0;
    std::optional<Window> best_;

public:
    template<class Seq>
    explicit MinimumMultisetWindow(const Seq& requirements,Less less={}) : buckets_(std::move(less)) {
        for (const auto& value:requirements) {
            auto& need=buckets_[value].need;
            if (need==std::numeric_limits<Z>::max()) throw std::length_error("window quota too large");
            ++need;
        }
        for (auto& [key,b]:buckets_) b.recent.resize(b.need);
        if (buckets_.empty()) best_=Window{0,0};
    }
    void reset() {
        processed_=0;
        frontiers_.clear();
        for (auto& [key,b]:buckets_) b.head=b.filled=0;
        best_.reset();
        if (buckets_.empty()) best_=Window{0,0};
    }
    Z processed() const { return processed_; }
    std::optional<Window> best() const { return best_; }

    std::optional<Window> push(const Token& value) {
        if (processed_==std::numeric_limits<Z>::max())
            throw std::length_error("window input stream too long");
        const auto i=processed_++;
        if (buckets_.empty()) return Window{processed_,processed_};
        auto it=buckets_.find(value);
        if (it!=buckets_.end()) {
            auto& b=it->second;
            if (b.filled<b.need) {
                b.recent[b.filled++]=i;
                if (b.filled==b.need) frontiers_.insert(b.recent.front());
            } else {
                frontiers_.erase(b.recent[b.head]);
                b.recent[b.head++]=i;
                if (b.head==b.need) b.head=0;
                frontiers_.insert(b.recent[b.head]);
            }
        }
        if (frontiers_.size()!=buckets_.size()) return std::nullopt;
        const Window out{*frontiers_.begin(),processed_};
        if (!best_ || out.second-out.first<best_->second-best_->first) best_=out;
        return out;
    }
};

template<class Seq,class Less=std::less<std::ranges::range_value_t<const Seq>>>
MinimumMultisetWindow(const Seq&,Less={}) -> MinimumMultisetWindow<std::ranges::range_value_t<const Seq>,Less>;

} // namespace eez::daily

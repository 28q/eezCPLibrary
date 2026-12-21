#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunLengthIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RunLengthIndex.hpp.html
#include "RunLengthPatternMatching.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class Token,class Less=std::less<Token>>
class RunLengthIndex {
public:
    using U=std::uint64_t;
    struct Block { Token symbol; U begin,end; };

private:
    struct Post { U begin,end,total; };
    U size_=0;
    std::vector<Block> blocks_;
    std::map<Token,std::vector<Post>,Less> post_;

    std::size_t locate(U p) const {
        return std::partition_point(blocks_.begin(),blocks_.end(),
            [p](const Block& b){return b.end<=p;})-blocks_.begin();
    }
public:
    explicit RunLengthIndex(std::span<const TextRun<Token>> runs,Less less={}) : post_(less) {
        for (const auto& x:runs) {
            if (!x.length) continue;
            if (x.length>std::numeric_limits<U>::max()-size_)
                throw std::overflow_error("run length total exceeds uint64");
            if (!blocks_.empty() && !less(blocks_.back().symbol,x.symbol) &&
                !less(x.symbol,blocks_.back().symbol)) blocks_.back().end=size_+x.length;
            else blocks_.push_back({x.symbol,size_,size_+x.length});
            size_+=x.length;
        }
        for (const auto& [symbol,l,r]:blocks_) {
            auto& v=post_[symbol];
            const auto prior=v.empty()?0:v.back().total;
            v.push_back({l,r,prior+(r-l)});
        }
    }
    U size() const { return size_; }
    std::size_t runs() const { return blocks_.size(); }

    const Block& run_at(U p) const {
        if (p>=size_) throw std::out_of_range("run length index position");
        return blocks_[locate(p)];
    }
    const Token& at(U p) const { return run_at(p).symbol; }

    U rank(const Token& symbol,U end) const {
        if (end>size_) throw std::out_of_range("run length rank prefix");
        const auto p=post_.find(symbol);
        if (p==post_.end()) return 0;
        const auto& v=p->second;
        const auto i=std::partition_point(v.begin(),v.end(),
            [end](Post x){return x.end<end;});
        if (i==v.end()) return v.back().total;
        const U prior=i->total-(i->end-i->begin);
        return prior+(end>i->begin?end-i->begin:0);
    }
    std::optional<U> select(const Token& symbol,U k) const {
        const auto p=post_.find(symbol);
        if (p==post_.end()) return std::nullopt;
        const auto& v=p->second;
        const auto i=std::partition_point(v.begin(),v.end(),
            [k](Post x){return x.total<=k;});
        if (i==v.end()) return std::nullopt;
        const U prior=i->total-(i->end-i->begin);
        return i->begin+(k-prior);
    }

    U count(const Token& symbol,U l,U r) const {
        if (l>r || r>size_) throw std::out_of_range("run length interval");
        return rank(symbol,r)-rank(symbol,l);
    }
    std::optional<U> select_in(const Token& symbol,U l,U r,U k) const {
        if (l>r || r>size_) throw std::out_of_range("run length interval");
        const U start=rank(symbol,l),end=rank(symbol,r);
        if (k>=end-start) return std::nullopt;
        return select(symbol,start+k);
    }
};

} // namespace eez::daily

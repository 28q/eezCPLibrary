#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WeightedCykParser.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WeightedCykParser.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class WeightedCykParser {
public:
    using Cost=std::int64_t;
    struct TerminalRule { std::size_t head; int token; Cost cost; };
    struct BinaryRule { std::size_t head,left,right; Cost cost; };
    static constexpr auto none=std::numeric_limits<std::size_t>::max();
    struct Node {
        std::size_t begin,end,state,rule,left,right;
        bool terminal() const { return left==none; }
    };

private:
    struct Choice { Cost cost; std::size_t rule,split; };
    std::size_t symbols_, side_;
    std::vector<BinaryRule> binary_;
    std::vector<std::optional<Choice>> dp_;

    std::size_t offset(std::size_t l,std::size_t r,std::size_t a) const {
        return (l*side_+r)*symbols_+a;
    }
    void check_range(std::size_t l,std::size_t r,std::size_t a) const {
        if (a>=symbols_ || l>r || r>=side_) throw std::out_of_range("invalid grammar query");
    }
    static Cost add(Cost a,Cost b) {
        constexpr auto lo=std::numeric_limits<Cost>::min(), hi=std::numeric_limits<Cost>::max();
        if ((b>0 && a>hi-b) || (b<0 && a<lo-b))
            throw std::overflow_error("grammar derivation cost outside int64");
        return a+b;
    }
    static Cost add_three(Cost a,Cost b,Cost c) {
        if ((a<0)==(b<0) && (a<0)!=(c<0)) std::swap(b,c);
        return add(add(a,b),c);
    }
    void improve(std::size_t l,std::size_t r,std::size_t a,Choice x) {
        auto& cell=dp_[offset(l,r,a)];
        if (!cell || x.cost<cell->cost) cell=x;
    }
    static std::vector<int> bytes(std::string_view s) {
        std::vector<int> a;
        a.reserve(s.size());
        for (unsigned char c:s) a.push_back(c);
        return a;
    }

public:
    WeightedCykParser(std::size_t states,std::span<const int> text,
                      std::span<const TerminalRule> terminal,std::span<const BinaryRule> binary)
        : symbols_(states),side_(text.size()+1),binary_(binary.begin(),binary.end()) {
        if (!states || !side_) throw std::invalid_argument("invalid grammar dimensions");
        auto state=[&](std::size_t a) {
            if (a>=states) throw std::invalid_argument("grammar state out of range");
        };
        for (auto r:terminal) state(r.head);
        for (auto r:binary_) { state(r.head); state(r.left); state(r.right); }
        if (side_>dp_.max_size()/states/side_)
            throw std::length_error("grammar table too large");
        dp_.resize(side_*side_*states);
        const auto n=text.size();
        for (std::size_t i=0;i<n;++i)
            for (std::size_t j=0;j<terminal.size();++j) {
                const auto r=terminal[j];
                if (text[i]==r.token) improve(i,i+1,r.head,{r.cost,j,none});
            }
        if (binary_.empty()) return;
        for (std::size_t len=2;len<=n;++len)
            for (std::size_t l=0;l<=n-len;++l) {
                const auto r=l+len;
                for (auto k=l+1;k<r;++k)
                    for (std::size_t j=0;j<binary_.size();++j) {
                        const auto b=binary_[j];
                        const auto& x=dp_[offset(l,k,b.left)];
                        const auto& y=dp_[offset(k,r,b.right)];
                        if (x && y) improve(l,r,b.head,{add_three(x->cost,y->cost,b.cost),j,k});
                    }
            }
    }
    WeightedCykParser(std::size_t states,std::string_view text,
                      std::span<const TerminalRule> terminal,std::span<const BinaryRule> binary)
        : WeightedCykParser(states,std::span<const int>(bytes(text)),terminal,binary) {}

    std::optional<Cost> cost(std::size_t l,std::size_t r,std::size_t state) const {
        check_range(l,r,state);
        const auto& c=dp_[offset(l,r,state)];
        if (!c) return std::nullopt;
        return c->cost;
    }
    std::optional<std::vector<Node>> parse(std::size_t l,std::size_t r,std::size_t state) const {
        if (!cost(l,r,state)) return std::nullopt;
        auto node=[&](std::size_t a,std::size_t b,std::size_t s) {
            return Node{a,b,s,dp_[offset(a,b,s)]->rule,none,none};
        };
        std::vector<Node> out{node(l,r,state)};
        for (std::size_t i=0;i<out.size();++i) {
            const auto x=out[i];
            const auto c=*dp_[offset(x.begin,x.end,x.state)];
            if (c.split==none) continue;
            const auto b=binary_[c.rule];
            out[i].left=out.size(); out[i].right=out.size()+1;
            out.push_back(node(x.begin,c.split,b.left));
            out.push_back(node(c.split,x.end,b.right));
        }
        return out;
    }
};

} // namespace eez::daily

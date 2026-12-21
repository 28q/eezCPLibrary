#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctLcsIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DistinctLcsIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class DistinctLcsIndex {
public:
    using Token=std::int64_t;
    struct Count { std::uint64_t value=0; bool overflow=false; };

private:
    struct Cell { std::size_t length=0; Count count; };
    std::size_t n_,m_;
    std::vector<Token> alphabet_;
    std::vector<std::size_t> next_a_,next_b_;
    std::vector<Cell> table_;

    static std::vector<Token> bytes(std::string_view s) {
        std::vector<Token> out;
        out.reserve(s.size());
        for (unsigned char c:s) out.push_back(c);
        return out;
    }
    static std::vector<Token> symbols(std::span<const Token> a) {
        std::vector<Token> out(a.begin(),a.end());
        std::sort(out.begin(),out.end());
        out.erase(std::unique(out.begin(),out.end()),out.end());
        return out;
    }
    Cell& at(std::size_t i,std::size_t j) { return table_[i*(m_+1)+j]; }
    const Cell& at(std::size_t i,std::size_t j) const { return table_[i*(m_+1)+j]; }
    static void add(Count& a,Count b) {
        constexpr auto max=std::numeric_limits<std::uint64_t>::max();
        if (a.overflow || b.overflow || b.value>max-a.value) a={max,true};
        else a.value+=b.value;
    }
    std::vector<std::size_t> next_table(std::span<const Token> a) const {
        std::vector<std::size_t> out;
        const auto k=alphabet_.size(),n=a.size();
        if (!k) return out;
        if (n+1>out.max_size()/k) throw std::length_error("LCS transition table too large");
        out.resize((n+1)*k,n);
        for (auto i=n;i;) {
            --i;
            std::copy_n(out.begin()+(i+1)*k,k,out.begin()+i*k);
            auto c=std::lower_bound(alphabet_.begin(),alphabet_.end(),a[i]);
            if (c!=alphabet_.end() && *c==a[i]) out[i*k+(c-alphabet_.begin())]=i;
        }
        return out;
    }
    struct Step { std::size_t i,j; };
    std::optional<Step> step(std::size_t i,std::size_t j,std::size_t c) const {
        const auto k=alphabet_.size();
        auto x=next_a_[i*k+c],y=next_b_[j*k+c];
        if (x==n_ || y==m_ || at(x+1,y+1).length+1!=at(i,j).length) return std::nullopt;
        return Step{x+1,y+1};
    }

public:
    DistinctLcsIndex(std::span<const Token> a,std::span<const Token> b) : n_(a.size()),m_(b.size()) {
        constexpr auto max=std::numeric_limits<std::size_t>::max();
        if (n_==max || m_==max || n_+1>table_.max_size()/(m_+1))
            throw std::length_error("LCS table too large");
        const auto x=symbols(a),y=symbols(b);
        std::set_intersection(x.begin(),x.end(),y.begin(),y.end(),std::back_inserter(alphabet_));
        next_a_=next_table(a); next_b_=next_table(b);
        table_.resize((n_+1)*(m_+1));
        for (auto ii=n_+1;ii;) {
            const auto i=--ii;
            for (auto jj=m_+1;jj;) {
                const auto j=--jj;
                auto& cell=at(i,j);
                if (i<n_ && j<m_) cell.length=a[i]==b[j]
                    ? at(i+1,j+1).length+1
                    : std::max(at(i+1,j).length,at(i,j+1).length);
                if (!cell.length) { cell.count={1,false}; continue; }
                for (std::size_t c=0;c<alphabet_.size();++c)
                    if (auto s=step(i,j,c)) add(cell.count,at(s->i,s->j).count);
            }
        }
    }
    DistinctLcsIndex(std::string_view a,std::string_view b)
        : DistinctLcsIndex(std::span<const Token>(bytes(a)),std::span<const Token>(bytes(b))) {}

    std::size_t length() const { return at(0,0).length; }
    Count count() const { return at(0,0).count; }
    std::optional<std::vector<Token>> kth(std::uint64_t k) const {
        auto total=count();
        if (!total.overflow && k>=total.value) return std::nullopt;
        std::size_t i=0,j=0;
        std::vector<Token> word;
        word.reserve(length());
        while (at(i,j).length)
            for (std::size_t c=0;c<alphabet_.size();++c) if (auto s=step(i,j,c)) {
                const auto block=at(s->i,s->j).count;
                if (!block.overflow && k>=block.value) { k-=block.value; continue; }
                word.push_back(alphabet_[c]);
                i=s->i; j=s->j;
                break;
            }
        return word;
    }
    std::optional<Count> rank(std::span<const Token> word) const {
        if (word.size()!=length()) return std::nullopt;
        Count out;
        std::size_t i=0,j=0;
        for (auto token:word) {
            std::size_t c=0;
            for (;c<alphabet_.size() && alphabet_[c]<token;++c)
                if (auto s=step(i,j,c)) add(out,at(s->i,s->j).count);
            if (c==alphabet_.size() || alphabet_[c]!=token) return std::nullopt;
            const auto s=step(i,j,c);
            if (!s) return std::nullopt;
            i=s->i; j=s->j;
        }
        return out;
    }
};

} // namespace eez::daily

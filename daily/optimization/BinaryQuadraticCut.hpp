#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BinaryQuadraticCut.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/BinaryQuadraticCut.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
class BinaryQuadraticCut {
public:
    using Wide=__int128_t;
    struct Term {int u,v; std::int64_t coefficient;};
    struct Arc {int from,to; Wide capacity;};
    struct Result {
        Wide twice_lower_bound;
        std::vector<int> labels; // -1 means unknown.
        std::optional<Wide> exact_value;
    };
private:
    int n_,s_,t_;
    bool lifted_=false;
    Wide offset_;
    std::vector<Arc> arcs_;

public:
    BinaryQuadraticCut(std::span<const std::int64_t> unary,std::span<const Term> terms,
                       std::int64_t constant=0):offset_(constant) {
        constexpr auto lim=std::size_t(std::numeric_limits<int>::max());
        if(unary.size()>(lim-2)/2 || terms.size()>lim)
            throw std::length_error("binary quadratic cut size");
        n_=int(unary.size());
        std::vector<Wide> a(unary.begin(),unary.end());
        std::vector<Term> pairs;
        for(auto e:terms){
            if(e.u<0 || e.v<0 || e.u>=n_ || e.v>=n_)
                throw std::out_of_range("binary quadratic variable");
            if(e.u==e.v){a[e.u]+=e.coefficient;continue;}
            if(e.u>e.v)std::swap(e.u,e.v);
            pairs.push_back(e);
        }
        std::sort(pairs.begin(),pairs.end(),[](auto x,auto y){
            return std::tie(x.u,x.v)<std::tie(y.u,y.v);
        });
        struct Pair {int u,v;Wide b;};
        std::vector<Pair> unique;
        for(auto [u,v,b]:pairs){
            if(!unique.empty() && unique.back().u==u && unique.back().v==v)unique.back().b+=b;
            else unique.push_back({u,v,b});
        }
        for(auto e:unique)if(e.b>0)lifted_=true;
        s_=lifted_?2*n_:n_;t_=s_+1;
        std::vector<Wide> linear(s_);
        const auto term=[&](int u,int v,Wide b){
            // b*x*y = b*x + (-b)*x*(1-y), for b<=0.
            if(b){linear[u]+=b;arcs_.push_back({u,v,-b});}
        };
        if(lifted_){
            offset_*=2;
            for(int i=0;i<n_;++i){offset_+=a[i];linear[i]+=a[i];linear[i+n_]-=a[i];}
            for(auto [u,v,b]:unique){
                if(b<0){
                    offset_+=b;linear[u+n_]-=b;linear[v+n_]-=b;
                    term(u,v,b);term(u+n_,v+n_,b);
                }else if(b>0){
                    linear[u]+=b;linear[v]+=b;
                    term(u,v+n_,-b);term(u+n_,v,-b);
                }
            }
        }else{
            linear=std::move(a);
            for(auto [u,v,b]:unique)term(u,v,b);
        }
        for(int i=0;i<s_;++i){
            if(linear[i]>0)arcs_.push_back({i,t_,linear[i]});
            if(linear[i]<0){offset_+=linear[i];arcs_.push_back({s_,i,-linear[i]});}
        }
    }
    int source() const {return s_;}
    int sink() const {return t_;}
    int vertex_count() const {return t_+1;}
    bool lifted() const {return lifted_;}
    Wide offset() const {return offset_;}
    std::span<const Arc> arcs() const {return arcs_;}

    // flow follows arcs() order. Equal flow and cut values certify optimality.
    Result decode(std::span<const std::uint8_t> side,std::span<const Wide> flow) const {
        if(side.size()!=std::size_t(vertex_count()) || flow.size()!=arcs_.size() || side[s_]!=1 || side[t_]!=0)
            throw std::invalid_argument("binary quadratic cut certificate shape");
        for(auto x:side)if(x>1)throw std::invalid_argument("nonbinary cut mask");
        std::vector<Wide> balance(vertex_count());
        Wide cut=0;
        for(std::size_t i=0;i<arcs_.size();++i){
            const auto [u,v,cap]=arcs_[i];
            if(flow[i]<0 || flow[i]>cap)throw std::invalid_argument("invalid cut flow");
            balance[u]+=flow[i];balance[v]-=flow[i];
            if(side[u] && !side[v])cut+=cap;
        }
        for(int i=0;i<s_;++i)if(balance[i])throw std::invalid_argument("cut flow not conserved");
        if(balance[s_]!=cut || balance[t_]!=-cut)
            throw std::invalid_argument("cut not certified minimum");
        Result result{(offset_+cut)*(lifted_?1:2),{},std::nullopt};
        bool complete=true;
        for(int i=0;i<n_;++i){
            const bool known=!lifted_ || side[i]!=side[i+n_];
            result.labels.push_back(known?int(side[i]):-1);
            complete=complete&&known;
        }
        if(complete)result.exact_value=result.twice_lower_bound/2;
        return result;
    }
};
} // namespace eez::daily

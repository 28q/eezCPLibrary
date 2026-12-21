#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SparsePolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SparsePolynomial.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class SparsePolynomial {
public:
    using U=std::uint64_t;
    using Term=std::pair<U,T>;
private:
    T zero_,one_;
    std::vector<Term> terms_;
    T pow(T x,U e) const {
        T q=one_;
        while(e){
            if(e&1)q=q*x;
            e>>=1;
            if(e)x=x*x;
        }
        return q;
    }
public:
    SparsePolynomial(std::vector<Term> terms,const T& zero,const T& one)
        :zero_(zero),one_(one) {
        std::sort(terms.begin(),terms.end(),[](const Term& a,const Term& b){return a.first<b.first;});
        for(std::size_t i=0;i<terms.size();){
            const U degree=terms[i].first;
            T sum=std::move(terms[i].second);
            for(++i;i<terms.size()&&terms[i].first==degree;++i)sum=sum+terms[i].second;
            if(!(sum==zero_))terms_.emplace_back(degree,std::move(sum));
        }
    }
    const std::vector<Term>& terms() const{return terms_;}
    T evaluate(const T& x) const {
        if(terms_.empty())return zero_;
        T a=terms_.back().second;
        for(auto i=terms_.size()-1;i-- >0;)
            a=a*pow(x,terms_[i+1].first-terms_[i].first)+terms_[i].second;
        return a*pow(x,terms_[0].first);
    }
    SparsePolynomial multiply(const SparsePolynomial& b,std::optional<U> max_degree={}) const {
        SparsePolynomial out({},zero_,one_);
        if(terms_.empty()||b.terms_.empty())return out;
        const auto& small=terms_.size()<=b.terms_.size()?terms_:b.terms_;
        const auto& large=terms_.size()<=b.terms_.size()?b.terms_:terms_;
        const U cap=max_degree.value_or(std::numeric_limits<U>::max());
        if(!max_degree&&small.back().first>cap-large.back().first)
            throw std::overflow_error("sparse polynomial degree overflow");
        struct Cursor{U degree;std::size_t i,j;};
        const auto later=[](const Cursor& a,const Cursor& b){return a.degree>b.degree;};
        std::priority_queue<Cursor,std::vector<Cursor>,decltype(later)> q(later);
        // Each row i contributes the increasing stream deg(small[i])+deg(large[j]).
        const auto enter=[&](std::size_t i,std::size_t j){
            if(j<large.size()&&small[i].first<=cap&&large[j].first<=cap-small[i].first)
                q.push({small[i].first+large[j].first,i,j});
        };
        for(std::size_t i=0;i<small.size();++i)enter(i,0);
        while(!q.empty()){
            const U e=q.top().degree;
            T sum=zero_;
            do{
                const auto r=q.top();q.pop();
                sum=sum+small[r.i].second*large[r.j].second;
                enter(r.i,r.j+1);
            }while(!q.empty()&&q.top().degree==e);
            if(!(sum==zero_))out.terms_.emplace_back(e,std::move(sum));
        }
        return out;
    }
};

} // namespace eez::daily

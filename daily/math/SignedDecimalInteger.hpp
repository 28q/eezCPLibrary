#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SignedDecimalInteger.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Signed decimal I/O and ordinary integer arithmetic. Multiplication is schoolbook.
class SignedDecimalInteger {
    using U=std::uint32_t;
    using W=std::uint64_t;
    static constexpr U base=1'000'000'000;
    std::vector<U> limbs_;
    bool negative_=false;
    void normalize() {
        while(!limbs_.empty()&&!limbs_.back())limbs_.pop_back();
        if(limbs_.empty())negative_=false;
    }
    static std::strong_ordering compare_abs(const SignedDecimalInteger& a,const SignedDecimalInteger& b) {
        if(a.limbs_.size()!=b.limbs_.size())return a.limbs_.size()<=>b.limbs_.size();
        for(auto i=a.limbs_.size();i-- >0;)if(a.limbs_[i]!=b.limbs_[i])return a.limbs_[i]<=>b.limbs_[i];
        return std::strong_ordering::equal;
    }
    static void sub_abs(std::vector<U>& a,const std::vector<U>& b) {
        U carry=0;
        for(std::size_t i=0;i<a.size();++i){
            const U v=(i<b.size()?b[i]:0)+carry;
            carry=a[i]<v;
            a[i]=a[i]+(carry?base:0)-v;
        }
    }
public:
    SignedDecimalInteger()=default;
    explicit SignedDecimalInteger(std::string_view s) {
        std::size_t begin=0;
        if(!s.empty()&&(s[0]=='-'||s[0]=='+')){negative_=s[0]=='-';++begin;}
        if(begin==s.size())throw std::invalid_argument("missing integer digits");
        for(auto end=s.size();end>begin;){
            const auto first=end-begin>9?end-9:begin;
            U v=0;
            for(auto i=first;i<end;++i){
                if(s[i]<'0'||s[i]>'9')throw std::invalid_argument("invalid decimal digit");
                v=10*v+U(s[i]-'0');
            }
            limbs_.push_back(v);
            end=first;
        }
        normalize();
    }
    std::string str() const {
        if(limbs_.empty())return "0";
        std::string out=negative_?"-":"";
        out+=std::to_string(limbs_.back());
        for(auto i=limbs_.size()-1;i-- >0;){
            const auto s=std::to_string(limbs_[i]);
            out.append(9-s.size(),'0');out+=s;
        }
        return out;
    }
    friend bool operator==(const SignedDecimalInteger&,const SignedDecimalInteger&)=default;
    friend std::strong_ordering operator<=>(const SignedDecimalInteger& a,const SignedDecimalInteger& b){
        if(a.negative_!=b.negative_)return a.negative_?std::strong_ordering::less:std::strong_ordering::greater;
        const auto r=compare_abs(a,b);
        return a.negative_?0<=>r:r;
    }
    SignedDecimalInteger operator-() const {
        auto out=*this;
        if(!limbs_.empty())out.negative_=!negative_;
        return out;
    }
    friend SignedDecimalInteger operator+(SignedDecimalInteger a,SignedDecimalInteger b){
        if(a.negative_!=b.negative_){
            if(compare_abs(a,b)<0)std::swap(a,b);
            sub_abs(a.limbs_,b.limbs_);a.normalize();
            return a;
        }
        if(a.limbs_.size()<b.limbs_.size())std::swap(a,b);
        U carry=0;
        for(std::size_t i=0;i<a.limbs_.size();++i){
            const U x=a.limbs_[i]+(i<b.limbs_.size()?b.limbs_[i]:0)+carry;
            carry=x>=base;a.limbs_[i]=x-(carry?base:0);
        }
        if(carry)a.limbs_.push_back(carry);
        return a;
    }
    friend SignedDecimalInteger operator-(const SignedDecimalInteger& a,const SignedDecimalInteger& b){return a+(-b);}
    friend SignedDecimalInteger operator*(const SignedDecimalInteger& a,const SignedDecimalInteger& b){
        SignedDecimalInteger c;
        if(a.limbs_.empty()||b.limbs_.empty())return c;
        if(a.limbs_.size()>c.limbs_.max_size()-b.limbs_.size())
            throw std::length_error("decimal product length overflow");
        c.limbs_.resize(a.limbs_.size()+b.limbs_.size());
        c.negative_=a.negative_!=b.negative_;
        for(std::size_t i=0;i<a.limbs_.size();++i){
            W carry=0;
            for(std::size_t j=0;j<b.limbs_.size();++j){
                const W v=W(a.limbs_[i])*b.limbs_[j]+c.limbs_[i+j]+carry;
                c.limbs_[i+j]=U(v%base);carry=v/base;
            }
            c.limbs_[i+b.limbs_.size()]=U(carry);
        }
        c.normalize();
        return c;
    }
    std::pair<SignedDecimalInteger,std::int64_t> divmod(U d) const {
        if(!d)throw std::invalid_argument("integer division by zero");
        auto a=*this;
        W r=0;
        for(auto i=a.limbs_.size();i-- >0;){
            const W v=r*base+a.limbs_[i];
            a.limbs_[i]=U(v/d);r=v%d;
        }
        a.normalize();
        const auto signed_r=std::int64_t(r);
        return {std::move(a),negative_?-signed_r:signed_r};
    }
};

} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/HermitePointTree.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/HermitePointTree.hpp.html
// Product tree for exact multipoint Hasse jets and confluent interpolation.

#include <algorithm>
#include <bit>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Convolve>
class HermitePointTree {
    using Poly = std::vector<T>;
    using Span = std::span<const T>;
    using Size = std::size_t;
    static constexpr Size cutoff = 32;

public:
    struct Point { T x; Size multiplicity; };

private:
    std::vector<Point> points_;
    std::vector<Size> offsets_;
    std::vector<Poly> product_;
    T zero_, one_;
    Convolve convolve_;

    Poly multiply(Span a,Span b) const {
        if (a.empty() || b.empty()) return {};
        const Size limit=Poly().max_size();
        if (b.size()>limit || a.size()>limit-(b.size()-1))
            throw std::length_error("Hermite convolution too large");
        const Size length=a.size()+b.size()-1;
        if (std::min(a.size(),b.size())>cutoff) {
            auto c=convolve_(a,b);
            if (c.size()!=length) throw std::length_error("wrong Hermite convolution length");
            return c;
        }
        Poly c(length,zero_);
        for (Size i=0;i<a.size();++i)
            for (Size j=0;j<b.size();++j) c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    }

    Poly linear_power(T c,Size n) const {
        if (n==1) return {std::move(c),one_};
        Poly ans{one_}, base{c,one_};
        while (n) {
            if (n&1) ans=multiply(ans,base);
            n>>=1;
            if (n) base=multiply(base,base);
        }
        return ans;
    }

    void build(Size v,Size l,Size r) {
        if (r-l==1) {
            product_[v]=linear_power(zero_-points_[l].x,points_[l].multiplicity);
            return;
        }
        const Size m=l+(r-l)/2;
        build(2*v,l,m);
        build(2*v+1,m,r);
        product_[v]=multiply(product_[2*v],product_[2*v+1]);
    }

    Poly reciprocal(Span a,T a0inv,Size n) const {
        Poly h{std::move(a0inv)};
        while (h.size()<n) {
            const Size next=h.size()+std::min(h.size(),n-h.size());
            Poly e=multiply(a.first(std::min(next,a.size())),h);
            e.resize(next,zero_);
            for (auto& x:e) x=zero_-x;
            e[0]=e[0]+one_+one_;
            h=multiply(h,e);
            h.resize(next,zero_);
        }
        return h;
    }

    Poly remainder(Span f,Span g) const {
        if (f.size()<g.size()) return Poly(f.begin(),f.end());
        const Size degree=g.size()-1, qn=f.size()-degree;
        if (std::min(degree,qn)<=cutoff) {
            Poly a(f.begin(),f.end());
            for (Size k=qn;k-- > 0;)
                for (Size j=0;j<degree;++j) a[k+j]=a[k+j]-a[k+degree]*g[j];
            a.resize(degree,zero_);
            return a;
        }
        Poly gr(g.rbegin(),g.rbegin()+std::min(g.size(),qn));
        Poly fq(f.rbegin(),f.rbegin()+qn);
        Poly q=multiply(fq,reciprocal(gr,one_,qn));
        q.resize(qn,zero_);
        std::reverse(q.begin(),q.end());
        Poly rem=multiply(q,g.first(degree));
        rem.resize(degree,zero_);
        for (Size i=0;i<degree;++i) rem[i]=f[i]-rem[i];
        return rem;
    }

    Poly shifted(Span f,const T& c) const {
        if (f.size()<=1 || c==zero_) return Poly(f.begin(),f.end());
        std::vector<Poly> powers;
        if (f.size()>cutoff) {
            powers.push_back({c,one_});
            for (Size k=1;k<=((f.size()-1)/2);k*=2)
                powers.push_back(multiply(powers.back(),powers.back()));
        }
        const auto visit=[&](auto&& self,Span a)->Poly {
            if (a.size()<=cutoff) {
                Poly result(a.size(),zero_);
                for (Size i=a.size();i-- > 0;) {
                    for (Size j=a.size()-i;j-- > 1;)
                        result[j]=result[j]*c+result[j-1];
                    result[0]=result[0]*c+a[i];
                }
                return result;
            }
            const Size k=std::bit_floor(a.size()-1);
            const Poly low=self(self,a.first(k)), high=self(self,a.subspan(k));
            Poly ans=multiply(high,powers[std::bit_width(k)-1]);
            for (Size i=0;i<low.size();++i) ans[i]=ans[i]+low[i];
            return ans;
        };
        return visit(visit,f);
    }

    void evaluate_at(Size v,Size l,Size r,Span f,Poly& out) const {
        const Size count=r-l, degrees=offsets_[r]-offsets_[l];
        if (count==degrees && count<=cutoff) {
            for (Size i=l;i<r;++i) {
                T val=zero_;
                for (Size j=f.size();j-- > 0;) val=val*points_[i].x+f[j];
                out[offsets_[i]]=val;
            }
        } else if (count==1) {
            const Poly local=shifted(f,points_[l].x);
            std::copy(local.begin(),local.end(),out.begin()+offsets_[l]);
        } else {
            const Size m=l+count/2;
            evaluate_at(2*v,l,m,remainder(f,product_[2*v]),out);
            evaluate_at(2*v+1,m,r,remainder(f,product_[2*v+1]),out);
        }
    }

    void local_weights(Size v,Size l,Size r,Span outside,std::vector<Poly>& out) const {
        if (r-l==1) {
            out[l]=shifted(outside,points_[l].x);
            return;
        }
        const Size mid=l+(r-l)/2;
        for (int right=0;right<2;++right) {
            const Size j=2*v+right,k=2*v+(1-right);
            Poly a=remainder(outside,product_[j]), b=remainder(product_[k],product_[j]);
            Poly next=remainder(multiply(a,b),product_[j]);
            local_weights(j,right?mid:l,right?r:mid,next,out);
        }
    }

    Poly recover(Size v,Size l,Size r,const std::vector<Poly>& local) const {
        if (r-l==1) return local[l];
        const Size m=l+(r-l)/2;
        Poly a=multiply(recover(2*v,l,m,local),product_[2*v+1]);
        const Poly b=multiply(recover(2*v+1,m,r,local),product_[2*v]);
        for (Size i=0;i<a.size();++i) a[i]=a[i]+b[i];
        return a;
    }

public:
    HermitePointTree(std::span<const Point> points,T zero,T one,Convolve convolve,
                     Size max_total=4'000'000)
        : zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve)) {
        if (points.size()>product_.max_size()/4 || points.size()>max_total)
            throw std::length_error("too many Hermite points");
        offsets_.push_back(0);
        for (const auto& p:points) {
            if (p.multiplicity==0) throw std::invalid_argument("zero Hermite multiplicity");
            if (p.multiplicity>max_total-total() || p.multiplicity>=Poly().max_size()-total())
                throw std::length_error("Hermite multiplicity budget exceeded");
            offsets_.push_back(total()+p.multiplicity);
        }
        points_.assign(points.begin(),points.end());
        if (!points_.empty()) {
            product_.resize(4*points_.size());
            build(1,0,points_.size());
        }
    }

    Size size() const { return points_.size(); }
    Size total() const { return offsets_.empty() ? 0 : offsets_.back(); }
    std::span<const Size> offsets() const { return offsets_; }

    Poly evaluate(Span coefficients) const {
        Poly out(total(),zero_);
        if (size()) evaluate_at(1,0,size(),remainder(coefficients,product_[1]),out);
        return out;
    }

    template<class Inverse>
    Poly interpolate(Span jets,Inverse inverse) const {
        if (jets.size()!=total()) throw std::invalid_argument("wrong number of Hermite jets");
        if (!size()) return {};
        std::vector<Poly> local(size());
        if (size()==total()) {
            Poly derivative(total(),zero_);
            T k=one_;
            for (Size i=1;i<=total();++i,k=k+one_) derivative[i-1]=product_[1][i]*k;
            const Poly d=evaluate(derivative);
            for (Size i=0;i<size();++i) local[i]={d[i]};
        } else {
            local_weights(1,0,size(),Poly{one_},local);
        }
        Poly prefix(size()+1,one_);
        for (Size i=0;i<size();++i) {
            if (local[i].empty() || local[i][0]==zero_)
                throw std::invalid_argument("distinct Hermite points required for interpolation");
            prefix[i+1]=prefix[i]*local[i][0];
        }
        T inv=inverse(prefix.back());
        if (!(inv*prefix.back()==one_)) throw std::invalid_argument("invalid field inverse");
        for (Size i=size();i-- > 0;) {
            const T weight=inv*prefix[i];
            inv=inv*local[i][0];
            const Size m=points_[i].multiplicity;
            if (m==1) {
                local[i]={jets[offsets_[i]]*weight};
            } else {
                Poly f=multiply(jets.subspan(offsets_[i],m),reciprocal(local[i],weight,m));
                f.resize(m,zero_);
                local[i]=shifted(f,zero_-points_[i].x);
            }
        }
        return recover(1,0,size(),local);
    }
};

} // namespace eez::daily

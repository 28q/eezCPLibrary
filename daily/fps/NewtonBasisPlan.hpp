#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/NewtonBasisPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/NewtonBasisPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T,class Convolve>
class NewtonBasisPlan {
    using Poly=std::vector<T>;
    using Span=std::span<const T>;
    using S=std::size_t;
    static constexpr S cutoff=32;
    S n_;
    T zero_,one_;
    [[no_unique_address]] Convolve convolve_;
    std::vector<Poly> product_;

    Poly multiply(Span a,Span b)const{
        if(a.empty()||b.empty())return {};
        const S lim=Poly().max_size();
        if(b.size()>lim || a.size()>lim-(b.size()-1))
            throw std::length_error("Newton basis product too large");
        const S size=a.size()+b.size()-1;
        if(std::min(a.size(),b.size())>cutoff){
            Poly r=convolve_(a,b);
            if(r.size()!=size)throw std::length_error("incorrect Newton basis convolution length");
            return r;
        }
        Poly r(size,zero_);
        for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j)
            r[i+j]=r[i+j]+a[i]*b[j];
        return r;
    }
    void build(S v,Span nodes){
        if(nodes.size()==1){product_[v]={zero_-nodes[0],one_};return;}
        const S m=nodes.size()/2;
        build(2*v,nodes.first(m));build(2*v+1,nodes.subspan(m));
        product_[v]=multiply(product_[2*v],product_[2*v+1]);
    }
    Poly reciprocal(Span f,S size)const{
        Poly h{one_};
        while(h.size()<size){
            const S k=h.size()+std::min(h.size(),size-h.size());
            auto r=multiply(h,f.first(std::min(k,f.size())));
            r.resize(k,zero_);
            for(T& x:r)x=zero_-x;
            r[0]=r[0]+one_+one_;
            h=multiply(h,r);
            h.resize(k,zero_);
        }
        return h;
    }
    std::pair<Poly,Poly> divide(Span f,Span g)const{
        const S m=g.size()-1,n=f.size()-m;
        if(std::min(m,n)<=cutoff){
            Poly a(f.begin(),f.end()),q(n,zero_);
            for(S i=n;i--!=0;){
                q[i]=a[i+m];
                for(S j=0;j<m;++j)a[i+j]=a[i+j]-q[i]*g[j];
            }
            a.resize(m,zero_);
            return {std::move(a),std::move(q)};
        }
        const Poly reversed_g(g.rbegin(),g.rbegin()+std::min(n,g.size()));
        const Poly reversed_f(f.rbegin(),f.rbegin()+n);
        auto q=multiply(reversed_f,reciprocal(reversed_g,n));
        q.resize(n,zero_);std::reverse(q.begin(),q.end());
        auto a=multiply(q,g.first(m));a.resize(m,zero_);
        for(S i=0;i<m;++i)a[i]=f[i]-a[i];
        return {std::move(a),std::move(q)};
    }
    void split(S v,Span f,S offset,Poly& out)const{
        if(f.size()==1){out[offset]=f[0];return;}
        auto [a,b]=divide(f,product_[2*v]);
        split(2*v,a,offset,out);split(2*v+1,b,offset+a.size(),out);
    }
    Poly join(S v,Span f)const{
        if(f.size()==1)return {f[0]};
        const S m=f.size()/2;
        auto a=join(2*v,f.first(m));
        auto b=multiply(product_[2*v],join(2*v+1,f.subspan(m)));
        for(S i=0;i<m;++i)b[i]=b[i]+a[i];
        return b;
    }
    Poly padded(Span f)const{
        if(f.size()>n_)throw std::invalid_argument("Newton basis input too long");
        Poly out(f.begin(),f.end());
        out.resize(n_,zero_);
        return out;
    }
public:
    NewtonBasisPlan(Span nodes,T zero,T one,Convolve convolve,S max_nodes=4'000'000)
        :n_(nodes.size()),zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve)){
        if(n_>max_nodes || n_>product_.max_size()/4 || n_>=Poly().max_size())
            throw std::length_error("Newton basis node budget exceeded");
        if(n_){product_.resize(4*n_);build(1,nodes);}
    }
    S size()const{return n_;}
    Poly to_newton(Span coefficients)const{
        auto f=padded(coefficients);
        Poly out(n_,zero_);
        if(n_)split(1,f,0,out);
        return out;
    }
    Poly to_monomial(Span coefficients)const{
        auto f=padded(coefficients);
        return n_?join(1,f):Poly{};
    }
};

} // namespace eez::daily

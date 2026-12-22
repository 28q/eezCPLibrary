---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/PartialFractions.hpp
    title: "\u91CD\u6839\u306B\u5BFE\u5FDC\u3057\u305F\u90E8\u5206\u5206\u6570\u5206\
      \u89E3\u3068\u518D\u5408\u6210"
  - icon: ':warning:'
    path: tests/daily_rational_queries.cpp
    title: tests/daily_rational_queries.cpp
  - icon: ':warning:'
    path: tests/hermite_point_tree.cpp
    title: tests/hermite_point_tree.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/hermite-multipoint-evaluation.test.cpp
    title: verify/verify-yosupo-fps/hermite-multipoint-evaluation.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
    title: verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/HermitePointTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/HermitePointTree.hpp
  bundledCode: "#line 2 \"daily/fps/HermitePointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/HermitePointTree.hpp.html\n\
    // Product tree for exact multipoint Hasse jets and confluent interpolation.\n\
    \n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Convolve>\nclass HermitePointTree {\n    using\
    \ Poly = std::vector<T>;\n    using Span = std::span<const T>;\n    using Size\
    \ = std::size_t;\n    static constexpr Size cutoff = 32;\n\npublic:\n    struct\
    \ Point { T x; Size multiplicity; };\n\nprivate:\n    std::vector<Point> points_;\n\
    \    std::vector<Size> offsets_;\n    std::vector<Poly> product_;\n    T zero_,\
    \ one_;\n    Convolve convolve_;\n\n    Poly multiply(Span a,Span b) const {\n\
    \        if (a.empty() || b.empty()) return {};\n        const Size limit=Poly().max_size();\n\
    \        if (b.size()>limit || a.size()>limit-(b.size()-1))\n            throw\
    \ std::length_error(\"Hermite convolution too large\");\n        const Size length=a.size()+b.size()-1;\n\
    \        if (std::min(a.size(),b.size())>cutoff) {\n            auto c=convolve_(a,b);\n\
    \            if (c.size()!=length) throw std::length_error(\"wrong Hermite convolution\
    \ length\");\n            return c;\n        }\n        Poly c(length,zero_);\n\
    \        for (Size i=0;i<a.size();++i)\n            for (Size j=0;j<b.size();++j)\
    \ c[i+j]=c[i+j]+a[i]*b[j];\n        return c;\n    }\n\n    Poly linear_power(T\
    \ c,Size n) const {\n        if (n==1) return {std::move(c),one_};\n        Poly\
    \ ans{one_}, base{c,one_};\n        while (n) {\n            if (n&1) ans=multiply(ans,base);\n\
    \            n>>=1;\n            if (n) base=multiply(base,base);\n        }\n\
    \        return ans;\n    }\n\n    void build(Size v,Size l,Size r) {\n      \
    \  if (r-l==1) {\n            product_[v]=linear_power(zero_-points_[l].x,points_[l].multiplicity);\n\
    \            return;\n        }\n        const Size m=l+(r-l)/2;\n        build(2*v,l,m);\n\
    \        build(2*v+1,m,r);\n        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n\
    \    }\n\n    Poly reciprocal(Span a,T a0inv,Size n) const {\n        Poly h{std::move(a0inv)};\n\
    \        while (h.size()<n) {\n            const Size next=h.size()+std::min(h.size(),n-h.size());\n\
    \            Poly e=multiply(a.first(std::min(next,a.size())),h);\n          \
    \  e.resize(next,zero_);\n            for (auto& x:e) x=zero_-x;\n           \
    \ e[0]=e[0]+one_+one_;\n            h=multiply(h,e);\n            h.resize(next,zero_);\n\
    \        }\n        return h;\n    }\n\n    Poly remainder(Span f,Span g) const\
    \ {\n        if (f.size()<g.size()) return Poly(f.begin(),f.end());\n        const\
    \ Size degree=g.size()-1, qn=f.size()-degree;\n        if (std::min(degree,qn)<=cutoff)\
    \ {\n            Poly a(f.begin(),f.end());\n            for (Size k=qn;k-- >\
    \ 0;)\n                for (Size j=0;j<degree;++j) a[k+j]=a[k+j]-a[k+degree]*g[j];\n\
    \            a.resize(degree,zero_);\n            return a;\n        }\n     \
    \   Poly gr(g.rbegin(),g.rbegin()+std::min(g.size(),qn));\n        Poly fq(f.rbegin(),f.rbegin()+qn);\n\
    \        Poly q=multiply(fq,reciprocal(gr,one_,qn));\n        q.resize(qn,zero_);\n\
    \        std::reverse(q.begin(),q.end());\n        Poly rem=multiply(q,g.first(degree));\n\
    \        rem.resize(degree,zero_);\n        for (Size i=0;i<degree;++i) rem[i]=f[i]-rem[i];\n\
    \        return rem;\n    }\n\n    Poly shifted(Span f,const T& c) const {\n \
    \       if (f.size()<=1 || c==zero_) return Poly(f.begin(),f.end());\n       \
    \ std::vector<Poly> powers;\n        if (f.size()>cutoff) {\n            powers.push_back({c,one_});\n\
    \            for (Size k=1;k<=((f.size()-1)/2);k*=2)\n                powers.push_back(multiply(powers.back(),powers.back()));\n\
    \        }\n        const auto visit=[&](auto&& self,Span a)->Poly {\n       \
    \     if (a.size()<=cutoff) {\n                Poly result(a.size(),zero_);\n\
    \                for (Size i=a.size();i-- > 0;) {\n                    for (Size\
    \ j=a.size()-i;j-- > 1;)\n                        result[j]=result[j]*c+result[j-1];\n\
    \                    result[0]=result[0]*c+a[i];\n                }\n        \
    \        return result;\n            }\n            const Size k=std::bit_floor(a.size()-1);\n\
    \            const Poly low=self(self,a.first(k)), high=self(self,a.subspan(k));\n\
    \            Poly ans=multiply(high,powers[std::bit_width(k)-1]);\n          \
    \  for (Size i=0;i<low.size();++i) ans[i]=ans[i]+low[i];\n            return ans;\n\
    \        };\n        return visit(visit,f);\n    }\n\n    void evaluate_at(Size\
    \ v,Size l,Size r,Span f,Poly& out) const {\n        const Size count=r-l, degrees=offsets_[r]-offsets_[l];\n\
    \        if (count==degrees && count<=cutoff) {\n            for (Size i=l;i<r;++i)\
    \ {\n                T val=zero_;\n                for (Size j=f.size();j-- >\
    \ 0;) val=val*points_[i].x+f[j];\n                out[offsets_[i]]=val;\n    \
    \        }\n        } else if (count==1) {\n            const Poly local=shifted(f,points_[l].x);\n\
    \            std::copy(local.begin(),local.end(),out.begin()+offsets_[l]);\n \
    \       } else {\n            const Size m=l+count/2;\n            evaluate_at(2*v,l,m,remainder(f,product_[2*v]),out);\n\
    \            evaluate_at(2*v+1,m,r,remainder(f,product_[2*v+1]),out);\n      \
    \  }\n    }\n\n    void local_weights(Size v,Size l,Size r,Span outside,std::vector<Poly>&\
    \ out) const {\n        if (r-l==1) {\n            out[l]=shifted(outside,points_[l].x);\n\
    \            return;\n        }\n        const Size mid=l+(r-l)/2;\n        for\
    \ (int right=0;right<2;++right) {\n            const Size j=2*v+right,k=2*v+(1-right);\n\
    \            Poly a=remainder(outside,product_[j]), b=remainder(product_[k],product_[j]);\n\
    \            Poly next=remainder(multiply(a,b),product_[j]);\n            local_weights(j,right?mid:l,right?r:mid,next,out);\n\
    \        }\n    }\n\n    Poly recover(Size v,Size l,Size r,const std::vector<Poly>&\
    \ local) const {\n        if (r-l==1) return local[l];\n        const Size m=l+(r-l)/2;\n\
    \        Poly a=multiply(recover(2*v,l,m,local),product_[2*v+1]);\n        const\
    \ Poly b=multiply(recover(2*v+1,m,r,local),product_[2*v]);\n        for (Size\
    \ i=0;i<a.size();++i) a[i]=a[i]+b[i];\n        return a;\n    }\n\npublic:\n \
    \   HermitePointTree(std::span<const Point> points,T zero,T one,Convolve convolve,\n\
    \                     Size max_total=4'000'000)\n        : zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve))\
    \ {\n        if (points.size()>product_.max_size()/4 || points.size()>max_total)\n\
    \            throw std::length_error(\"too many Hermite points\");\n        offsets_.push_back(0);\n\
    \        for (const auto& p:points) {\n            if (p.multiplicity==0) throw\
    \ std::invalid_argument(\"zero Hermite multiplicity\");\n            if (p.multiplicity>max_total-total()\
    \ || p.multiplicity>=Poly().max_size()-total())\n                throw std::length_error(\"\
    Hermite multiplicity budget exceeded\");\n            offsets_.push_back(total()+p.multiplicity);\n\
    \        }\n        points_.assign(points.begin(),points.end());\n        if (!points_.empty())\
    \ {\n            product_.resize(4*points_.size());\n            build(1,0,points_.size());\n\
    \        }\n    }\n\n    Size size() const { return points_.size(); }\n    Size\
    \ total() const { return offsets_.empty() ? 0 : offsets_.back(); }\n    std::span<const\
    \ Size> offsets() const { return offsets_; }\n\n    Poly evaluate(Span coefficients)\
    \ const {\n        Poly out(total(),zero_);\n        if (size()) evaluate_at(1,0,size(),remainder(coefficients,product_[1]),out);\n\
    \        return out;\n    }\n\n    template<class Inverse>\n    Poly interpolate(Span\
    \ jets,Inverse inverse) const {\n        if (jets.size()!=total()) throw std::invalid_argument(\"\
    wrong number of Hermite jets\");\n        if (!size()) return {};\n        std::vector<Poly>\
    \ local(size());\n        if (size()==total()) {\n            Poly derivative(total(),zero_);\n\
    \            T k=one_;\n            for (Size i=1;i<=total();++i,k=k+one_) derivative[i-1]=product_[1][i]*k;\n\
    \            const Poly d=evaluate(derivative);\n            for (Size i=0;i<size();++i)\
    \ local[i]={d[i]};\n        } else {\n            local_weights(1,0,size(),Poly{one_},local);\n\
    \        }\n        Poly prefix(size()+1,one_);\n        for (Size i=0;i<size();++i)\
    \ {\n            if (local[i].empty() || local[i][0]==zero_)\n               \
    \ throw std::invalid_argument(\"distinct Hermite points required for interpolation\"\
    );\n            prefix[i+1]=prefix[i]*local[i][0];\n        }\n        T inv=inverse(prefix.back());\n\
    \        if (!(inv*prefix.back()==one_)) throw std::invalid_argument(\"invalid\
    \ field inverse\");\n        for (Size i=size();i-- > 0;) {\n            const\
    \ T weight=inv*prefix[i];\n            inv=inv*local[i][0];\n            const\
    \ Size m=points_[i].multiplicity;\n            if (m==1) {\n                local[i]={jets[offsets_[i]]*weight};\n\
    \            } else {\n                Poly f=multiply(jets.subspan(offsets_[i],m),reciprocal(local[i],weight,m));\n\
    \                f.resize(m,zero_);\n                local[i]=shifted(f,zero_-points_[i].x);\n\
    \            }\n        }\n        return recover(1,0,size(),local);\n    }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/HermitePointTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/HermitePointTree.hpp.html\n//\
    \ Product tree for exact multipoint Hasse jets and confluent interpolation.\n\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class T, class Convolve>\nclass HermitePointTree {\n    using Poly\
    \ = std::vector<T>;\n    using Span = std::span<const T>;\n    using Size = std::size_t;\n\
    \    static constexpr Size cutoff = 32;\n\npublic:\n    struct Point { T x; Size\
    \ multiplicity; };\n\nprivate:\n    std::vector<Point> points_;\n    std::vector<Size>\
    \ offsets_;\n    std::vector<Poly> product_;\n    T zero_, one_;\n    Convolve\
    \ convolve_;\n\n    Poly multiply(Span a,Span b) const {\n        if (a.empty()\
    \ || b.empty()) return {};\n        const Size limit=Poly().max_size();\n    \
    \    if (b.size()>limit || a.size()>limit-(b.size()-1))\n            throw std::length_error(\"\
    Hermite convolution too large\");\n        const Size length=a.size()+b.size()-1;\n\
    \        if (std::min(a.size(),b.size())>cutoff) {\n            auto c=convolve_(a,b);\n\
    \            if (c.size()!=length) throw std::length_error(\"wrong Hermite convolution\
    \ length\");\n            return c;\n        }\n        Poly c(length,zero_);\n\
    \        for (Size i=0;i<a.size();++i)\n            for (Size j=0;j<b.size();++j)\
    \ c[i+j]=c[i+j]+a[i]*b[j];\n        return c;\n    }\n\n    Poly linear_power(T\
    \ c,Size n) const {\n        if (n==1) return {std::move(c),one_};\n        Poly\
    \ ans{one_}, base{c,one_};\n        while (n) {\n            if (n&1) ans=multiply(ans,base);\n\
    \            n>>=1;\n            if (n) base=multiply(base,base);\n        }\n\
    \        return ans;\n    }\n\n    void build(Size v,Size l,Size r) {\n      \
    \  if (r-l==1) {\n            product_[v]=linear_power(zero_-points_[l].x,points_[l].multiplicity);\n\
    \            return;\n        }\n        const Size m=l+(r-l)/2;\n        build(2*v,l,m);\n\
    \        build(2*v+1,m,r);\n        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n\
    \    }\n\n    Poly reciprocal(Span a,T a0inv,Size n) const {\n        Poly h{std::move(a0inv)};\n\
    \        while (h.size()<n) {\n            const Size next=h.size()+std::min(h.size(),n-h.size());\n\
    \            Poly e=multiply(a.first(std::min(next,a.size())),h);\n          \
    \  e.resize(next,zero_);\n            for (auto& x:e) x=zero_-x;\n           \
    \ e[0]=e[0]+one_+one_;\n            h=multiply(h,e);\n            h.resize(next,zero_);\n\
    \        }\n        return h;\n    }\n\n    Poly remainder(Span f,Span g) const\
    \ {\n        if (f.size()<g.size()) return Poly(f.begin(),f.end());\n        const\
    \ Size degree=g.size()-1, qn=f.size()-degree;\n        if (std::min(degree,qn)<=cutoff)\
    \ {\n            Poly a(f.begin(),f.end());\n            for (Size k=qn;k-- >\
    \ 0;)\n                for (Size j=0;j<degree;++j) a[k+j]=a[k+j]-a[k+degree]*g[j];\n\
    \            a.resize(degree,zero_);\n            return a;\n        }\n     \
    \   Poly gr(g.rbegin(),g.rbegin()+std::min(g.size(),qn));\n        Poly fq(f.rbegin(),f.rbegin()+qn);\n\
    \        Poly q=multiply(fq,reciprocal(gr,one_,qn));\n        q.resize(qn,zero_);\n\
    \        std::reverse(q.begin(),q.end());\n        Poly rem=multiply(q,g.first(degree));\n\
    \        rem.resize(degree,zero_);\n        for (Size i=0;i<degree;++i) rem[i]=f[i]-rem[i];\n\
    \        return rem;\n    }\n\n    Poly shifted(Span f,const T& c) const {\n \
    \       if (f.size()<=1 || c==zero_) return Poly(f.begin(),f.end());\n       \
    \ std::vector<Poly> powers;\n        if (f.size()>cutoff) {\n            powers.push_back({c,one_});\n\
    \            for (Size k=1;k<=((f.size()-1)/2);k*=2)\n                powers.push_back(multiply(powers.back(),powers.back()));\n\
    \        }\n        const auto visit=[&](auto&& self,Span a)->Poly {\n       \
    \     if (a.size()<=cutoff) {\n                Poly result(a.size(),zero_);\n\
    \                for (Size i=a.size();i-- > 0;) {\n                    for (Size\
    \ j=a.size()-i;j-- > 1;)\n                        result[j]=result[j]*c+result[j-1];\n\
    \                    result[0]=result[0]*c+a[i];\n                }\n        \
    \        return result;\n            }\n            const Size k=std::bit_floor(a.size()-1);\n\
    \            const Poly low=self(self,a.first(k)), high=self(self,a.subspan(k));\n\
    \            Poly ans=multiply(high,powers[std::bit_width(k)-1]);\n          \
    \  for (Size i=0;i<low.size();++i) ans[i]=ans[i]+low[i];\n            return ans;\n\
    \        };\n        return visit(visit,f);\n    }\n\n    void evaluate_at(Size\
    \ v,Size l,Size r,Span f,Poly& out) const {\n        const Size count=r-l, degrees=offsets_[r]-offsets_[l];\n\
    \        if (count==degrees && count<=cutoff) {\n            for (Size i=l;i<r;++i)\
    \ {\n                T val=zero_;\n                for (Size j=f.size();j-- >\
    \ 0;) val=val*points_[i].x+f[j];\n                out[offsets_[i]]=val;\n    \
    \        }\n        } else if (count==1) {\n            const Poly local=shifted(f,points_[l].x);\n\
    \            std::copy(local.begin(),local.end(),out.begin()+offsets_[l]);\n \
    \       } else {\n            const Size m=l+count/2;\n            evaluate_at(2*v,l,m,remainder(f,product_[2*v]),out);\n\
    \            evaluate_at(2*v+1,m,r,remainder(f,product_[2*v+1]),out);\n      \
    \  }\n    }\n\n    void local_weights(Size v,Size l,Size r,Span outside,std::vector<Poly>&\
    \ out) const {\n        if (r-l==1) {\n            out[l]=shifted(outside,points_[l].x);\n\
    \            return;\n        }\n        const Size mid=l+(r-l)/2;\n        for\
    \ (int right=0;right<2;++right) {\n            const Size j=2*v+right,k=2*v+(1-right);\n\
    \            Poly a=remainder(outside,product_[j]), b=remainder(product_[k],product_[j]);\n\
    \            Poly next=remainder(multiply(a,b),product_[j]);\n            local_weights(j,right?mid:l,right?r:mid,next,out);\n\
    \        }\n    }\n\n    Poly recover(Size v,Size l,Size r,const std::vector<Poly>&\
    \ local) const {\n        if (r-l==1) return local[l];\n        const Size m=l+(r-l)/2;\n\
    \        Poly a=multiply(recover(2*v,l,m,local),product_[2*v+1]);\n        const\
    \ Poly b=multiply(recover(2*v+1,m,r,local),product_[2*v]);\n        for (Size\
    \ i=0;i<a.size();++i) a[i]=a[i]+b[i];\n        return a;\n    }\n\npublic:\n \
    \   HermitePointTree(std::span<const Point> points,T zero,T one,Convolve convolve,\n\
    \                     Size max_total=4'000'000)\n        : zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve))\
    \ {\n        if (points.size()>product_.max_size()/4 || points.size()>max_total)\n\
    \            throw std::length_error(\"too many Hermite points\");\n        offsets_.push_back(0);\n\
    \        for (const auto& p:points) {\n            if (p.multiplicity==0) throw\
    \ std::invalid_argument(\"zero Hermite multiplicity\");\n            if (p.multiplicity>max_total-total()\
    \ || p.multiplicity>=Poly().max_size()-total())\n                throw std::length_error(\"\
    Hermite multiplicity budget exceeded\");\n            offsets_.push_back(total()+p.multiplicity);\n\
    \        }\n        points_.assign(points.begin(),points.end());\n        if (!points_.empty())\
    \ {\n            product_.resize(4*points_.size());\n            build(1,0,points_.size());\n\
    \        }\n    }\n\n    Size size() const { return points_.size(); }\n    Size\
    \ total() const { return offsets_.empty() ? 0 : offsets_.back(); }\n    std::span<const\
    \ Size> offsets() const { return offsets_; }\n\n    Poly evaluate(Span coefficients)\
    \ const {\n        Poly out(total(),zero_);\n        if (size()) evaluate_at(1,0,size(),remainder(coefficients,product_[1]),out);\n\
    \        return out;\n    }\n\n    template<class Inverse>\n    Poly interpolate(Span\
    \ jets,Inverse inverse) const {\n        if (jets.size()!=total()) throw std::invalid_argument(\"\
    wrong number of Hermite jets\");\n        if (!size()) return {};\n        std::vector<Poly>\
    \ local(size());\n        if (size()==total()) {\n            Poly derivative(total(),zero_);\n\
    \            T k=one_;\n            for (Size i=1;i<=total();++i,k=k+one_) derivative[i-1]=product_[1][i]*k;\n\
    \            const Poly d=evaluate(derivative);\n            for (Size i=0;i<size();++i)\
    \ local[i]={d[i]};\n        } else {\n            local_weights(1,0,size(),Poly{one_},local);\n\
    \        }\n        Poly prefix(size()+1,one_);\n        for (Size i=0;i<size();++i)\
    \ {\n            if (local[i].empty() || local[i][0]==zero_)\n               \
    \ throw std::invalid_argument(\"distinct Hermite points required for interpolation\"\
    );\n            prefix[i+1]=prefix[i]*local[i][0];\n        }\n        T inv=inverse(prefix.back());\n\
    \        if (!(inv*prefix.back()==one_)) throw std::invalid_argument(\"invalid\
    \ field inverse\");\n        for (Size i=size();i-- > 0;) {\n            const\
    \ T weight=inv*prefix[i];\n            inv=inv*local[i][0];\n            const\
    \ Size m=points_[i].multiplicity;\n            if (m==1) {\n                local[i]={jets[offsets_[i]]*weight};\n\
    \            } else {\n                Poly f=multiply(jets.subspan(offsets_[i],m),reciprocal(local[i],weight,m));\n\
    \                f.resize(m,zero_);\n                local[i]=shifted(f,zero_-points_[i].x);\n\
    \            }\n        }\n        return recover(1,0,size(),local);\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/HermitePointTree.hpp
  requiredBy:
  - tests/hermite_point_tree.cpp
  - tests/daily_rational_queries.cpp
  - daily/fps/PartialFractions.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
  - verify/verify-yosupo-fps/hermite-multipoint-evaluation.test.cpp
documentation_of: daily/fps/HermitePointTree.hpp
layout: document
title: "Hermite \u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593"
---

`daily/fps/HermitePointTree.hpp` は、点 x ごとに `f(x+Z)` の低次係数を求め、
逆にその係数から多項式を復元します。通常の導関数を階乗で割るのではなく、
Hasse 係数を直接扱うので、重複度が標数以上でも利用できます。

## API

- `HermitePointTree<T,Convolve>(points,zero,one,convolve,max_total)`：
  入力は `Point{x,multiplicity}` の列。重複度は正で、総和の既定上限は400万です。
  係数型は厳密な体を想定します。`convolve(a,b)` は const 呼び出し可能で、
  低次から並ぶ `span<const T>` に対して長さ `a.size()+b.size()-1` のベクトルを返します。
- `size()` は点数、`total()` は全重複度、`offsets()` は累積重複度のビューです。
- `evaluate(coefficients)`：点 i の低次係数を `offsets()[i]` から重複度個、入力点順に返します。
  重複座標があっても評価できます。
- `interpolate(jets,inverse)`：同じ形式の係数列から次数が全重複度未満の多項式を復元します。
  返値は低次から全重複度個です。座標は相異なる必要があり、重複座標は例外です。
  `inverse(x)` は非零の体要素の逆元を返します。
  評価だけなら逆元は不要です。空の点列では評価・補間とも空です。

全重複度を D、点数を P、入力多項式の係数数を F、畳み込み費用を M とします。
構築は O(M(D) log P) です。
M(n)/n が非減少で通常の準線形畳み込みを用いる場合、
評価は O(M(max(F,D))+M(D) log D)、補間は
O(M(D) log D) に加え体の逆元1回です。点数 P は重複度の総和 D 以下です。
積木が保持する係数は O(D log P)。畳み込みの作業領域と最大サイズは
呼び出し側のバックエンドに依存します。

```cpp
#include <cassert>
#include <vector>
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/HermitePointTree.hpp"

int main() {
    using namespace eez::daily;
    using ntt998::mint;
    using Tree = HermitePointTree<mint,decltype(&ntt998::convolution)>;
    const Tree::Point points[] = { {2,2}, {3,1} };
    const Tree tree(points,0,1,ntt998::convolution);
    const std::vector<mint> f{0,0,1};
    const auto jets = tree.evaluate(f); // At 2: 4 + 4Z + ...; at 3: 9 + ...
    assert(jets == std::vector<mint>({4,4,9}));
    assert(tree.interpolate(jets,[](mint x){return x.inv();}) == f);
}
```

Library Checker の通常の多点評価・補間はすべての重複度が1の場合です。
重複度2以上や小標数は別の独立テストで確認しています。

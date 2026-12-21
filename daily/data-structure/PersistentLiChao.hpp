#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentLiChao.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentLiChao.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class PersistentLiChao {
public:
    using I=std::int64_t;
    using Version=std::size_t;
    struct Line {I a,b,id;};
    struct Result{I value,id;};

private:
    using S=std::size_t;
    struct Node {S left=0,right=0;std::optional<Line> line;};
    std::vector<I> x_;
    std::vector<Node> nodes_{Node{}};
    std::vector<S> roots_{0};
    bool max_;

    static Result eval(Line f,I x) {
        constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
        if((x>0&&(f.a<lo/x||f.a>hi/x))||
           (x<0&&((f.a>0&&x<lo/f.a)||(f.a<0&&f.a<hi/x))))
            throw std::overflow_error("PersistentLiChao product overflow");
        const I p=f.a*x;
        if((f.b>0&&p>hi-f.b)||(f.b<0&&p<lo-f.b))
            throw std::overflow_error("PersistentLiChao add overflow");
        return {p+f.b,f.id};
    }
    bool better(Result a,Result b) const {
        return a.value==b.value ? a.id<b.id : max_ ? a.value>b.value : a.value<b.value;
    }
    bool better(Line a,Line b,S i) const {return better(eval(a,x_[i]),eval(b,x_[i]));}
    S save(Node a){nodes_.push_back(a);return nodes_.size()-1;}
    S insert(S p,S l,S r,Line f) {
        Node a=nodes_[p];
        if(!a.line){a.line=f;return save(a);}
        const S m=l+(r-l)/2;
        if(better(f,*a.line,m))std::swap(f,*a.line);
        if(r-l>1){
            if(better(f,*a.line,l))a.left=insert(a.left,l,m,f);
            else if(better(f,*a.line,r-1))a.right=insert(a.right,m,r,f);
        }
        return save(a);
    }
    S segment(S p,S l,S r,S a,S b,Line f){
        if(r<=a||b<=l)return p;
        if(a<=l&&r<=b)return insert(p,l,r,f);
        const S m=l+(r-l)/2;
        Node next=nodes_[p];
        next.left=segment(next.left,l,m,a,b,f);next.right=segment(next.right,m,r,a,b,f);
        return save(next);
    }
    S rank(I x) const{return static_cast<S>(std::lower_bound(x_.begin(),x_.end(),x)-x_.begin());}

public:
    explicit PersistentLiChao(std::vector<I> xs,bool maximize=false):x_(std::move(xs)),max_(maximize){
        std::sort(x_.begin(),x_.end());x_.erase(std::unique(x_.begin(),x_.end()),x_.end());
    }
    S coordinates() const{return x_.size();}
    S versions() const{return roots_.size();}
    Version add_index_segment(Version v,S l,S r,Line f){
        if(l>r||r>x_.size())throw std::out_of_range("PersistentLiChao index range");
        S p=roots_.at(v);
        if(l<r){
            eval(f,x_[l]);eval(f,x_[r-1]);
            p=segment(p,0,x_.size(),l,r,f);
        }
        roots_.push_back(p);return roots_.size()-1;
    }
    Version add_line(Version v,Line f){return add_index_segment(v,0,x_.size(),f);}
    Version add_segment(Version v,I l,I r,Line f){
        if(l>r)throw std::out_of_range("PersistentLiChao coordinate range");
        return add_index_segment(v,rank(l),rank(r),f);
    }
    std::optional<Result> query(Version v,I x) const {
        S i=rank(x);
        if(i==x_.size()||x_[i]!=x)throw std::out_of_range("PersistentLiChao coordinate");
        std::optional<Result> ans;
        for(S p=roots_.at(v),l=0,r=x_.size();p;){
            const auto& a=nodes_[p];
            if(a.line){
                const auto z=eval(*a.line,x);
                if(!ans||better(z,*ans))ans=z;
            }
            if(r-l==1)break;
            const S m=l+(r-l)/2;
            if(i<m){r=m;p=a.left;}else{l=m;p=a.right;}
        }
        return ans;
    }
};

} // namespace eez::daily

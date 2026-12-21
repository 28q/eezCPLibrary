#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/Int32MinTree.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html
#ifndef __AVX2__
#error "Int32MinTree requires AVX2 (-mavx2)."
#endif
#include <bit>
#include <cassert>
#include <climits>
#include <stdexcept>
#include <immintrin.h>
#include <utility>
#include <vector>
namespace eez::fast {
class Int32MinTree {
    static_assert(sizeof(int)==4);
    struct alignas(32) Group { int x[8]; };
    using V=__m256i;
    int n_;
    std::vector<std::vector<Group>> a_;
    static V inf(){return _mm256_set1_epi32(INT_MAX);}
    static V load(const Group& g){return _mm256_load_si256(reinterpret_cast<const V*>(&g));}
    static int horizontal(V x){
        __m128i v=_mm_min_epi32(_mm256_castsi256_si128(x),_mm256_extracti128_si256(x,1));
        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0x4e));
        v=_mm_min_epi32(v,_mm_shuffle_epi32(v,0xb1));
        return _mm_cvtsi128_si32(v);
    }
    static V clip(V x,int lo,int hi){
        const auto i=_mm256_setr_epi32(0,1,2,3,4,5,6,7);
        auto ok=_mm256_and_si256(_mm256_cmpgt_epi32(i,_mm256_set1_epi32(lo-1)),
                                _mm256_cmpgt_epi32(_mm256_set1_epi32(hi),i));
        return _mm256_blendv_epi8(inf(),x,ok);
    }
    static unsigned less(V x,V threshold){return static_cast<unsigned>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(threshold,x))));}
    static std::vector<Group> filled(unsigned n){
        Group g{};
        _mm256_store_si256(reinterpret_cast<V*>(&g),inf());
        return std::vector<Group>(n,g);
    }
    int descend(unsigned h,unsigned node,V bound,bool left)const {
        while(h){
            const unsigned b=less(load(a_[--h][node]),bound);
            node=node*8+(left?std::countr_zero(b):std::bit_width(b)-1);
        }
        return static_cast<int>(node);
    }
public:
    explicit Int32MinTree(const std::vector<int>& v={}):n_(0){
        if(v.size()>static_cast<unsigned>(INT_MAX)) throw std::length_error("Int32MinTree size");
        n_=static_cast<int>(v.size());
        unsigned g=(v.size()+7)/8;
        if(!g)return;
        a_.push_back(filled(g));
        for(unsigned i=0;i<v.size();++i)a_[0][i/8].x[i%8]=v[i];
        while(g>1){
            auto next=filled((g+7)/8);
            for(unsigned i=0;i<g;++i)next[i/8].x[i%8]=horizontal(load(a_.back()[i]));
            g=(g+7)/8;
            a_.push_back(std::move(next));
        }
        top_=horizontal(load(a_.back()[0]));
    }
    int get(int i)const {assert(0<=i&&i<n_);return a_[0][i/8].x[i%8];}
    int all_prod()const{return top_;}
    void set(int i,int x){
        assert(0<=i&&i<n_);
        unsigned p=i;
        for(unsigned h=0;h<a_.size();++h){
            auto& g=a_[h][p/8];
            const int old=g.x[p%8];
            if(old==x)return;
            g.x[p%8]=x;p/=8;
            const bool last=h+1==a_.size();
            const int mn=last?top_:a_[h+1][p/8].x[p%8];
            // If neither value contributes to the minimum, no ancestor changes.
            if(x>=mn&&old>mn)return;
            x=x<mn?x:horizontal(load(g));
        }
        top_=x;
    }
    int prod(int l,int r)const {
        assert(0<=l&&l<=r&&r<=n_);
        if(l==r)return INT_MAX;
        if(l+1==r)return get(l);
        V v=inf();
        unsigned x=l,y=r;
        // Carry only complete groups up; accumulate fringe lanes in one vector.
        for(unsigned h=0;x<y;++h){
            const auto& a=a_[h];
            if(x/8==(y-1)/8){
                v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,(y-1)%8+1));
                break;
            }
            if(x%8)v=_mm256_min_epi32(v,clip(load(a[x/8]),x%8,8));
            if(y%8)v=_mm256_min_epi32(v,clip(load(a[y/8]),0,y%8));
            x=(x+7)/8;y/=8;
        }
        return horizontal(v);
    }
    // Smallest i>=l with a[i]<bound, n if none.
    int first_less(int l,int bound)const{
        assert(0<=l&&l<=n_);
        if(l==n_)return n_;
        auto b=_mm256_set1_epi32(bound);
        unsigned x=l;
        for(unsigned h=0;h<a_.size();++h){
            auto& a=a_[h];
            if(x/8>=a.size())break;
            if(unsigned mask=less(load(a[x/8]),b)&(255u<<(x%8)))return descend(h,(x&~7u)+std::countr_zero(mask),b,true);
            x=x/8+1;
        }
        return n_;
    }
    // Largest i<r with a[i]<bound, -1 if none.
    int last_less(int r,int bound)const{
        assert(0<=r&&r<=n_);
        auto b=_mm256_set1_epi32(bound);
        unsigned x=r;
        for(unsigned h=0;x;++h){
            auto& a=a_[h];
            const unsigned p=(x-1)/8, k=(x-1)%8+1;
            if(unsigned mask=less(load(a[p]),b)&((1u<<k)-1))return descend(h,p*8+std::bit_width(mask)-1,b,false);
            x=p;
        }
        return -1;
    }
private:
    int top_=INT_MAX;
};
}

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/HotPivotWaveletMatrix.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/HotPivotWaveletMatrix.hpp.html
#include "DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez {
namespace hot_pivot_detail {

// First plane marks positions unequal to the pivot. The second is indexed
// only by the rank in those positions, and records which side of the pivot
// each remaining value is on. The pivot itself never updates the second.
template<class Bits>
class Route {
    Bits cold_, above_;
public:
    using Counts=std::array<int,3>;
    struct Ranks {int old,old_rank,new_rank;};
private:
    static Counts counts(int pos,int cold,int above){
        return {cold-above,pos-cold,above};
    }
    static int rank(int pos,int cold,int above,int digit){
        return digit==0?cold-above:digit==1?pos-cold:above;
    }
public:
    int size()const{return cold_.size();}
    void clear(){cold_.clear();above_.clear();}
    void reserve(int n){cold_.reserve(n);}
    void prepare(){cold_.prepare_queries();above_.prepare_queries();}
    void build_uniform(int n,int d){
        assert(d==1);(void)d;
        cold_.build_packed(std::vector<std::uint64_t>((std::size_t(n)+63)/64),n);
        above_.clear();
    }
    void build(const std::vector<unsigned char>& tag){
        std::vector<std::uint64_t> cold((tag.size()+63)/64),above;
        int c=0;
        for(std::size_t i=0;i<tag.size();++i)if(tag[i]!=1){
            cold[i/64]|=std::uint64_t(1)<<(i%64);
            if((c&63)==0)above.push_back(0);
            if(tag[i]==2)above.back()|=std::uint64_t(1)<<(c&63);
            ++c;
        }
        cold_.build_packed(cold,int(tag.size()));
        above_.build_packed(above,c);
    }
    std::pair<Counts,Counts> rank_pair(int l,int r)const{
        const auto [a,b]=cold_.rank1_pair(l,r);
        const auto [x,y]=above_.rank1_pair(a,b);
        return {counts(l,a,x),counts(r,b,y)};
    }
    std::pair<int,int> rank_digit_pair(int l,int r,int d)const{
        const auto [a,b]=cold_.rank1_pair(l,r);
        if(d==1)return {l-a,r-b};
        const auto [x,y]=above_.rank1_pair(a,b);
        return {rank(l,a,x,d),rank(r,b,y,d)};
    }
    std::pair<int,int> access_rank(int i)const{
        const auto [present,c]=cold_.access_rank(i);
        if(!present)return {1,i-c};
        const auto [high,q]=above_.access_rank(c);
        return {high?2:0,high?q:c-q};
    }
    template<int Width>
    void access_rank_batch(const int* ids,int* digits,int* positions)const{
        std::array<bool,Width> hit;
        std::array<int,Width> cold;
        cold_.template access_rank_batch<Width>(ids,hit.data(),cold.data());
        for(int j=0;j<Width;++j){
            if(!hit[j]){digits[j]=1;positions[j]=ids[j]-cold[j];}
            else{
                const auto [high,q]=above_.access_rank(cold[j]);
                digits[j]=high?2:0;positions[j]=high?q:cold[j]-q;
            }
        }
    }
    int insert_rank(int i,int d){
        const int c=cold_.insert_rank(i,d!=1);
        if(d==1)return i-c;
        const int q=above_.insert_rank(c,d==2);
        return rank(i,c,q,d);
    }
    std::pair<int,int> erase_rank(int i){
        const auto [present,c]=cold_.erase_rank(i);
        if(!present)return {1,i-c};
        const auto [high,q]=above_.erase_rank(c);
        return {high?2:0,high?q:c-q};
    }
    Ranks set_rank(int i,int d){
        const auto [present,c]=cold_.set_rank(i,d!=1);
        if(!present){
            if(d==1)return {1,i-c,i-c};
            const int q=above_.insert_rank(c,d==2);
            return {1,i-c,rank(i,c,q,d)};
        }
        const auto [high,q]=d==1?above_.erase_rank(c):above_.set_rank(c,d==2);
        const int old=high?2:0;
        return {old,rank(i,c,q,old),rank(i,c,q,d)};
    }
};

// Optional exact strategy for an integer sequence dominated by one value.
// Category 0 = below pivot, 1 = pivot, 2 = above pivot.
// The pivot can be chosen at construction; future values are unrestricted.
template<class T,int LOG,class ColdMatrix,class TagRoute>
class Matrix {
    static_assert(std::is_integral_v<T> && !std::is_same_v<T,bool> && sizeof(T)<=sizeof(std::uint64_t));
    static_assert(1<=LOG && LOG<=64);
    using Route=TagRoute;
    using Hist=typename Route::Counts;
    // Historical binary snapshots advance by 64 after the last block.
    static constexpr int max_length=std::numeric_limits<int>::max()-63;
    struct Slice {
        Hist l,r;
        int count(int d)const{return r[d]-l[d];}
        int preceding(int d)const{return d==0?0:count(0)+(d==2?count(1):0);}
    };
    std::optional<T> pivot_;
    Route route_;
    std::array<ColdMatrix,2> cold_;

    static bool valid(T x){
        if constexpr(std::is_signed_v<T>)if(x<0)return false;
        if constexpr(LOG<64)return std::uint64_t(x)<(std::uint64_t(1)<<LOG);
        else return true;
    }
    static std::optional<T> choose(const std::vector<T>& a){
        if(a.size()<64)return std::nullopt;
        constexpr int k=128;
        std::array<T,k> sample;
        for(int i=0;i<k;++i)sample[i]=a[std::uint64_t(i)*(a.size()-1)/(k-1)];
        std::sort(sample.begin(),sample.end());
        int best=0;T x{};
        for(int i=0;i<k;){
            int j=i+1;
            while(j<k&&sample[j]==sample[i])++j;
            if(j-i>best){best=j-i;x=sample[i];}
            i=j;
        }
        if(best<k/5)return std::nullopt;
        const auto count=std::size_t(std::count(a.begin(),a.end(),x));
        if(count<=a.size()/4)return std::nullopt;
        return x;
    }
    static std::size_t side(int d){return d==0?0:1;}
    int cat(T x)const{return x<*pivot_?0:x>*pivot_?2:1;}
    void check([[maybe_unused]] int l,[[maybe_unused]] int r)const{
        assert(0<=l&&l<=r&&r<=size());
    }
    Slice split(int l,int r)const{
        const auto [a,b]=route_.rank_pair(l,r);
        return {a,b};
    }
    int less_at(const Slice& s,T x)const{
        const int d=cat(x);
        return s.preceding(d)+(d==1?0:cold_[side(d)].range_freq(s.l[d],s.r[d],x));
    }
    void build_impl(const std::vector<T>& a,std::optional<T> pivot){
        if(a.size()>std::size_t(max_length))throw std::length_error("hot pivot wavelet length");
        if(pivot&&!valid(*pivot))throw std::invalid_argument("hot pivot wavelet value");
        for([[maybe_unused]] T x:a)assert(valid(x));
        clear();pivot_=pivot;
        if(!pivot_){cold_[0].build(a);return;}
        std::vector<T> low,high;
        std::vector<unsigned char> tags(a.size());
        for(std::size_t i=0;i<a.size();++i){
            const int d=cat(a[i]);tags[i]=static_cast<unsigned char>(d);
            if(d==0)low.push_back(a[i]);else if(d==2)high.push_back(a[i]);
        }
        if(low.empty()&&high.empty())route_.build_uniform(int(a.size()),1);
        else route_.build(tags);
        route_.prepare();
        cold_[0].build(low);cold_[1].build(high);
    }

public:
    using value_type=T;
    struct Counts {int less,equal,greater;};
    struct Quantile {T value;int less,equal;};
    struct Neighbors {std::optional<T> previous,next;};

private:
    template<bool Previous,bool Next>
    Neighbors near(int l,int r,T x)const{
        check(l,r);
        if(!pivot_){
            if constexpr(Previous&&Next){
                const auto q=cold_[0].neighbors(l,r,x);
                return {q.previous,q.next};
            }else{
                Neighbors out;
                if constexpr(Previous)out.previous=cold_[0].prev_value(l,r,x);
                if constexpr(Next)out.next=cold_[0].next_value(l,r,x);
                return out;
            }
        }
        if(l==r)return {};
        const auto s=split(l,r);
        const int d=cat(x);
        Neighbors out;
        if constexpr(Previous){
            if(d==2&&s.count(2))out.previous=cold_[1].prev_value(s.l[2],s.r[2],x);
            if(!out.previous&&d==2&&s.count(1))out.previous=pivot_;
            if(!out.previous&&s.count(0)){
                if(d==0)out.previous=cold_[0].prev_value(s.l[0],s.r[0],x);
                else out.previous=cold_[0].kth_largest(s.l[0],s.r[0],0);
            }
        }
        if constexpr(Next){
            if(d==0&&s.count(0))out.next=cold_[0].next_value(s.l[0],s.r[0],x);
            if(!out.next&&d!=2&&s.count(1))out.next=pivot_;
            if(!out.next&&s.count(2)){
                if(d==2)out.next=cold_[1].next_value(s.l[2],s.r[2],x);
                else out.next=cold_[1].kth_smallest(s.l[2],s.r[2],0);
            }
        }
        return out;
    }
public:
    Matrix()=default;
    explicit Matrix(const std::vector<T>& a){build(a);}
    Matrix(const std::vector<T>& a,T pivot){build(a,pivot);}
    void build(const std::vector<T>& a){
        if(a.size()>std::size_t(max_length))throw std::length_error("hot pivot wavelet length");
        build_impl(a,choose(a));
    }
    void build(const std::vector<T>& a,T pivot){build_impl(a,pivot);}

    // Explicitly pick a most frequent value if its frequency exceeds n/4.
    // Edits never call this method automatically.
    bool retune_pivot(){
        const int n=size();
        if(pivot_&&n-cold_size()>n/2)return false;
        std::optional<T> next;
        int best=n/4;
        if(n){
            // Every unmarked contiguous rank interval has at most floor(n/4)
            // entries, so these three ranks see every qualifying value.
            const std::array<int,3> probes{n/2,n/4,int(std::uint64_t(3)*n/4)};
            for(int k:probes){
                const auto q=kth_smallest_with_count(0,n,k);
                if(q.equal>best||(q.equal==best&&next&&q.value<*next)){
                    next=q.value;
                    best=q.equal;
                }
                if(best>n/2)break;
            }
        }
        if(next==pivot_)return false;
        if(!n){clear();return true;}
        if(best==n){
            clear();
            pivot_=next;
            route_.build_uniform(n,1);
            return true;
        }
        std::vector<T> values(static_cast<std::size_t>(n));
        prepare_quad_queries();
        constexpr int batch=256;
        std::array<int,batch> positions;
        for(int p=0;p<n;){
            const int len=std::min(batch,n-p);
            for(int j=0;j<len;++j)positions[j]=p+j;
            access_many(positions.data(),len,values.data()+p);
            p+=len;
        }
        build_impl(values,next);
        return true;
    }

    void clear(){pivot_.reset();route_.clear();for(auto& a:cold_)a.clear();}
    int size()const{return pivot_?route_.size():cold_[0].size();}
    bool empty()const{return size()==0;}
    std::optional<T> pivot()const{return pivot_;}
    int cold_size()const{return cold_[0].size()+cold_[1].size();}
    void reserve(int n){assert(n>=0);if(pivot_)route_.reserve(n);else cold_[0].reserve(n);}
    void prepare_queries(){
        if(pivot_){route_.prepare();cold_[1].prepare_queries();}
        cold_[0].prepare_queries();
    }
    void prepare_quad_queries(){
        if(pivot_){route_.prepare();cold_[1].prepare_quad_queries();}
        cold_[0].prepare_quad_queries();
    }
    T access(int i)const{
        assert(0<=i&&i<size());
        if(!pivot_)return cold_[0].access(i);
        const auto [d,p]=route_.access_rank(i);
        return d==1?*pivot_:cold_[side(d)].access(p);
    }
    T get(int i)const{return access(i);}
    T operator[](int i)const{return access(i);}
    void access_many(const int* source,std::size_t count,T* result)const{
        if(!pivot_){cold_[0].access_many(source,count,result);return;}
        assert(!count||(source&&result));
        static constexpr int width=16;
        for(std::size_t i=0;i<count;){
            const int m=int(std::min(count-i,std::size_t(width)));
            std::array<int,width> digits,ranks;
            if(m==width)route_.template access_rank_batch<width>(source+i,digits.data(),ranks.data());
            else for(int j=0;j<m;++j){const auto z=route_.access_rank(source[i+j]);digits[j]=z.first;ranks[j]=z.second;}
            std::array<std::array<int,width>,2> p,where;
            std::array<T,width> output;
            std::array<int,2> count_side{};
            for(int j=0;j<m;++j){
                const int d=digits[j];
                if(d==1){result[i+j]=*pivot_;continue;}
                const auto s=side(d);const int k=count_side[s]++;
                p[s][k]=ranks[j];where[s][k]=j;
            }
            for(std::size_t s=0;s<2;++s){
                cold_[s].access_many(p[s].data(),count_side[s],output.data());
                for(int j=0;j<count_side[s];++j)result[i+where[s][j]]=output[j];
            }
            i+=m;
        }
    }
    std::vector<T> access_many(const std::vector<int>& source)const{
        std::vector<T> out(source.size());access_many(source.data(),source.size(),out.data());return out;
    }
    void insert(int i,T x){
        assert(0<=i&&i<=size()&&valid(x));
        if(size()==max_length)throw std::length_error("hot pivot wavelet length");
        if(!pivot_){cold_[0].insert(i,x);return;}
        const int d=cat(x),p=route_.insert_rank(i,d);
        if(d!=1)cold_[side(d)].insert(p,x);
    }
    void push_back(T x){insert(size(),x);}
    T erase(int i){
        assert(0<=i&&i<size());
        if(!pivot_)return cold_[0].erase(i);
        const auto [d,p]=route_.erase_rank(i);
        return d==1?*pivot_:cold_[side(d)].erase(p);
    }
    T pop_back(){assert(!empty());return erase(size()-1);}
    T set(int i,T x){
        assert(0<=i&&i<size()&&valid(x));
        if(!pivot_)return cold_[0].set(i,x);
        if(x==*pivot_&&cold_size()==0)return x;
        const int d=cat(x);const auto r=route_.set_rank(i,d);
        if(d==r.old)return d==1?*pivot_:cold_[side(d)].set(r.old_rank,x);
        const auto old=r.old==1?*pivot_:cold_[side(r.old)].erase(r.old_rank);
        if(d!=1)cold_[side(d)].insert(r.new_rank,x);
        return old;
    }
    int rank(T x,int l,int r)const{
        check(l,r);
        if(!pivot_)return cold_[0].rank(x,l,r);
        if(l==r)return 0;
        const int d=cat(x);const auto [a,b]=route_.rank_digit_pair(l,r,d);
        return d==1?b-a:cold_[side(d)].rank(x,a,b);
    }
    int rank(T x,int r)const{return rank(x,0,r);}
    int count(int l,int r,T x)const{return rank(x,l,r);}
    Counts rank_all(int l,int r,T x)const{
        check(l,r);
        if(!pivot_){const auto q=cold_[0].rank_all(l,r,x);return {q.less,q.equal,q.greater};}
        if(l==r)return {};
        const int d=cat(x);const auto s=split(l,r);
        if(d==1)return {s.count(0),s.count(1),s.count(2)};
        const auto q=cold_[side(d)].rank_all(s.l[d],s.r[d],x);
        const int less=s.preceding(d)+q.less;
        return {less,q.equal,r-l-less-q.equal};
    }
    int range_freq(int l,int r,T upper)const{
        check(l,r);
        if(!pivot_)return cold_[0].range_freq(l,r,upper);
        if(l==r)return 0;
        return less_at(split(l,r),upper);
    }
    std::pair<int,int> count_less_pair(int l,int r,T lo,T hi)const{
        check(l,r);assert(lo<=hi);
        if(!pivot_)return cold_[0].count_less_pair(l,r,lo,hi);
        if(l==r)return {};
        const int a=cat(lo),b=cat(hi);const auto s=split(l,r);
        if(a==b&&a!=1){
            const auto q=cold_[side(a)].count_less_pair(s.l[a],s.r[a],lo,hi);
            const int p=s.preceding(a);return {p+q.first,p+q.second};
        }
        return {less_at(s,lo),less_at(s,hi)};
    }
    int range_freq(int l,int r,T lo,T hi)const{
        check(l,r);if(!(lo<hi))return 0;
        const auto [a,b]=count_less_pair(l,r,lo,hi);
        return b-a;
    }
    Quantile kth_smallest_with_count(int l,int r,int k)const{
        check(l,r);assert(0<=k&&k<r-l);
        if(!pivot_){const auto q=cold_[0].kth_smallest_with_count(l,r,k);return {q.value,q.less,q.equal};}
        const auto s=split(l,r);const int low=s.count(0),same=s.count(1);
        if(k<low){const auto q=cold_[0].kth_smallest_with_count(s.l[0],s.r[0],k);return {q.value,q.less,q.equal};}
        if(k<low+same)return {*pivot_,low,same};
        const auto q=cold_[1].kth_smallest_with_count(s.l[2],s.r[2],k-low-same);
        return {q.value,q.less+low+same,q.equal};
    }
    T kth_smallest(int l,int r,int k)const{return kth_smallest_with_count(l,r,k).value;}
    T kth_largest(int l,int r,int k)const{return kth_smallest(l,r,r-l-1-k);}
    Neighbors neighbors(int l,int r,T x)const{return near<true,true>(l,r,x);}
    std::optional<T> prev_value(int l,int r,T x)const{return near<true,false>(l,r,x).previous;}
    std::optional<T> next_value(int l,int r,T x)const{return near<false,true>(l,r,x).next;}
};
} // namespace hot_pivot_detail

template<class T=int,int LOG=std::numeric_limits<T>::digits>
using HotPivotWaveletMatrix=hot_pivot_detail::Matrix<
    T,LOG,DynamicWaveletMatrix<T,LOG>,hot_pivot_detail::Route<DynamicBitVector>>;
} // namespace eez

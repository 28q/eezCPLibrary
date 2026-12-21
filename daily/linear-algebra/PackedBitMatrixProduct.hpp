#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PackedBitMatrixProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PackedBitMatrixProduct.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Dense F_2 matrix with a portable block-table product.
class PackedBitMatrix {
    using U=std::uint64_t;
    std::size_t rows_,cols_,words_;
    std::vector<U> data_;
    void check(std::size_t i,std::size_t j) const {
        if(i>=rows_||j>=cols_)throw std::out_of_range("bit matrix coordinate");
    }
public:
    PackedBitMatrix(std::size_t rows,std::size_t cols)
        :rows_(rows),cols_(cols),words_(cols/64+(cols%64!=0)) {
        if(words_&&rows>data_.max_size()/words_)throw std::length_error("bit matrix is too large");
        data_.resize(rows*words_);
    }
    std::size_t rows() const{return rows_;}
    std::size_t cols() const{return cols_;}
    bool get(std::size_t i,std::size_t j) const{
        check(i,j);return (data_[i*words_+j/64]>>(j%64))&1;
    }
    void set(std::size_t i,std::size_t j,bool value=true) {
        check(i,j);
        auto& w=data_[i*words_+j/64];
        const U b=U{1}<<(j%64);
        if(value)w|=b;else w&=~b;
    }
    PackedBitMatrix multiply(const PackedBitMatrix& b,unsigned block_bits=8) const {
        if(cols_!=b.rows_)throw std::invalid_argument("bit matrix product dimensions");
        if(!block_bits||block_bits>10)throw std::invalid_argument("block_bits must be in [1,10]");
        PackedBitMatrix c(rows_,b.cols_);
        if(!rows_||!cols_||!c.words_)return c;
        std::vector<U> table;
        const auto k=std::size_t{1}<<std::min<std::size_t>(block_bits,cols_);
        if(c.words_>table.max_size()/k)throw std::length_error("bit product work table too large");
        table.resize(k*c.words_);
        for(std::size_t first=0;first<cols_;){
            const auto bits=std::min<std::size_t>(block_bits,cols_-first);
            const auto masks=U{1}<<bits;
            for(std::size_t j=0;j<bits;++j){
                const auto power=std::size_t{1}<<j;
                const auto* row=b.data_.data()+(first+j)*c.words_;
                for(std::size_t h=0;h<power;++h){
                    const auto* from=table.data()+h*c.words_;
                    auto* to=table.data()+(h+power)*c.words_;
                    for(std::size_t w=0;w<c.words_;++w)to[w]=from[w]^row[w];
                }
            }
            const auto shift=first%64;
            const auto w=first/64;
            for(std::size_t i=0;i<rows_;++i){
                U mask=data_[i*words_+w]>>shift;
                if(shift+bits>64)mask|=data_[i*words_+w+1]<<(64-shift);
                mask&=masks-1;
                if(!mask)continue;
                auto* to=c.data_.data()+i*c.words_;
                const auto* from=table.data()+mask*c.words_;
                for(std::size_t j=0;j<c.words_;++j)to[j]^=from[j];
            }
            first+=bits;
        }
        return c;
    }
};

} // namespace eez::daily

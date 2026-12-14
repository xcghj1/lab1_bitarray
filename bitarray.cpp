#include "bitarray.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace{
    const int BITS = std::numeric_limits<unsigned long>::digits;
    int word_count(int n){
        return static_cast<int>((static_cast<unsigned long long>(n) + BITS - 1) / BITS);
    }
}

BitArray::BitArray() : num_bits(0) {}
BitArray::~BitArray() = default;

BitArray::BitArray(int num_bits, unsigned long value){
    if(num_bits < 0)
        throw std::invalid_argument("Negative size");
    this->num_bits = num_bits;
    bits.resize(word_count(num_bits), 0);
    if(!bits.empty())
        bits[0] = value;
    reset_last_word();
}

BitArray::BitArray(const BitArray& b) : bits(b.bits), num_bits(b.num_bits){}

void BitArray::swap(BitArray& b){
    bits.swap(b.bits);
    std::swap(num_bits, b.num_bits);
}

BitArray& BitArray::operator=(const BitArray& b){
    if (this != &b){
        BitArray temp(b);
        swap(temp);
    }
    return *this;
}

void BitArray::reset_last_word(){
    if(num_bits == 0 || num_bits % BITS == 0){
        return;
    }
    int remainder = num_bits % BITS;
    bits.back() &= (1UL << remainder) - 1;
}

void BitArray::resize(int num_bits, bool value){
    if (num_bits < 0)
        throw std::invalid_argument("Negative size");
    if (num_bits == this->num_bits)
        return;
    int old_size = this->num_bits;
    bits.resize(word_count(num_bits), 0);
    this->num_bits = num_bits;
    if(value){
        for(int i = old_size; i < num_bits; ++i)
            set(i);
    }
    reset_last_word();
}

void BitArray::clear(){
    bits.clear();
    num_bits = 0;
}

void BitArray::push_back(bool bit){
    if (num_bits == std::numeric_limits<int>::max())
        throw std::length_error("BitArray is too large");
    resize(num_bits + 1, bit);
}

BitArray& BitArray::operator&=(const BitArray& b){
    if (num_bits != b.num_bits)
        throw std::invalid_argument("Different sizes");
    for (int i = 0; i < static_cast<int>(bits.size()); ++i)
        bits[i] &= b.bits[i];
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b){
    if(num_bits != b.num_bits)
        throw std::invalid_argument("Different sizes");
    for (int i = 0; i < static_cast<int>(bits.size()); ++i)
        bits[i] |= b.bits[i];
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b){
    if (num_bits != b.num_bits)
        throw std::invalid_argument("Different sizes");
    for (int i = 0; i < static_cast<int>(bits.size()); ++i)
        bits[i] ^= b.bits[i];
    return *this;
}

BitArray& BitArray::operator<<=(int n){
    if(n < 0)
        throw std::invalid_argument("Negative shift");
    if(n == 0)
        return *this;
    if(n >= num_bits)
        return reset();
    for(int i = num_bits - 1; i >= n; --i)
        set(i, (*this)[i - n]);
    for(int i = 0; i < n; ++i)
        reset(i);
    return *this;
}

BitArray& BitArray::operator>>=(int n){
    if(n < 0)
        throw std::invalid_argument("Negative shift");
    if(n == 0)
        return *this;
    if(n >= num_bits)
        return reset();
    for(int i = 0; i < num_bits - n; ++i)
        set(i, (*this)[i + n]);
    for(int i = num_bits - n; i < num_bits; ++i)
        reset(i);
    return *this;
}

BitArray BitArray::operator<<(int n) const{
    BitArray result(*this);
    result <<= n;
    return result;
}

BitArray BitArray::operator>>(int n) const{
    BitArray result(*this);
    result >>= n;
    return result;
}

BitArray& BitArray::set(int n, bool val){
    if(n < 0 || n >= num_bits)
        throw std::out_of_range("Index out of range");
    unsigned long mask = 1UL << (n % BITS);
    if(val)
        bits[n / BITS] |= mask;
    else
        bits[n / BITS] &= ~mask;
    return *this;
}

BitArray& BitArray::set(){
    std::fill(bits.begin(), bits.end(), ~0UL);
    reset_last_word();
    return *this;
}

BitArray& BitArray::reset(int n){
    return set(n, false);
}

BitArray& BitArray::reset(){
    std::fill(bits.begin(), bits.end(), 0);
    return *this;
}

bool BitArray::any() const{
    for (unsigned long word : bits){
        if (word != 0)
            return true;
    }
    return false;
}

bool BitArray::none() const{
    return !any();
}

BitArray BitArray::operator~() const{
    BitArray result(*this);
    for (unsigned long& word : result.bits)
        word = ~word;
    result.reset_last_word();
    return result;
}

int BitArray::count() const{
    int result = 0;
    for (int i = 0; i < num_bits; ++i){
        if ((*this)[i])
            ++result;
    }
    return result;
}

bool BitArray::operator[](int i) const{
    if (i < 0 || i >= num_bits)
        throw std::out_of_range("Index out of range");

    return (bits[i / BITS] >> (i % BITS)) & 1UL;
}

int BitArray::size() const{
    return num_bits;
}

bool BitArray::empty() const{
    return num_bits == 0;
}

std::string BitArray::to_string() const{
    std::string result;
    result.reserve(num_bits);
    for (int i = num_bits - 1; i >= 0; --i)
        if((*this)[i]){
            result += '1';
        }
        else {
            result += '0';
        }
    return result;
}

bool operator==(const BitArray& a, const BitArray& b){
    if (a.size() != b.size())
        return false;
    for (int i = 0; i < a.size(); ++i){
        if (a[i] != b[i])
            return false;
    }

    return true;
}

bool operator!=(const BitArray& a, const BitArray& b){
    return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2){
    BitArray result(b1);
    result &= b2;
    return result;
}

BitArray operator|(const BitArray& b1, const BitArray& b2){
    BitArray result(b1);
    result |= b2;
    return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2){
    BitArray result(b1);
    result ^= b2;
    return result;
}

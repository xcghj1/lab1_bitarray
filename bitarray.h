#ifndef BITARRAY_H
#define BITARRAY_H

#include <vector>
#include <string>

class BitArray{
private:
    std::vector<unsigned long> bits;
    int num_bits;
    void reset_last_word();

public:
    BitArray(); //constructor
    ~BitArray(); //destructor

    explicit BitArray(int num_bits, unsigned long value = 0); //Constructs a bit array of num_bits initialized with value
                                                              
    BitArray(const BitArray& b); //copy constructor

    void swap(BitArray& b); //Swaps the values of two bit arrays.
    BitArray& operator=(const BitArray& b);

    void resize(int num_bits, bool value = false);  //Resizes the array, filling new bits with value
    void clear(); //Clears the array
    void push_back(bool bit); //Adds a new bit to the end of the array

    BitArray& operator&=(const BitArray& b);
    BitArray& operator|=(const BitArray& b);
    BitArray& operator^=(const BitArray& b);

    BitArray& operator<<=(int n);
    BitArray& operator>>=(int n);

    BitArray operator<<(int n) const;
    BitArray operator>>(int n) const;

    BitArray& set(int n, bool val = true); //Sets the bit at index n to value val
    BitArray& set(); //Sets all bits to true

    BitArray& reset(int n); //Sets the bit at index n to false
    BitArray& reset(); //Sets all bits to false

    bool any() const; //Returns true if the array contains at least one true bit
    bool none() const; //Returns true if all bits in the array are false

    BitArray operator~() const; //Bitwise inversion

    int count() const; //Counts the number of set bits
    bool operator[](int i) const;  //Returns the value of the bit at index i

    int size() const;
    bool empty() const;

    std::string to_string() const; //Returns a string representation of the array
};

bool operator==(const BitArray& a, const BitArray& b);
bool operator!=(const BitArray& a, const BitArray& b);

BitArray operator&(const BitArray& b1, const BitArray& b2);
BitArray operator|(const BitArray& b1, const BitArray& b2);
BitArray operator^(const BitArray& b1, const BitArray& b2);

#endif

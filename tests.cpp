#include <gtest/gtest.h>
#include "bitarray.h"
#include <stdexcept>


TEST(BitArrayTest, Constructor) {
    BitArray a;
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.to_string(), "");
}


TEST(BitArrayTest, ConstructorWithSize) {
    BitArray a(5, 19);
    EXPECT_EQ(a.size(), 5);
    EXPECT_EQ(a.to_string(), "10011");
    BitArray b(5, 0);
    EXPECT_EQ(b.to_string(), "00000");
}


TEST(BitArrayTest, CopyConstructor) {
    BitArray a(5, 19);
    BitArray b(a);
    EXPECT_EQ(b.to_string(), "10011");
    EXPECT_EQ(a, b);
}


TEST(BitArrayTest, Swap) {
    BitArray a(4, 5);
    BitArray b(4, 3);
    a.swap(b);
    EXPECT_EQ(a.to_string(), "0011");
    EXPECT_EQ(b.to_string(), "0101");
}


TEST(BitArrayTest, AssignmentOperator) {
    BitArray a(4, 5);
    BitArray b(4, 3);
    b = a;
    EXPECT_EQ(b, a);
    EXPECT_EQ(b.to_string(), "0101");
    b = b;
    EXPECT_EQ(b, a);
}


TEST(BitArrayTest, Resize) {
    BitArray a(3, 5);
    a.resize(5, true);
    EXPECT_EQ(a.to_string(), "11101");
    a.resize(3);
    EXPECT_EQ(a.to_string(), "101");
}


TEST(BitArrayTest, Clear) {
    BitArray a(5, 19);
    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0);
    EXPECT_EQ(a.to_string(), "");
}


TEST(BitArrayTest, PushBack) {
    BitArray a(3, 5);
    a.push_back(true);
    EXPECT_EQ(a.to_string(), "1101");
    a.push_back(false);
    EXPECT_EQ(a.to_string(), "01101");
}


TEST(BitArrayTest, CompoundLogicOperations) {
    BitArray a(5, 19);
    BitArray b(5, 27);
    a &= b;
    EXPECT_EQ(a.to_string(), "10011");
    BitArray c(5, 19);
    c |= b;
    EXPECT_EQ(c.to_string(), "11011");
    BitArray d(5, 19);
    d ^= b;
    EXPECT_EQ(d.to_string(), "01000");
    EXPECT_THROW(c &= BitArray(3, 1), std::invalid_argument);
    EXPECT_THROW(c |= BitArray(3, 1), std::invalid_argument);
    EXPECT_THROW(d ^= BitArray(3, 1), std::invalid_argument);
}


TEST(BitArrayTest, Shifts) {
    BitArray a(5, 19);
    a <<= 1;
    EXPECT_EQ(a.to_string(), "00110");
    BitArray b(5, 19);
    b >>= 1;
    EXPECT_EQ(b.to_string(), "01001");
    BitArray c(5, 19);
    c >>= 10;
    EXPECT_EQ(c.to_string(), "00000");
    BitArray d(5, 19);
    d <<= 0;
    EXPECT_EQ(d.to_string(), "10011");
    EXPECT_THROW(a <<= -1, std::invalid_argument);
    EXPECT_THROW(b >>= -1, std::invalid_argument);
}


TEST(BitArrayTest, NonMutatingShifts) {
    BitArray a(5, 19);
    BitArray b = a << 1;
    EXPECT_EQ(b.to_string(), "00110");
    EXPECT_EQ(a.to_string(), "10011");
    BitArray c = a >> 1;
    EXPECT_EQ(c.to_string(), "01001");
    EXPECT_EQ(a.to_string(), "10011");
    EXPECT_THROW(a << -1, std::invalid_argument);
    EXPECT_THROW(a >> -1, std::invalid_argument);
}

TEST(BitArrayTest, SetBit) {
    BitArray a(5, 0);
    a.set(2);
    EXPECT_EQ(a.to_string(), "00100");
    a.set(2, false);
    EXPECT_EQ(a.to_string(), "00000");
    EXPECT_THROW(a.set(10), std::out_of_range);
    EXPECT_THROW(a.set(-1), std::out_of_range);
}

TEST(BitArrayTest, SetAll) {
    BitArray a(5, 0);
    a.set();
    EXPECT_EQ(a.to_string(), "11111");
}


TEST(BitArrayTest, ResetBit) {
    BitArray a(5, 31);
    a.reset(0);
    EXPECT_EQ(a.to_string(), "11110");
    EXPECT_THROW(a.reset(5), std::out_of_range);
    EXPECT_THROW(a.reset(-1), std::out_of_range);
}


TEST(BitArrayTest, ResetAll) {
    BitArray a(5, 31);
    a.reset();
    EXPECT_EQ(a.to_string(), "00000");
}


TEST(BitArrayTest, Any) {
    BitArray a(5, 0);
    EXPECT_FALSE(a.any());
    BitArray b(5, 19);
    EXPECT_TRUE(b.any());
}


TEST(BitArrayTest, None) {
    BitArray a(5, 0);
    EXPECT_TRUE(a.none());
    BitArray b(5, 19);
    EXPECT_FALSE(b.none());
}

TEST(BitArrayTest, BitwiseNot) {
    BitArray a(5, 19);
    BitArray b = ~a;
    EXPECT_EQ(b.to_string(), "01100");
    EXPECT_EQ(a.to_string(), "10011");
}


TEST(BitArrayTest, Count) {
    BitArray a(5, 19);
    EXPECT_EQ(a.count(), 3);
    a.reset();
    EXPECT_EQ(a.count(), 0);
}


TEST(BitArrayTest, IndexOperator) {
    BitArray a(5, 19);
    EXPECT_TRUE(a[0]);
    EXPECT_TRUE(a[1]);
    EXPECT_FALSE(a[2]);
    EXPECT_FALSE(a[3]);
    EXPECT_TRUE(a[4]);
}


TEST(BitArrayTest, Size) {
    BitArray a(5, 19);
    EXPECT_EQ(a.size(), 5);
    a.resize(7);
    EXPECT_EQ(a.size(), 7);
}


TEST(BitArrayTest, Empty) {
    BitArray a;
    EXPECT_TRUE(a.empty());
    BitArray b(5, 0);
    EXPECT_FALSE(b.empty());
    b.clear();
    EXPECT_TRUE(b.empty());
}


TEST(BitArrayTest, ToString) {
    BitArray a(5, 19);
    EXPECT_EQ(a.to_string(), "10011");
    BitArray b;
    EXPECT_EQ(b.to_string(), "");
}


TEST(BitArrayTest, ComparisonOperators) {
    BitArray a(5, 19);
    BitArray b(5, 19);
    BitArray c(5, 27);
    BitArray d(4, 3);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != c);
    EXPECT_TRUE(a != d);
}

TEST(BitArrayTest, LogicOperations) {
    BitArray a(5, 19);
    BitArray b(5, 27);
    BitArray c = a & b;
    EXPECT_EQ(c.to_string(), "10011");
    BitArray d = a | b;
    EXPECT_EQ(d.to_string(), "11011");
    BitArray e = a ^ b;
    EXPECT_EQ(e.to_string(), "01000");
    BitArray f(3, 1);
    EXPECT_THROW(a &= f, std::invalid_argument);
    EXPECT_THROW(a | f, std::invalid_argument);
    EXPECT_THROW(a ^ f, std::invalid_argument);
}

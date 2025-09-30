//
// Created by Рустам on 9/29/25.
//

#include "Binary.hpp"
#include "gtest/gtest.h"

TEST(BinaryBasics, ConstructFromString) {
    Binary a("1010");
    EXPECT_EQ(a.size(), 4);
    EXPECT_EQ(a.toString(), std::string("1010"));
    EXPECT_EQ(a.toInt(), 10ull);
}

TEST(BinaryBasics, ConstructFromSize) {
    Binary a(4, 1); // 4 бита, все единицы
    EXPECT_EQ(a.size(), 4);
    EXPECT_EQ(a.toString(), std::string("1111"));
    EXPECT_EQ(a.toInt(), 15ull);
}

TEST(BinaryArithmetic, AddNoOverflow) {
    Binary a("00101101"); // 45
    Binary b("00000111"); // 7
    Binary c = a.add(b);
    EXPECT_EQ(c.toInt(), 52ull);
    EXPECT_EQ(c.toString(), std::string("00110100"));
}

TEST(BinaryArithmetic, AddOverflowThrows) {
    Binary a("1111");
    Binary b("0001");
    EXPECT_THROW(a.add(b), std::overflow_error);
}

TEST(BinaryArithmetic, SubNoUnderflow) {
    Binary a("00101101"); // 45
    Binary b("00000111"); // 7
    Binary c = a.sub(b);
    EXPECT_EQ(c.toInt(), 38ull);
    EXPECT_EQ(c.toString(), std::string("00100110"));
}

TEST(BinaryArithmetic, SubUnderflowThrows) {
    Binary a("0000");
    Binary b("0001");
    EXPECT_THROW(a.sub(b), std::underflow_error);
}

TEST(BinaryCompare, Ordering) {
    Binary a("0101"); // 5
    Binary b("0110"); // 6
    EXPECT_TRUE(a.lessThan(b));
    EXPECT_TRUE(b.greaterThan(a));
    EXPECT_FALSE(a.equals(b));
}

TEST(BinaryCompare, Equality) {
    Binary a("01010101");
    Binary b("01010101");
    EXPECT_TRUE(a.equals(b));
}

TEST(BinaryErrors, WidthMismatchThrows) {
    Binary a("0101");
    Binary b("01");
    EXPECT_THROW(a.add(b), std::length_error);
    EXPECT_THROW(a.sub(b), std::length_error);
    EXPECT_THROW(a.equals(b), std::length_error);
}

TEST(BinaryErrors, InvalidString) {
    EXPECT_THROW(Binary("0123"), std::invalid_argument); // недопустимые символы
    EXPECT_THROW(Binary("1a01"), std::invalid_argument);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
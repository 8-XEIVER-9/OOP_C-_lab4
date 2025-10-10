#include "gtest/gtest.h"
#include "../include/binary.h" 
#include <sstream>

// === Тесты Конструкторов ===

TEST(BinaryConstructorTest, DefaultConstructor) {
    Binary b;
    ASSERT_EQ(b.getSize(), 0);
}

TEST(BinaryConstructorTest, FillConstructor) {
    Binary b(4, 1);
    ASSERT_EQ(b.getSize(), 4);
    for (size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(b.getBit(i), 1);
    }
}

TEST(BinaryConstructorTest, FillConstructorThrowsOnInvalidBit) {
    ASSERT_THROW(Binary(5, 2), std::invalid_argument);
}

TEST(BinaryConstructorTest, StringConstructorCorrectOrder) {
    // Строка "1101" (MSB=1, LSB=1).
    // Внутреннее хранение (младший индекс = младший бит): {1, 0, 1, 1}
    Binary b("1101");
    ASSERT_EQ(b.getSize(), 4);
    EXPECT_EQ(b.getBit(0), 1); // LSB
    EXPECT_EQ(b.getBit(3), 1); // MSB
}

TEST(BinaryConstructorTest, StringConstructorThrowsOnInvalidChar) {
    ASSERT_THROW(Binary("101a0"), std::invalid_argument);
}

TEST(BinaryConstructorTest, InitializerListConstructorCorrectOrder) {
    // Список {1, 1, 0, 1} (MSB=1, LSB=1).
    // Ваш цикл итерации должен поместить 1 (LSB) в dataBinary[0].
    Binary b({1, 1, 0, 1});
    ASSERT_EQ(b.getSize(), 4);
    EXPECT_EQ(b.getBit(0), 1); // LSB
    EXPECT_EQ(b.getBit(3), 1); // MSB
}

TEST(BinaryConstructorTest, InitializerListConstructorThrows) {
    ASSERT_THROW(Binary({1, 2, 0}), std::invalid_argument);
}

TEST(BinaryConstructorTest, CopyConstructorDeepCopy) {
    Binary b1("101");
    Binary b2(b1);
    ASSERT_TRUE(b1.equals(b2));
}

TEST(BinaryConstructorTest, MoveConstructorStealsResources) {
    Binary b1("111000");
    Binary b2(std::move(b1));

    // Проверка, что ресурсы "украдены"
    ASSERT_EQ(b2.getSize(), 6);
    // Проверка, что исходный объект обнулен
    ASSERT_EQ(b1.getSize(), 0);
}

// === Тесты Операций Сложения и Вычитания ===

TEST(BinaryOperationTest, AdditionWithoutCarry) {
    Binary b1("1001"); // 9
    Binary b2("0110"); // 6
    Binary result = b1.add(b2);
    Binary expected("1111"); // 15
    ASSERT_TRUE(result.equals(expected));
}

TEST(BinaryOperationTest, AdditionWithFinalCarry) {
    Binary b1("011"); // 3
    Binary b2("001"); // 1
    Binary result = b1.add(b2);
    Binary expected("100"); // 4
    ASSERT_TRUE(result.equals(expected));
}

TEST(BinaryOperationTest, AdditionThrowsOverflow) {
    Binary b1("11"); // 3
    Binary b2("11"); // 3
    // 3 + 3 = 6 (110), что переполняет 2 бита
    ASSERT_THROW(b1.add(b2), std::overflow_error);
}

TEST(BinaryOperationTest, SubtractionSimple) {
    Binary b1("111"); // 7
    Binary b2("010"); // 2
    Binary result = b1.sub(b2);
    Binary expected("101"); // 5
    ASSERT_TRUE(result.equals(expected));
}

TEST(BinaryOperationTest, SubtractionWithBorrowing) {
    Binary b1("100"); // 4
    Binary b2("001"); // 1
    Binary result = b1.sub(b2);
    Binary expected("011"); // 3
    ASSERT_TRUE(result.equals(expected));
}

TEST(BinaryOperationTest, SubtractionThrowsNegativeResult) {
    Binary b1("010"); // 2
    Binary b2("100"); // 4
    // 2 - 4 = -2
    ASSERT_THROW(b1.sub(b2), std::runtime_error);
}

TEST(BinaryOperationTest, ThrowsOnMismatchedLengths) {
    Binary b1("101");
    Binary b2("11");
    ASSERT_THROW(b1.add(b2), std::length_error);
    ASSERT_THROW(b1.sub(b2), std::length_error);
}

// === Тесты Сравнения ===

TEST(BinaryComparisonTest, Equals) {
    Binary b1("1011");
    Binary b2("1011");
    Binary b3("0000");
    ASSERT_TRUE(b1.equals(b2));
    ASSERT_FALSE(b1.equals(b3));
}

TEST(BinaryComparisonTest, Greater) {
    Binary b1("1011"); // 11
    Binary b2("1010"); // 10
    ASSERT_TRUE(b1.greater(b2));
    ASSERT_FALSE(b2.greater(b1));
    ASSERT_FALSE(b1.greater(b1)); // Проверка на равенство
}

TEST(BinaryComparisonTest, Less) {
    Binary b1("1010"); // 10
    Binary b2("1011"); // 11
    ASSERT_TRUE(b1.less(b2));
    ASSERT_FALSE(b2.less(b1));
    ASSERT_FALSE(b1.less(b1)); // Проверка на равенство
}

// === Тесты Вывода (print) ===

TEST(BinaryIOTest, PrintCorrectOrder) {
    Binary b("11010");
    std::stringstream ss;
    b.print(ss);
    // Вывод должен быть MSB->LSB ("11010")
    ASSERT_EQ(ss.str(), "11010");
}
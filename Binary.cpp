//
// Binary.cpp - implementation
//

#include "Binary.hpp"
#include <cstring>

Binary::Binary() : bits(nullptr), size_(0) {}

Binary::Binary(int numBits, unsigned char fillBit) : size_(numBits) {
    if (numBits <= 0) {
        bits = nullptr;
        return;
    }

    if (fillBit != 0 && fillBit != 1) {
        throw std::invalid_argument("Bit must be 0 or 1");
    }

    bits = new unsigned char[numBits];
    for (int i = 0; i < numBits; i++) {
        bits[i] = fillBit;
    }
}

Binary::Binary(const std::string& bitsStr) : size_(bitsStr.length()) {
    if (size_ == 0) {
        bits = nullptr;
        return;
    }

    bits = new unsigned char[size_];

    for (int i = 0; i < size_; i++) {
        char c = bitsStr[size_ - 1 - i];
        if (c == '0') {
            bits[i] = 0;
        } else if (c == '1') {
            bits[i] = 1;
        } else {
            delete[] bits;
            throw std::invalid_argument("String must contain only 0 or 1");
        }
    }
}

Binary::Binary(const Binary& other) : size_(other.size_) {
    if (size_ == 0) {
        bits = nullptr;
        return;
    }

    bits = new unsigned char[size_];
    for (int i = 0; i < size_; i++) {
        bits[i] = other.bits[i];
    }
}

Binary Binary::addAssign(const Binary& other) const {
    return add(other);
}

Binary Binary::subAssign(const Binary& other) const {
    return sub(other);
}

Binary::~Binary() {
    delete[] bits;
}

int Binary::size() const {
    return size_;
}

std::string Binary::toString() const {
    if (size_ == 0) return "";

    std::string result;
    for (int i = size_ - 1; i >= 0; i--) {
        result += (bits[i] ? '1' : '0');
    }
    return result;
}

unsigned long long Binary::toInt() const {
    unsigned long long result = 0;
    for (int i = 0; i < size_; i++) {
        if (bits[i] == 1) {
            result += (1ULL << i);
        }
    }
    return result;
}

Binary Binary::add(const Binary& other) const {
    if (size_ != other.size_) {
        throw std::length_error("Different sizes");
    }

    Binary result(size_, 0);
    int carry = 0;

    for (int i = 0; i < size_; i++) {
        int sum = bits[i] + other.bits[i] + carry;
        result.bits[i] = sum % 2;
        carry = sum / 2;
    }

    if (carry != 0) {
        throw std::overflow_error("Overflow in addition");
    }

    return result;
}

Binary Binary::sub(const Binary& other) const {
    if (size_ != other.size_) {
        throw std::length_error("Different sizes");
    }

    // Проверяем что this >= other
    if (this->lessThan(other)) {
        throw std::underflow_error("Underflow in subtraction");
    }

    Binary result(size_, 0);
    int borrow = 0;

    for (int i = 0; i < size_; i++) {
        int diff = bits[i] - other.bits[i] - borrow;
        if (diff < 0) {
            diff += 2;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.bits[i] = diff;
    }

    return result;
}

bool Binary::equals(const Binary& other) const {
    if (size_ != other.size_) {
        throw std::length_error("Different sizes");
    }

    for (int i = 0; i < size_; i++) {
        if (bits[i] != other.bits[i]) {
            return false;
        }
    }
    return true;
}

bool Binary::lessThan(const Binary& other) const {
    if (size_ != other.size_) {
        throw std::length_error("Different sizes");
    }

    for (int i = size_ - 1; i >= 0; i--) {
        if (bits[i] < other.bits[i]) return true;
        if (bits[i] > other.bits[i]) return false;
    }
    return false; // равны
}

bool Binary::greaterThan(const Binary& other) const {
    if (size_ != other.size_) {
        throw std::length_error("Different sizes");
    }

    return !this->lessThan(other) && !this->equals(other);
}

//
// Binary.hpp - immutable fixed-length unsigned binary numbers
//
// Representation: dynamic array of unsigned char bits (0 or 1).
// Index 0 is the least significant bit (LSB). Higher indices are higher significance.
//
// No operator overloading is used. Arithmetic methods return new instances (immutability).
//

#ifndef OOP2_BINARY_HPP
#define OOP2_BINARY_HPP


#include <string>
#include <stdexcept>

class Binary {
private:
    unsigned char* bits;
    int size_;

public:
    Binary();
    Binary(int numBits, unsigned char fillBit = 0);
    Binary(const std::string& bitsStr);
    Binary(const Binary& other);
    ~Binary();

    int size() const;
    std::string toString() const;
    unsigned long long toInt() const;

    Binary add(const Binary& other) const;
    Binary sub(const Binary& other) const;

    Binary addAssign(const Binary& other) const;
    Binary subAssign(const Binary& other) const;

    bool equals(const Binary& other) const;
    bool lessThan(const Binary& other) const;
    bool greaterThan(const Binary& other) const;
};

#endif // OOP2_BINARY_HPP




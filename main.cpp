//
// Created by Рустам on 9/29/25.
//

#include <iostream>
#include "Binary.hpp"

int main() {
    try {
        Binary a("00101101");
        Binary b("00000111");

        Binary sum = a.add(b);
        Binary diff = a.sub(b);

        std::cout << "a       = " << a.toString() << " (" << a.toInt() << ")\n";
        std::cout << "b       = " << b.toString() << " (" << b.toInt() << ")\n";
        std::cout << "a + b   = " << sum.toString() << " (" << sum.toInt() << ")\n";
        std::cout << "a - b   = " << diff.toString() << " (" << diff.toInt() << ")\n";
        std::cout << "a > b ? = " << (a.greaterThan(b) ? "true" : "false") << "\n";
        std::cout << "a == b ?= " << (a.equals(b) ? "true" : "false") << "\n";

        Binary max("11111111");
        try {
            (void)max.add(Binary("00000001"));
        } catch (const std::overflow_error &e) {
            std::cout << "Overflow caught: " << e.what() << "\n";
        }
        try {
            (void)Binary("00000000").sub(Binary("00000001"));
        } catch (const std::underflow_error &e) {
            std::cout << "Underflow caught: " << e.what() << "\n";
        }

    } catch (const std::exception &ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
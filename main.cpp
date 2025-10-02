//
// Created by Рустам on 9/29/25.
//

#include <iostream>
#include "Binary.hpp"

int main() {
    try {
        Binary a("00101101");
        Binary b("00000111");

        std::cout << "a = " << a.toString() << " (" << a.toInt() << ")\n";
        std::cout << "b = " << b.toString() << " (" << b.toInt() << ")\n";

        Binary a_copy = a;

        std::cout << "\n--- Копирование ---\n";
        std::cout << "a_copy = a = " << a_copy.toString() << " (" << a_copy.toInt() << ")\n";
        std::cout << "a.equals(a_copy) = " << (a.equals(a_copy) ? "true" : "false") << "\n";

        Binary c = a.add(b);
        Binary d = a.sub(b);

        std::cout << "\n--- Арифметические операции ---\n";
        std::cout << "c = a + b = " << c.toString() << " (" << c.toInt() << ")\n";
        std::cout << "d = a - b = " << d.toString() << " (" << d.toInt() << ")\n";

        bool eq = a.equals(b);
        bool lt = a.lessThan(b);
        bool gt = a.greaterThan(b);

        std::cout << "\n--- Операции сравнения ---\n";
        std::cout << "a == b ? " << (eq ? "true" : "false") << "\n";
        std::cout << "a <  b ? " << (lt ? "true" : "false") << "\n";
        std::cout << "a >  b ? " << (gt ? "true" : "false") << "\n";

        std::cout << "\n--- Проверка иммутабельности ---\n";
        std::cout << "a       = " << a.toString() << " (" << a.toInt() << ") → нельзя изменить!\n";
        std::cout << "a_copy  = " << a_copy.toString() << " (" << a_copy.toInt() << ") → независимая копия!\n";
        std::cout << "b       = " << b.toString() << " (" << b.toInt() << ") → нельзя изменить!\n";
        std::cout << "Адрес объекта a: " << &a << "\n";
        std::cout << "Адрес объекта a_copy: " << &a_copy << "\n";ё

    } catch (const std::exception &ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
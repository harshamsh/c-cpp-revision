#include <iostream>
// using namespace std;
#include "circular_buffer.hpp"
// g++ .\001-circular-buf\main.cpp -std=c++17 -O2 -Wall -Wextra -o .\001-circular-buf\app.exe; if ($LASTEXITCODE -eq 0) { .\001-circular-buf\app.exe }

// Why std::cout is preferred in real projects:

// using namespace std; dumps ~800+ names into the global scope, risking name collisions (e.g., if you define your own count, sort, or find).
// In headers, using namespace std; is considered bad practice because it pollutes every file that includes that header.
// std::cout makes it explicit where the symbol comes from.
// Your file uses using namespace std; (line 2), so both forms compile identically. The compile error (exit code 1) is likely 
// because circular_buffer.hpp is missing — check it exists in circular_buf.hpp


int main() {
    CircularBuffer<float, 4> buf;


    buf.push(1.0f);
    buf.push(2.0f);
    buf.push(3.0f);
    buf.push(4.0f);
    std::cout << "Buffer size: " << buf.size() << std::endl; // Should print 4
    std::cout << "Buffer capacity: " << buf.capacity() << std::endl; // Should print 4
    std::cout << "Buffer full: " << (buf.full() ? "Yes" : "No") << std::endl; // Should print Yes

    //pop and print
    while (!buf.empty()) {
        auto val = buf.pop();
        if (val.has_value()) {
            std::cout << "Popped: " << val.value() << "\n";
        }
    }
//is empty check
    std::cout << "Buffer empty: " << (buf.empty() ? "Yes" : "No") << std::endl; // Should print Yes
     // Test overwrite: push 6 values into size-4 buffer
    std::cout << "\n--- Overwrite test ---\n";
    for (int i = 1; i <= 6; i++) {
        buf.push(static_cast<float>(i) * 10.0f);
        //curent size and capacity and values in buffer
        std::cout << "Pushed: " << i * 10.0f << ", Size: " << buf.size() << ", Capacity: " << buf.capacity() << "\n";
    }
    std::cout << "Size after 6 pushes: " << buf.size() << "\n";
 
    while (!buf.empty()) {
        auto val = buf.pop();
        if (val.has_value()) {
            std::cout << "Popped: " << val.value() << "\n";
        }
    }
    // NOTE: buffer_ is private — you CANNOT access it directly from main() or
// any outside code. This is encapsulation. Unlike Python where you can just
// print(obj.some_list), C++ private members are enforced by the compiler.
// To read buffer contents without removing them, use peek().
// To remove and read, use pop().
// There is no way to "just print the array" from outside the class.
 
    return 0;
}

#define CATCH_CONFIG_MAIN    // tells Catch2 to generate main() for you
#include "catch.hpp"          // v2 single header, not catch2/catch_test_macros.hpp

#include "circular_buffer.hpp"

TEST_CASE("Empty buffer returns nullopt on pop") {
    CircularBuffer<int, 4> buf;
    REQUIRE(buf.empty() == true);
    REQUIRE(buf.pop().has_value() == false);
}

// YOUR TURN — write test cases for:
// 1. "Push and pop single element" — push 42, pop it, check value is 42
// 2. "FIFO order" — push 10, 20, 30, pop should come back 10, 20, 30
// 3. "Full detection" — push 4 items into size-4 buffer, check full() is true
// 4. "Overwrite on overflow" — push 6 into size-4, pop should give 30,40,50,60

TEST_CASE("Push and pop single element"){
    CircularBuffer<int, 1> buf;
    buf.push(42);
    REQUIRE(buf.empty() != true);
    auto res = buf.pop();
    REQUIRE(res.has_value()); 
    REQUIRE(res == 42);

}

TEST_CASE("FIFO order"){
    CircularBuffer<int, 3> buf;
    buf.push(10);
    buf.push(20);
    buf.push(30);
    int i =1;
    while (i<4){
        auto res = buf.pop();
        if(res.has_value()){
            REQUIRE(i*10 == res.value());
            i++;
        }
        
    }


}
// #include <iostream>
// using namespace std;
#pragma once
#include <array>
#include <cstddef>
#include <optional>
// ⚠️ This is a critical embedded/safety distinction. Pointer = "the data is somewhere else, I just know where." Direct member = "the data IS here, inside me." In safety-critical code, you want the second one. No chasing pointers, no wondering who owns the memory, no risk of dangling references.
// 3. You don't need maxSize. That's what N already is — it's baked in at compile time. You can access it as N anywhere in the class.
// 4. Index types should be std::size_t, not int. size_t is an unsigned type meant for sizes and indices. Using int for an index means you could accidentally go negative, which is undefined behavior on array access.
template <typename T, std::size_t N>
class CircularBuffer{
    private:
        std::array<T, N> buffer_;
        std::size_t head_;
        std::size_t tail_;
        std::size_t count_;
        // bool full;
    public:
        CircularBuffer() : head_(0), tail_(0), count_(0) {}
            

        void push(const T& item) {
            buffer_[head_] = item;
            head_ = (head_ + 1) % N;
            if (count_ < N) {
                count_++;
            } else {
                tail_ = (tail_ + 1) % N; // Overwrite the oldest element
            }
        }
        std::optional<T> pop(){
            if (count_ > 0) {
                T item = buffer_[tail_];
                tail_ = (tail_ + 1) % N;
                count_--;
                return item;
            } else {
                return std::nullopt;
            }
        }

        size_t size() const {
            return count_;
        }
        size_t capacity() const {
            return N;
        }
        bool empty() const {
            return count_ == 0;
        }
        bool full() const {
            return count_ == N;
        }


};

        // ⚠️ Safety-critical note on exceptions: throw works here for 
        // learning, but in real embedded/safety-critical systems, exceptions are
        //  often banned entirely (MISRA C++ forbids them). They cause unpredictable 
        //  control flow, can allocate heap memory internally, and make worst-case execution 
        //  time analysis impossible. In your sensor pipeline later, we'll replace this with 
        //  std::optional<T> — which returns either a value or "nothing" without throwing. But for now, this is fine.
template <typename T>

class Pair {
    private:
        T first_, second_;
    public:
        Pair(T a, T b) : first_(a), second_(b) {}
        T getMax() {
            return (first_ > second_) ? first_ : second_;
        }
        T first() const { return first_; }
        T second() const { return second_; }
};

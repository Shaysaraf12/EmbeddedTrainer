template <typename T>
class UniquePtr {
public:
    explicit UniquePtr(T* p = nullptr) : ptr_(p) {}

    // Only one owner: no copies
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    // Delete the object we own
    ~UniquePtr()
    {
        // TODO
    }

    // Take ownership from other, and leave other empty
    UniquePtr(UniquePtr&& other) noexcept : ptr_(nullptr)
    {
        // TODO
    }

    // Delete what we own, then take ownership from other, and leave other empty
    UniquePtr& operator=(UniquePtr&& other) noexcept
    {
        // TODO
        return *this;
    }

    T* get() const { return ptr_; }
    T& operator*() const { return *ptr_; }

private:
    T* ptr_;
};

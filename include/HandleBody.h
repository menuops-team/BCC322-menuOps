/**
 * @file HandleBody.h
 * @brief Implements the handle/body idiom with shared reference counting.
 * @author Prof. Tiago Garcia de Senna Carneiro - UFOP, MG, Brazil
 */

#if ! defined( HANDLE_BODY )
#define HANDLE_BODY

#include <atomic>
#include <memory>

/**
 * @brief Lightweight, reference-counted owner of an implementation object.
 *
 * Copies share the same implementation. Separate handles may share ownership
 * across threads after publication. The caller must synchronize access to a
 * handle that is itself modified or destroyed concurrently, and synchronize
 * any shared mutation performed by the implementation.
 * The implementation type must provide attach() and detach() operations.
 */
template <class T>
class Handle
{
public:
    /** @brief Creates a new implementation and attaches this handle to it. */
    Handle() {
        auto body = std::make_unique<T>();
        body->attach();
        pImpl_ = body.release();
    }

    /** @brief Detaches this handle from its implementation. */
    virtual ~Handle() { pImpl_->detach(); }

    /** @brief Copies a handle and attaches it to the shared implementation. */
    Handle(const Handle& hd) : pImpl_(hd.pImpl_) { pImpl_->attach(); }

    /** @brief Replaces this handle's implementation with another handle's implementation. */
    Handle<T>& operator=(const Handle& hd) {
        if (this != &hd) {
            hd.pImpl_->attach();
            pImpl_->detach();
            pImpl_ = hd.pImpl_;
        }
        return *this;
    }

protected:
    /** @brief Pointer to the shared implementation object. */
    T* pImpl_;
};

/**
 * @brief Base for implementations shared by Handle instances.
 *
 * Tracks attached handles and deletes itself when the final handle detaches.
 */
class Body
{
public:
    /** @brief Starts with no attached handles. */
    Body() : refCount_(0) {}

    /** @brief Increments the number of attached handles. */
    void attach() noexcept { refCount_.fetch_add(1, std::memory_order_relaxed); }

    /** @brief Decrements the handle count and deletes this object when it reaches zero. */
    void detach() noexcept {
        if (refCount_.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete this;
        }
    }

    /** @brief Returns the number of attached handles. */
    int refCount() const noexcept { return refCount_.load(std::memory_order_acquire); }

    /** @brief Destroys the implementation. */
    virtual ~Body() {}

private:
    /** @brief Copy construction is disabled. */
    Body(const Body&) = delete;

    /** @brief Copy assignment is disabled. */
    Body& operator=(const Body&) = delete;

    std::atomic<int> refCount_; ///< Number of handles attached to this implementation.
};

#endif

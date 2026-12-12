/**
 * @file HandleBody.h
 * @brief Implements the handle/body idiom with shared reference counting.
 * @author Prof. Tiago Garcia de Senna Carneiro - UFOP, MG, Brazil
 */

#if ! defined( HANDLE_BODY )
#define HANDLE_BODY

/**
 * @brief Lightweight, reference-counted owner of an implementation object.
 *
 * Copies share the same implementation. The implementation type must provide
 * attach() and detach() operations.
 */
template <class T>
class Handle
{
public:
    /** @brief Creates a new implementation and attaches this handle to it. */
    Handle() {
        pImpl_ = new T;
        pImpl_->attach();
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
    void attach() { refCount_++; }

    /** @brief Decrements the handle count and deletes this object when it reaches zero. */
    void detach() {
        if (--refCount_ == 0) {
            delete this;
        }
    }

    /** @brief Returns the number of attached handles. */
    int refCount() { return refCount_; }

    /** @brief Destroys the implementation. */
    virtual ~Body() {}

private:
    /** @brief Copy construction is disabled. */
    Body(const Body&);

    /** @brief Copy assignment is disabled. */
    Body& operator=(const Body&) { return *this; }

    int refCount_; ///< Number of handles attached to this implementation.
};

#endif

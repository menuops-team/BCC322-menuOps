/** @file HandleBody.h  @brief Idioma Handle-Body (Bridge) com contagem de referencias. */
#ifndef HANDLEBODY_H
#define HANDLEBODY_H

#include <type_traits>

/** Base das implementacoes: conta quantos handles usam o corpo. Nao e thread-safe. */
class Body {
public:
    Body() = default;
    Body(const Body&) {}                       // um clone comeca sem referencias
    Body& operator=(const Body&) = delete;
    void attach() { ++refs_; }
    void detach() { if (--refs_ == 0) delete this; }
    unsigned refCount() const { return refs_; }
protected:
    virtual ~Body() = default;
private:
    unsigned refs_ = 0;
};

/**
 * Ponteiro do handle para o corpo. Copias compartilham o corpo; um acesso
 * nao-const a um corpo copiavel e compartilhado clona antes (copy-on-write).
 */
template <class T>
class Handle {
public:
    explicit Handle(T* body) : body_(body) { body_->attach(); }
    Handle(const Handle& other) : body_(other.body_) { body_->attach(); }
    Handle& operator=(const Handle& other) {
        other.body_->attach();                 // antes do detach: seguro em a = a
        body_->detach();
        body_ = other.body_;
        return *this;
    }
    ~Handle() { body_->detach(); }

    const T* operator->() const { return body_; }
    T* operator->() {
        if constexpr (std::is_copy_constructible_v<T>) {
            if (body_->refCount() > 1) {
                T* clone = new T(*body_);
                clone->attach();
                body_->detach();
                body_ = clone;
            }
        }
        return body_;
    }
    const T& operator*() const { return *body_; }
    void swap(Handle& other) { T* t = body_; body_ = other.body_; other.body_ = t; }
private:
    T* body_;
};

#endif

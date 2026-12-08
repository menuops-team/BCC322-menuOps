#ifndef COPYONWRITE_H
#define COPYONWRITE_H

/** Antes de escrever: se o corpo esta compartilhado, passa a usar uma copia propria. */
template <class T>
void makeUnique(T*& body) {
    if (body->refCount() > 1) {
        T* clone = new T;
        clone->copyFrom(*body);
        clone->attach();
        body->detach();
        body = clone;
    }
}

#endif

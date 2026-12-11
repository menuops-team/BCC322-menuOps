/**
 * @file CopyOnWrite.h
 * @brief Declares the private state for CopyOnWrite.
 */

#ifndef COPYONWRITE_H
#define COPYONWRITE_H

/**
 * @brief Separa o corpo compartilhado antes de modificá-lo.
 * @details Quando mais de um handle referencia o corpo, copia o estado e
 * redireciona este handle para a cópia independente.
 * @param body Endereço do ponteiro de implementação mantido pelo handle.
 */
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

#ifndef STACK_HPP
#define STACK_HPP

#include "LinkedList.hpp"

// Pilha LIFO genérica: o último a entrar é o primeiro a sair
template <typename T>
class Stack
{
    private:
        LinkedList<T> elements;      // A pilha é implementada sobre a lista

    public:
        void push(const T &value);   // Entra no topo da pilha
        T pop();                     // Sai do topo da pilha
        bool isEmpty() const;
};

template <typename T>
void Stack<T>::push(const T &value)
{
    elements.insertBegin(value);
}

template <typename T>
T Stack<T>::pop()
{
    return elements.removeBegin();
}

template <typename T>
bool Stack<T>::isEmpty() const
{
    return elements.isEmpty();
}

#endif
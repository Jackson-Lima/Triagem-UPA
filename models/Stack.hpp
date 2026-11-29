#ifndef STACK_HPP
#define STACK_HPP

#include "LinkedList.hpp"

// Pilha LIFO genérica: o último a entrar é o primeiro a sair
template <typename T>
class Stack
{
    private:
        LinkedList<T> elements;   // A pilha é implementada sobre a lista

    public:
        void push(const T &value);   // Entra no topo da pilha
        T pop();                     // Sai do topo da pilha
        bool isEmpty() const;        // True se não há nada na pilha
};

// Entra no topo da pilha: é o início da lista
template <typename T>
void Stack<T>::push(const T &value)
{
    elements.insertFirst(value);
}

// Sai do topo da pilha e devolve o valor: também é o início da lista
template <typename T>
T Stack<T>::pop()
{
    return elements.removeFirst();
}

// True se a pilha está vazia
template <typename T>
bool Stack<T>::isEmpty() const
{
    return elements.isEmpty();
}

#endif
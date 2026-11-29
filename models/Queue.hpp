#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "LinkedList.hpp"

// Fila FIFO genérica: o primeiro a entrar é o primeiro a sair
// Por dentro usa uma LinkedList, mas expõe só as operações de fila
template <typename T>
class Queue
{
    private:
        LinkedList<T> elements;   // A fila é implementada sobre a lista

    public:
        void enqueue(const T &value);   // Entra no fim da fila
        T dequeue();                    // Sai do início da fila
        bool isEmpty() const;           // True se não há ninguém na fila
};

// Entra no fim da fila
template <typename T>
void Queue<T>::enqueue(const T &value)
{
    elements.insertLast(value);
}

// Sai do início da fila e retorna o valor
template <typename T>
T Queue<T>::dequeue()
{
    return elements.removeFirst();
}

// True se a fila está vazia
template <typename T>
bool Queue<T>::isEmpty() const
{
    return elements.isEmpty();
}

#endif
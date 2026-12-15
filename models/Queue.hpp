#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "LinkedList.hpp"

// Fila FIFO genérica: o primeiro a entrar é o primeiro a sair
template <typename T>
class Queue
{
    private:
        LinkedList<T> elements;         // A fila é implementada sobre a lista

    public:
        bool isEmpty() const;
        void enqueue(const T &value);   // Entra no fim da fila
        T dequeue();                    // Sai do início da fila

        vector<T> toVector() const;     // Cópia dos atendidos, na ordem em que foram chamados, sem remover nada
};

template <typename T>
bool Queue<T>::isEmpty() const
{
    return elements.isEmpty();
}

template <typename T>
void Queue<T>::enqueue(const T &value)
{
    elements.insertEnd(value);
}

template <typename T>
T Queue<T>::dequeue()
{
    return elements.removeBegin();
}

template <typename T>
vector<T> Queue<T>::toVector() const
{
    return elements.toVector();
}

#endif
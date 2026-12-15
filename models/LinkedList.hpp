#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include <functional>
#include <vector>
using namespace std;

// template <typename T>: diz ao compilador que a struct/class abaixo usa um tipo genérico chamado "T"
template <typename T>
struct Node     // Nó da lista duplamente encadeada: guarda um valor e os ponteiros para os vizinhos
{
    T data;     // Guarda o valor
    Node<T> *previous;
    Node<T> *next;

    // Cria um nó com o valor dado, sem vizinhos
    Node(const T &value) : data(value), previous(nullptr), next(nullptr) {}
};

// Lista duplamente encadeada genérica usada para as desistências e como base da Queue e da Stack
template <typename T>
class LinkedList
{
    private:
        Node<T> *head;
        Node<T> *tail;
        int size;

    public:
        LinkedList();
        int getSize() const;
        bool isEmpty() const;

        LinkedList(const LinkedList &other);    // Construtor de cópia
        ~LinkedList();                          // Destrutor

        void insertBegin(const T &value);                 
        void insertEnd(const T &value);

        T removeBegin();                                  
        bool removeFromListById(int id);        // Remove o primeiro elemento com esse id

        vector<T> toVector() const;             // Cópia dos valores do início ao fim sem alterar a lista
};

// Construtor
template <typename T>
LinkedList<T>::LinkedList(){
    head = nullptr; 
    tail= nullptr; 
    size = 0; 
}

// Quantidade de elementos
template <typename T>
int LinkedList<T>::getSize() const
{
    return size;
}

template <typename T>
bool LinkedList<T>::isEmpty() const
{
    return head == nullptr;     // Retorna true se a lista não tem nenhum elemento
}

template <typename T>
void LinkedList<T>::insertBegin(const T &value)
{
    Node<T> *newNode = new Node<T>(value);   // Cria o nó com o valor

    if (isEmpty()){
        head = tail = newNode;               // Único elemento: é início e fim ao mesmo tempo
    }
    else{
        newNode->next = head;                // O novo nó aponta para o antigo primeiro
        head->previous = newNode;            // O antigo primeiro aponta de volta para o novo
        head = newNode;                      // O novo passa a ser o primeiro
    }

    size++;
}

template <typename T>
void LinkedList<T>::insertEnd(const T &value)
{
    Node<T> *newNode = new Node<T>(value);   // Cria o nó com o valor

    if (isEmpty()){
        head = tail = newNode;               // Único elemento: é início e fim ao mesmo tempo
    }
    else{
        newNode->previous = tail;            // O novo nó aponta para o antigo último
        tail->next = newNode;                // O antigo último aponta para o novo
        tail = newNode;                      // O novo passa a ser o último
    }

    size++;
}

// Remove o primeiro elemento e retorna o valor
template <typename T>
T LinkedList<T>::removeBegin()
{
    Node<T> *old = head;          // Guarda o nó que vai sair
    T value = old->data;          // Copia o valor antes de liberar o nó

    if (head == tail){
        head = tail = nullptr;    // Era o único elemento: a lista fica vazia
    }
    else{
        head = head->next;        // O segundo elemento passa a ser o primeiro
        head->previous = nullptr; // Ele não tem mais anterior
    }

    delete old;                   // Libera a memória do nó removido
    size--;

    return value;                 // Retorna o valor copiado (que foi removido)
}

// Destrutor
template <typename T>
LinkedList<T>::~LinkedList()
{
    Node<T> *current = head;            // Começa pelo head

    while (current != nullptr){
        Node<T> *next = current->next;  // Guarda o próximo antes de deletar o atual
        delete current;                 // Libera o nó atual
        current = next;                 // Avança para o próximo
    }

    head = tail = nullptr;
    size = 0;
}

// Construtor de cópia: cria uma lista nova com cópias dos valores de "other", na mesma ordem
template <typename T>
LinkedList<T>::LinkedList(const LinkedList &other)
{
    head = nullptr;
    tail = nullptr;
    size = 0;

    Node<T> *current = other.head;     // Começa pelo primeiro nó da lista original

    while (current != nullptr)
    {
        insertEnd(current->data);      // Cria um nó novo com uma cópia do valor
        current = current->next;       // Avança na lista original
    }
}

// Remove o primeiro elemento cujo id é o informado. Exige que T tenha o método getId()
template <typename T>
bool LinkedList<T>::removeFromListById(int id)
{
    Node<T> *current = head;

    while (current != nullptr)
    {
        if (current->data.getId() == id)   // Este nó tem o id que está sendo procurado? Se sim, remove
        {
            // Caso 1: é o único elemento
            if (current == head && current == tail)
            {
                head = tail = nullptr;
            }
            // Caso 2: é o primeiro (e há outros depois)
            else if (current == head)
            {
                head = current->next;
                head->previous = nullptr;
            }
            // Caso 3: é o último (e há outros antes)
            else if (current == tail)
            {
                tail = current->previous;
                tail->next = nullptr;
            }
            // Caso 4: está no meio
            else
            {
                current->previous->next = current->next;
                current->next->previous = current->previous;
            }

            delete current;
            size--;
            return true;
        }

        current = current->next;   // Não é este: segue para o próximo
    }

    return false;   // Nenhum elemento com esse id
}

// Devolve uma cópia dos valores, do primeiro ao último, sem alterar a lista
template <typename T>
vector<T> LinkedList<T>::toVector() const
{
    vector<T> result;                      // Vetor que vai receber as cópias
    Node<T> *current = head;               // Começa pelo primeiro nó

    while (current != nullptr)
    {
        result.push_back(current->data);   // Copia o valor do nó atual para o vetor
        current = current->next;           // Avança para o próximo nó
    }

    return result;                         // Retorna o vetor pronto
}

#endif
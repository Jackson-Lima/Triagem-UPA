#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include <functional>
#include <vector>
using namespace std;

// Nó da lista duplamente encadeada: guarda um valor e os ponteiros para os vizinhos
// template <typename T>: diz ao compilador que a struct/class abaixo usa um tipo genérico chamado "T"
// Quando o código usa LinkedList<Patient>, o compilador gera uma versão concreta com "T" trocado por "Patient"
// Assim não é necessário escrever uma lista separada para cada tipo
template <typename T>
struct Node
{
    T data;
    Node<T> *previous;
    Node<T> *next;

    explicit Node(const T &value) : data(value), previous(nullptr), next(nullptr) {}
};

// Lista duplamente encadeada genérica. Usada para as desistências e como base da Queue
template <typename T>
class LinkedList
{
    private:
        Node<T> *head;   // Primeiro nó
        Node<T> *tail;   // Último nó
        int size;        // Quantidade de elementos

    public:
        LinkedList();
        int getSize() const;
        bool isEmpty() const;

        LinkedList(const LinkedList &other);              // Construtor de cópia
        LinkedList &operator=(const LinkedList &other);   // Libera os nós atuais e copia os valores de other, sem compartilhar nós
        ~LinkedList();                                    // Destrutor

        void insertFirst(const T &value);                 // Insere no início
        void insertLast(const T &value);                  // Insere no fim
        T removeFirst();                                  // Remove o primeiro elemento
        bool removeIf(const function<bool(const T &)> &criterion, T &removed);  // Remove o primeiro elemento que satisfaz o critério

        vector<T> toVector() const;   // Cópia dos valores do início ao fim, sem alterar a lista
};

// Construtor: lista vazia, sem nós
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

// True se a lista não tem nenhum elemento
template <typename T>
bool LinkedList<T>::isEmpty() const
{
    return head == nullptr;
}

// Insere um valor no fim da lista
template <typename T>
void LinkedList<T>::insertLast(const T &value)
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

// Insere um valor no início da lista
template <typename T>
void LinkedList<T>::insertFirst(const T &value)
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

// Remove o primeiro elemento e retorna o valor (a lista não pode estar vazia)
template <typename T>
T LinkedList<T>::removeFirst()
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

    return value;                 // Retorna o valor copiado
}

// Destrutor
template <typename T>
LinkedList<T>::~LinkedList()
{
    Node<T> *current = head;      // Começa pelo head

    while (current != nullptr){
        Node<T> *next = current->next;  // Guarda o próximo ANTES de deletar o atual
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

    Node<T> *current = other.head;     // começa pelo primeiro nó da lista original

    while (current != nullptr)
    {
        insertLast(current->data);     // cria um nó novo com uma cópia do valor
        current = current->next;       // avança na lista original
    }
}

// Operador de atribuição: substitui o conteúdo desta lista por uma cópia dos valores de "other"
template <typename T>
LinkedList<T> &LinkedList<T>::operator=(const LinkedList &other)
{
    // Evita copiar a lista para ela mesma (lista = lista)
    if (this == &other)
    {
        return *this;
    }

    // Libera os nós que essa lista já tinha
    Node<T> *current = head;
    while (current != nullptr){
        Node<T> *next = current->next;   // Guarda o próximo antes de deletar o atual
        delete current;
        current = next;
    }

    head = tail = nullptr;
    size = 0;

    // Copia os valores de "other", na mesma ordem
    Node<T> *source = other.head;
    while (source != nullptr){
        insertLast(source->data);
        source = source->next;
    }

    return *this;   // Retorna a própria lista
}

// Remove o primeiro elemento que satisfaz o critério. O valor removido sai pelo parâmetro "removed"
// Devolve false se nenhum elemento satisfizer o critério
template <typename T>
bool LinkedList<T>::removeIf(const std::function<bool(const T &)> &criterion, T &removed)

{
    Node<T> *current = head;

    while (current != nullptr)
    {
        if (criterion(current->data))
        {
            removed = current->data;       // copia o valor antes de liberar o nó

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

        current = current->next;   // Não satisfez: segue para o próximo
    }

    return false;   // Percorreu tudo e nenhum elemento satisfez o critério
}

// Devolve uma cópia dos valores, do primeiro ao último, sem alterar a lista
template <typename T>
vector<T> LinkedList<T>::toVector() const
{
    vector<T> result;                  // Vetor que vai receber as cópias
    Node<T> *current = head;           // Começa pelo primeiro nó

    while (current != nullptr)
    {
        result.push_back(current->data);   // Copia o valor do nó atual para o vetor
        current = current->next;           // Avança para o próximo nó
    }

    return result;                     // Retorna o vetor pronto
}

#endif
#include <iostream>
#include <string>
#include "../models/Heap.hpp"
#include "../models/LinkedList.hpp"
#include "../models/Queue.hpp"
#include "../models/Stack.hpp"

using namespace std;

int failures = 0;

void check(bool condition, const string &description)
{
    if (condition)
    {
        cout << "[OK]    " << description << endl;
    }
    else
    {
        cout << "[FALHA] " << description << endl;
        failures++;
    }
}

// Critério simples para a lista de inteiros
bool isNegative(const int &value)
{
    return value < 0;
}

int main()
{
    cout << "--- LinkedList ---" << endl;
    {
        LinkedList<int> list;
        check(list.isEmpty(), "lista nova começa vazia");

        list.insertLast(1);
        list.insertLast(2);
        list.insertLast(3);
        check(list.getSize() == 3, "insertLast: tamanho 3");

        list.insertFirst(0);
        check(list.getSize() == 4, "insertFirst: tamanho 4");

        // Ordem esperada: 0, 1, 2, 3 (removeFirst devolve nessa sequência)
        check(list.removeFirst() == 0, "removeFirst devolve 0");
        check(list.removeFirst() == 1, "removeFirst devolve 1");

        // removeIf: remove o primeiro negativo (nenhum na lista atual)
        int removed = 0;
        check(!list.removeIf(isNegative, removed), "removeIf sem correspondência retorna false");

        list.insertLast(-5);   // agora há um negativo no fim
        check(list.removeIf(isNegative, removed) && removed == -5, "removeIf remove o negativo do fim");
        check(list.getSize() == 2, "tamanho 2 após removeIf");
    }

    cout << "\n--- LinkedList: cópia e atribuição ---" << endl;
    {
        LinkedList<int> original;
        original.insertLast(1);
        original.insertLast(2);

        LinkedList<int> copia = original;   // construtor de cópia
        original.insertLast(3);             // mexe só no original
        check(copia.getSize() == 2 && original.getSize() == 3, "cópia independente do original");

        LinkedList<int> outra;
        outra.insertLast(9);
        outra = original;                   // operator=
        check(outra.getSize() == 3, "operator= copia o tamanho");
        check(outra.removeFirst() == 1, "operator= copia a ordem (primeiro é 1)");
    }

    cout << "\n--- Queue ---" << endl;
    {
        Queue<int> queue;
        queue.enqueue(1);
        queue.enqueue(2);
        queue.enqueue(3);

        // FIFO: sai na mesma ordem em que entrou
        check(queue.dequeue() == 1, "dequeue devolve 1 (primeiro a entrar)");
        check(queue.dequeue() == 2, "dequeue devolve 2");
        check(queue.dequeue() == 3, "dequeue devolve 3");
        check(queue.isEmpty(), "fila vazia após esvaziar");
    }

    cout << "\n--- Stack ---" << endl;
    {
        Stack<int> stack;
        stack.push(1);
        stack.push(2);
        stack.push(3);

        // LIFO: sai na ordem inversa
        check(stack.pop() == 3, "pop devolve 3 (último a entrar)");
        check(stack.pop() == 2, "pop devolve 2");
        check(stack.pop() == 1, "pop devolve 1");
        check(stack.isEmpty(), "pilha vazia após esvaziar");
    }

    cout << "\n--- Heap ---" << endl;
    {
        Heap heap;
        heap.insert(Patient(1, "Bruno", 40, "tosse", PatientPriority::BLUE, 1));
        heap.insert(Patient(2, "Diego", 35, "corte", PatientPriority::GREEN, 2));
        heap.insert(Patient(3, "Ana", 30, "febre", PatientPriority::YELLOW, 3));
        heap.insert(Patient(4, "Carla", 25, "dor", PatientPriority::BLUE, 4));

        check(heap.peekTop().getId() == 3, "peekTop: raiz é YELLOW (id 3)");

        // removeById com o novo parâmetro de saída
        Patient removed(0, "", 0, "", PatientPriority::BLUE, 0);
        check(heap.removeById(2, removed), "removeById retorna true para id no meio");
        check(removed.getId() == 2 && removed.getName() == "Diego",
              "removeById devolve o paciente removido (id 2, Diego)");
        check(!heap.removeById(2, removed), "removeById de paciente já removido retorna false");
        check(!heap.removeById(99, removed), "removeById de id inexistente retorna false");

        // Ordem restante: YELLOW(3), BLUE(1) chegada 1, BLUE(4) chegada 4
        check(heap.removeTop().getId() == 3, "após removeById, sai YELLOW (id 3)");
        check(heap.removeTop().getId() == 1, "depois sai BLUE de chegada 1 (id 1)");
        check(heap.removeTop().getId() == 4, "por último sai BLUE de chegada 4 (id 4)");
        check(heap.isEmpty(), "heap vazio após remover todos");
    }

    cout << "\n--- Heap: reclassify e listOrdered ---" << endl;
    {
        Heap heap;
        heap.insert(Patient(1, "A", 1, "x", PatientPriority::BLUE, 1));
        heap.insert(Patient(2, "B", 1, "x", PatientPriority::YELLOW, 2));
        heap.insert(Patient(3, "C", 1, "x", PatientPriority::GREEN, 3));
        heap.insert(Patient(4, "D", 1, "x", PatientPriority::RED, 4));

        check(heap.reclassify(1, PatientPriority::RED), "reclassify retorna true");
        vector<Patient> lista = heap.listOrdered();
        check(lista.size() == 4, "listOrdered devolve os 4 pacientes");
        check(heap.getSize() == 4, "listOrdered não altera o heap");
    }

    cout << endl;
    if (failures == 0)
        cout << "Todos os testes passaram." << endl;
    else
        cout << failures << " teste(s) falharam." << endl;

    return failures == 0 ? 0 : 1;
}
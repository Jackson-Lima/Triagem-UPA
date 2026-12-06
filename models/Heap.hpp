#ifndef HEAP_HPP
#define HEAP_HPP

#include <vector>
#include "Patient.hpp"

using namespace std;

// Min-heap de pacientes
class Heap
{
    private:
        vector<Patient> data;  // Árvore binária guardada em vetor
        vector<int> position;  // position[id] = índice do paciente id em data, ou -1 se não estiver no heap

        // Índices de pai e filhos na numeração do vetor, começando em 0
        int parent(int i) const;
        int leftChild(int i) const;
        int rightChild(int i) const;
        
        void swapAt(int i, int j);      // Troca dois elementos do vetor
        void heapfyUp(int i);           // Sobe o elemento na posição i até a posição correta
        void heapfyDown(int i);         // Desce o elemento da posição i enquanto um dos filhos precede ele

    public:
        Heap();
        bool isEmpty() const;
        int getSize() const;    // Tamanho do vetor

        vector<Patient> listOrdered() const;  // Lista a fila de espera sem alterar o heap

        void insert(const Patient &p);  // Inserção no Heap
        const Patient &peekTop() const; // Consulta a raiz (topo)
        Patient removeTop();            // Remove o paciente mais urgente (topo)

        bool reclassify(int id, PatientPriority newPriority, int priorityStart);  // Altera a prioridade de um paciente
        bool removeById(int id, Patient &removed);      // Remove um paciente com determinado id
        bool findById(int id, Patient &found) const;    // Consulta um paciente pelo id sem removê-lo
};

#endif
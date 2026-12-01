#ifndef TRIAGE_HPP
#define TRIAGE_HPP

#include <iostream>
#include <string>
#include <vector>
#include "Heap.hpp"
#include "Patient.hpp"
#include "Attendance.hpp"
#include "Action.hpp"
#include "LinkedList.hpp"
#include "Queue.hpp"
#include "Stack.hpp"

using namespace std;

// Classe de controle: junta o heap, as filas e pilhas e o relógio da simulação.
class Triage
{
    private:
        Heap heap;                           // Pacientes aguardando, na ordem de atendimento
        Queue<Attendance> attended;          // Atendidos, na ordem em que foram chamados
        LinkedList<Patient> withdrawals;     // Pacientes que desistiram
        Stack<Action> undoStack;             // Operações reversíveis, para o desfazer
        int clock;                           // Relógio simulado, em minutos (começa em 0)
        int nextId;                          // Próxima senha a ser gerada (começa em 1)

    public:
        Triage();
        bool isWaitingEmpty() const;
        int getClock() const;

        // Registra a chegada: gera a senha, usa o relógio atual como chegada e insere no heap
        void registerArrival(const string &name, int age, const string &complaint, PatientPriority priority);

        // Consulta o próximo paciente sem remover. Pré-condição: a fila de espera não pode estar vazia
        const Patient &peekNext() const;

        // Chama o próximo paciente: remove do heap e envia para os atendidos
        // Pré-condição: a fila de espera não pode estar vazia
        Patient callNext();

        // Altera a prioridade de um paciente em espera. False se o id não estiver na fila
        bool reclassify(int id, PatientPriority newPriority);

        // Desfaz a última operação reversível (chegada, reclassificação ou desistência)
        bool undoLast();

        // Registra desistência: remove do heap e guarda na lista. False se não estiver na fila
        bool registerWithdrawal(int id);

        // Lista a fila de espera na ordem de atendimento, sem alterar o heap
        vector<Patient> listWaiting() const;

        // Avança o relógio e promove, em cascata, quem excedeu o tempo da classe atual
        vector<Patient> advanceClock(int minutes);

        // Consulta um paciente em espera pelo id, sem alterar a fila. False se não estiver na fila
        bool findWaiting(int id, Patient &found) const;

        // Relatório final da simulação
        void showReport() const;        
};

#endif
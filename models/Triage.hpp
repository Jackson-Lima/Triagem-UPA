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

// Classe de controle: junta heap, fila, pilha e o relógio da simulação
class Triage
{
    private:
        Heap heap;                           // Pacientes aguardando, na ordem de atendimento
        Queue<Attendance> attended;          // Fila de atendidos, na ordem em que foram chamados
        LinkedList<Patient> withdrawals;     // Lista de pacientes que desistiram
        Stack<Action> undoStack;             // Pilha de operações reversíveis, para o desfazer
        int clock;                           // Relógio simulado em minutos (começa em 0)
        int nextId;                          // Próxima senha a ser gerada (começa em 1)

    public:
        Triage();
        bool isWaitingEmpty() const;
        int getClock() const;

        void registerArrival(const string &name, int age, const string &complaint, PatientPriority priority);  // Registra a chegada
        const Patient &peekNext() const;  // Consulta o próximo paciente sem remover
        Patient callNext();  // Chama o próximo paciente: remove do heap e envia para os atendidos
        
        bool reclassify(int id, PatientPriority newPriority);  // Altera a prioridade de um paciente em espera
        string undoLast();  // Desfaz a última operação reversível e devolve a descrição do que foi desfeito
        bool registerWithdrawal(int id);  // Registra desistência: remove do heap e guarda na lista
  
        vector<Patient> listWaiting() const;  // Retorna a fila de espera na ordem de atendimento sem alterar o heap
        vector<Patient> advanceClock(int minutes);  // Avança o relógio e promove quem excedeu o tempo da prioridade atual
        bool findWaiting(int id, Patient &found) const;  // Consulta um paciente em espera pelo id, sem alterar a fila
        
        void showReport() const;  // Relatório final  
};

#endif
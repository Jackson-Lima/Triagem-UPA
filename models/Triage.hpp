#ifndef TRIAGE_HPP
#define TRIAGE_HPP

#include <string>
#include <vector>
#include "Heap.hpp"
#include "Patient.hpp"
//#include "Fila.hpp"              // fila de atendidos (a ser criada)
//#include "ListaEncadeada.hpp"    // lista de desistências (a ser criada)

using namespace std;

class Triage
{
    private:
        Heap heap;                          // pacientes aguardando, na ordem de atendimento
        //Fila<Patient> attended;             // atendidos, na ordem em que foram chamados
        //ListaEncadeada<Patient> withdrawals; // pacientes que desistiram
        int clock;                          // relógio simulado, em minutos (começa em 0)
        int nextId;                         // próxima senha a ser gerada (começa em 1)

    public:
        Triage();

        // Registra a chegada: gera a senha, usa o relógio atual como chegada e insere no heap
        void registerArrival(const string &name, int age, const string &complaint, PatientPriority priority);

        // Consulta o próximo paciente sem remover (a fila de espera não pode estar vazia)
        const Patient &peekNext() const;

        // Chama o próximo paciente: remove do heap e envia para os atendidos (fila de espera não pode estar vazia)    
        Patient callNext();

        // Altera a prioridade de um paciente em espera. False se o id não estiver na fila
        bool reclassify(int id, PatientPriority newPriority);

        // Registra desistência: remove do heap e guarda na lista de desistências. False se não estiver na fila
        bool registerWithdrawal(int id);

        // Lista a fila de espera na ordem de atendimento, sem alterar o heap
        vector<Patient> listWaiting() const;

        // Avança o relógio e promove em um nível quem excedeu o tempo máximo da sua classe
        void advanceClock(int minutes);

        bool isWaitingEmpty() const;
        int getClock() const;

        // Relatório final da simulação
        void showReport() const;
};

#endif
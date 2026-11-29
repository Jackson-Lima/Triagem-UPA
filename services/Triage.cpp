#include "../models/Triage.hpp"

Triage::Triage()
{
    clock = 0;
    nextId = 1;   // a primeira senha é 1
}

// Registra a chegada
void Triage::registerArrival(const string &name, int age, const string &complaint, PatientPriority priority)
{
    Patient p(nextId, name, age, complaint, priority, clock);  // Chegada = minuto atual da simulação
    heap.insert(p);
    nextId++;                                                  // A próxima senha é a seguinte
}

// Consulta o próximo paciente sem remover da fila de espera
const Patient &Triage::peekNext() const
{
    return heap.peekTop();  // Retorna uma referência à raiz do heap (sem copiar), que é o próximo paciente
}


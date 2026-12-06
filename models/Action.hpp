#ifndef ACTION_HPP
#define ACTION_HPP

#include "Patient.hpp"
#include "../enums/PatientPriority.hpp" 

// Tipo de operação que pode ser desfeita
enum class ActionType
{
    REGISTER_ARRIVAL,   // Desfazer: remover o paciente do heap
    RECLASSIFY,         // Desfazer: restaurar a prioridade anterior
    WITHDRAWAL          // Desfazer: devolver o paciente ao heap
};

// Registro de uma operação reversível, guardado na pilha de desfazer
struct Action
{
    ActionType type;                    // O que foi feito
    Patient patient;                    // Paciente afetado (completo, para poder devolvê-lo)
    PatientPriority previousPriority;   // Prioridade anterior, usada só em RECLASSIFY
    int previousPriorityStart;             // Início da prioridade anterior, usado só em RECLASSIFY
};

#endif
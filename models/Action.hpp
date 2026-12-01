#ifndef ACTION_HPP
#define ACTION_HPP

#include "Patient.hpp"
#include "../enums/PatientPriority.hpp" 

// Tipo de operação que pode ser desfeita
enum class ActionType
{
    REGISTER_ARRIVAL,   // desfazer: remover o paciente do heap
    RECLASSIFY,         // desfazer: restaurar a prioridade anterior
    WITHDRAWAL          // desfazer: devolver o paciente ao heap
};

// Registro de uma operação reversível, guardado na pilha de desfazer
struct Action
{
    ActionType type;                 // o que foi feito
    Patient patient;                 // paciente afetado (completo, para poder devolvê-lo)
    PatientPriority previousPriority; // prioridade anterior, usada só em RECLASSIFY
    int previousClassStart;             // início da classe anterior, usado só em RECLASSIFY
};

#endif
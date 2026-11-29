#ifndef PATIENT_PRIORITY_HPP
#define PATIENT_PRIORITY_HPP

// Classificação de risco 
enum class PatientPriority
{
    RED = 1,     // Emergência: atendimento imediato (0 min)
    ORANGE = 2,  // Muito urgente: 10 min
    YELLOW = 3,  // Urgente: 60 min
    GREEN = 4,   // Pouco urgente: 120 min
    BLUE = 5     // Não urgente: 240 min
};

// Tempo máximo de espera, em minutos, para a classe de risco
int maxWaitMinutes(PatientPriority priority);

// Classe imediatamente mais grave (RED já é a mais grave)
PatientPriority promote(PatientPriority priority);

#endif
#include "../enums/PatientPriority.hpp"

int maxWaitMinutes(PatientPriority priority)
{
    switch (priority)
    {
        case PatientPriority::RED:    
            return 0;
        case PatientPriority::ORANGE: 
            return 10;
        case PatientPriority::YELLOW: 
            return 60;
        case PatientPriority::GREEN:  
            return 120;
        case PatientPriority::BLUE:   
            return 240;
        default:
            return -1;  // classe inválida: não deveria acontecer, pois o enum tem só os 5 valores acima
    }
}

// Retorna a classe um nível mais grave
PatientPriority promote(PatientPriority priority)
{
    if (priority == PatientPriority::RED){
        return PatientPriority::RED;
    }

    // Converte para int e depois de volta para priority
    return static_cast<PatientPriority>(static_cast<int>(priority) - 1); 
}
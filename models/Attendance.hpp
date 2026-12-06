#ifndef ATTENDANCE_HPP
#define ATTENDANCE_HPP

#include "Patient.hpp"

// Registro de um atendimento
struct Attendance
{
    Patient patient;     // O paciente atendido
    int waitMinutes;     // Tempo de espera: relógio na chamada − chegada 
};

#endif
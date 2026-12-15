#include "../models/Patient.hpp"

Patient::Patient(int id, const string &name, int age, const string &complaint, PatientPriority priority, int arrival)
{
    this->id = id;
    this->name = name;
    this->age = age;
    this->complaint = complaint;
    this->priority = priority;
    this->arrival = arrival;
    this->priorityStart = arrival;
}

int Patient::getId() const
{
    return id;
}

const string &Patient::getName() const
{
    return name;
}

int Patient::getAge() const
{
    return age;
}

const string &Patient::getComplaint() const
{
    return complaint;
}

PatientPriority Patient::getPriority() const
{
    return priority;
}

int Patient::getArrival() const
{
    return arrival;
}

// Minuto da simulação em que o paciente entrou na prioridade atual
int Patient::getPriorityStart() const
{
    return priorityStart;
}

// Muda a prioridade e zera o relógio da prioridade, mas a chegada não muda
void Patient::setPriority(PatientPriority newPriority, int priorityStart)
{
    priority = newPriority;
    this->priorityStart = priorityStart;  // Minuto em que o paciente entrou na nova prioridade
}

// Regra de precedência: prioridade, depois chegada, depois id
bool Patient::precedes(const Patient &other) const
{
    if (priority != other.priority){
        return priority < other.priority;
    }
    else if (arrival != other.arrival){
        return arrival < other.arrival;
    }
    else{
        return id < other.id;
    }
}
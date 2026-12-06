#ifndef PATIENT_HPP
#define PATIENT_HPP

#include <string>
#include "../enums/PatientPriority.hpp"

using namespace std;

class Patient
{
    private:
        int id;                    
        string name;               
        int age;                   
        string complaint;          // Queixa principal
        PatientPriority priority;  
        int arrival;               // Minuto simulado de chegada
        int priorityStart;         // Minuto em que entrou na prioridade atual (zerado a cada promoção)

    public:
        Patient(int id, const string &name, int age, const string &complaint, PatientPriority priority, int arrival);

        int getId() const;
        const string &getName() const;
        int getAge() const;
        const string &getComplaint() const;
        PatientPriority getPriority() const;
        int getArrival() const;
        int getPriorityStart() const;

        // Muda a prioridade e reinicia o relógio da prioridade, usando o minuto atual da simulação
        void setPriority(PatientPriority newPriority, int priorityStart);

        // Precedência
        bool precedes(const Patient &other) const;

};

#endif
#include "../models/Triage.hpp"

Triage::Triage()
{
    clock = 0;
    nextId = 1;   // a primeira senha é 1
}

// True se não tem ninguém aguardando na fila de espera
bool Triage::isWaitingEmpty() const
{
    return heap.isEmpty();
}

// Relógio atual da simulação
int Triage::getClock() const
{
    return clock;
}

// Registra a chegada
void Triage::registerArrival(const string &name, int age, const string &complaint, PatientPriority priority)
{
    Patient p(nextId, name, age, complaint, priority, clock);  // Clock = chegada (minuto atual da simulação)
    heap.insert(p);

    // Empilha a chegada para desfazer: tipo da ação, paciente, e campos de preenchimento (só usados em RECLASSIFY)
    Action action{ActionType::REGISTER_ARRIVAL, p, priority, p.getPriorityStart()};
    undoStack.push(action);

    nextId++;  // A próxima senha é a seguinte
}

// Consulta o próximo paciente sem remover da fila de espera
const Patient &Triage::peekNext() const
{
    return heap.peekTop();  // Retorna uma referência à raiz do heap (sem copiar), que é o próximo paciente
}

// Chama o próximo paciente: remove do heap, calcula o tempo de espera e envia para os atendidos
Patient Triage::callNext()
{
    
    Patient next = heap.removeTop();  // Tira o paciente mais urgente da fila de espera

    int waitMinutes = clock - next.getArrival();  // Calcula quanto tempo ele esperou: relógio atual menos a chegada

    Attendance record{next, waitMinutes};  // Cria um objeto Attendance com os dados do atendimento 
    attended.enqueue(record);  // Coloca o registro no fim da fila de atendidos

    return next;  // Retorna o paciente para o menu exibir
}

// Altera a prioridade de um paciente em espera e registra a operação para o desfazer
bool Triage::reclassify(int id, PatientPriority newPriority)
{
    Patient current(0, "", 0, "", PatientPriority::BLUE, 0);  // Receptor temporário para o findById

    bool found = heap.findById(id, current);   // Faz a busca e guarda o resultado

    if (!found){
        return false;  // Paciente não está na fila: nada a fazer
    }

    PatientPriority previous = current.getPriority();  // Prioridade que o paciente tinha antes da mudança (para desfazer)
    int previousStart = current.getPriorityStart();    // Minuto em que ele entrou nessa prioridade anterior (para desfazer)

    heap.reclassify(id, newPriority, clock);           // Muda a prioridade e registra que a nova começou neste minuto

    // Empilha para desfazer: tipo, paciente, prioridade anterior e início da prioridade anterior
    Action action{ActionType::RECLASSIFY, current, previous, previousStart};
    undoStack.push(action);

    return true;
}

// Desfaz a última operação reversível e devolve a descrição do que foi desfeito
string Triage::undoLast()
{
    if (undoStack.isEmpty()){
        return "";   // Nada para desfazer
    }

    Action action = undoStack.pop();   // Retira a operação mais recente da pilha

    switch (action.type)
    {
        case ActionType::RECLASSIFY:
            // Volta a prioridade que o paciente tinha antes da mudança, com o início dela
            heap.reclassify(action.patient.getId(), action.previousPriority, action.previousPriorityStart);

            return "Reclassificacao de " + action.patient.getName()
                 + " (id " + to_string(action.patient.getId()) + ") desfeita";

        case ActionType::REGISTER_ARRIVAL:
            // Desfaz a chegada: tira o paciente do heap pelo id
            heap.removeById(action.patient.getId(), action.patient);

            return "Chegada de " + action.patient.getName()
                 + " (id " + to_string(action.patient.getId()) + ") desfeita";

        case ActionType::WITHDRAWAL:
        {
            // Devolve o paciente ao heap, com a mesma prioridade e chegada que tinha
            heap.insert(action.patient);

            // Remove da lista de desistências o paciente com esse id
            withdrawals.removeFromListById(action.patient.getId());

            return "Desistencia de " + action.patient.getName()
                 + " (id " + to_string(action.patient.getId()) + ") desfeita";
        }
    }

    return "";
}

// Registra a desistência: remove o paciente do heap e guarda na lista de desistências
bool Triage::registerWithdrawal(int id)
{
    Patient removed(0, "", 0, "", PatientPriority::BLUE, 0);   // Receptor temporário para o removeById

    bool removedOk = heap.removeById(id, removed);  // Tira o paciente da fila de espera (heap) e copia para removed
    
    if (!removedOk){
        return false;   // Paciente não está na fila: nada a fazer
    }

    withdrawals.insertEnd(removed);   // Guarda na lista de desistências

    // Empilha a desistência para poder desfazer
    Action action{ActionType::WITHDRAWAL, removed, removed.getPriority(), removed.getPriorityStart()};
    undoStack.push(action);

    return true;
}

// Retorna a fila de espera na ordem de atendimento sem alterar o heap
vector<Patient> Triage::listWaiting() const
{
    return heap.listOrdered();
}

// Avança o relógio e promove quem excedeu o tempo da prioridade atual
vector<Patient> Triage::advanceClock(int minutes)
{
    clock += minutes;

    vector<Patient> promoted;  // Guardar os pacientes que subiram de prioridade para o menu mostrar o alerta
    vector<Patient> waiting = listWaiting();  // Cópia da fila de espera para o laço não sofrer com as alterações no heap

    for (const Patient &original : waiting)
    {
        PatientPriority priority = original.getPriority();  // Prioridade atual
        int priorityStart = original.getPriorityStart();    // Minuto que o paciente entrou na prioridade atual
        bool changed = false;

        // Enquanto a espera na prioridade atual passar do limite, sobe um nível (repete)
        while (priority != PatientPriority::RED && clock - priorityStart > maxWaitMinutes(priority))
        {
            priorityStart += maxWaitMinutes(priority);  // Novo início da prioridade é o início antigo somado ao limite da prioridade que ele deixa
            priority = promote(priority);   // Sobe um nível na prioridade
            changed = true;
        }

        if (changed)
        {
            heap.reclassify(original.getId(), priority, priorityStart);   // Atualiza paciente no heap

            Patient updated(0, "", 0, "", PatientPriority::BLUE, 0);
            heap.findById(original.getId(), updated);  // Lê do heap o estado do paciente depois da mudança e copia para updated
            promoted.push_back(updated);
        }
    }

    return promoted;
}

// Consulta um paciente em espera pelo id sem alterar a fila
bool Triage::findWaiting(int id, Patient &found) const
{
    return heap.findById(id, found);
}

// Mostra o relatório final: totais, médias por prioridade, maior espera e lista de atendidos
void Triage::showReport() const
{
    // Pega os atendidos, sem remover da fila
    vector<Attendance> served = attended.toVector();

    // Totais
    int registered = nextId - 1;                 // Ids gerados = pacientes registrados
    int attendedCount = (int)(served.size());
    int withdrawn = withdrawals.getSize();
    int waiting = (int)(listWaiting().size());

    cout << "===== RELATORIO DO PLANTAO =====" << endl;
    cout << "Registrados: " << registered << endl;
    cout << "Atendidos: " << attendedCount << endl;
    cout << "Desistencias: " << withdrawn << endl;
    cout << "Aguardando: " << waiting << endl;

    // Média de espera por prioridade, e maior espera, entre os atendidos
    int sum[5] = {0, 0, 0, 0, 0};     // Soma das esperas por prioridade (índice = prioridade - 1)
    int count[5] = {0, 0, 0, 0, 0};   // Quantos atendidos de cada prioridade
    int longestWait = -1;             // Maior espera registrada (em minutos)
    int longestWaitId = -1;           // Paciente que esperou mais
    int outOfTime = 0;                // Atendidos que passaram do limite
    string longestWaitName = "";      // Nome do paciente que esperou mais

    for (int i = 0; i < attendedCount; i++)
    {
        const Attendance &a = served[i];  // Served[i] pega o atendido da posição i
        int priorityIndex = (int)(a.patient.getPriority()) - 1;   // RED=1 vira índice 0

        sum[priorityIndex] += a.waitMinutes;  // Sum acumula a espera e count conta mais um naquela prioridade
        count[priorityIndex]++;

        if (a.waitMinutes > longestWait){
            longestWait = a.waitMinutes;
            longestWaitId = a.patient.getId();
            longestWaitName = a.patient.getName();
        }

        if (a.waitMinutes > maxWaitMinutes(a.patient.getPriority())){
            outOfTime++;
        }
    }

    cout << "\nMedia de espera por prioridade:" << endl;
    for (int c = 0; c < 5; c++)
    {
        if (count[c] > 0){
            cout << "  prioridade " << (c + 1) << ": " << (sum[c] / count[c]) << " min" << endl;
        } else {
            cout << "  prioridade " << (c + 1) << ": sem atendidos" << endl;
        }
    }

    // Maior espera registrada entre os atendidos
    if (longestWait < 0){
        cout << "\nMaior espera: nenhum atendido ainda" << endl;  // Não há nenhum atendido, então não existe "maior espera"
    }
    else{
        // Mostra o tempo de espera e o id do paciente que esperou mais
        cout << "\nMaior espera: " << longestWait << " min" << endl;
        cout << "Paciente que mais esperou: id " << longestWaitId << " - " << longestWaitName << endl;
    }

    // Quantidade de atendidos além do limite da sua prioridade
    cout << "Atendidos fora do tempo maximo recomendado: " << outOfTime << endl;

    // Lista de atendidos, na ordem de chamada
    cout << "\nAtendidos, na ordem de chamada:" << endl;

    if(attendedCount == 0){
        cout << "nenhum atendido ainda" << endl;
    }
    else{
        for (int i = 0; i < attendedCount; i++)
        {
            cout << "  " << (i + 1) << ". id " << served[i].patient.getId()
                << " - " << served[i].patient.getName()
                << " (espera " << served[i].waitMinutes << " min)" << endl;
        }
    }

    cout << "===============================" << endl;
}
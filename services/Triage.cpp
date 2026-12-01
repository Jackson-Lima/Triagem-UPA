#include "../models/Triage.hpp"

Triage::Triage()
{
    clock = 0;
    nextId = 1;   // a primeira senha é 1
}

// True se não há ninguém aguardando na fila de espera
bool Triage::isWaitingEmpty() const
{
    return heap.isEmpty();
}

// Relógio atual da simulação, em minutos
int Triage::getClock() const
{
    return clock;
}

// Registra a chegada
void Triage::registerArrival(const string &name, int age, const string &complaint, PatientPriority priority)
{
    Patient p(nextId, name, age, complaint, priority, clock);  // Chegada = minuto atual da simulação
    heap.insert(p);

    // Empilha a chegada para poder desfazer: o paciente é o que foi registrado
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
    // Tira o paciente mais urgente da fila de espera
    Patient next = heap.removeTop();

    // Calcula quanto tempo ele esperou: relógio atual menos a chegada
    int waitMinutes = clock - next.getArrival();

    // Cria um objeto Attendance com os dados do atendimento
    Attendance record{next, waitMinutes};   

    // Coloca o registro no fim da fila de atendidos
    attended.enqueue(record);

    // Retorna o paciente para o menu exibir
    return next;
}

// Altera a prioridade de um paciente em espera e registra a operação para o desfazer
bool Triage::reclassify(int id, PatientPriority newPriority)
{
    Patient current(0, "", 0, "", PatientPriority::BLUE, 0);  // Receptor temporário para o findById

    bool found = heap.findById(id, current);   // Faz a busca e guarda o resultado

    if (!found){
        return false;  // Paciente não está na fila: nada a fazer
    }

    PatientPriority previous = current.getPriority();   // Guarda a prioridade antes da mudança
    int previousStart = current.getPriorityStart();
    heap.reclassify(id, newPriority, clock);            // A nova classe começa agora

    // Empilha a operação para poder desfazer: o tipo, o paciente, a prioridade anterior e o inicio da nova prioridade
    Action action{ActionType::RECLASSIFY, current, previous, previousStart};
    undoStack.push(action);

    return true;
}

// Desfaz a última operação reversível registrada na pilha
bool Triage::undoLast()
{
    if (undoStack.isEmpty()){
        return false;   // Nada para desfazer
    }

    Action action = undoStack.pop();   // Retira a operação mais recente

    switch (action.type)
    {
        case ActionType::RECLASSIFY:
            // Volta a prioridade que o paciente tinha antes da mudança
            heap.reclassify(action.patient.getId(), action.previousPriority, action.previousClassStart);
            break;

        case ActionType::REGISTER_ARRIVAL:
            // Desfaz a chegada: tira o paciente do heap pelo id
            heap.removeById(action.patient.getId(), action.patient);
            break;

        case ActionType::WITHDRAWAL:
        {
            // Pega o id do paciente que voltará ao heap
            int idToRestore = action.patient.getId();

            // Devolve o paciente ao heap, com a mesma prioridade e chegada que tinha
            heap.insert(action.patient);

            // Monta o critério que identifica o paciente na lista de desistências
            // matchesId guarda idToRestore, então a comparação usa o id guardado
            auto matchesId = [idToRestore](const Patient &p)
            {
                return p.getId() == idToRestore;    // True só para o paciente com esse id
            };

            // Remove esse paciente da lista de desistências
            // O valor removido sai em um receptor temporário, que não usamos depois
            Patient removedFromList(0, "", 0, "", PatientPriority::BLUE, 0);

            // Remove da lista de desistências o paciente que bate com matchesId (o valor removido vai para removedFromList)
            withdrawals.removeIf(matchesId, removedFromList);
            break;
        }
    }

    return true;
}

// Registra a desistência: remove o paciente do heap e guarda na lista de desistências
bool Triage::registerWithdrawal(int id)
{
    Patient removed(0, "", 0, "", PatientPriority::BLUE, 0);   // Receptor temporário para o removeById

    bool removedOk = heap.removeById(id, removed);
    
    if (!removedOk){
        return false;   // Paciente não está na fila: nada a fazer
    }

    withdrawals.insertLast(removed);   // Guarda na lista de desistências

    // Empilha a desistência para poder desfazer: o paciente é o que saiu da fila
    Action action{ActionType::WITHDRAWAL, removed, removed.getPriority(), removed.getPriorityStart()};
    undoStack.push(action);

    return true;
}

// Lista a fila de espera na ordem de atendimento, sem alterar o heap
vector<Patient> Triage::listWaiting() const
{
    return heap.listOrdered();   // o heap já faz a cópia internamente
}

// Avança o relógio e promove, em cascata, quem excedeu o tempo da classe atual
vector<Patient> Triage::advanceClock(int minutes)
{
    clock += minutes;

    vector<Patient> promoted;
    vector<Patient> waiting = listWaiting();   // cópia: o heap pode mudar sem afetar o laço

    for (const Patient &original : waiting)
    {
        PatientPriority priority = original.getPriority();
        int classStart = original.getPriorityStart();
        bool changed = false;

        // Enquanto a espera na classe atual passar do limite, sobe um nível.
        // A nova classe começa no minuto em que o limite foi estourado.
        while (priority != PatientPriority::RED && clock - classStart > maxWaitMinutes(priority))
        {
            classStart += maxWaitMinutes(priority);
            priority = promote(priority);
            changed = true;
        }

        if (changed)
        {
            heap.reclassify(original.getId(), priority, classStart);   // uma única atualização no heap

            Patient updated(0, "", 0, "", PatientPriority::BLUE, 0);
            heap.findById(original.getId(), updated);                  // lê o estado final
            promoted.push_back(updated);
        }
    }

    return promoted;
}

// Consulta um paciente em espera pelo id, sem alterar a fila
bool Triage::findWaiting(int id, Patient &found) const
{
    return heap.findById(id, found);   // Repassa a consulta ao heap desta Triage
}

// Mostra o relatório final: totais, médias por classe, maior espera e lista de atendidos
void Triage::showReport() const
{
    // Pega os atendidos, sem remover da fila
    vector<Attendance> served = attended.toVector();

    // Totais
    int registered = nextId - 1;                 // Senhas geradas = pacientes registrados
    int attendedCount = (int)(served.size());
    int withdrawn = withdrawals.getSize();
    int waiting = (int)(listWaiting().size());

    cout << "===== RELATORIO DO PLANTAO =====" << endl;
    cout << "Registrados: " << registered << endl;
    cout << "Atendidos: " << attendedCount << endl;
    cout << "Desistencias: " << withdrawn << endl;
    cout << "Aguardando: " << waiting << endl;

    // Média de espera por classe, e maior espera, entre os atendidos
    int sum[5] = {0, 0, 0, 0, 0};     // Soma das esperas por classe (índice = prioridade - 1)
    int count[5] = {0, 0, 0, 0, 0};   // Quantos atendidos de cada classe
    int longestWait = -1;             // Maior espera registrada
    int longestId = -1;               // Paciente que esperou mais
    int outOfTime = 0;                // Atendidos que passaram do limite

    for (int i = 0; i < attendedCount; i++)
    {
        const Attendance &a = served[i];  // Served[i] pega o atendido da posição i
        int classIndex = (int)(a.patient.getPriority()) - 1;   // RED=1 vira índice 0

        sum[classIndex] += a.waitMinutes;  // Sum acumula a espera e count conta mais um naquela classe
        count[classIndex]++;

        if (a.waitMinutes > longestWait){
            longestWait = a.waitMinutes;
            longestId = a.patient.getId();
        }

        if (a.waitMinutes > maxWaitMinutes(a.patient.getPriority())){
            outOfTime++;
        }
    }

    cout << "\nMedia de espera por classe:" << endl;
    for (int c = 0; c < 5; c++)
    {
        if (count[c] > 0){
            cout << "  classe " << (c + 1) << ": " << (sum[c] / count[c]) << " min" << endl;
        } else {
            cout << "  classe " << (c + 1) << ": sem atendidos" << endl;
        }
    }

    // Maior espera registrada entre os atendidos
    if (longestWait < 0){
        cout << "\nMaior espera: nenhum atendido ainda" << endl;  // Não há nenhum atendido, então não existe "maior espera"
    }
    else{
        // Mostra o tempo de espera e o id do paciente que esperou mais
        cout << "\nMaior espera: " << longestWait << " min" << endl;
        cout << "Paciente que mais esperou: id " << longestId << endl;
    }

    // Quantidade de atendidos além do limite da sua classe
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
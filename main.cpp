#include <iostream>
#include <vector>
#include <string>
#include "models/Triage.hpp"

using namespace std;

// Configurações
int readInt(const string &prompt);
bool hasContent(const string &text);
string readNonEmptyText(const string &prompt);
void showMenu(const Triage &t);

// Opções do menu
void registerArrivalMenu(Triage &t);      // 1 - cadastrar chegada
void callNextMenu(Triage &t);             // 2 - chamar próximo
void peekNextMenu(const Triage &t);       // 3 - consultar próximo
void reclassifyMenu(Triage &t);           // 4 - reclassificar paciente
void withdrawalMenu(Triage &t);           // 5 - registrar desistência
void listWaitingMenu(const Triage &t);    // 6 - listar fila de espera
void undoMenu(Triage &t);                 // 7 - desfazer última ação
void advanceClockMenu(Triage &t);         // 8 - avançar relógio
void reportMenu(const Triage &t);         // 9 - relatório do plantão


// ---- Programa principal ----

int main()
{
    Triage triage;
    int option = -1;

    do
    {
        showMenu(triage);
        option = readInt("\nEscolha uma opcao: ");

        switch (option)
        {
            case 0:
                cout << "\nEncerrando o Sistema!! Até mais!!\n";
                break;

            case 1:
                registerArrivalMenu(triage);
                break;
            case 2:
                callNextMenu(triage);
                break;
            case 3:
                peekNextMenu(triage);
                break;
            case 4:
                reclassifyMenu(triage);
                break;
            case 5:
                withdrawalMenu(triage);
                break;
            case 6:
                listWaitingMenu(triage);
                break;
            case 7:
                undoMenu(triage);
                break;
            case 8:
                advanceClockMenu(triage); 
                break;
            case 9:
                reportMenu(triage);
                break;
            default:
                cout << "\nOpcao invalida.\n" << endl;
                break;
        }
    } while (option != 0);

    return 0;
}


// ---- Funções ----

// Mostra o cabeçalho com o relógio e as opções do menu
void showMenu(const Triage &t)
{
    cout << "\n======== TRIAGEM UPA ========" << endl;
    cout << "Relogio: " << t.getClock() << " min" << endl;
    cout << "\n1 - Cadastrar chegada" << endl;
    cout << "2 - Chamar proximo" << endl;
    cout << "3 - Consultar proximo" << endl;
    cout << "4 - Reclassificar paciente" << endl;
    cout << "5 - Registrar desistencia" << endl;
    cout << "6 - Listar fila de espera" << endl;
    cout << "7 - Desfazer ultima acao" << endl;
    cout << "8 - Avancar relogio" << endl;
    cout << "9 - Relatorio do plantao" << endl;
    cout << "0 - Sair" << endl;
}

// Lê um inteiro do teclado e repete enquanto a entrada não for um número
int readInt(const string &prompt)
{
    int value;
    cout << prompt; // Imprime a pergunta na tela, ex.: "Idade: "
    while (!(cin >> value))
    {
        cout << "\nEntrada invalida. Digite um numero: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return value;
}

// Confere se o texto tem pelo menos um caractere que não seja espaço ou quebra de linha
bool hasContent(const string &text)
{
    return text.find_first_not_of(" \t\r\n") != string::npos;
}

// Pergunta até o usuário digitar um texto com conteúdo
string readNonEmptyText(const string &prompt)
{
    string text;

    cout << prompt; // Imprime a pergunta na tela, ex.: "Nome: "
    getline(cin, text); // Lê a linha inteira (com espaços) até o Enter, e guarda em text

    while (!hasContent(text))
    {
        cout << "Campo obrigatorio. Digite um texto valido: ";
        getline(cin, text);
    }

    return text;
}

// 1- Cadastra uma chegada: lê os dados, valida e registra na Triage
void registerArrivalMenu(Triage &t)
{
    cout << "\n-------- Cadastro de chegada --------" << endl;

    // Consome o '\n' que o readInt deixou no buffer
    cin.ignore(1000, '\n');

    string name = readNonEmptyText("Nome: ");

    int age = readInt("Idade: ");
    while (age <= 0)
    {
        cout << "\nA idade deve ser positiva.\n" << endl;
        age = readInt("Idade: ");
    }

    // Consome o '\n' que o readInt deixou no buffer
    cin.ignore(1000, '\n');

    string complaint = readNonEmptyText("Queixa principal: ");

    int priorityOption = readInt("\nPrioridades:\n1- Vermelho (Emergência)\n2- Laranja (Muito urgente)\n3- Amarelo (Urgente)\n4- Verde (Pouco urgente)\n5- Azul(Não urgente)\n\nDigite a prioridade do paciente: ");
    while (priorityOption < 1 || priorityOption > 5)
    {
        cout << "\nA prioridade deve estar entre 1 e 5.\n" << endl;
        priorityOption = readInt("Prioridade (1 vermelho a 5 azul): ");
    }

    t.registerArrival(name, age, complaint, (PatientPriority)priorityOption);
    cout << "\n-------- Paciente cadastrado com sucesso --------" << endl;
}

// 2- Chama o próximo paciente da fila e mostra os dados do atendimento
void callNextMenu(Triage &t)
{
    cout << "\n-------- Chamar proximo --------" << endl;

    if (t.isWaitingEmpty())
    {
        cout << "-------- Nenhum paciente aguardando --------" << endl;
        return;
    }

    Patient next = t.callNext();

    cout << "\nPaciente chamado:" << endl;
    cout << "Id: " << next.getId() << endl;
    cout << "Nome: " << next.getName() << endl;
    cout << "Idade: " << next.getAge() << endl;
    cout << "Queixa: " << next.getComplaint() << endl;
    cout << "Tempo de espera: " << (t.getClock() - next.getArrival()) << " min" << endl;
}

// 3- Mostra quem é o próximo paciente sem removê-lo da fila de espera
void peekNextMenu(const Triage &t)
{
    cout << "\n-------- Consultar proximo --------" << endl;

    if (t.isWaitingEmpty())
    {
        cout << "-------- Nenhum paciente aguardando --------" << endl;
        return;
    }

    const Patient &next = t.peekNext();

    cout << "\nProximo paciente:\n" << endl;
    cout << "Id: " << next.getId() << endl;
    cout << "Nome: " << next.getName() << endl;
    cout << "Idade: " << next.getAge() << endl;
    cout << "Queixa: " << next.getComplaint() << endl;
    cout << "Tempo de espera ate agora: " << (t.getClock() - next.getArrival()) << " min" << endl;
}

// 4 - Altera a prioridade de um paciente em espera, pelo id da senha
void reclassifyMenu(Triage &t)
{
    cout << "\n-------- Reclassificar paciente --------" << endl;

    if (t.isWaitingEmpty())
    {
        cout << "-------- Nenhum paciente aguardando --------" << endl;
        return;
    }

    int id = readInt("ID do paciente: ");

    // Confere se o id existe na fila antes de pedir a nova prioridade
    Patient found(0, "", 0, "", PatientPriority::BLUE, 0);
    if (!t.findWaiting(id, found))
    {
        cout << "\n-------- ID nao encontrado na fila de espera --------" << endl;
        return;
    }

    // Mostra os dados para o operador confirmar que é o paciente certo
    cout << "\nPaciente encontrado:" << endl;
    cout << "\nId: " << found.getId() << endl;
    cout << "Nome: " << found.getName() << endl;
    cout << "Queixa: " << found.getComplaint() << endl;
    cout << "Prioridade atual: " << (int)found.getPriority() << endl;

    int newPriority = readInt("\nPrioridades:\n1- Vermelho (Emergência)\n2- Laranja (Muito urgente)\n3- Amarelo (Urgente)\n4- Verde (Pouco urgente)\n5- Azul (Não urgente)\n\nNova prioridade: ");
    while (newPriority < 1 || newPriority > 5)
    {
        cout << "\nA prioridade deve estar entre 1 e 5.\n" << endl;
        newPriority = readInt("Nova prioridade: ");
    }

    // Se a nova classe for a mesma, não reclassifica (não zera o início da classe)
    if ((int)found.getPriority() == newPriority)
    {
        cout << "\n-------- O paciente ja esta nessa prioridade --------" << endl;
        return;
    }

    t.reclassify(id, (PatientPriority)newPriority);
    cout << "\n-------- Prioridade alterada com sucesso --------" << endl;

    // Found tem a prioridade antiga (é uma cópia de antes da mudança), então consulta de novo para pegar a nova
    t.findWaiting(id, found);

    // Mostra os dados do paciente após a mudança de prioridade
    cout << "\nPaciente atualizado:" << endl;
    cout << "\nId: " << found.getId() << endl;
    cout << "Nome: " << found.getName() << endl;
    cout << "Queixa: " << found.getComplaint() << endl;
    cout << "Nova prioridade: " << (int)found.getPriority() << endl;
}

// 5 - Registra a desistência de um paciente em espera, pelo id da senha
void withdrawalMenu(Triage &t)
{
    cout << "\n-------- Registrar desistencia --------" << endl;

    if (t.isWaitingEmpty())
    {
        cout << "Nenhum paciente aguardando" << endl;
        return;
    }

    int id = readInt("ID do paciente: ");

    cin.ignore(1000, '\n');   // Consome o Enter deixado pelo readInt

    // Confere se o id existe na fila antes de qualquer alteração
    Patient found(0, "", 0, "", PatientPriority::BLUE, 0);
    if (!t.findWaiting(id, found))
    {
        cout << "\n-------- ID nao encontrado na fila de espera --------" << endl;
        return;
    }

    // Mostra os dados para o usuário confirmar
    cout << "\nPaciente:" << endl;
    cout << "Id: " << found.getId() << endl;
    cout << "Nome: " << found.getName() << endl;
    cout << "Queixa: " << found.getComplaint() << endl;
    cout << "Prioridade: " << (int)found.getPriority() << endl;

    // Pede a confirmação
    cout << "\nConfirmar desistencia? (s/n): ";
    string answer;
    getline(cin, answer);

    if (answer == "s" || answer == "S")
    {
        t.registerWithdrawal(id);
        cout << "\n-------- Desistencia registrada --------" << endl;
    }
    else
    {
        cout << "\n-------- Operacao cancelada --------" << endl;
    }
}

// 6 - Mostra todos os pacientes em espera, na ordem em que serão chamados
void listWaitingMenu(const Triage &t)
{
    cout << "\n-------- Fila de espera --------" << endl;

    if (t.isWaitingEmpty())
    {
        cout << "Nenhum paciente aguardando." << endl;
        return;
    }

    vector<Patient> waiting = t.listWaiting();

    cout << "Total aguardando: " << waiting.size() << endl;
    cout << "Ordem | Id | Nome | Queixa | Prioridade | Chegada | Tempo de espera" << endl;

    for (int i = 0; i < (int)waiting.size(); i++)
    {
        const Patient &p = waiting[i];
        cout << "  " << (i + 1) << "   |  " << p.getId()
            << " | " << p.getName()
            << " | " << p.getComplaint()
            << " | " << (int)p.getPriority()
            << " | " << p.getArrival() << " min"
            << " | " << (t.getClock() - p.getArrival()) << " min" << endl;
    }
}

// 7 - Desfaz a última operação reversível realizada (chegada, reclassificação ou desistência)
void undoMenu(Triage &t)
{
    cout << "\n-------- Desfazer ultima acao --------" << endl;

    string description = t.undoLast();

    if (description.empty())
        cout << "\n-------- Nenhuma acao disponivel para desfazer --------" << endl;
    else
        cout << "\n-------- " << description << " --------" << endl;
}

// 8 - Avança o relógio simulado em N minutos e promove quem excedeu o tempo limite
void advanceClockMenu(Triage &t)
{
    cout << "\n-------- Avancar relogio --------" << endl;

    int minutes = readInt("Minutos a avancar: ");
    while (minutes <= 0)
    {
        cout << "\nA quantidade de minutos deve ser positiva.\n" << endl;
        minutes = readInt("Minutos a avancar: ");
    }

    vector<Patient> promoted = t.advanceClock(minutes);

    cout << "\n-------- Relogio avancado para " << t.getClock() << " min --------" << endl;

    if (promoted.empty())
    {
        cout << "Nenhum paciente excedeu o tempo da sua prioridade." << endl;
        return;
    }

    for (const Patient &p : promoted)
    {
        cout << "\n*** ALERTA: id " << p.getId() << " - " << p.getName()
             << " - excedeu o tempo da prioridade anterior e agora esta na prioridade "
             << (int)p.getPriority() << " ***" << endl;
    }
}

// 9 - Exibe o relatório final do plantão
void reportMenu(const Triage &t)
{
    cout << endl;
    t.showReport();
}
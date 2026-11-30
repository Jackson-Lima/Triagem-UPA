// main.cpp
#include <iostream>
#include <string>
#include <limits>
#include "models/Triage.hpp"

using namespace std;

// ---- Declarações (índice do menu) ----

// Leitura e exibição
int readInt(const string &prompt);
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

// ---- Definições ----

// Lê um inteiro do teclado. Repete enquanto a entrada não for um número.
int readInt(const string &prompt)
{
    int value;
    cout << prompt;
    while (!(cin >> value))
    {
        cout << "Entrada invalida. Digite um numero: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

// Lê um texto que não pode ser vazio. Usa getline, então aceita espaços.
string readNonEmptyText(const string &prompt)
{
    string text;
    do
    {
        cout << prompt;
        getline(cin, text);
        if (text.empty())
            cout << "\nCampo obrigatorio. Tente novamente.\n" << endl;
    } while (text.empty());
    return text;
}

// Mostra o cabeçalho com o relógio e as opções do menu
void showMenu(const Triage &t)
{
    cout << "\n======== TRIAGEM UPA ========" << endl;
    cout << "Relogio: " << t.getClock() << " min" << endl;
    cout << "1 - Cadastrar chegada" << endl;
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

            
            default:
                cout << "Opcao invalida." << endl;
                break;
        }
    } while (option != 0);

    return 0;
}


// ---- Funções ----

// Cadastra uma chegada: lê os dados, valida e registra na Triage
void registerArrivalMenu(Triage &t)
{
    cout << "\n-------- Cadastro de chegada --------" << endl;

    // Consome o '\n' que o readInt deixou no buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name = readNonEmptyText("Nome: ");

    int age = readInt("Idade: ");
    while (age <= 0)
    {
        cout << "\nA idade deve ser positiva.\n" << endl;
        age = readInt("Idade: ");
    }

    // Consome o '\n' que o readInt deixou no buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string complaint = readNonEmptyText("Queixa principal: ");

    int priorityOption = readInt("\nPrioridades:\n1- Vermelho (Emergência)\n2- Laranja (Muito urgente)\n3- Amarelo (Urgente)\n4- Verde (Pouco urgente)\n5- Azul(Não urgente)\n\nDigite a prioridade do paciente: ");
    while (priorityOption < 1 || priorityOption > 5)
    {
        cout << "A prioridade deve estar entre 1 e 5." << endl;
        priorityOption = readInt("Prioridade (1 vermelho a 5 azul): ");
    }

    t.registerArrival(name, age, complaint, static_cast<PatientPriority>(priorityOption));
    cout << "\nPaciente cadastrado com sucesso!" << endl;
}
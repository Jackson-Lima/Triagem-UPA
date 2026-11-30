#include <iostream>
#include <string>
#include <limits>
#include "models/Triage.hpp"

using namespace std;

// Lê um inteiro do teclado. Repete enquanto a entrada não for um número.
int readInt(const string &prompt)
{
    int value;
    cout << prompt;
    while (!(cin >> value))
    {
        cout << "Entrada invalida. Digite um numero: ";
        cin.clear();                                          // limpa o estado de erro do cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // descarta o resto da linha
    }
    return value;
}

// Mostra o cabeçalho com o relógio e as opções do menu
void showMenu(const Triage &t)
{
    cout << "\n==== TRIAGEM UPA ====" << endl;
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

int main()
{
    Triage triage;
    int option = -1;

    do
    {
        showMenu(triage);
        option = readInt("Escolha uma opcao: ");

        switch (option)
        {
            case 0:
                cout << "Encerrando a simulacao." << endl;
                break;

            // As demais opções serão preenchidas uma a uma
            default:
                cout << "Opcao invalida." << endl;
                break;
        }
    } while (option != 0);

    return 0;
}
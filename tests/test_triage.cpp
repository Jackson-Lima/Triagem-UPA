// tests/test_triage.cpp
#include <iostream>
#include <string>
#include "../models/Triage.hpp"

using namespace std;

int failures = 0;

void check(bool condition, const string &description)
{
    if (condition)
    {
        cout << "[OK]    " << description << endl;
    }
    else
    {
        cout << "[FALHA] " << description << endl;
        failures++;
    }
}

int main()
{
    cout << "--- Cadastro e relógio ---" << endl;
    {
        Triage t;
        check(t.getClock() == 0, "relógio começa em 0");
        check(t.isWaitingEmpty(), "fila de espera começa vazia");

        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::BLUE);
        t.registerArrival("Carla", 25, "dor", PatientPriority::RED);

        check(!t.isWaitingEmpty(), "fila não está vazia após cadastros");
        check(t.peekNext().getName() == "Carla", "próximo é Carla (RED) mesmo chegando por último");
    }

    cout << "\n--- Chamada e tempo de espera ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);   // senha 1, chegada 0
        t.advanceClock(20);                                               // relógio = 20
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::YELLOW); // senha 2, chegada 20

        // Mesma prioridade: Ana chegou antes, então é chamada primeiro
        Patient first = t.callNext();
        check(first.getName() == "Ana", "chamada 1: Ana (chegou antes, mesma prioridade)");

        Patient second = t.callNext();
        check(second.getName() == "Bruno", "chamada 2: Bruno");
        check(t.isWaitingEmpty(), "fila vazia após chamar os dois");
    }

    cout << "\n--- Reclassificação ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::BLUE);     // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::GREEN);  // senha 2

        check(t.peekNext().getName() == "Bruno", "antes: Bruno (GREEN) é o próximo");

        check(t.reclassify(1, PatientPriority::RED), "reclassify da Ana para RED retorna true");
        check(t.peekNext().getName() == "Ana", "depois: Ana (RED) virou o próximo");

        check(!t.reclassify(99, PatientPriority::RED), "reclassify de id inexistente retorna false");
    }

    cout << "\n--- Desfazer reclassificação ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::BLUE);     // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::GREEN);  // senha 2

        t.reclassify(1, PatientPriority::RED);                            // Ana vira RED
        check(t.peekNext().getName() == "Ana", "Ana é o próximo após reclassificar");

        check(t.undoLast(), "undoLast devolve true quando há operação");
        check(t.peekNext().getName() == "Bruno", "após desfazer, Ana volta para BLUE e Bruno (GREEN) é o próximo");

        // Ainda restam as duas chegadas na pilha: desfaz até esvaziar antes de testar o caso vazio
        t.undoLast();   // desfaz a chegada de Bruno
        t.undoLast();   // desfaz a chegada de Ana
        check(!t.undoLast(), "undoLast sem nada na pilha retorna false");
        check(t.isWaitingEmpty(), "após desfazer as chegadas, a fila de espera fica vazia");
    }

    cout << "\n--- Desfazer chegada ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);   // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::BLUE);   // senha 2

        check(t.undoLast(), "undoLast desfaz a última chegada (Bruno)");
        check(t.peekNext().getName() == "Ana", "após desfazer Bruno, só Ana continua na fila");

        check(t.undoLast(), "undoLast desfaz a chegada de Ana");
        check(t.isWaitingEmpty(), "após desfazer as duas chegadas, a fila está vazia");
    }

    cout << "\n--- Desfazer desistência ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);   // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::BLUE);   // senha 2

        t.registerWithdrawal(1);                                          // Ana desiste
        check(t.peekNext().getName() == "Bruno", "após desistência de Ana, Bruno é o próximo");

        // Pilha agora tem: chegada Ana, chegada Bruno, desistência Ana (topo)
        check(t.undoLast(), "undoLast desfaz a desistência");
        check(t.peekNext().getName() == "Ana", "Ana volta para a fila e vira o próximo (YELLOW)");
        check(t.listWaiting().size() == 2, "fila de espera volta a ter 2 pacientes");
    }

    cout << "\n--- Desistência ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);   // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::BLUE);   // senha 2
        t.registerArrival("Carla", 25, "dor", PatientPriority::GREEN);    // senha 3

        check(t.registerWithdrawal(2), "registerWithdrawal retorna true para id na fila");
        check(!t.registerWithdrawal(2), "desistência repetida retorna false");
        check(!t.registerWithdrawal(99), "desistência de id inexistente retorna false");

        vector<Patient> waiting = t.listWaiting();
        check(waiting.size() == 2, "após desistência, sobram 2 na fila de espera");
        check(waiting[0].getName() == "Ana" && waiting[1].getName() == "Carla",
              "fila restante na ordem: Ana (YELLOW), Carla (GREEN)");
    }

    cout << "\n--- Avanço do relógio e promoção ---" << endl;
    {
        Triage t;
        // Bruno é BLUE, limite 240. Ana é YELLOW, limite 60. Chegam ambos no minuto 0.
        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);   // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::BLUE);   // senha 2

        t.advanceClock(60);   // Ana esperou 60: ainda não passou do limite (60 não é > 60)
        check(t.peekNext().getName() == "Ana", "Ana (YELLOW) ainda é a próxima com 60 min");

        t.advanceClock(1);    // Ana esperou 61: passou do limite, sobe para ORANGE
        check(t.getClock() == 61, "relógio em 61");

        t.advanceClock(0);    // nova verificação: Ana já é ORANGE com limite 10, esperou 61: sobe para RED
        check(t.peekNext().getName() == "Ana", "Ana continua na frente após promoções");

        // Bruno (BLUE, limite 240) ainda não passou do limite
        t.advanceClock(200);  // Bruno esperou 261 > 240: sobe para GREEN
        check(t.peekNext().getName() == "Ana", "Ana (RED) segue na frente de Bruno");
    }

    cout << "\n--- Relatório ---" << endl;
    {
        Triage t;
        t.registerArrival("Ana", 30, "febre", PatientPriority::YELLOW);   // senha 1
        t.registerArrival("Bruno", 40, "tosse", PatientPriority::BLUE);   // senha 2

        t.advanceClock(30);
        t.callNext();   // Ana atendida com 30 min de espera (dentro do limite de 60)

        t.advanceClock(250);
        t.callNext();   // Bruno atendido com 280 min de espera (passou do limite de 240)

        // showReport só imprime: confira visualmente
        // esperado: 2 atendidos, 1 fora do tempo máximo, maior espera 280 min (Bruno, id 2)
        cout << "(conferir visualmente a saída abaixo)" << endl;
        t.showReport();
        check(true, "showReport executa sem erro");
    }

    cout << endl;
    if (failures == 0)
        cout << "Todos os testes passaram." << endl;
    else
        cout << failures << " teste(s) falharam." << endl;

    return failures == 0 ? 0 : 1;
}
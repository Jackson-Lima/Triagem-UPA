#include "../models/Heap.hpp"

Heap::Heap() {}

bool Heap::isEmpty() const
{
    return data.empty();
}

// Tamanho do vetor
int Heap::getSize() const
{
    return (int)data.size(); // Converte o retorno size_t (int sem sinal) em int
}

// Índice do pai
int Heap::parent(int i) const
{
    return (i - 1) / 2;
}

// Índice do filho esquerdo
int Heap::leftChild(int i) const
{
    return 2 * i + 1;
}

// Índice do filho direito
int Heap::rightChild(int i) const
{
    return 2 * i + 2;
}

// Troca os elementos das posições i e j
void Heap::swapAt(int i, int j)
{
    Patient temp = data[i];
    data[i] = data[j];
    data[j] = temp;

    // Atualiza as posições dos dois ids que trocaram de lugar
    position[data[i].getId()] = i;  // O paciente de id "X" agora está na posição i
    position[data[j].getId()] = j;  // O paciente de id "Y" agora está na posição j
}

// Sobe o elemento da posição i enquanto ele precede o pai (O menor para o topo)
void Heap::heapfyUp(int i)
{
    while (i > 0)
    {
        int p = parent(i);

        // Se o elemento não precede o pai, a propriedade já está valendo: break
        if (!data[i].precedes(data[p])){
            break;
        } 
        else {
            swapAt(i, p);
            i = p;  // i passa a ser a posição do paciente que subiu, para o laço continuar comparando ele com o próximo pai
        }
    }
}

// Desce o elemento da posição i enquanto um dos filhos precede ele (O maior pra baixo)
void Heap::heapfyDown(int i)
{
    int n = getSize();

    while (true)    // Continua até break parar o laço
    {
        int left = leftChild(i);
        int right = rightChild(i);
        int mostUrgent = i;  // Índice do mais urgente entre i e seus filhos nesta volta. Começa valendo i e muda só se um filho vencer

        // Filho esquerdo existe e precede o mostUrgent atual?
        if (left < n && data[left].precedes(data[mostUrgent])){
            mostUrgent = left;
        }

        // Filho direito existe e precede o mostUrgent atual (que pode já ser o esquerdo)?
        if (right < n && data[right].precedes(data[mostUrgent])){
            mostUrgent = right;
        }

        // Ninguém precede o elemento: a propriedade do heap já está valendo 
        if (mostUrgent == i){
            break;
        }

        // O filho vencedor (mostUrgent) sobe e o que estava sendo testado (em i) desce na árvore (vetor)
        swapAt(i, mostUrgent);  

        // Passa para "i" a posição do mostUrgent (onde o elemento que desceu foi parar). A próxima volta compara os filhos dele
        i = mostUrgent;
    }
}

// Inserção
void Heap::insert(const Patient &p)
{
    // Garante que position tem espaço para o id do paciente (-1 = ainda fora do heap)
    if (p.getId() >= (int)position.size()){
        position.resize(p.getId() + 1, -1);     // Adiciona +1 espaço e coloca o -1 nele, informando que está fora
    }

    // Coloca o paciente no fim do vetor (última posição da árvore)
    data.push_back(p);

    // Descobre em qual posição ele ficou
    int newPosition = (int)(data.size()) - 1;  // Size() conta elementos e o vetor começa em 0, por isso diminui 1

    // Registra a posição de entrada, antes do heapfyUp (que pode mudar ela depois, no swapAt)
    position[p.getId()] = newPosition;

    // Sobe o paciente enquanto ele preceder o pai
    heapfyUp(newPosition);
}

// Consulta a raiz
const Patient &Heap::peekTop() const
{
    return data[0];  // A raiz (topo) é o mais urgente
}

// Remove e retorna o paciente mais urgente
Patient Heap::removeTop()
{
    Patient top = data[0];        // Guarda a raiz, o paciente que vai sair (topo)

    swapAt(0, getSize() - 1);     // Leva a raiz (que vai sair) para o fim e o último para o topo
    data.pop_back();              // Remove o último (que agora é a raiz antiga)
    position[top.getId()] = -1;   // -1 indica que este id não está mais no heap

    if (!isEmpty()){
        heapfyDown(0);            // Desce o novo topo (que antes era o ultimo) para a posição correta
    }

    return top;                   // Retorna o paciente removido
}

// Altera a prioridade de um paciente pelo id e reorganiza o heap
bool Heap::reclassify(int id, PatientPriority newPriority, int priorityStart)
{
    // Checa se o id existe na árvore e se o paciente está no heap (-1 = fora)
    if (id < 0 || id >= (int)position.size() || position[id] == -1){
        return false;
    }

    int index = position[id];           // Onde o paciente está agora
    data[index].setPriority(newPriority, priorityStart);   // priorityStart = horario que entrou na prioridade

    heapfyUp(index);                    // Se ficou mais urgente, sobe
    heapfyDown(position[id]);           // Se ficou menos urgente, desce (usa a posição atual pois heapfyUp pode ter mudado ela)

    return true;
}

// Remove o paciente com o id dado, de qualquer posição do heap
bool Heap::removeById(int id, Patient &removed)
{
    // Checa id negativo, id fora do vetor e id já removido (-1)
    if (id < 0 || id >= (int)(position.size()) || position[id] == -1){
        return false;
    }

    int index = position[id];          // Onde o paciente está agora
    removed = data[index];             // Copia o paciente antes de ele ser movido/removido

    swapAt(index, getSize() - 1);      // Leva o paciente para o fim
    data.pop_back();                   // Remove o paciente do vetor
    position[id] = -1;                 // Paciente saiu do heap

    // Reorganiza o paciente que era o último e ficou no lugar do removido
    // Se o paciente removido era o último, não há ninguém para reorganizar
    if (index < getSize()){
        heapfyUp(index);      // Se o paciente que veio do fim é mais urgente que o pai, sobe
        heapfyDown(index);    // Verifica quem ficou em index (o próprio paciente, se não subiu, ou o pai antigo, se subiu) 
    }

    return true;
}

// Retorna a fila de espera na ordem de atendimento e sem alterar o heap original
vector<Patient> Heap::listOrdered() const
{
    Heap copy = *this;   // Cópia completa (data e position), para poder remover sem afetar o original
    
    vector<Patient> ordered;

    while (!copy.isEmpty()){
        ordered.push_back(copy.removeTop());  // O removeTop retorna sempre o mais urgente restante (topo)
    }
    
    return ordered;
}

// Consulta um paciente pelo id sem removê-lo
bool Heap::findById(int id, Patient &found) const
{
    if (id < 0 || id >= (int)(position.size()) || position[id] == -1){
        return false;
    }

    found = data[position[id]];   // Copia o paciente que está nessa posição
    return true;
}
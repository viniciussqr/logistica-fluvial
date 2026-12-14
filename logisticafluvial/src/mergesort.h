#ifndef MergeSort_h
#define MergeSort_h

#include <vector>

template <typename T, typename Comparador>
void Intercalar(
    std::vector<T>& elementos,
    int inicio,
    int meio,
    int fim,
    Comparador comparar
);

template <typename T, typename Comparador>
void MergeSort(
    std::vector<T>& elementos,
    Comparador comparar
);

template <typename T, typename Comparador>
void Intercalar(
    std::vector<T>& elementos,
    int inicio,
    int meio,
    int fim,
    Comparador comparar
){
    int i = inicio;
    int j = meio + 1;

    std::vector<T> auxiliar;

    // Compara os elementos das duas metades
    while (i <= meio && j <= fim) {

        if (comparar(elementos[j], elementos[i])) {
            auxiliar.push_back(elementos[j]);
            j++;
        }
        else {
            auxiliar.push_back(elementos[i]);
            i++;
        }
    }

    // Copia os elementos restantes da metade esquerda
    while (i <= meio) {
        auxiliar.push_back(elementos[i]);
        i++;
    }
    // Copia os elementos restantes da metade direita
    while (j <= fim) {
        auxiliar.push_back(elementos[j]);
        j++;
    }
    // Devolve os elementos ordenados ao vetor original
    for (size_t k = 0; k < auxiliar.size(); k++) {
        elementos[inicio + k] = auxiliar[k];
    }
}

template <typename T, typename Comparador>
void MergeSortRec(
    std::vector<T>& elementos,
    int inicio,
    int fim,
    Comparador comparar
) {
    // Condição de parada
    if (inicio >= fim) {
        return;
    }

    // Encontra o meio do trecho
    int meio = inicio + (fim - inicio) / 2;

    // Ordena a metade esquerda
    MergeSortRec(elementos, inicio, meio, comparar);

    // Ordena a metade direita
    MergeSortRec(elementos, meio + 1, fim, comparar);

    // Junta as duas metades ordenadas
    Intercalar(elementos, inicio, meio, fim, comparar);
}

template <typename T, typename Comparador>
void MergeSort(
    std::vector<T>& elementos,
    Comparador comparar
) {
    if (elementos.size() <= 1) {
        return;
    }

    MergeSortRec(
        elementos,
        0,
        elementos.size() - 1,
        comparar
    );
}

#endif
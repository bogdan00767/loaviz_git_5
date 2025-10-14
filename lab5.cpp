#include <iostream>
#include <ctime>
#include <cstdlib>
#include <locale>

void clearScreen();

int main() {
    setlocale(LC_ALL, "Rus");
    clearScreen();
    srand(time(NULL));
    int** G;
    int N, size = 0;
    int* loop, *deg;
    std::cout << "Введите количество вершин графа: ";
    std::cin >> N;

    G = (int**)malloc(sizeof(int*) * N);
    loop = (int*)malloc(N * sizeof(int));
    deg = (int*)malloc(N * sizeof(int));
    
    for (int i = 0; i < N; i++) {
        G[i] = (int*)malloc(N * sizeof(int));
        loop[i] = deg[i] = 0;
    }

    for (int i = 0; i < N; i++) {
        for (int j = i; j < N; j++) {
            G[i][j] = G[j][i] = rand() % 2;
            size += G[i][j];
        }
    }

    std::cout << "Размер: " << size << "\n";

    std::cout << "Матрица смежности:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cout << G[i][j] << " ";
        }
        std::cout << "\n";
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                loop[i] = G[i][j];
            }
            else {
                deg[i] += G[i][j];
            }
        }
        deg[i] += loop[i] * 2;
    }

    for (int i = 0; i < N; i++){
        if ((loop[i] == 0 && deg[i] == 0) || (loop[i] == 1 && deg[i] == 2)) {
            std::cout << "Изолированная вершина: " << i << "\n";
        }
        if ((deg[i] - 2 * loop[i]) == (N - 1)) {
            std::cout << "Доминирующая вершина: " << i << "\n";
        }
        if (deg[i] == 1) {
            std::cout << "Концевая вершина: " << i << "\n";
        }
    }

    free(loop);
    free(deg);
    for (int i = 0; i < N; i++) {
        free(G[i]);
    }
    free(G);

    return 0;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
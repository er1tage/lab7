#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int N = 0;              /* количество вершин */
int** G = NULL;         /* матрица смежности N x N */
int* NUM = NULL;        /* посещена ли вершина (для матрицы) */

int** adj = NULL;       /* списки смежности */
int* deg = NULL;        /* количество соседей */
int* visited = NULL;    /* посещена ли вершина (для списков) */

int** createMatrix(int n, int m) {
    int** mat = (int**)malloc(n * sizeof(int*));
    if (mat == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        mat[i] = (int*)calloc(m, sizeof(int));
        if (mat[i] == NULL) {
            printf("Ошибка выделения памяти!\n");
            exit(1);
        }
    }
    return mat;
}
void freeMatrix(int** mat, int n) {
    if (mat == NULL) return;
    for (int i = 0; i < n; i++) free(mat[i]);
    free(mat);
}
int inputGraphParams(int* n, float* p) {
    printf("Введите количество вершин: ");
    scanf("%d", n);
    if (*n <= 0) {
        printf("Ошибка: количество вершин должно быть больше 0.\n");
        return 0;
    }
    printf("Введите вероятность появления ребра (0.0 - 1.0): ");
    scanf("%f", p);
    if (*p < 0.0 || *p > 1.0) {
        printf("Ошибка: вероятность должна быть от 0.0 до 1.0.\n");
        return 0;
    }
    return 1;
}
void generateAdjMatrix(int n, float p, int** adjMat) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int val = ((float)rand() / RAND_MAX < p) ? 1 : 0;
            adjMat[i][j] = val;
            adjMat[j][i] = val;
        }
    }
}
void printMatrix(int** mat, int n, int m, const char* title) {
    printf("\n%s:\n   ", title);
    for (int j = 0; j < m; j++) printf("%d ", j + 1);
    printf("\n\n");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i + 1);
        for (int j = 0; j < m; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}
void DFS_matrix(int v) {
    NUM[v] = 1;
    printf("%d ", v + 1);

    for (int i = 0; i < N; i++) {
        if (G[v][i] == 1 && NUM[i] == 0)
            DFS_matrix(i);
    }
}
void buildAdjList(void) {
    int i, j;

    if (adj != NULL) {
        for (i = 0; i < N; i++) free(adj[i]);
        free(adj);
        adj = NULL;
    }
    free(deg); deg = NULL;

    deg = (int*)calloc(N, sizeof(int));
    if (deg == NULL) { printf("Ошибка памяти!\n"); exit(1); }

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (G[i][j] == 1) deg[i]++;

    adj = (int**)malloc(N * sizeof(int*));
    if (adj == NULL) { printf("Ошибка памяти!\n"); exit(1); }

    for (i = 0; i < N; i++) {
        if (deg[i] > 0) {
            adj[i] = (int*)malloc(deg[i] * sizeof(int));
            if (adj[i] == NULL) { printf("Ошибка памяти!\n"); exit(1); }
        }
        else {
            adj[i] = NULL;
        }
    }
    int* k = (int*)calloc(N, sizeof(int));
    if (k == NULL) { printf("Ошибка памяти!\n"); exit(1); }
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (G[i][j] == 1)
                adj[i][k[i]++] = j;
    free(k);
}
void printAdjList(const char* title) {
    printf("\n%s:\n", title);
    for (int i = 0; i < N; i++) {
        printf("%d: ", i + 1);
        for (int j = 0; j < deg[i]; j++)
            printf("%d ", adj[i][j] + 1);
        printf("\n");
    }
}
void DFS_list(int v) {
    visited[v] = 1;
    printf("%d ", v + 1);

    for (int i = 0; i < deg[v]; i++) {
        int to = adj[v][i];
        if (visited[to] == 0)
            DFS_list(to);
    }
}
void freeAll(void) {
    int i;
    if (G != NULL) {
        for (i = 0; i < N; i++) free(G[i]);
        free(G); G = NULL;
    }
    if (adj != NULL) {
        for (i = 0; i < N; i++) free(adj[i]);
        free(adj); adj = NULL;
    }
    free(NUM);     NUM = NULL;
    free(deg);     deg = NULL;
    free(visited); visited = NULL;
    N = 0;
}
void taskMatrix(void) {
    float p;

    printf("\n--- Матрица смежности ---\n");

    freeAll();

    if (!inputGraphParams(&N, &p)) return;

    G = createMatrix(N, N);
    generateAdjMatrix(N, p, G);

    NUM = (int*)calloc(N, sizeof(int));
    if (NUM == NULL) { printf("Ошибка памяти!\n"); return; }

    printMatrix(G, N, N, "Матрица смежности");

    for (int i = 0; i < N; i++) NUM[i] = 0;
    printf("\nDFS по матрице, порядок обхода: ");
    for (int v = 0; v < N; v++)
        if (NUM[v] == 0)
            DFS_matrix(v);
    printf("\n");
}
void taskAdjList(void) {
    printf("\n--- Списки смежности ---\n");

    if (G == NULL) {
        printf("Сначала выполните пункт 1 (матрица смежности не создана)!\n");
        return;
    }

    buildAdjList();

    printAdjList("Списки смежности");

    visited = (int*)calloc(N, sizeof(int));
    if (visited == NULL) { printf("Ошибка памяти!\n"); return; }

    printf("\nDFS по спискам, порядок обхода: ");
    for (int v = 0; v < N; v++)
        if (visited[v] == 0)
            DFS_list(v);
    printf("\n");
}
int main() {
    int choice;

    srand(time(NULL));

    while (1) {
        printf("\n===== МЕНЮ =====\n");
        printf("1 - Матрица смежности (создание, вывод, DFS)\n");
        printf("2 - Списки смежности (создание, вывод, DFS)\n");
        printf("3 - Выход\n");
        printf("Выберите пункт: ");
        scanf("%d", &choice);

        if (choice == 1) {
            taskMatrix();
        }
        else if (choice == 2) {
            taskAdjList();
        }
        else if (choice == 3) {
            printf("Выход из программы.\n");
            break;
        }
        else {
            printf("Неверный пункт меню!\n");
        }
    }
    freeAll();
    return 0;
}
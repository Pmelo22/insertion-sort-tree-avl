/* Insertion Sort x Tree Sort (AVL) - time comparison */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_COUNT 10
#define DATA_PATH_PATTERN "dados/dados_%d.txt"
#define RESULTS_PATH "resultados.txt"

/* ---------- Insertion Sort ---------- */
void insertionSort(int *v, int n)
{
    for (int i = 1; i < n; i++) {
        int key = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > key) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

/* ---------- AVL tree ---------- */
typedef struct Node {
    int key;
    int count; /* repeated keys */
    int height;
    struct Node *left;
    struct Node *right;
} Node;

static int height(const Node *node)
{
    return node ? node->height : 0;
}

static int maxInt(int a, int b)
{
    return a > b ? a : b;
}

static void updateHeight(Node *node)
{
    node->height = 1 + maxInt(height(node->left), height(node->right));
}

static int balanceFactor(const Node *node)
{
    return node ? height(node->left) - height(node->right) : 0;
}

static Node *newNode(int key)
{
    Node *node = malloc(sizeof(Node));
    if (!node) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    node->key = key;
    node->count = 1;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static Node *rotateRight(Node *y)
{
    Node *x = y->left;
    Node *b = x->right;
    x->right = y;
    y->left = b;
    updateHeight(y);
    updateHeight(x);
    return x;
}

static Node *rotateLeft(Node *x)
{
    Node *y = x->right;
    Node *b = y->left;
    y->left = x;
    x->right = b;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node *avlInsert(Node *node, int key)
{
    if (node == NULL)
        return newNode(key);

    if (key < node->key)
        node->left = avlInsert(node->left, key);
    else if (key > node->key)
        node->right = avlInsert(node->right, key);
    else {
        node->count++;
        return node;
    }

    updateHeight(node);
    int balance = balanceFactor(node);

    /* LL */
    if (balance > 1 && balanceFactor(node->left) >= 0)
        return rotateRight(node);

    /* LR */
    if (balance > 1 && balanceFactor(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    /* RR */
    if (balance < -1 && balanceFactor(node->right) <= 0)
        return rotateLeft(node);

    /* RL */
    if (balance < -1 && balanceFactor(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

static void inOrder(const Node *node, int *v, int *pos)
{
    if (node == NULL)
        return;
    inOrder(node->left, v, pos);
    for (int c = 0; c < node->count; c++)
        v[(*pos)++] = node->key;
    inOrder(node->right, v, pos);
}

static void freeTree(Node *node)
{
    if (node == NULL)
        return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

/* ---------- Tree Sort ---------- */
void treeSort(int *v, int n)
{
    Node *root = NULL;
    for (int i = 0; i < n; i++)
        root = avlInsert(root, v[i]);

    int pos = 0;
    inOrder(root, v, &pos);
    freeTree(root);
}

/* ---------- file reading and timing ---------- */

/* skips the first number if it is the count n */
static int *readDataFile(const char *path, int *n)
{
    FILE *file = fopen(path, "r");
    if (!file)
        return NULL;

    int capacity = 1024;
    int size = 0;
    int *v = malloc(capacity * sizeof(int));
    int value;

    while (fscanf(file, "%d", &value) == 1) {
        if (size == capacity) {
            capacity *= 2;
            v = realloc(v, capacity * sizeof(int));
        }
        v[size++] = value;
    }
    fclose(file);

    if (size > 1 && v[0] == size - 1) {
        memmove(v, v + 1, (size - 1) * sizeof(int));
        size--;
    }

    *n = size;
    return v;
}

static int isSorted(const int *v, int n)
{
    for (int i = 1; i < n; i++)
        if (v[i - 1] > v[i])
            return 0;
    return 1;
}

typedef void (*SortFunction)(int *, int);

/* sorts a copy so both methods get the same input */
static double measure(SortFunction sort, const int *data, int n, int *ok)
{
    int *v = malloc(n * sizeof(int));
    memcpy(v, data, n * sizeof(int));

    clock_t start = clock();
    sort(v, n);
    clock_t end = clock();

    *ok = isSorted(v, n);
    free(v);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

static int runFile(int index, FILE *results)
{
    char path[256];
    int n;
    snprintf(path, sizeof(path), DATA_PATH_PATTERN, index);

    int *data = readDataFile(path, &n);
    if (!data) {
        printf("Nao foi possivel abrir %s\n", path);
        return 0;
    }

    printf("\nArquivo %2d: %s (n = %d)\n", index, path, n);

    int okTree, okInsertion;
    double treeTime = measure(treeSort, data, n, &okTree);
    printf("  Tree Sort (AVL) : %10.4f s  %s\n", treeTime, okTree ? "[ordenado]" : "[ERRO]");
    fflush(stdout);

    double insertionTime = measure(insertionSort, data, n, &okInsertion);
    printf("  Insertion Sort  : %10.4f s  %s\n", insertionTime, okInsertion ? "[ordenado]" : "[ERRO]");

    if (results) {
        fprintf(results, "%d %.6f %.6f\n", n, insertionTime, treeTime);
        fflush(results);
    }
    free(data);
    return 1;
}

static void runAll(void)
{
    FILE *results = fopen(RESULTS_PATH, "w");
    if (!results) {
        printf("Nao foi possivel criar %s\n", RESULTS_PATH);
        return;
    }
    fprintf(results, "n insertion_sort_s tree_sort_avl_s\n");

    clock_t start = clock();
    for (int i = 1; i <= FILE_COUNT; i++)
        runFile(i, results);
    fclose(results);

    printf("\nTempo total: %.1f s\n", (double)(clock() - start) / CLOCKS_PER_SEC);
    printf("Resultados salvos em %s\n", RESULTS_PATH);
}

int main(int argc, char *argv[])
{
    if (argc > 1 && strcmp(argv[1], "--all") == 0) {
        runAll();
        return 0;
    }

    int option;
    do {
        printf("\n===== Insertion Sort x Tree Sort (AVL) =====\n");
        printf("1 - Rodar os %d arquivos e salvar em %s\n", FILE_COUNT, RESULTS_PATH);
        printf("2 - Rodar um arquivo so (demonstracao)\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        if (scanf("%d", &option) != 1)
            break;

        if (option == 1) {
            runAll();
        } else if (option == 2) {
            int index;
            printf("Numero do arquivo (1 a %d): ", FILE_COUNT);
            if (scanf("%d", &index) == 1 && index >= 1 && index <= FILE_COUNT)
                runFile(index, NULL);
            else
                printf("Arquivo invalido.\n");
        }
    } while (option != 0);

    return 0;
}

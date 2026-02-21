#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 10000

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void writeArrayToFile(const char *filename, int arr[], int n)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Erro ao abrir o arquivo %s para escrita.\n", filename);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(file, "%d\n", arr[i]);
    }

    fclose(file);
}

void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
    writeArrayToFile("bubble_sorted.txt", arr, n);
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void quickSortWrapper(int arr[], int n)
{
    quickSort(arr, 0, n - 1);
    writeArrayToFile("quick_sorted.txt", arr, n);
}

void selectionSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min_idx = i;

        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[min_idx])
            {
                min_idx = j;
            }
        }

        swap(&arr[min_idx], &arr[i]);
    }

    writeArrayToFile("selection_sorted.txt", arr, n);
}

void insertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

double measureSortTime(void (*sortFunc)(int[], int), int arr[], int n)
{
    int *arrCopy = (int *)malloc(n * sizeof(int));
    if (!arrCopy) return 0;

    for (int i = 0; i < n; i++)
        arrCopy[i] = arr[i];

    clock_t start = clock();
    sortFunc(arrCopy, n);
    clock_t end = clock();

    double timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    free(arrCopy);
    return timeTaken;
}

int isSorted(int arr[], int n)
{
    int ascending = 1, descending = 1;

    for (int i = 1; i < n; i++)
    {
        if (arr[i] < arr[i - 1])
            ascending = 0;
        if (arr[i] > arr[i - 1])
            descending = 0;
    }

    if (ascending) return 1;
    if (descending) return -1;
    return 0;
}

/*
    NOVO: leitura digitada pelo usuario
    - Voce escolhe quantos numeros vai inserir (ate SIZE)
    - Pode colar varios numeros de uma vez (separados por espaco e/ou quebra de linha)
*/
int readNumbersFromUser(int arr[], int maxSize)
{
    int n;

    printf("Quantos numeros voce quer inserir? (1 a %d): ", maxSize);
    if (scanf("%d", &n) != 1)
    {
        printf("Entrada invalida.\n");
        return 0;
    }

    if (n < 1 || n > maxSize)
    {
        printf("Quantidade fora do limite.\n");
        return 0;
    }

    printf("Agora digite os %d numeros (pode separar por espaco ou Enter):\n", n);

    for (int i = 0; i < n; i++)
    {
        if (scanf("%d", &arr[i]) != 1)
        {
            printf("Entrada invalida no numero %d.\n", i + 1);
            return 0;
        }
    }

    return n;
}

int main()
{
    int arr[SIZE];

    // Em vez de ler arquivo, agora o usuario digita
    int n = readNumbersFromUser(arr, SIZE);
    if (n == 0)
    {
        printf("Nenhum numero foi lido.\n");
        return 1;
    }

    int order = isSorted(arr, n);

    if (order == 1)
        printf("Os numeros estao em ordem crescente.\n");
    else if (order == -1)
        printf("Os numeros estao em ordem decrescente.\n");
    else
        printf("Os numeros nao estao ordenados.\n");

    double timeBubble = measureSortTime(bubbleSort, arr, n);
    double timeInsertion = measureSortTime(insertionSort, arr, n);
    double timeSelection = measureSortTime(selectionSort, arr, n);

    printf("Bubble Sort: %.6f segundos\n", timeBubble);
    printf("Insertion Sort: %.6f segundos\n", timeInsertion);
    printf("Selection Sort: %.6f segundos\n", timeSelection);

    if (timeBubble < timeInsertion && timeBubble < timeSelection)
        printf("O melhor algoritmo foi Bubble Sort.\n");
    else if (timeInsertion < timeBubble && timeInsertion < timeSelection)
        printf("O melhor algoritmo foi Insertion Sort.\n");
    else
        printf("O melhor algoritmo foi Selection Sort.\n");

    return 0;
}

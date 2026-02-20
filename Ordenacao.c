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

int readNumbersFromFile(const char *filename, int arr[], int maxSize)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Erro ao abrir o arquivo %s.\n", filename);
        return 0;
    }

    int count = 0;
    while (count < maxSize && fscanf(file, "%d", &arr[count]) == 1)
        count++;

    fclose(file);
    return count;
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

int main()
{
    int arr[SIZE];
    char filename[256];

    printf("Digite o caminho completo do arquivo .txt: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';

    int n = readNumbersFromFile(filename, arr, SIZE);
    if (n == 0)
    {
        printf("Nenhum número foi lido do arquivo.\n");
        return 1;
    }

    int order = isSorted(arr, n);

    if (order == 1)
        printf("O arquivo está em ordem crescente.\n");
    else if (order == -1)
        printf("O arquivo está em ordem decrescente.\n");
    else
        printf("O arquivo não está ordenado.\n");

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
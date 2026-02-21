# 📊 Comparação de Algoritmos de Ordenação em C

Este projeto implementa e compara diferentes algoritmos clássicos de ordenação em linguagem C, medindo o tempo de execução de cada um.

Agora, os números são inseridos diretamente pelo usuário via teclado, sem necessidade de upload de arquivo `.txt`.

---

## 🚀 Algoritmos Implementados

* 🔁 Bubble Sort
* 📌 Insertion Sort
* 🎯 Selection Sort
* ⚡ Quick Sort

---

## 🧠 Como Funciona

1. O programa pergunta quantos números o usuário deseja inserir.
2. O usuário digita os números (separados por espaço ou Enter).
3. O sistema:

   * Verifica se os números já estão ordenados.
   * Executa cada algoritmo de ordenação.
   * Mede o tempo de execução de cada um.
   * Indica qual foi o algoritmo mais rápido.
4. Os vetores ordenados são salvos automaticamente em arquivos `.txt`.

---

## 📥 Entrada de Dados

O usuário deve informar:

* Quantidade de números (até 10000)
* Os números inteiros a serem ordenados

Exemplo:

```
Quantos numeros voce quer inserir? (1 a 10000): 5
Agora digite os 5 numeros:
10 4 7 2 9
```

---

## 📤 Arquivos Gerados

Após a execução, os seguintes arquivos são criados automaticamente:

* `bubble_sorted.txt`
* `quick_sorted.txt`
* `selection_sorted.txt`

Cada arquivo contém os números ordenados pelo respectivo algoritmo.

---

## ⏱ Medição de Tempo

O tempo é calculado utilizando a função `clock()` da biblioteca `<time.h>`, retornando o tempo em segundos.

Exemplo de saída:

```
Bubble Sort: 0.012345 segundos
Insertion Sort: 0.003210 segundos
Selection Sort: 0.005678 segundos
O melhor algoritmo foi Insertion Sort.
```

---

## 🛠 Como Compilar

No terminal (Linux, Mac ou WSL):

```
gcc main.c -o ordenacao
./ordenacao
```

No Windows (MinGW):

```
gcc main.c -o ordenacao.exe
ordenacao.exe
```

---

## 📚 Conceitos Demonstrados

* Manipulação de arrays
* Ponteiros e função `swap`
* Recursividade (Quick Sort)
* Medição de desempenho
* Escrita em arquivos
* Validação de entrada do usuário

---

## 🎯 Objetivo do Projeto

O objetivo é comparar o desempenho de algoritmos clássicos de ordenação e analisar qual se comporta melhor dependendo da quantidade e organização inicial dos dados.

# 🌳 Trabalho 6 — Árvore AVL

## 📌 Descrição

Este trabalho consiste na implementação de uma estrutura de dados baseada em **árvore AVL**, utilizando a linguagem C.

A árvore armazena informações de alunos contendo:

* Matrícula
* Nome (chave de ordenação)
* Endereço
* CPF

⚠️ **Importante:**
A árvore **não realiza rotações AVL**. O objetivo é apenas manter o **fator de balanceamento (FB)** atualizado após as inserções.

---

## 🧠 Disciplina

**Complexidade e Algoritmos**

---

## 🏗️ Estrutura da Árvore

```c
typedef struct ARV {
    int mat;
    char nome[STRMAX + 1];
    char endereco[STRMAX * 10];
    char cpf[20];
    int bal;
    struct ARV *e;
    struct ARV *d;
} AVL;
```

* A **chave da árvore é o campo `nome`**
* A árvore é organizada alfabeticamente

---

## ⚙️ Funcionalidades Implementadas

### 🌱 Inserção

* Inserção de nós respeitando a ordenação por nome

### 🔍 Busca

* Busca por **nome** (utiliza a estrutura da árvore)
* Busca por **matrícula** (varredura completa)

### 🔄 Percursos

* Em ordem (**in-order**) → retorna os dados ordenados
* Pré-ordem (**pre-order**)
* Pós-ordem (**post-order**)

### ⚖️ Fator de Balanceamento

* Cálculo baseado em:

  ```
  FB = altura(esquerda) - altura(direita)
  ```

* Atualizado após todas as inserções

### 🧹 Remoção

* Liberação completa da memória da árvore

---

## 📂 Leitura de Arquivo

Os dados são carregados a partir de um arquivo `.txt` com o seguinte formato:

```
matricula
nome
endereço
cpf
```

### 📌 Exemplo:

```
2345
Beltrano da silava
Rua X, 123
123.456.789-00
```

---

## ▶️ Execução

### Compilar:

```bash
gcc trab6.c -o trab6
```

### Executar:

```bash
./trab6 dados.txt
```

---

## 📊 Complexidade

Como não há implementação de rotações AVL, a árvore pode se tornar desbalanceada.

| Operação              | Complexidade |
|----------------------|-------------|
| Inserção             | O(n)        |
| Busca por nome       | O(n)        |
| Busca por matrícula  | O(n)        |
| Atualização do FB    | O(n²)       |

Caso a árvore estivesse balanceada (AVL completa), essas operações seriam O(log n).

---

## 🚧 Limitações

* Não possui rotações AVL (LL, RR, LR, RL)
* O cálculo do fator de balanceamento é feito de forma recursiva (menos eficiente)

---

## 💡 Observações

* O foco do trabalho é compreender:

  * Estruturas de árvores
  * Percursos
  * Cálculo de altura e balanceamento
  * Complexidade de algoritmos

---

# 🚀 SIMI - Sistema Inteligente de Monitoramento Industrial

Projeto desenvolvido para a disciplina de **Estruturas de Dados**, com o objetivo de comparar diferentes estruturas de dados em um ambiente simulado de monitoramento industrial utilizando um dataset sintético de **100.000 sensores**.

---

## 📌 Objetivo

Desenvolver um sistema capaz de armazenar, organizar e consultar informações provenientes de sensores industriais, comparando o desempenho de diferentes estruturas de dados por meio de benchmarks.

---

## 🏗️ Estruturas Implementadas

### Estruturas Clássicas

* 📄 Lista Encadeada
* 🌳 Árvore AVL
* #️⃣ Hash Table

### Estruturas Adicionais

* 🔤 Trie
* 🪺 Cuckoo Hash

---

## ⚙️ Funcionalidades

* ✅ Geração de dataset sintético
* ✅ Inserção de sensores
* ✅ Busca por ID
* ✅ Busca por nome (Trie)
* ✅ Remoção de sensores
* ✅ Estatísticas do dataset
* ✅ Classificação automática dos sensores
* ✅ Benchmark comparativo entre estruturas

---

## 📊 Benchmarks

Foram realizados testes de desempenho considerando:

* Tempo de Inserção
* Tempo de Busca
* Tempo de Remoção

Além disso, foi realizado um benchmark específico para avaliar o desempenho da **Trie** em buscas por nome.

---

## 💻 Tecnologias Utilizadas

* Linguagem C
* Dev-C++
* GCC (MinGW)

---

## 📂 Organização do Projeto

```text
Codigo/
├── main.c
├── menu.c
├── sensor.c
├── dataset.c
├── lista.c
├── avl.c
├── hash.c
├── trie.c
├── cuckoo.c
└── benchmark.c

Relatorio/
└── Relatorio_Final.pdf

Executavel/
└── ProjetoEstrutura2.exe
```

---

## 👨‍💻 Autor

**Matheus Cocato**

Disciplina: Estruturas de Dados

---

## 📚 Observação

Este projeto possui finalidade exclusivamente acadêmica, sendo desenvolvido para aplicação prática dos conceitos estudados na disciplina de Estruturas de Dados, incluindo implementação, comparação de desempenho e análise de diferentes estruturas de armazenamento e recuperação de dados.

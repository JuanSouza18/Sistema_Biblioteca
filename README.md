# 📚 Sistema de Gerenciamento de Biblioteca

Projeto final da disciplina **Algoritmos e Linguagem de Programação**  
Curso: **Engenharia de Software – 2025**

---

## 🧠 Descrição

Este projeto implementa um **sistema de gerenciamento de biblioteca em C**, com foco na aplicação prática dos conceitos básicos de programação:

- variáveis  
- estruturas condicionais (`if`, `else`)  
- laços de repetição (`for`, `while`)  
- vetores  
- funções  
- `structs`

O sistema permite **cadastrar, consultar, emprestar, devolver e remover livros**.  
Todos os dados são manipulados diretamente na memória, simulando uma pequena biblioteca funcional.

---

## ⚙️ Funcionalidades

1. **Cadastrar livro**  
   - Adiciona um novo livro à biblioteca (até 100 livros).  
   - Impede IDs duplicadas.  
   - Define quantidade de exemplares (máximo 10).

2. **Listar livros**  
   - Mostra todos os livros cadastrados com título, autor, ano e exemplares disponíveis.

3. **Buscar livro por ID**  
   - Exibe as informações de um livro específico a partir do código.

4. **Emprestar livro**  
   - Registra o nome e CPF da pessoa que fez o empréstimo.  
   - Diminui a quantidade disponível.  
   - Impede que a mesma pessoa pegue o mesmo livro duas vezes.

5. **Devolver livro**  
   - Aumenta a quantidade disponível.  
   - Remove a pessoa do vetor de empréstimos.

6. **Remover livro**  
   - Exclui um livro do sistema.

7. **Encerrar programa**  
   - Fecha o sistema de forma segura.

---





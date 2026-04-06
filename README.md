# Projeto BigInt 🧮

Este repositório contém a implementação da classe `BigInt`, um projeto desenvolvido como avaliação prática para a disciplina de **Programação Avançada**.

A classe oferece um tipo de dado personalizado em C++ capaz de trabalhar com armazenamento, cálculos e gerenciamento dinâmico de números inteiros de tamanho arbitrário (Infinitos/Sem Limite de precisão nativa), driblando o estouro de memória (overflow) das representações numéricas comuns.

## 🛠 Tecnologias e Métodos Utilizados

- **Linguagem:** C++.
- **Estruturação de Dados:** Utilizamos manipulação explicita de arrays dinâmicos de bytes (`int8_t*`) para escalonar os dígitos de trás para frente.
- **Gerenciamento de Memória:** O escopo de construção foi completamente idealizado de forma estrita para combater *Memory Leaks* a partir de alocação/desalocação dinâmica (`new` e `delete[]`), dispensando totalmente contêineres e o uso da biblioteca Padrão de Templates (STL).
- **Semântica de Movimento (*Move Semantics*):** Otimiza as operações matemáticas complexas sem onerar realocação indevida e recópias massivas utilizando *Construtores por Movimento* (R-values).
- **Sobrecarga de Operadores (Operator Overloading):** A classe redefine rigorosamente operadores (`+`, `-`, `*`, `/`, `%`, `!!`, `<<`, `<`, `==`) usando orientação a objetos para se comportarem fluentemente de modo análogo a primitivas literais numéricas.

Foi inclusa uma via interativa (`main.cpp`) em formato **REPL** que age como uma Calculadora de Inteiros Sem Limites para testes e validações.

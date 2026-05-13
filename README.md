# Sistema de Controle de Funcionários 🏢

Este projeto é um sistema de gestão de RH desenvolvido em **Linguagem C** para a disciplina de **Laboratório de Programação**. O objetivo é gerenciar registros de colaboradores com persistência de dados em arquivos binários.

## 🚀 Funcionalidades

O sistema oferece um conjunto completo de operações CRUD (Create, Read, Update, Delete) com os seguintes diferenciais:

- **Cadastro de Funcionários**: Registro detalhado com Nome, CPF, Cargo, Departamento e Salário.
- **Validação de Formato**: Verificação automática de máscara para CPF (`XXX.XXX.XXX-XX`).
- **Listagem e Busca**: 
  - Exibição de todos os funcionários ativos.
  - Busca por ID.
  - Busca por nome (com suporte a *case-insensitive* e busca parcial).
- **Alteração Flexível**: Permite atualizar campos específicos mantendo os dados originais caso o usuário deixe em branco.
- **Exclusão Lógica**: Implementação de "soft delete" através de uma flag `ativo`, preservando a integridade do histórico no arquivo.
- **Relatório por Departamento**: Agrupamento dinâmico que gera estatísticas por setor:
  - Quantidade de colaboradores.
  - Folha de pagamento total.
  - Média salarial, maior e menor salário do departamento.

## 🛠️ Conceitos Técnicos Aplicados

O desenvolvimento deste software aplicou os seguintes conceitos de ciência da computação:

- **Estruturas de Dados**: Uso de `structs` e vetores para organização de entidades complexas.
- **Persistência em Arquivo**: Manipulação de arquivos binários (`.dat`) para garantir que os dados não sejam perdidos ao fechar o programa.
- **Modularização**: Funções independentes para cada responsabilidade do sistema.
- **Lógica de Strings**: Uso de bibliotecas como `string.h` para manipulação e comparação de textos.
- **UX no Terminal**: Interface amigável utilizando caracteres da tabela ASCII para melhor visualização.

## 💻 Como Executar

### Pré-requisitos
Certifique-se de ter um compilador C instalado (como **GCC**, **Clang** ou o ambiente do **Code::Blocks**).

### Passos
1. Clone o repositório ou baixe o arquivo `main.c`.
2. Abra o terminal na pasta do projeto.
3. Compile o código:
   ```bash
   gcc main.c -o sistema_rh

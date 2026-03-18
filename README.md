# Solver de Equação do 2º Grau

Programa em C para visualizar gráficos de parábolas (funções do 2º grau) usando raylib. (meu primeiro projeto em C - iniciante)
-> Basicamente um solucionador de equações de segundo grau em C utilizando raylib como ambiente grafico para as parabolas.

## Requisitos

- CMake 3.11+
- Compilador C (GCC, Clang ou MSVC)
- Git

## Como Compilar e Executar

O projeto usa CMake com FetchContent, que baixa o raylib automaticamente:

```bashhttps://account.hackthebox.com/dashboard
# Clone o repositório
git clone https://github.com/Rrenew/Solver-de-Equacao-do-2-Grau.git
cd Solver-de-Equacao-do-2-Grau

# Compile
make build

# Execute
make run
```

Ou em um único comando:
```bash
make run
```

## Limpeza

```bash
make clean
```

## Estrutura do Projeto

- `main.c` - Programa principal com interface gráfica
- `CMakeLists.txt` - Configuração CMake (gerencia dependências e compilação)
- `Makefile` - Wrapper simples para compilar

## O que o Programa Faz

Visualiza gráficos de funções quadráticas (parábolas) permitindo ajustar os coeficientes.

![etapa 3 de 7](https://img.shields.io/badge/etapa-03%20%2F%2007-FF405B?style=flat-square)

# calculadora de expressões

aqui eu quis entender como ler uma conta inteira. separei a leitura em somas, produtos e fatores pra resolver cada operação na ordem certa.

```text
8 - 3 * 2
2
(8 - 3) * 2
10
```

pra compilar no Windows com Visual Studio 2022 e CMake:

```cmd
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\calculadora.exe
```

digita uma expressão por linha. usa ponto nos decimais e `sair` pra fechar.


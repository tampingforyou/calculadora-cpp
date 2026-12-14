#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class Conta {
    std::istringstream entrada;

    bool aceitar(char c) {
        entrada >> std::ws;
        if (entrada.peek() != c) return false;
        entrada.get();
        return true;
    }

    double fator(int nivel) {
        if (nivel > 64) throw std::runtime_error("expressao muito profunda");
        if (aceitar('-')) return -fator(nivel + 1);
        if (aceitar('+')) return fator(nivel + 1);
        if (aceitar('(')) {
            auto valor = soma(nivel + 1);
            if (!aceitar(')')) throw std::runtime_error("faltou fechar parenteses");
            return valor;
        }
        double valor;
        if (!(entrada >> valor)) throw std::runtime_error("esperava um numero");
        return valor;
    }

    double produto(int nivel) {
        auto valor = fator(nivel);
        while (true) {
            if (aceitar('*')) valor *= fator(nivel);
            else if (aceitar('/')) {
                auto divisor = fator(nivel);
                if (divisor == 0) throw std::runtime_error("divisao por zero");
                valor /= divisor;
            } else return valor;
        }
    }

    double soma(int nivel) {
        auto valor = produto(nivel);
        while (true) {
            if (aceitar('+')) valor += produto(nivel);
            else if (aceitar('-')) valor -= produto(nivel);
            else return valor;
        }
    }

public:
    explicit Conta(std::string texto) : entrada(texto) {}
    double calcular() {
        auto valor = soma(0);
        if (!entrada.eof() || !std::isfinite(valor))
            throw std::runtime_error("expressao invalida");
        return valor;
    }
};

int main() {
    std::cout << std::setprecision(14);
    for (std::string linha; std::getline(std::cin, linha) && linha != "sair";) {
        try {
            std::cout << Conta(linha).calcular() << '\n';
        } catch (const std::exception& erro) {
            std::cout << erro.what() << '\n';
        }
    }
}

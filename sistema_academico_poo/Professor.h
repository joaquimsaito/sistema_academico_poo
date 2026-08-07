#pragma once

#include "Pessoa.h"
#include "Universidade.h"

class Professor : public Pessoa {
private:
    Universidade* uniAfiliado;
    Departamento* dptoAfiliado;
    float salario;
    float bolsaProjeto;

public:
    Professor(int diaNa, int mesNa, int anoNa, const char* nome = "");
    Professor();
    ~Professor();
    // Renomeado de "inicializa()" para "zerarProventos()": o nome
    // "inicializa" já existe em Pessoa com assinatura diferente
    // (dia,mes,ano,nome) e, por regra do C++, uma função derivada com o
    // mesmo nome ESCONDE todas as sobrecargas da base — o que impedia
    // Simao.inicializa(3,10,1976,"Jean Simão") de compilar.
    void zerarProventos();
    void setUniAfiliado(Universidade* u);
    void setDepartamento(Departamento* dpto);
    void ondeTrabalho();
    void qualDepartamentoTrabalho();
    void setSalario(float s);
    float getSalario() const;
    void setBolsaProjeto(float bp);
    float getBolsaProjeto() const;
    void getProventos();
};

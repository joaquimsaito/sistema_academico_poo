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

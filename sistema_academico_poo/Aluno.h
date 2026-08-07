#pragma once

#include "Departamento.h"
#include "Pessoa.h"

class Aluno : public Pessoa {
private:
    int id;
    int	RA;
    Departamento* dptoAssociado;
public:
    Aluno(int diaNa, int mesNa, int anoNa, const char* nome = "");
    Aluno(int i);
    Aluno();
    ~Aluno();
    void setRA(int ra);
    int getRA();
    void setDepartamento(Departamento* d);
    Departamento* getDepartamento();
    void setId(int i);
    int getId();
};


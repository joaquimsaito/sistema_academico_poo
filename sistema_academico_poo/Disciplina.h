#pragma once

#include "Aluno.h"
#include "Departamento.h"
#include "stdafx.h"
#define MAX 45

class Disciplina {
private:
    int id;
    string nome;
    string areaConhecimento;

    Departamento* dptoAssociado;
    vector<Aluno*> objLAlunos;
    vector<Aluno*>::iterator it;

public:
    Disciplina(int i, int max = MAX, const char* ac = "");
    ~Disciplina();
    void setId(int i);
    int getId();
    void setNome(const char* n);
    const string getNome();
    void setDepartamento(Departamento* d);
    Departamento* getDepartamento() const;
    void setAluno(Aluno* a);
    void listeAlunos();
};

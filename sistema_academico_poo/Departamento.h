#pragma once

#include "stdafx.h"

class Universidade;
class Disciplina;

class Departamento {
private:
    int id;
    string nome;
    // Ponteiro de volta para a Universidade a que pertence. É preenchido
    // por Universidade::setDepartamento (associação bidirecional) — nunca
    // deve ser setado diretamente sem também registrar o departamento na
    // lista da universidade.
    Universidade* univ;
    vector<Disciplina*>* pObjLDisciplinas;
public:
    Departamento(int i);
    ~Departamento();
    int getId();
    void setNome(const char* n);
    const string getNome() const;
    void setUniversidade(Universidade* u);
    Universidade* getUniversidade();
    void setDisciplina(Disciplina* d);
    void listeDisciplinas();
};

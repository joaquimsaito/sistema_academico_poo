#pragma once

#include "stdafx.h"

class Departamento;

class Universidade {
private:
    string nome;
    vector<Departamento*> objLDepartamentos;

public:
    Universidade();
    ~Universidade();
    void setNome(const char* n);
    const string getNome() const;
    void setDepartamento(Departamento* d);
    void listeDepartamentos();
};

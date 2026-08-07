#pragma once

// Precisa de string (via stdafx.h). No projeto original (Visual C++), a
// precompiled header garantia que stdafx.h já estivesse visível aqui
// independente da ordem de #include nos .cpp; no g++ isso não acontece,
// então cada header inclui explicitamente o que usa.
#include "stdafx.h"

// Classe base da hierarquia de pessoas (Pessoa -> Aluno -> Estagiario,
// Pessoa -> Professor). É usada de forma polimórfica através de
// ponteiros Pessoa* (ver Principal::LPessoas), por isso precisa de
// destrutor virtual e de getProventos() virtual.
class Pessoa {
protected:
    int diaP;
    int mesP;
    int anoP;
    int idadeP;
    string nomeP;
public:
    Pessoa(int diaNa, int mesNa, int anoNa, const char* nome = "");
    Pessoa();
    virtual ~Pessoa();
    void inicializa(int diaNa, int mesNa, int anoNa, const char* nome = "");
    void calcIdade(int diaAT, int mesAT, int anoAT);
    int getIdade() const;
    void setNome(const char* n);
    const string getNome();
    virtual void getProventos();
};
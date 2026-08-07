#include "Pessoa.h"

#include"stdafx.h"

Pessoa::Pessoa(int diaNa, int mesNa, int anoNa, const char* nome) {
    inicializa(diaNa, mesNa, anoNa, nome);
}

Pessoa::Pessoa() {
    inicializa(0, 0, 0);
}

Pessoa::~Pessoa() {
}

void Pessoa::inicializa(int diaNa, int mesNa, int anoNa, const char* nome) {
    diaP = diaNa;
    mesP = mesNa;
    anoP = anoNa;
    nomeP = nome;
}

void Pessoa::calcIdade(int diaAT, int mesAT, int anoAT) {
    idadeP = anoAT - anoP;
    if((mesP > mesAT) || (mesP == mesAT && diaP > diaAT)) {
        idadeP--;
    }
    cout << endl << " A idade de " << nomeP << " é " << idadeP << "." << endl;
}

int Pessoa::getIdade() const {
    return idadeP;
}

void Pessoa::setNome(const char* nome) { 
    nomeP = nome;
}

const string Pessoa::getNome() {
    return nomeP;
}

void Pessoa::getProventos() {
    cout << "Nenhuma informação sobre proventos de " << nomeP << "." << endl;
}
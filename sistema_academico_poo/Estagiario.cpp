#include "Estagiario.h" 

#include "stdafx.h"

Estagiario::Estagiario(int diaNa, int mesNa, int anoNa, const char* nome) :
	Aluno(diaNa, mesNa, anoNa, nome) {
	inicializa();
}

Estagiario::Estagiario() : Aluno() {
	inicializa();
}

Estagiario::~Estagiario() {
}

void Estagiario::inicializa() {
	bolsaEstudo = 0;
}

void Estagiario::setBolsaEstudo(float b) {
	bolsaEstudo = b;
}

float Estagiario::getBolsaEstudo() const {
	return bolsaEstudo;
}

void Estagiario::getProventos() {
	cout << "O valor da bolsa de " << nomeP
		<< " é " << bolsaEstudo << "." << endl;
}

#include "Universidade.h"

#include"stdafx.h"
#include"Departamento.h"

Universidade::Universidade() : objLDepartamentos() {
}

Universidade::~Universidade() {
}

const string Universidade::getNome() const {
	return nome;
}

void Universidade::setNome(const char* n) {
	nome = n;
}

void Universidade::setDepartamento(Departamento* d) {
	if(d) {
		objLDepartamentos.push_back(d);
		// Sem esta linha, Departamento::univ nunca seria atribuído e
		// getUniversidade() sempre devolveria o ponteiro nulo/lixo inicial.
		d->setUniversidade(this);
	}
}

void Universidade::listeDepartamentos()
{
	int tam = (int) objLDepartamentos.size();
	for(int i = 0; i < tam; i++) {
		cout << (objLDepartamentos[i])->getNome() << endl;
	}
}
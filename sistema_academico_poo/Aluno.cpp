#include "Aluno.h"

#include "stdafx.h"

Aluno::Aluno(int diaNa, int mesNa, int anoNa, const char* nome) :
 Pessoa(diaNa, mesNa, anoNa, nome) {
	id = 0;
	RA = 0;
	dptoAssociado = nullptr;
}

Aluno::Aluno(int i) : Pessoa() {
	id = i; RA = 0;
	dptoAssociado = nullptr;
}

Aluno::Aluno() : Pessoa() {
	id = 0;
	RA = 0;
	dptoAssociado = nullptr;
}

Aluno::~Aluno() {
}

void Aluno::setRA(int ra) {
	RA = ra;
}

int Aluno::getRA() {
	return RA;
}

void Aluno::setDepartamento(Departamento* d) {
	if(d) dptoAssociado = d;
}

Departamento* Aluno::getDepartamento() {
	return dptoAssociado;
}

void Aluno::setId(int i) {
	id = i;
}

int Aluno::getId() {
	return id;
}
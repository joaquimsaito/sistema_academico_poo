#include "Departamento.h"

#include "stdafx.h"
#include "Universidade.h"
#include "Disciplina.h"

Departamento::Departamento(int i) {
	id = i;
	univ = nullptr;
	pObjLDisciplinas = new vector<Disciplina*>;
}

Departamento::~Departamento() {
	if(pObjLDisciplinas) delete pObjLDisciplinas;
}

int Departamento::getId() {
	return id;
}

void Departamento::setNome(const char* n) {
	nome = n;
}

const string Departamento::getNome() const {
	return nome;
}

void Departamento::setUniversidade(Universidade* u) {
	univ = u;
}

Universidade* Departamento::getUniversidade() {
	return univ;
}

void Departamento::setDisciplina(Disciplina* d) {
	pObjLDisciplinas->push_back(d);
}

void Departamento::listeDisciplinas() {
	int tam = (int) pObjLDisciplinas->size();
	for(int i = 0; i < tam; i++) {
		Disciplina* aux = NULL;
		aux = (*pObjLDisciplinas)[i];
		cout << aux->getNome() << endl;
	}
}
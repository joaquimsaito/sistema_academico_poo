#include "Disciplina.h"

#include "stdafx.h"

Disciplina::Disciplina(int i, int na, const char* ac) : objLAlunos() {
	id = i;
	dptoAssociado = NULL;
	areaConhecimento = ac;
}

Disciplina::~Disciplina() {
	dptoAssociado = NULL;
}

void Disciplina::setId(int i) {
	id = i;
}

int Disciplina::getId() {
	return id;
}

void Disciplina::setNome(const char* n) {
	nome = n;
}

const string Disciplina::getNome() {
	return nome;
}

void Disciplina::setDepartamento(Departamento* d) {
	if(d) {
		dptoAssociado = d;
		dptoAssociado->setDisciplina(this);
	}
}

Departamento* Disciplina::getDepartamento() const {
	return  dptoAssociado;
}

void Disciplina::setAluno(Aluno* a) {
	objLAlunos.push_back(a);
}

void Disciplina::listeAlunos() {
	it = objLAlunos.begin();
	while(it != objLAlunos.end()) {
		cout << (*it)->getNome() << endl;
		it++;
	}
}
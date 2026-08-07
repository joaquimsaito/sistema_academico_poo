#include "Professor.h"

#include "stdafx.h"
#include "Departamento.h"

Professor::Professor(int diaNa, int mesNa, int anoNa, const char* nome) :
 Pessoa(diaNa, mesNa, anoNa, nome) {
	uniAfiliado = nullptr;
	dptoAfiliado = nullptr;
	zerarProventos();
}

Professor::Professor() : Pessoa() {
	uniAfiliado = nullptr;
	dptoAfiliado = nullptr;
	zerarProventos();
}

Professor::~Professor() {
	zerarProventos();
}

void Professor::zerarProventos() {
	salario = 0;
	bolsaProjeto = 0;
}

void Professor::setUniAfiliado(Universidade* u) {
     uniAfiliado = u;
}

void Professor::setDepartamento(Departamento* dep) {
    dptoAfiliado = dep;
}


void Professor::ondeTrabalho() {
	 cout << endl << nomeP << " trabalha na " << uniAfiliado->getNome() << "." << endl;
}

void Professor::qualDepartamentoTrabalho() {
	 cout << endl << " "
		  << nomeP
		  << " trabalha na " 
		  << uniAfiliado->getNome()
		  << " no departamento de "
		  << dptoAfiliado->getNome()
		  << "." << endl;
}

void Professor::setSalario(float s) {
	salario = s;
}

float Professor::getSalario() const {
	return salario;
}

void Professor::setBolsaProjeto(float bp) {
	bolsaProjeto = bp;
}

float Professor::getBolsaProjeto() const {
	return bolsaProjeto;
}

void Professor::getProventos ( ) {
    cout << "O valor da salário do Prof. "  << nomeP
         << "  é " <<  (salario + bolsaProjeto) << endl;
}
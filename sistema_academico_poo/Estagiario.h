#pragma once

#include "Aluno.h"

class Estagiario : public Aluno {
private:
protected:
	float bolsaEstudo;
public:
	Estagiario(int diaNa, int mesNa, int anoNa, const char* nome = "");
	Estagiario();
	~Estagiario();
	void inicializa();
	void setBolsaEstudo(float b);
	float getBolsaEstudo() const;
	// SEM 'const' aqui: a versão base (Pessoa::getProventos) não é const,
	// então declarar esta como const NÃO sobrescreve a virtual — o
	// compilador aceita silenciosamente porque são funções diferentes
	// (uma delas apenas "esconde" a outra). Um Pessoa* apontando para um
	// Estagiario acabaria chamando Pessoa::getProventos() em vez desta.
	void getProventos();
};

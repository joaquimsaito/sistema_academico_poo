// Ponto de entrada do programa. Este arquivo não existia no projeto
// original (nenhum .cpp continha uma função main), por isso o projeto
// não gerava um executável.
#include "stdafx.h"
#include "Principal.h"

int main() {
	Principal objetoPrincipal(7, 8, 2026);
	objetoPrincipal.executar();
	return 0;
}

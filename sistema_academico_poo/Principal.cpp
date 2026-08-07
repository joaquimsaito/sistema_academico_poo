#include "Principal.h"

#include "stdafx.h"

namespace {

// Lê uma linha inteira (aceita nomes com espaço, ex: "Ana Paula Ribeiro").
string lerLinha(const string& mensagem) {
	cout << mensagem << endl;
	string linha;
	std::getline(cin, linha);
	return linha;
}

// Lê um inteiro validando a entrada; repete se o usuário digitar algo que
// não seja um número, e não trava se a entrada padrão fechar (EOF).
int lerInteiro(const string& mensagem) {
	int valor;
	while(true) {
		cout << mensagem << endl;
		cin >> valor;
		if(cin.eof()) return 0;
		if(cin.fail()) {
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << "Entrada inválida. Digite um número." << endl;
			continue;
		}
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		break;
	}
	return valor;
}

// Lê a opção de um menu; se não for um número, devolve -1 (cai no
// "default" do switch em vez de travar ou entrar em loop infinito).
int lerOpcaoMenu() {
	int valor;
	cin >> valor;
	if(cin.fail()) {
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return -1;
	}
	cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return valor;
}

// Separa uma linha em campos usando ';' — formato usado pelos arquivos de
// persistência (gravar*/recuperar*).
vector<string> split(const string& linha, char separador) {
	vector<string> campos;
	string atual;
	for(char c : linha) {
		if(c == separador) { campos.push_back(atual); atual.clear(); }
		else atual += c;
	}
	campos.push_back(atual);
	return campos;
}

} // namespace

Universidade* Principal::buscarUniversidade(const string& nome) {
	itLUniversidades = LUniversidades.begin();
	while(itLUniversidades != LUniversidades.end()) {
		if(nome == (*itLUniversidades)->getNome()) return *itLUniversidades;
		itLUniversidades++;
	}
	return nullptr;
}

Departamento* Principal::buscarDepartamento(const string& nome) {
	itLDepartamentos = LDepartamentos.begin();
	while(itLDepartamentos != LDepartamentos.end()) {
		if(nome == (*itLDepartamentos)->getNome()) return *itLDepartamentos;
		itLDepartamentos++;
	}
	return nullptr;
}

Disciplina* Principal::buscarDisciplina(const string& nome) {
	itLDisciplinas = LDisciplinas.begin();
	while(itLDisciplinas != LDisciplinas.end()) {
		if(nome == (*itLDisciplinas)->getNome()) return *itLDisciplinas;
		itLDisciplinas++;
	}
	return nullptr;
}

Aluno* Principal::criarAluno(int id, const string& nome, int ra) {
	Aluno* pAluno = new Aluno(id);
	pAluno->setNome(nome.c_str());
	pAluno->setRA(ra);

	LAlunos.push_back(pAluno);
	heapAlunos.push_back(pAluno);

	Pessoa* pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

	return pAluno;
}

Principal::Principal(int dia, int mes, int ano) :
	cont_idAluno(0),
	cont_idDisc(0),
	cont_idDepart(0),

	Computacao1_2006(cont_idDisc++),
	Introd_Alg_2007(cont_idDisc++),
	Computacao2_2007(cont_idDisc++),
	Metodos2_2007(cont_idDisc++),

	AAA(cont_idAluno++),
	BBB(cont_idAluno++),
	CCC(cont_idAluno++),
	DDD(cont_idAluno++),
	EEE(cont_idAluno++),

	EletronicaUTFPR(cont_idDepart++),
	MatematicaUTFPR(cont_idDepart++),
	FisicaUTFPR(cont_idDepart++),
	MatematicaPrinceton(cont_idDepart++),
	FisicaPrinceton(cont_idDepart++),
	MatematicaCambridge(cont_idDepart++),
	FisicaCambridge(cont_idDepart++) {
	diaAtual = dia;
	mesAtual = mes;
	anoAtual = ano;
	inicializa();
}

Principal::~Principal() {
	// Libera só os objetos alocados dinamicamente (cadastro/recuperação);
	// os demais (AAA, Simao, EletronicaUTFPR...) são membros e são
	// destruídos automaticamente.
	for(Universidade* u : heapUniversidades) delete u;
	for(Departamento* d : heapDepartamentos) delete d;
	for(Disciplina* disc : heapDisciplinas) delete disc;
	for(Aluno* a : heapAlunos) delete a;
}

void Principal::inicializa() {
	inicializaAlunos();
	inicializaUnivesidades();
	inicializaDepartamentos();
	inicializaProfessores();
	inicializaDisciplinas();
	inicializaEstagiarios();
}

void Principal::inicializaAlunos() {
	Pessoa* pPessoa;
	Aluno* pAluno;

	AAA.setNome("AAA");
	LAlunos.push_back(&AAA);
	pAluno = &AAA;
	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

	BBB.setNome("BBB");
	LAlunos.push_back(&BBB);
	pAluno = &BBB;
	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

	CCC.setNome("CCC");
	LAlunos.push_back(&CCC);
	pAluno = &CCC;
	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

	DDD.setNome("DDD");
	LAlunos.push_back(&DDD);
	pAluno = &DDD;
	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

	EEE.setNome("EEE");
	LAlunos.push_back(&EEE);
	pAluno = &EEE;
	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);
}

void Principal::inicializaEstagiarios() {
	Pessoa* pPessoa;
	Aluno* pAluno;
	Estagiario* pEstagiario;

	Fulano.setNome("Fulano");
	Fulano.setBolsaEstudo(800);
	pEstagiario = &Fulano;

	pAluno = static_cast<Aluno*>(pEstagiario);
	LAlunos.push_back(pAluno);

	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

	Ciclano.setNome("Ciclano");
	Ciclano.setBolsaEstudo(801);
	pEstagiario = &Ciclano;

	pAluno = static_cast<Aluno*>(pEstagiario);
	LAlunos.push_back(pAluno);

	pPessoa = static_cast<Pessoa*>(pAluno);
	LPessoas.push_back(pPessoa);

}

void Principal::inicializaUnivesidades() {
	UTFPR.setNome("UTFPR");
	LUniversidades.push_back(&UTFPR);

	Princeton.setNome("Princeton");
	LUniversidades.push_back(&Princeton);

	Cambridge.setNome("Cambridge");
	LUniversidades.push_back(&Cambridge);
}

void Principal::inicializaDepartamentos() {

	EletronicaUTFPR.setNome("Eletronica UTFPR");
	MatematicaUTFPR.setNome("Matematica UTFPR");
	FisicaUTFPR.setNome("Fisica UTFPR");
	MatematicaPrinceton.setNome("Matematica Princeton");
	FisicaPrinceton.setNome("Fisica Pirnceton");
	MatematicaCambridge.setNome("Matematica Cambridge");
	FisicaCambridge.setNome("Fisica Cambridge");

	LDepartamentos.push_back(&EletronicaUTFPR);
	LDepartamentos.push_back(&MatematicaUTFPR);
	LDepartamentos.push_back(&FisicaUTFPR);
	LDepartamentos.push_back(&MatematicaPrinceton);
	LDepartamentos.push_back(&FisicaPrinceton);
	LDepartamentos.push_back(&MatematicaCambridge);
	LDepartamentos.push_back(&FisicaCambridge);

	UTFPR.setDepartamento(&EletronicaUTFPR);
	UTFPR.setDepartamento(&MatematicaUTFPR);
	UTFPR.setDepartamento(&FisicaUTFPR);

	Princeton.setDepartamento(&MatematicaPrinceton);
	Princeton.setDepartamento(&FisicaPrinceton);
	Cambridge.setDepartamento(&MatematicaCambridge);
	Cambridge.setDepartamento(&FisicaCambridge);
}

void Principal::inicializaProfessores() {
	Pessoa* ponteiroPessoa;
	Professor* ponteiroProfessor;

	Simao.inicializa(3, 10, 1976, "Jean Simão");
	Einstein.inicializa(14, 3, 1879, "Albert Einstein");
	Newton.inicializa(4, 1, 1643, "Isaac Newton");

	Simao.setBolsaProjeto(1000);
	Simao.setSalario(4000);

	Einstein.setSalario(25000);
	Newton.setSalario(25000);

	Simao.setUniAfiliado(&UTFPR);
	Einstein.setUniAfiliado(&Princeton);
	Newton.setUniAfiliado(&Cambridge);

	Simao.setDepartamento(&EletronicaUTFPR);
	Einstein.setDepartamento(&FisicaPrinceton);
	Newton.setDepartamento(&MatematicaCambridge);

	ponteiroProfessor = &Simao;
	ponteiroPessoa = static_cast<Pessoa*>(ponteiroProfessor);
	LPessoas.push_back(ponteiroPessoa);

	ponteiroProfessor = &Einstein;
	ponteiroPessoa = static_cast<Pessoa*>(ponteiroProfessor);
	LPessoas.push_back(ponteiroPessoa);

	ponteiroProfessor = &Newton;
	ponteiroPessoa = static_cast<Pessoa*>(ponteiroProfessor);
	LPessoas.push_back(ponteiroPessoa);
}

void Principal::inicializaDisciplinas() {
	Computacao1_2006.setNome("Computacao I 2006");
	Introd_Alg_2007.setNome("Introducao de Algoritmos de Programacao 2007");
	Computacao2_2007.setNome("Computao II");
	Metodos2_2007.setNome("Métodos II");

	LDisciplinas.push_back(&Computacao1_2006);
	LDisciplinas.push_back(&Introd_Alg_2007);
	LDisciplinas.push_back(&Computacao2_2007);
	LDisciplinas.push_back(&Metodos2_2007);

	Computacao1_2006.setDepartamento(&EletronicaUTFPR);
	Introd_Alg_2007.setDepartamento(&EletronicaUTFPR);
	Computacao2_2007.setDepartamento(&EletronicaUTFPR);
	Metodos2_2007.setDepartamento(&EletronicaUTFPR);

	Metodos2_2007.setAluno(&AAA);
	Metodos2_2007.setAluno(&BBB);
	Metodos2_2007.setAluno(&CCC);
	Metodos2_2007.setAluno(&DDD);
	Metodos2_2007.setAluno(&EEE);

	Computacao2_2007.setAluno(&AAA);
	Computacao2_2007.setAluno(&EEE);
	Computacao2_2007.setAluno(&DDD);
}

void Principal::calcIdadeProfs() {
	// Cálculo da idade.
	Simao.calcIdade(diaAtual, mesAtual, anoAtual);
	Einstein.calcIdade(diaAtual, mesAtual, anoAtual);
	Newton.calcIdade(diaAtual, mesAtual, anoAtual);
	printf("\n");
}

void Principal::univOndeProfsTrabalham() {
	Simao.ondeTrabalho();
	Einstein.ondeTrabalho();
	Newton.ondeTrabalho();

	cout << endl;
}

void Principal::dptoOndeProfsTrabalham() {
	Simao.qualDepartamentoTrabalho();
	Einstein.qualDepartamentoTrabalho();
	Newton.qualDepartamentoTrabalho();
	cout << endl;
}

void Principal::listeDiscDeptos() {
	EletronicaUTFPR.listeDisciplinas();
	cout << endl;
}

void Principal::listeAlunosDisc() {
	Metodos2_2007.listeAlunos();
	cout << endl;

	Computacao2_2007.listeAlunos();
	cout << endl;
}

void Principal::listeProventosPessoas() {
	itLPessoas = LPessoas.begin();
	while(itLPessoas != LPessoas.end()) {
		(*itLPessoas)->getProventos();
		itLPessoas++;
	}
}

void Principal::executar() {
	menu();
}

void Principal::cadDisciplina() {
	// Esta função não tinha implementação nenhuma no projeto original.
	string nomeDisc = lerLinha("Nome da disciplina: ");
	string nomeArea = lerLinha("Área de conhecimento: ");
	string nomeDepto = lerLinha("Departamento responsável: ");

	Departamento* depto = buscarDepartamento(nomeDepto);
	if(depto == nullptr) {
		cout << "Departamento inexistente." << endl;
		PAUSAR();
		return;
	}

	Disciplina* disc = new Disciplina(cont_idDisc++, MAX, nomeArea.c_str());
	disc->setNome(nomeDisc.c_str());
	disc->setDepartamento(depto); // já associa disc<->depto nos dois sentidos

	LDisciplinas.push_back(disc);
	heapDisciplinas.push_back(disc);
}

void Principal::cadDepartamento() {
	string nomeUniversidade = lerLinha("Nome da universidade do departamento: ");
	Universidade* univ = buscarUniversidade(nomeUniversidade);

	if(univ != nullptr) {
		string nomeDepartamento = lerLinha("Nome do departamento: ");
		Departamento* depart = new Departamento(cont_idDepart++);
		depart->setNome(nomeDepartamento.c_str());

		LDepartamentos.push_back(depart);
		heapDepartamentos.push_back(depart);
		// setDepartamento já associa depart->univ de volta (ver Universidade.cpp)
		univ->setDepartamento(depart);
	}
	else {
		cout << "Universidade inexistente." << endl;
		PAUSAR();
	}
}

void Principal::cadUniversidade() {
	string nomeUniversidade = lerLinha("Nome da universidade: ");

	Universidade* univ = new Universidade();
	univ->setNome(nomeUniversidade.c_str());

	LUniversidades.push_back(univ);
	heapUniversidades.push_back(univ);
}

void Principal::cadAluno() {
	string nomeAluno = lerLinha("Nome do aluno: ");
	int ra = lerInteiro("RA do aluno: ");

	criarAluno(cont_idAluno++, nomeAluno, ra);
}

// Persistência em arquivos-texto simples, um registro por linha, campos
// separados por ';'. Não escapa ';' dentro de nomes — suficiente para o
// propósito didático, mas não é um formato robusto para produção.

void Principal::gravarTudo() {
	gravarUniversidades();
	gravarDepartamentos();
	gravarDisciplinas();
	gravarAlunos();
	gravarProfessores();
	cout << "Dados gravados com sucesso." << endl;
}

void Principal::gravarUniversidades() {
	ofstream arquivo("universidades.txt");
	if(!arquivo) { cout << "Não foi possível abrir 'universidades.txt'." << endl; return; }
	itLUniversidades = LUniversidades.begin();
	while(itLUniversidades != LUniversidades.end()) {
		arquivo << (*itLUniversidades)->getNome() << "\n";
		itLUniversidades++;
	}
}

void Principal::gravarDepartamentos() {
	ofstream arquivo("departamentos.txt");
	if(!arquivo) { cout << "Não foi possível abrir 'departamentos.txt'." << endl; return; }
	itLDepartamentos = LDepartamentos.begin();
	while(itLDepartamentos != LDepartamentos.end()) {
		Departamento* d = *itLDepartamentos;
		string nomeUniv = (d->getUniversidade() != nullptr) ? d->getUniversidade()->getNome() : "";
		arquivo << d->getId() << ";" << d->getNome() << ";" << nomeUniv << "\n";
		itLDepartamentos++;
	}
}

void Principal::gravarDisciplinas() {
	ofstream arquivo("disciplinas.txt");
	if(!arquivo) { cout << "Não foi possível abrir 'disciplinas.txt'." << endl; return; }
	itLDisciplinas = LDisciplinas.begin();
	while(itLDisciplinas != LDisciplinas.end()) {
		Disciplina* disc = *itLDisciplinas;
		string nomeDepto = (disc->getDepartamento() != nullptr) ? disc->getDepartamento()->getNome() : "";
		arquivo << disc->getId() << ";" << disc->getNome() << ";" << nomeDepto << "\n";
		itLDisciplinas++;
	}
}

void Principal::gravarAlunos() {
	ofstream arquivo("alunos.txt");
	if(!arquivo) { cout << "Não foi possível abrir 'alunos.txt'." << endl; return; }
	itLAlunos = LAlunos.begin();
	while(itLAlunos != LAlunos.end()) {
		Aluno* a = *itLAlunos;
		arquivo << a->getId() << ";" << a->getRA() << ";" << a->getNome() << "\n";
		itLAlunos++;
	}
}

void Principal::gravarProfessores() {
	// Professores são um conjunto fixo (Simao, Einstein, Newton) — não há
	// cadastro dinâmico —, então só gravamos os proventos para restaurar.
	ofstream arquivo("professores.txt");
	if(!arquivo) { cout << "Não foi possível abrir 'professores.txt'." << endl; return; }
	arquivo << Simao.getNome()    << ";" << Simao.getSalario()    << ";" << Simao.getBolsaProjeto()    << "\n";
	arquivo << Einstein.getNome() << ";" << Einstein.getSalario() << ";" << Einstein.getBolsaProjeto() << "\n";
	arquivo << Newton.getNome()   << ";" << Newton.getSalario()   << ";" << Newton.getBolsaProjeto()   << "\n";
}

void Principal::recuperarTudo() {
	recuperarUniversidades();
	recuperarDepartamentos();
	recuperarDisciplinas();
	recuperarAlunos();
	recuperarProfessores();
	cout << "Dados recuperados com sucesso." << endl;
}

void Principal::recuperarUniversidades() {
	ifstream arquivo("universidades.txt");
	if(!arquivo) { cout << "Arquivo 'universidades.txt' não encontrado." << endl; return; }
	string linha;
	while(std::getline(arquivo, linha)) {
		if (linha.empty() || buscarUniversidade(linha) != nullptr) continue;
		Universidade* univ = new Universidade();
		univ->setNome(linha.c_str());
		LUniversidades.push_back(univ);
		heapUniversidades.push_back(univ);
	}
}

void Principal::recuperarDepartamentos() {
	ifstream arquivo("departamentos.txt");
	if(!arquivo) { cout << "Arquivo 'departamentos.txt' não encontrado." << endl; return; }
	string linha;
	while(std::getline(arquivo, linha)) {
		if(linha.empty()) continue;
		vector<string> campos = split(linha, ';');
		if(campos.size() < 3) continue;

		int id = atoi(campos[0].c_str());
		string nome = campos[1];
		string nomeUniv = campos[2];
		if(buscarDepartamento(nome) != nullptr) continue;

		Departamento* depart = new Departamento(id);
		depart->setNome(nome.c_str());
		LDepartamentos.push_back(depart);
		heapDepartamentos.push_back(depart);

		Universidade* univ = nomeUniv.empty() ? nullptr : buscarUniversidade(nomeUniv);
		if(univ != nullptr) univ->setDepartamento(depart);

		if(id >= cont_idDepart) cont_idDepart = id + 1;
	}
}

void Principal::recuperarDisciplinas() {
	ifstream arquivo("disciplinas.txt");
	if(!arquivo) { cout << "Arquivo 'disciplinas.txt' não encontrado." << endl; return; }
	string linha;
	while(std::getline(arquivo, linha)) {
		if(linha.empty()) continue;
		vector<string> campos = split(linha, ';');
		if(campos.size() < 3) continue;

		int id = atoi(campos[0].c_str());
		string nome = campos[1];
		string nomeDepto = campos[2];
		if(buscarDisciplina(nome) != nullptr) continue;

		Disciplina* disc = new Disciplina(id);
		disc->setNome(nome.c_str());
		LDisciplinas.push_back(disc);
		heapDisciplinas.push_back(disc);

		Departamento* depto = nomeDepto.empty() ? nullptr : buscarDepartamento(nomeDepto);
		if(depto != nullptr) disc->setDepartamento(depto);

		if(id >= cont_idDisc) cont_idDisc = id + 1;
	}
}

void Principal::recuperarAlunos() {
	ifstream arquivo("alunos.txt");
	if(!arquivo) { cout << "Arquivo 'alunos.txt' não encontrado." << endl; return; }
	string linha;
	while(std::getline(arquivo, linha)) {
		if(linha.empty()) continue;
		vector<string> campos = split(linha, ';');
		if(campos.size() < 3) continue;

		int id = atoi(campos[0].c_str());
		int ra = atoi(campos[1].c_str());
		string nome = campos[2];

		bool jaExiste = false;
		itLAlunos = LAlunos.begin();
		while(itLAlunos != LAlunos.end()) {
			if((*itLAlunos)->getRA() == ra) { jaExiste = true; break; }
			itLAlunos++;
		}
		if(jaExiste) continue;

		criarAluno(id, nome, ra);
		if(id >= cont_idAluno) cont_idAluno = id + 1;
	}
}

void Principal::recuperarProfessores() {
	ifstream arquivo("professores.txt");
	if(!arquivo) { cout << "Arquivo 'professores.txt' não encontrado." << endl; return; }
	string linha;
	while(std::getline(arquivo, linha)) {
		if(linha.empty()) continue;
		vector<string> campos = split(linha, ';');
		if(campos.size() < 3) continue;

		string nome = campos[0];
		float salario = static_cast<float>(atof(campos[1].c_str()));
		float bolsa = static_cast<float>(atof(campos[2].c_str()));

		// Conjunto fixo de professores (sem cadastro dinâmico): só
		// restauramos os proventos de quem já existe com esse nome.
		if(nome == Simao.getNome())         { Simao.setSalario(salario); Simao.setBolsaProjeto(bolsa); }
		else if(nome == Einstein.getNome()) { Einstein.setSalario(salario); Einstein.setBolsaProjeto(bolsa); }
		else if(nome == Newton.getNome())   { Newton.setSalario(salario); Newton.setBolsaProjeto(bolsa); }
	}
}

void Principal::menuCad() {
	int op = -1;

	while(op != 5) {
		LIMPAR_TELA();
		cout << "  Informe sua opção: " << endl;
		cout << "  1 - Cadastrar Disciplina	" << endl;
		cout << "  2 - Cadastrar Departamentos " << endl;
		cout << "  3 - Cadastrar Universidade " << endl;
		cout << "  4 - Cadastrar Aluno " << endl;
		cout << "  5 – Sair " << endl;
		op = lerOpcaoMenu();

		switch(op) {
			case 1: { cadDisciplina(); }
			break;

			case 2: { cadDepartamento(); }
			break;

			case 3: { cadUniversidade(); }
			break;

			case 4: { cadAluno(); }
			break;

			case 5: { cout << " FIM " << endl; }
			break;

			default: {
				cout << " Opção invalida - Pressione uma tecla " << endl;
				getchar();
			}
		}
	}
}

void Principal::menuExe() {
	int op = -1;
	while(op != 8) {
		LIMPAR_TELA();
		cout << "  Informe sua opção: " << endl;
		cout << "  1 - Listar Disciplinas " << endl;
		cout << "  2 - Listar Departamentos " << endl;
		cout << "  3 - Listar Universidade " << endl;
		cout << "  4 - Listar Alunos " << endl;
		cout << "  5 - Listar Professores " << endl;
		cout << "  6 - Listar Pessoas " << endl;
		cout << "  7 - Listar Proventos " << endl;
		cout << "  8 – Sair " << endl;
		op = lerOpcaoMenu();

		switch(op) {
			case 1: {
				itLDisciplinas = LDisciplinas.begin();
				while(itLDisciplinas != LDisciplinas.end()) {
					cout << (*itLDisciplinas)->getNome() << endl;
					itLDisciplinas++;
				}
				PAUSAR();
			}
			break;
			case 2: {
				itLDepartamentos = LDepartamentos.begin();
				while(itLDepartamentos != LDepartamentos.end()) {
					cout << (*itLDepartamentos)->getNome() << endl;
					itLDepartamentos++;
				}
				PAUSAR();
			}
			break;
			case 3: { 
				itLUniversidades = LUniversidades.begin();
				while(itLUniversidades != LUniversidades.end()) {
					cout << (*itLUniversidades)->getNome() << endl;
					itLUniversidades++;
				}
				PAUSAR();
			}
			break;
			case 4: {
				itLAlunos = LAlunos.begin();
				while(itLAlunos != LAlunos.end()) {
					cout << (*itLAlunos)->getNome() << endl;
					itLAlunos++;
				}
				PAUSAR();
			}
			break;
			case 5: {
				dptoOndeProfsTrabalham();
				PAUSAR();
			}
			break;
			case 6: {
				itLPessoas = LPessoas.begin();
				while(itLPessoas != LPessoas.end()) {
					cout << (*itLPessoas)->getNome() << endl;
					itLPessoas++;
				}
				PAUSAR();
			}
			break;
			case 7: {
				listeProventosPessoas();
				PAUSAR();
			}
			break;
			case 8: {
				cout << " FIM " << endl;
			}
			break;
			default: {
				cout << " Opção Invalida - Pressione uma tecla " << endl;
				getchar();
			}
		}
	}
}

void Principal::menuGravar() {
	int op = -1;
	while(op != 6) {
		LIMPAR_TELA();
		cout << "  Informe sua opção: " << endl;
		cout << "  0 - Gravar Tudo " << endl;
		cout << "  1 - Gravar Universidades " << endl;
		cout << "  2 - Gravar Departamentos " << endl;
		cout << "  3 - Gravar Disciplinas " << endl;
		cout << "  4 - Gravar Alunos " << endl;
		cout << "  5 - Gravar Professores " << endl;
		cout << "  6 – Sair " << endl;
		op = lerOpcaoMenu();

		switch (op) {
			case 0: { gravarTudo(); }
			break;
			case 1: { gravarUniversidades(); }
			break;
			case 2: { gravarDepartamentos(); }
			break;
			case 3: { gravarDisciplinas(); }
			break;
			case 4: { gravarAlunos();	}
			break;
			case 5: { gravarProfessores(); }
			break;
			case 6: { cout << " FIM " << endl; }
			break;
			default: { cout << " Opção Invalida - Pressione uma tecla " << endl;
				getchar(); }
		}
	}
}

void Principal::menuRecuperar() {
	int op = -1;
	while(op != 6) {
		LIMPAR_TELA();
		cout << "  Informe sua opção: " << endl;
		cout << "  0 - Recuperar Tudo " << endl;
		cout << "  1 - Recuperar Universidades " << endl;
		cout << "  2 - Recuperar Departamentos " << endl;
		cout << "  3 - Recuperar Disciplinas " << endl;
		cout << "  4 - Recuperar Alunos " << endl;
		cout << "  5 - Recuperar Professores " << endl;
		cout << "  6 – Sair " << endl;
		op = lerOpcaoMenu();

		switch(op) {
			case 0: { recuperarTudo(); }
			break;
			case 1: { recuperarUniversidades(); }
			break;
			case 2: { recuperarDepartamentos();	}
			break;
			case 3: { recuperarDisciplinas(); }
			break;
			case 4: { recuperarAlunos(); }
			break;
			case 5: { recuperarProfessores(); }
			break;
			case 6: { cout << " FIM " << endl; }
			break;
			default: { cout << "Opção Inválida - Pressione uma tecla." << endl;
				getchar(); }
		}
	}
}

void Principal::menu() {
	int op = -1;
	while(op != 5) {
		LIMPAR_TELA();
		cout << "  Informe sua opção:" << endl;
		cout << "  1 - Cadastrar " << endl;
		cout << "  2 - Executar " << endl;
		cout << "  3 - Gravar " << endl;
		cout << "  4 - Recuperar " << endl;
		cout << "  5 – Sair " << endl;
		op = lerOpcaoMenu();

		switch(op) {
			case 1: { menuCad(); }
			break;
			case 2: { menuExe(); }
			break;
			case 3: { menuGravar(); }
			break;
			case 4: { menuRecuperar(); }
			break;
			case 5: { cout << " FIM " << endl; }
			break;
			default: { cout << "Opção Inválida - Pressione uma tecla." << endl;
				getchar(); }
		}
	}
}
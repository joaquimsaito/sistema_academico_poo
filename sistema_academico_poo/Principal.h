#pragma once

#include "Professor.h"
#include "Universidade.h"
#include "Departamento.h"
#include "Disciplina.h"
#include "Aluno.h"
#include "Estagiario.h"

class Principal {
private:
    int cont_idDisc;
    int cont_idDepart;
    int cont_idAluno;

    Universidade UTFPR;
    Universidade Princeton;
    Universidade Cambridge;

    Departamento EletronicaUTFPR;
    Departamento MatematicaUTFPR;
    Departamento FisicaUTFPR;

    Departamento MatematicaPrinceton;
    Departamento FisicaPrinceton;

    Departamento MatematicaCambridge;
    Departamento FisicaCambridge;

    Professor Simao;
    Professor Einstein;
    Professor Newton;

    Disciplina Computacao1_2006;
    Disciplina Introd_Alg_2007;
    Disciplina Computacao2_2007;
    Disciplina Metodos2_2007;

    Aluno AAA;
    Aluno BBB;
    Aluno CCC;
    Aluno DDD;
    Aluno EEE;

    Estagiario Fulano;
    Estagiario Ciclano;

    int	diaAtual;
    int	mesAtual;
    int	anoAtual;

    list<Universidade*>	LUniversidades;
    list<Departamento*>	LDepartamentos;
    list<Disciplina*> LDisciplinas;
    list<Aluno*> LAlunos;
    list<Pessoa*> LPessoas;

    list<Universidade*>::iterator itLUniversidades;
    list<Departamento*>::iterator itLDepartamentos;
    list<Disciplina*>::iterator	itLDisciplinas;
    list<Aluno*>::iterator itLAlunos;
    list<Pessoa*>::iterator	itLPessoas;

    // Rastreiam apenas os objetos criados dinamicamente ("new") pelos
    // menus de cadastro e pela recuperação de arquivos, para poderem ser
    // liberados no destrutor (os demais objetos das listas acima, como
    // AAA, Simao, EletronicaUTFPR..., são membros da própria Principal e
    // são destruídos automaticamente).
    vector<Universidade*> heapUniversidades;
    vector<Departamento*> heapDepartamentos;
    vector<Disciplina*>   heapDisciplinas;
    vector<Aluno*>        heapAlunos;

    // Auxiliares para reencontrar um objeto já cadastrado pelo nome
    // (usados pelo cadastro e pela persistência em arquivo).
    Universidade* buscarUniversidade(const string& nome);
    Departamento* buscarDepartamento(const string& nome);
    Disciplina*   buscarDisciplina(const string& nome);
    Aluno*        criarAluno(int id, const string& nome, int ra);

public:
    Principal(int dia, int mes, int ano);
    ~Principal();
    void inicializa();
    void inicializaUnivesidades();
    void inicializaDepartamentos();
    void inicializaProfessores();
    void inicializaAlunos();
    void inicializaDisciplinas();
    void inicializaEstagiarios();

    void executar();

    void calcIdadeProfs();
    void univOndeProfsTrabalham();
    void dptoOndeProfsTrabalham();
    void listeDiscDeptos();
    void listeAlunosDisc();
    void listeProventosPessoas();

    void cadDisciplina();
    void cadDepartamento();
    void cadUniversidade();
    void cadAluno();

    void gravarTudo();
    void gravarUniversidades();
    void gravarDepartamentos();
    void gravarDisciplinas();
    void gravarAlunos();
    void gravarProfessores();

    void recuperarTudo();
    void recuperarUniversidades();
    void recuperarDepartamentos();
    void recuperarDisciplinas();
    void recuperarAlunos();
    void recuperarProfessores();

    void menuCad();
    void menuExe();
    void menuGravar();
    void menuRecuperar();
    void menu();
};
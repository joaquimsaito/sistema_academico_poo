# sistema_academico_poo

Sistema acadêmico em C++ (Universidade → Departamento → Disciplina → Pessoa/Professor/Aluno/Estagiário) — uma versão reorganizada (nomes em camelCase) do exemplo clássico de POO. O projeto estava **incompleto** e não compilava; este documento resume a análise feita e o que foi preciso para terminá-lo.

## Diagnóstico (estado em que o projeto chegou)

1. **Faltava o `main()`** — nenhum `.cpp` do projeto continha um ponto de entrada. O `.vcxproj` do Visual Studio referenciava só as classes, sem nenhum arquivo "principal" tipo `sistema_academico_poo.cpp`. Ou seja, **o projeto nunca gerou um executável**, nem no Visual Studio original.
2. **Vários `Gravar*`/`Recuperar*` e `cadDisciplina()` eram stubs vazios** — funções declaradas e chamadas pelos menus, mas sem corpo nenhum.
3. **Não compilava fora do Visual Studio** por três motivos distintos (detalhes abaixo): uso de `tchar.h`/`WIN32_LEAN_AND_MEAN`, headers que dependiam da ordem de inclusão do precompiled header do MSVC, e um parâmetro `char*` incompatível com `string` literal em C++ moderno.
4. **Três bugs de lógica genuínos**, dois deles do tipo "esconder função da classe base" (name hiding) — um erro clássico e traiçoeiro em C++ que o compilador não avisa como erro na hora errada (só aparece quando alguém tenta *chamar* a versão escondida). Detalhes na seção de comentários abaixo.
5. **Codificação**: `Estagiario.cpp`, `Pessoa.cpp`, `Professor.cpp` e `Principal.cpp` estavam em Latin-1/Windows-1252, não UTF-8 — os acentos apareciam como `Sim�o` etc. Convertidos para UTF-8.

## O que foi feito para terminar o projeto

### 1. Portabilidade Visual C++ → g++ (para compilar fora do Visual Studio)
- `stdafx.h`: `tchar.h`/`WIN32_LEAN_AND_MEAN` isolados com `#ifdef _WIN32`; `system("cls")`/`system("Pause")` viraram as macros `LIMPAR_TELA()`/`PAUSAR()`, que usam `clear`/leitura de ENTER em Linux/macOS.
- **Headers autossuficientes**: `Pessoa.h`, `Departamento.h` e `Universidade.h` usavam `string`/`vector` sem incluir nada que os declarasse — funcionava no Visual Studio porque a precompiled header (`stdafx.h`) é injetada no início de todo `.cpp` *independente* da ordem dos `#include`; no g++ a ordem importa de verdade. Cada header agora inclui `stdafx.h` explicitamente.
- `Departamento::setNome(char*)` e `Disciplina::setNome(char*)` viraram `const char*` — parâmetro que recebe uma string literal (como em `EletronicaUTFPR.setNome("Eletronica UTFPR")`) precisa ser `const char*` em C++ moderno; isso não compilava.

### 2. Bugs de lógica corrigidos

- **`Professor::inicializa()` escondia `Pessoa::inicializa(dia,mes,ano,nome)`.** Em C++, uma função na classe derivada com o mesmo nome de uma da base **esconde todas as sobrecargas da base**, mesmo com assinaturas diferentes. `Professor` declarava seu próprio `inicializa()` (sem argumentos, só zera salário/bolsa) e isso impedia `Simao.inicializa(3, 10, 1976, "Jean Simão")` de sequer compilar. Renomeei o método do `Professor` para `zerarProventos()`, deixando `inicializa(...)` livre para resolver para a versão herdada de `Pessoa`.
- **`Estagiario::getProventos() const` não sobrescrevia `Pessoa::getProventos()`** (que não é `const`). Por serem assinaturas diferentes, isso também é "esconder", não "sobrescrever" — um `Pessoa*` apontando para um `Estagiario` chamaria silenciosamente a versão da base ("Nenhuma informação sobre proventos...") em vez da versão certa (valor da bolsa). Removi o `const` para bater com a base.
- **`Professor::qualDepartamentoTrabalho()` imprimia o nome da universidade duas vezes** em vez de universidade + departamento (copy-paste bug: usava `uniAfiliado->getNome()` nos dois lugares). Corrigido para usar `dptoAfiliado->getNome()` na segunda ocorrência.
- **Ponteiros nunca inicializados** — `Aluno::dptoAssociado`/`id`, `Departamento::univ`, `Professor::uniAfiliado`/`dptoAfiliado` ficavam com lixo de memória em alguns construtores. Todos inicializados agora (`nullptr`/`0`).
- **`Universidade::setDepartamento()` não associava o departamento de volta à universidade** — `Departamento::setUniversidade()` existia mas nunca era chamada, então `getUniversidade()` sempre devolvia lixo. Agora `setDepartamento()` também chama `d->setUniversidade(this)`.

### 3. Funcionalidades que faltavam, agora implementadas

- **`cadDisciplina()`** — pede nome, área de conhecimento e departamento responsável; associa a nova disciplina ao departamento (dos dois lados).
- **`gravar*`/`recuperar*`** — persistência real em arquivos-texto (`universidades.txt`, `departamentos.txt`, `disciplinas.txt`, `alunos.txt`, `professores.txt`), um registro por linha, campos separados por `;`. `recuperar` não duplica dados já carregados e reconstrói as associações Departamento↔Universidade e Disciplina↔Departamento.
- **Vazamentos de memória** — todo `new Universidade()`/`new Departamento()`/`new Disciplina()`/`new Aluno()` feito nos menus de cadastro e na recuperação de arquivo agora é rastreado e liberado no destrutor de `Principal` (que também não existia).
- **Destrutor virtual em `Pessoa`** — necessário porque a classe é usada polimorficamente (`Pessoa*` apontando para `Aluno`/`Estagiario`/`Professor`).
- **Entrada de usuário segura** — `cin >> nome` virou leitura de linha inteira (aceita nomes com espaço), e as opções de menu são validadas (entrada não-numérica não trava mais o programa).
- **`main.cpp`** — criado do zero; instancia `Principal` e chama `executar()`.

## O que ainda pode ser melhorado (fora do escopo desta rodada)

- O formato de persistência (texto com `;`) não escapa `;` dentro de nomes — suficiente para fins didáticos, não para produção.
- `calcIdadeProfs()` existe mas não está conectada a nenhuma opção de menu (mesma situação do projeto anterior que você me pediu para revisar) — função "órfã".
- Não há cadastro dinâmico de novos professores; `gravar/recuperarProfessores` só restaura os proventos dos 3 professores fixos (Simão, Einstein, Newton).
- `Professor::~Professor()` chama `zerarProventos()` no destrutor — zera os campos um instante antes de o objeto deixar de existir; inofensivo, mas não faz sentido nenhum (resquício do código original).

## Como rodar no VS Code

1. Abra a pasta `sistema_academico_poo` no VS Code.
2. Instale a extensão **C/C++** (ms-vscode.cpptools), se ainda não tiver.
3. Garanta que você tem um `g++` instalado (MinGW-w64 no Windows, `g++`/`build-essential` no Linux, `xcode-select --install` no macOS).
4. Ajuste o `compilerPath` em `.vscode/c_cpp_properties.json` para onde está o seu `g++` (só afeta o IntelliSense).
5. `Ctrl+Shift+B` para compilar, `F5` para compilar e rodar com debug (o programa é interativo via `cin`, então usa console externo).

## Estrutura do menu

```
1 - Cadastrar   → Disciplina, Departamento, Universidade, Aluno
2 - Executar    → Listar Disciplinas/Departamentos/Universidades/Alunos/
                  Depto. onde Profs trabalham/Pessoas/Proventos
3 - Gravar      → grava cada entidade (ou "0 - Gravar Tudo") em arquivo-texto
4 - Recuperar   → carrega cada entidade (ou "0 - Recuperar Tudo") do arquivo
5 - Sair
```

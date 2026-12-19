# Sistema acadêmico em C++

Programa de terminal que cadastra universidades, departamentos, disciplinas e alunos, e grava os dados em arquivos de texto.

O projeto parte do exemplo de orientação a objetos usado na disciplina da UTFPR. Sobre essa base foram acrescentados o cadastro de disciplinas, a gravação e a leitura em arquivo, a validação das entradas e a compilação fora do Visual Studio.

## Conceitos aplicados

- Herança: `Pessoa` é a base de `Aluno`, `Estagiario` e `Professor`
- Polimorfismo: os proventos são listados por ponteiros para `Pessoa`
- Associação nos dois sentidos entre universidade, departamento e disciplina
- Liberação dos objetos criados com `new` no destrutor de `Principal`

## Como rodar

```bash
g++ -std=c++17 sistema_academico_poo/*.cpp -o sistema
./sistema
```

## Menu

| Opção | O que faz |
| --- | --- |
| 1 Cadastrar | Disciplina, departamento, universidade ou aluno |
| 2 Executar | Lista os dados cadastrados |
| 3 Gravar | Salva em `.txt`, com campos separados por `;` |
| 4 Recuperar | Carrega os arquivos salvos |
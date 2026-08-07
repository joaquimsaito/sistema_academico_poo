#pragma once

// WIN32_LEAN_AND_MEAN e tchar.h só existem no Visual C++ (Windows). Fora
// dele não há _tmain/_TCHAR — não são usados neste projeto (não há função
// main aqui, main.cpp usa main()/char normais), então só evitamos que a
// inclusão quebre a build em Linux/macOS.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <tchar.h>
#endif

#include <stdio.h>
#include <iostream>
using std::cout;
using std::endl;
using std::cin;
using std::ios;
using std::cerr;
#include <fstream>
using std::ofstream;
using std::ifstream;
#include <cstdlib>
#include <string>
using std::string;
#include <sstream>
using std::ostringstream;
#include <limits>
#include <vector>
using std::vector;
#include <list>
using std::list;
#include <algorithm>

// system("cls") e system("Pause") só existem no Windows (cmd.exe). Estas
// macros tornam o programa executável também em Linux/macOS.
#ifdef _WIN32
#define LIMPAR_TELA() system("cls")
#define PAUSAR()      system("pause")
#else
#define LIMPAR_TELA() system("clear")
#define PAUSAR()      do { std::cout << "Pressione ENTER para continuar..."; \
                            std::cin.get(); } while (0)
#endif

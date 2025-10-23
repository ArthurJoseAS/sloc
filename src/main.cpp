/*!
 * @file main.cpp
 * @description
 * This program implements a single line of code count for C/C++ programs.
 * @author	Add your name here
 * @date	September, 9th 2024.
 * @remark On 2022-09-9 changed ...
 */
#include <iostream> //temporario
#include <bits/stdc++.h>
#include <iomanip>
#include <cstdlib>
#include <dirent.h>
#include <string>
#include <utility>
#include <vector>
#include <filesystem>
#include "filehandler.hpp"
/// @brief Vector global para armazenar os dados de todos os arquivos
std::vector<FileInfo> Arquivos;
/*! 
* \brief Struct para armazenar os parametros passados pelo terminal
*/
struct RunningOpt {
  std::vector<std::string> input_list;  //!< This is the list of valid filenames or a directories.
  char sort = 's'; //! Parametro de ordenação
  bool doxygen = false; //! Parametro de comentário doxygen
  bool increasing = true; //! Parametro de ordem crescente ou decrescente
  bool recursive = false; //! Parametro de busca recursiva na pasta
  };

/**
 * \brief Functor para passar a função de comparação
 */
struct Functor{
  bool is_ascending = true;
  char parameter = 'a';
  
  Functor(bool is_asc=true, char a='a'){
    is_ascending = is_asc, parameter = a;
  }
  /*!
  * @brief Função compare para a ordenação
  * @param a Primeiro elemento do fileinfo a ser comparado
  * @param b Segundo elemento do fileinfo a ser comparado
  *
  * @return Retorna verdadeiro se o primeiro elemento é menor que o segundo
  *
  */
  bool operator()(const FileInfo& a, const FileInfo& b) const {
    if(parameter == 'b'){
      return is_ascending ? a.n_blank < b.n_blank : b.n_blank < a.n_blank;
    }
    if(parameter == 'c'){
      return is_ascending ? a.n_comments < b.n_comments : b.n_comments < a.n_comments;
    }
    if(parameter == 't'){
      return is_ascending ? a.type < b.type : b.type < a.type;
    }
    if(parameter == 's'){
      return is_ascending ? a.n_loc < b.n_loc : b.n_loc < a.n_loc;
    }
    if(parameter == 'f'){
      int primeiro = 0, segundo = 0, t1 = a.filename.size(), t2 = b.filename.size();

      for(int i = 0; i < std::min(t1, t2); ++i){
        primeiro = std::tolower(a.filename[i]);
        segundo = std::tolower(b.filename[i]);
        if(primeiro != segundo)
        {
          return is_ascending ? primeiro < segundo : segundo < primeiro;
        }        
      }
      return is_ascending ? t1 < t2 : t2 < t1;
    }
    return is_ascending ? a.n_lines < b.n_lines : b.n_lines < a.n_lines;
  };



  ~Functor() = default;
};


/*!
* @brief Imprime o caractere escolhido uma quantidade definida de vezes.
* @param character Caracter a ser impresso.
* @param amount Quantidade de vezes que vai ser impresso.
*/
void bulk_print(char character, int amount){
  for(int i=0;i<amount;i++){
    std::cout << character;
  }
}
/*!
* @brief Conta a quantidade de caracteres de um inteiro
* @tparam tipo Tipo de dado do numero inteiro
* @param a Numero inteiro a ser analisado
* @return Quantidade de digitos do numero 
*/
template<typename tipo>
int amount_digits(tipo a){
  int count=0;
  if(a==0){
    return 1;
  }
  else
    while(a>0){
      a=a/10;
      count++;
    }
  return count;
}
/*!
* @brief Conta a quantidade de digitos inteiros do float
* @param a Numero inteiro a ser analisado
* @return Quantidade de digitos da parte inteira do float
*/
int amount_digits(float a){
  a = std::trunc(a);
  int count=0;
  if(a==0){
    return 1;
  }
  else
    while(a>0){
      a=std::floor(a/10);
      count++;
    }
  return count;
}
/*!
* @brief Imprime os dados do fileinfo formatados para a tabela de output
* @param arquivo Referência ao FileInfo cujos dados serão impressos
* @param dox Condição de imprimir com as informações de doxygen
* @return Quantidade de digitos do numero 
*/
void print_fileinfo(FileInfo& arquivo, bool dox){
  //Filename             Language        Comments        Blank           Code            All
  int tot_condic;
  tot_condic=arquivo.n_blank+arquivo.n_comments+arquivo.n_loc;
  float porcentocomm=0, porcentoblank=0, porcentocode=0, porcentodocomm=0;
  if(tot_condic != 0){
    porcentocomm=arquivo.n_comments*100./tot_condic;
    porcentodocomm=arquivo.n_doxycom*100./tot_condic;
    porcentoblank=arquivo.n_blank*100./tot_condic;
    porcentocode=arquivo.n_loc*100./tot_condic;
  }
  int spaces1=21;
  int spaces2=16;
  int spaces3=16;
  int spaces4=16;
  int spaces5=16;
  int spacesdox=16;
  if(arquivo.filename.size()>19){
    std::string substring= "~";
    substring+=arquivo.filename.substr(arquivo.filename.size()-1-18, 19);
    std::cout << substring;
    spaces1-=substring.size();
  }
  else{
    std::cout << arquivo.filename;
    spaces1-=arquivo.filename.size();
  }
  bulk_print(' ', spaces1);
  switch (arquivo.type)
  {
  case(UNDEF):
    std::cout << "???";
    bulk_print(' ', spaces2-3);
    break;
  case(CPP):
    std::cout << "C++";
    bulk_print(' ', spaces2-3);
    break;
  case(C):
    std::cout << "C";
    bulk_print(' ', spaces2-1);
    break;
  case(H):
    std::cout << "C/C++";
    bulk_print(' ', spaces2-5);
    break;
  case(HPP):
    std::cout << "C++";
    bulk_print(' ', spaces2-3);
    break;
  }
  std::cout << std::fixed << std::setprecision(1) << arquivo.n_comments << " (" << porcentocomm << "%)";
  spaces3=spaces3-amount_digits(arquivo.n_comments)-(amount_digits(porcentocomm) + 6); //esse 6 é a quantidade de caracteres adicionados pelo espaço + () + . + a primeira casa decimal do float + %
  bulk_print(' ', spaces3);

  if(dox){
    std::cout << std::fixed << std::setprecision(1) << arquivo.n_doxycom << " (" << porcentodocomm << "%)";
    spacesdox=spacesdox-amount_digits(arquivo.n_doxycom)-(amount_digits(porcentodocomm) + 6);
    bulk_print(' ', spacesdox);
  }

  std::cout << arquivo.n_blank << " (" << porcentoblank << "%)";
  spaces4 = spaces4 - amount_digits(arquivo.n_blank) - (amount_digits(porcentoblank)+6);
  bulk_print(' ', spaces4);

  std::cout << arquivo.n_loc << " (" << porcentocode << "%)";
  spaces5=spaces5-amount_digits(arquivo.n_loc)-(amount_digits(porcentocode) + 6);
  bulk_print(' ', spaces5);

  std::cout << arquivo.n_lines;
}
/*!
* @brief Converte a string em minúsculo
* @param normal String a ser convertida
* @return String convertida para minusculo 
*/
std::string stringtolower(std::string normal){
  for(char i : normal){
    i = tolower(i);
  }
  return normal;
}
/*! 
* @brief Analisa se a extensão do arquivo lido é suportada 
* @param extension string contendo a extensão a ser analisada
* @param File Ponteiro para o arquivo a ser alterado
* @return true se for suportada false se não for
*/ 
bool permit(std::string extension, FileInfo* File){
  if(stringtolower(extension) == "c"){File->type = C; return true;}
  else if(stringtolower(extension) == "cpp"){File->type = CPP; return true;}
  else if(stringtolower(extension) == "hpp"){File->type = HPP; return true;}
  else if(stringtolower(extension) == "h"){File->type = H; return true;}
  
  return false;
}
/*! 
* @brief Imprime o prompt do -h/--help
*/ 
void givehelp(){
  std::cout << "Welcome to sloc cpp, version 1.0, (c) MidGap/UFRN.\n\
  \n\
  NAME\n\
    sloc - single line of code counter.\n\
  \n\
  SYNOPSIS\n\
    sloc [-h | --help] [-r] [(-s | -S) f|t|c|b|s|a] <file | directory>\n\
  \n\
  EXAMPLES\n\
    sloc main.cpp sloc.cpp\n\
      Counts loc, comments, blanks of the source files 'main.cpp' and 'sloc.cpp'\n\
  \n\
    sloc source\n\
      Counts loc, comments, blanks of all C/C++ source files inside 'source'\n\
  \n\
    sloc -r -s c source\n\
      Counts loc, comments, blanks of all C/C++ source files recursively inside 'source'\n\
      and sort the result in ascending order by # of comment lines.\n\
  \n\
  DESCRIPTION\n\
    Sloc counts the individual number **lines of code** (LOC), comments, and blank\n\
    lines found in a list of files or directories passed as the last argument\n\
    (after options).\n\
    After the counting process is concluded the program prints out to the standard\n\
    output a table summarizing the information gathered, by each source file and/or\n\
    directory provided.\n\
    It is possible to inform which fields sloc should use to sort the data by, as\n\
    well as if the data should be presented in ascending/descending numeric order.\n\
  \n\
  OPTIONS:\n\
    -h/--help\n\
              Display this information.\n\
  \n\
    -r\n\
              Look for files recursively in the directory provided.\n\
  \n\
    -d\n\
              Details the amount of doxygen style comments\n\
    \n\
    -s f|t|c|b|s|a\n\
              Sort table in ASCENDING order by (f)ilename, (t) filetype,\n\
              (c)omments, (b)lank lines, (s)loc, or (a)ll. Default is to show\n\
              files in ordem of appearance.\n\
  \n\
    -S f|t|c|b|s|a\n\
              Sort table in DESCENDING order by (f)ilename, (t) filetype,\n\
              (c)omments, (b)lank lines, (s)loc, or (a)ll. Default is to show\n\
              files in ordem of appearance.\n";

}
/*!
 * @brief Recebe um dos inputs do usuário e analisa se é válido para usar no programa
 * @param possib O input a ser analisado.
 * @param Opt Ponteiro para o RunningOpt do programa
 * @param look Booleano para saber se é preciso ter o complemento para um argumento
 * @return Retorna 0 se o input é válido, retorna -1 se é inválido, retorna 1 tem um -s como parâmetro, retorna 8 para o -h/--help
*/
int validarguments(std::string possib, RunningOpt* Opt, bool look){
  if(look){
    possib = stringtolower(possib);
    if(possib == "f" || possib == "t" || possib == "c" || possib == "b" || possib == "s" || possib == "a"){
      Opt->sort = possib[0];
      return 0;
    }
    else
    return -1;
  }
  if(possib == "-d"){
    Opt->doxygen = true;
    return 0;
  }

  if(possib == "-h" || possib == "--help"){
    return 8;
  }
  else if ( possib == "-r"){
    Opt->recursive = true;
    return 0;
  }
  else if ( possib == "-s"){
    Opt->increasing = true;
    return 1;
  }
  else if ( possib == "-S"){
    Opt->increasing = false;
    return 1;
  }

  return -1;
}
/*!
 *  @brief Recebe os argumentos utilizados e lida com cada um. 
 *  @param argc Quantidade de argumentos(incluindo o nome do executável).
 *  @param argv Array de arrays de caracteres que contém cada um dos argumentos como um array de caracteres.
 *  @param Opt Ponteiro para o objeto que representa as configurações do programa. 
 *
*/
void handleargv(int argc, char* argv[], RunningOpt* Opt){
  std::vector<std::string> strings;
  if(argc == 1){
    std::cout << "Insufficient parameters. Try \"sloc [-h]\" for more information.\n";
    exit(1);
  }
  for(int i=1; i<argc; ++i){
    strings.push_back(argv[i]);
  }  
  bool lookingfor = false;
  for(int i=0; i<argc-1; ++i){
    if(strings[i][0] == '-' || lookingfor == true){
      int k = validarguments(strings[i], Opt, lookingfor);
      lookingfor = false;
      if(k == 8){
        givehelp();
        exit(0);
      }
      if(k == -1){
        std::cout << "Invalid argument \"" << strings[i] << "\"\n";
        exit(1);
      } 
      if(k == 1){ 
        lookingfor = true;
        if(i+1==argc-1){
          std::cout << "Missing sorting parameter, try \"sloc [-h]\" for more information.\n";
          exit(1);
        }
      }
    }
    else
    {
      Opt->input_list.push_back(strings[i]);
    }
  }
  }
/*!
 * @brief Trabalha com os arquivos/diretórios passados para leitura.
 * @param Name Nome do arquivo/diretório a ser analisado.
 * @param Options Ponteiro para o objeto que representa as configurações do programa.
 * @param recursivestep Booleano para representar se a função já foi recursivamente chamada.
 *
*/
  void handleinput(std::string Name, RunningOpt* Options, bool recursivestep){
    std::string extension;
    std::filesystem::path path = Name;
    if(std::filesystem::is_directory(path)){  
      for (const auto& entry : std::filesystem::directory_iterator(path)) {
        if( std::filesystem::is_regular_file(entry.path()) || (std::filesystem::is_directory(entry.path()) && Options->recursive == true) )
        {
          handleinput(entry.path().string(), Options, 1);
        }
      }
    }
    else if(std::filesystem::is_regular_file(path)){
      FileInfo File;
      for(int i=Name.size() - 1 ; i>0 ; --i){
        if( Name[i] == '.') break;
        extension = Name[i] + extension;
      }
      if(permit(extension, &File)){
        File.filename = path.string();
        filesloc(File);
        Arquivos.push_back(File);
      

        // READ file.               
      }
      else if(recursivestep==0){
        std::cout << "Sorry, can't read " << extension << " file.\n" ;
      }
    }
    else{
      std::cout << "Cannot read '" << path << "': No such file or directory\n";
    }
  }

/// @brief Gera a interface do programa
/// @param Options Opções definidas do programa
void table(RunningOpt& Options){

  int n;
  if(Options.doxygen){
    n = 117;
    bulk_print('-', n); 
    std::cout << "\nFilename             Language        Comments        Doxygen         Blank           Code            All" << "\n";
  
  }
  else{
    n = 101;
    bulk_print('-', n); 
    std::cout << "\nFilename             Language        Comments        Blank           Code            All" << "\n";
  }
  //fname lang = 13 espaços
  //lang comm = 8 espaços
  //comm blank = 8 espaços
  //blank code = 11 espaços
  //code all 12 espaços
  bulk_print('-', n);
  std::cout << "\n";
  int count_comms=0;
  int count_blanks=0;
  int count_code=0;
  int count_all=0;
  int count_dox=0;
  for(FileInfo arquivo : Arquivos){
    count_comms+=arquivo.n_comments;
    count_blanks+=arquivo.n_blank;
    count_code+=arquivo.n_loc;
    count_all+=arquivo.n_lines;
    count_dox+=arquivo.n_doxycom;
    print_fileinfo(arquivo, Options.doxygen);
    std::cout << "\n";
  }
  bulk_print('-', n);
  std::cout << "\n";

  
  if(Arquivos.size() > 1)
  {
    std::cout << "SUM";
    bulk_print(' ', 34);

    std::cout << count_comms;
    bulk_print(' ', 16-amount_digits(count_comms));

    if(Options.doxygen){
    std::cout << count_dox;
    bulk_print(' ', 16-amount_digits(count_dox));
    }

    std::cout << count_blanks;
    bulk_print(' ', 16-amount_digits(count_blanks));
    
    std::cout << count_code;
    bulk_print(' ', 16-amount_digits(count_code));

    std::cout << count_all;
    
    std::cout << "\n";

    bulk_print('-', n);
    std::cout << "\n";
  }

}  

//== Main entry

int main(int argc, char* argv[]) {
  std::vector<FileInfo> db;
  RunningOpt Options;
  handleargv(argc, argv, &Options);
  Functor cmp{Options.increasing, Options.sort};
  if(Options.input_list.empty()) {
  std::cout << "No files were passed, try \"sloc [-h]\"\n";
  exit(1);
  }
  for(std::string Files : Options.input_list){
    handleinput(Files, &Options, 0);
  }

  std::sort(Arquivos.begin(), Arquivos.end(), cmp);

  if(Arquivos.size() != 0){
    table(Options);
  }

  return EXIT_SUCCESS;
}
/*-----------------------------------------------------------------------------------------------------
Filename             Language        Comments        Blank           Code            All
-----------------------------------------------------------------------------------------------------
src/core/cowsay.h    C/C++ header    93 (56.0%)      19 (11.4%)      96 (57.8%)      166
src/core/main.cpp    C++             41 (64.1%)      7 (10.9%)       17 (26.6%)      64
src/core/cowsay.cpp  C++             165 (35.5%)     26 (5.6%)       330 (71.0%)     465
-----------------------------------------------------------------------------------------------------
SUM                                  299             52              443             695
-----------------------------------------------------------------------------------------------------*/


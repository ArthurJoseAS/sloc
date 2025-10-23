#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include "filehandler.hpp"
//condições de ser um comentário
//coisas pra se ligar
// se houver um \' ou \" isso não conta como aspa 


/*!
 * Takes a FileInfo object with filename only and fills the object with it's data.
 *
 * @param file The file that was sent for analysis.
 */
void filesloc(FileInfo& file){
  std::ifstream arquivo(file.filename);
  bool aspas = false;
  bool aspassimples = false;
  bool contrabarra = false;
  bool barra = false;
  bool comentario = false;
  bool doxygen = false;
  std::string nullchars = " \t\r\f\v\n\b\a";

  if(arquivo.is_open()){
    
    std::string line;
    
    while(std::getline(arquivo, line)){
      bool loc = false;
    
      int tamanho = line.size();
      file.n_lines++;
      int qtdevazia=0;
      for(int i=0; i<tamanho; ++i){

        if(nullchars.find(line[i]) != std::string::npos){ 
         qtdevazia++; 
        }
      }
      if(tamanho == qtdevazia){
          if(!comentario) file.n_blank++;
          else file.n_comments++;
          if(doxygen) file.n_doxycom++;
          continue;
      }

      for(int i=0; i<tamanho; ++i){
        char a = line[i];
        if(a == '\\' && !comentario && !contrabarra && i != tamanho-1){
          contrabarra = true;
          continue;
        }
        if(contrabarra){
          contrabarra = !contrabarra;
          continue;
        }
        if(!comentario && !aspas){
          if(a == '/'){
            if(barra){
              comentario = false;
              barra = false;
              file.n_comments++;
              if(i != tamanho - 1 && line[i+1] == '/'){
                file.n_doxycom++;
              }
              break;
            }
            else barra = true;
            continue;
          }
          if(barra){
            if(a == '*'){
              comentario = true;
              if(i != tamanho - 1 && line[i+1] == '!'){
                doxygen = true;
              }
              continue;
            }
            else barra = false;
          }
        }
        if(comentario){
          if(a == '*' && i != tamanho-1 && line[i+1] == '/'){ //  verificar tamanho antes pra evitar seg fault
            file.n_comments++;
            if(doxygen){
              file.n_doxycom++;
              doxygen = false;
            }
            comentario = false;
            i++;
            continue;
          }
        }
        if(!comentario && !contrabarra){
          if(a == '"' && !aspassimples){
            aspas = !aspas;
          }
          if(a == '\'' && !aspas){
            aspassimples = !aspassimples;
          }
        }
        if(!comentario && nullchars.find(a) == std::string::npos){
          loc = true;
        }



      }

      if(loc){
        file.n_loc++;
      }
      if(comentario){
        file.n_comments++;
      }
      if(doxygen){
        file.n_doxycom++;
      }





    }



  }

  else{
    std::cout << "Unable to read file: " << file.filename << "\n";
  }
}
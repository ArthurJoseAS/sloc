#ifndef __FILEHAND
#define __FILEHAND

#include <cstdlib>
#include <sstream>
#include <fstream>
#include <dirent.h>
#include <string>
#include <utility>
#include <vector>
#include <filesystem>


enum lang_type_e {
  C = 0,  //!< C language
  CPP,    //!< C++ language
  H,      //!< C/C++ header
  HPP,    //!< C++ header
  UNDEF,  //!< Undefined type.
};


//== Class/Struct declaration

/// Integer type for counting lines.
using count_t = unsigned long;


/// Stores the file information we are collecting.
//O struct vai ser o tipo de retorno da função do filehandler.
//ele vai conter: o numero de linhas de codigo, numero de linhas de comentario, numero de linhas vazias, numero de linhas real


class FileInfo {
  public:
  std::string filename;  //!< the filename.
  lang_type_e type;      //!< the language type.
  count_t n_blank;       //!< # of blank lines in the file.
  count_t n_comments;    //!< # of comment lines.
  count_t n_loc;         //!< # lines of code.
  count_t n_lines;       //!< # of lines.
  count_t n_doxycom;
  /// Ctro.
  FileInfo(std::string fn = "",
           lang_type_e t = UNDEF,
           count_t nb = 0,
           count_t nc = 0,
           count_t nl = 0,
           count_t ni = 0,
           count_t nd = 0)
      : filename{ std::move(fn) }, type{ t }, n_blank{ nb }, n_comments{ nc }, n_loc{ nl },
        n_lines{ ni }, n_doxycom{ nd }
  {
    /* empty*/  
  }



};
void filesloc(FileInfo&);

#endif
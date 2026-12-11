%option noyywrap

%{
    #include <iostream>
    #include <string>
    #include <cstdlib>
    #include "matrice.hpp"

    #include "parser.tab.hpp"

%}

%%

addRow                      { return add_row; }

addColumn                   { return add_column; }

print                       { return print; }

[a-zA-Z_][a-zA-Z_0-9]*      { 
        yylval.s = new std::string(yytext);
        return id; 
    }

[()+\-=\[\];,~]             { return *yytext; }

-?[0-9]+([.][0-9]+)?        { 
        yylval.d = atof(yytext);
        return broj; 
    }

[ \t\n]|"//".*              { }

.                           {
        std::cerr << "Leksicka greska: " << yytext << std::endl;
        exit(EXIT_FAILURE);
    }

%%
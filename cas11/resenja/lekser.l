%option noyywrap

%{
    #include <iostream>
    #include <cstdlib>
    #include <string>
    #include "sintaksno_stablo.hpp"
    #include "parser.tab.hpp"
%}

%%

"def"                   { return def; }

"print"                 { return print; }

[a-zA-Z_][a-zA-Z_0-9]*  { 
        yylval.s = new std::string(yytext);
        return id; 
    }

[0-9]+([.][0-9]+)?      { 
        yylval.d = atof(yytext);
        return broj; 
    }

"=="                    { return jednako; }

[()\-*+;=]              { return *yytext; }

[ \t\n]|"//".*          { }

.                       {
        std::cerr << "Leksicka greska: " << yytext << std::endl;
        exit(EXIT_FAILURE);
    }

%%
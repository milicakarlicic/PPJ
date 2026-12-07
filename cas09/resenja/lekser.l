%option noyywrap

%{
    #include <iostream>
    #include <cstdlib>
    #include <vector>
    #include "polinomi.hpp"
    #include "parser.tab.hpp"
%}

%%

"poly"                  { return poly; }

"print"                 { return print; }

"deg"                   { return deg; }

"int"                   { return integral; }

"=="                    { return jednako; }

"!="                    { return razlicito; }

[a-zA-Z_][a-zA-Z_0-9]*  { 
        yylval.s = new std::string(yytext);
        return id; 
    }

[=;,<>()*\-+\[\]']      { return *yytext; }

-?[0-9]+([.][0-9]+)?    { 
        yylval.d = atof(yytext);
        return broj; 
    }

[ \t\n]                 { }

.                       {
        std::cerr << "Leksicka greska: " << yytext << std::endl;
        exit(EXIT_FAILURE);
    }

%%
%option noyywrap

%{
    #include <iostream>
    #include <string>
    #include <cstdlib>
    #include "parser.tab.hpp"
%}

%%

"print"                     { return print; }

[a-zA-Z_][a-zA-Z_0-9]*      { 
        yylval.s = new std::string(yytext);
        return id; 
    }

0|[1-9][0-9]*               { 
        yylval.i = atoi(yytext);
        return broj; 
    }

[+*()/\-;=]                 { return *yytext; } 

[ \t\n]                     { }

"=="                        { return jednako; }

"!="                        { return razlicito; }

"//".*                      { } // ignorisemo komentare

.                           {
        std::cerr << "Leksicka greska: " << yytext << std::endl;
        exit(EXIT_FAILURE);
    }

%%
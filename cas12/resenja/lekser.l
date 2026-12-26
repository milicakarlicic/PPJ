%option noyywrap

%{
    #include <iostream>
    #include <cstdlib>
    #include <string>
    #include "sintaksno_stablo.hpp"
    #include "parser.tab.hpp"
%}

%%

"begin"                 { return begin_token; }

"end"                   { return end_token; }

"while"                 { return while_token; }

"if"                    { return if_token; }

"then"                  { return then_token; }

"else"                  { return else_token; }

"print"                 { return print_token; }

"do"                    { return do_token; }

":="                    { return dodela_token; }

[a-zA-Z_][a-zA-Z_0-9]*  { 
        yylval.s = new std::string(yytext);
        return id_token; 
    }

[0-9]+                  { 
        yylval.i = atoi(yytext);
        return broj_token; 
    }

[<>+;.\-()]             { return *yytext; }

[ \t\n]                 { }

.                       {
        std::cerr << "Leksicka greska: " << yytext << std::endl;
        exit(EXIT_FAILURE);
    }

%%
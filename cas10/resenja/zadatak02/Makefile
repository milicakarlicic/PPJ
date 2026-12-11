CXX = g++

izvrsni: parser.tab.o lex.yy.o tablica_simbola.o matrice.o
	$(CXX) $^ -o $@

matrice.o: matrice.cpp matrice.hpp
	$(CXX) -c $<

tablica_simbola.o: tablica_simbola.cpp tablica_simbola.hpp
	$(CXX) -c $<	

parser.tab.o: parser.tab.cpp parser.tab.hpp tablica_simbola.hpp
	$(CXX) -c $< 

parser.tab.cpp parser.tab.hpp: parser.ypp
	bison -d $<

lex.yy.o: lex.yy.c parser.tab.hpp tablica_simbola.hpp
	$(CXX) -c $< 

lex.yy.c: lekser.l
	flex $<

.PHONY: clean
clean:	
	rm -f *.o parser.tab* lex.yy* izvrsni

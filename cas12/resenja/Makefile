CXX = g++

izvrsni: lex.yy.o parser.tab.o tablica_simbola.o sintaksno_stablo.o
	$(CXX) $^ -o $@

sintaksno_stablo.o: sintaksno_stablo.cpp sintaksno_stablo.hpp
	$(CXX) -c $<

tablica_simbola.o: tablica_simbola.cpp tablica_simbola.hpp 
	$(CXX) -c $<

lex.yy.o: lex.yy.c parser.tab.hpp sintaksno_stablo.hpp
	$(CXX) -c $<

lex.yy.c: lekser.l
	flex $<

parser.tab.o: parser.tab.cpp parser.tab.hpp tablica_simbola.hpp sintaksno_stablo.hpp
	$(CXX) -c $<

parser.tab.cpp parser.tab.hpp: parser.ypp
	bison -d -v $<

.PHONY: clean
clean:
	rm -f *.o parser.tab* lex.yy* izvrsni parser.output
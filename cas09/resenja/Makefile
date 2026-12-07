CXX = g++

izvrsni: lex.yy.o parser.tab.o polinomi.o
	$(CXX) $^ -o $@

polinomi.o: polinomi.cpp polinomi.hpp
	$(CXX) -c $<

lex.yy.o: lex.yy.c parser.tab.hpp polinomi.hpp
	$(CXX) -c $<

lex.yy.c: lekser.l parser.tab.hpp
	flex $<

parser.tab.o: parser.tab.cpp parser.tab.hpp polinomi.hpp
	$(CXX) -c $<

parser.tab.cpp parser.tab.hpp: parser.ypp
	bison -d $<

.PHONY: clean
clean:
	rm -f *.o parser.tab* lex.yy* izvrsni
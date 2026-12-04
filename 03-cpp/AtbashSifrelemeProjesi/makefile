all : compile run

compile :
	g++ -Iinclude -c src/Atbash.cpp -o lib/Atbash.o
	g++ -Iinclude -c src/main.cpp -o lib/main.o
	g++ -Iinclude lib/main.o lib/Atbash.o -o AtbashSifreleme

run :
	./AtbashSifreleme
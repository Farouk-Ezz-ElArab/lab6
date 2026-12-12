lab6:
	g++ -std=c++11 -Wall -I. -Ialgorithms -o lab6 *.cpp algorithms/*.cpp

clean:
	rm -f lab6
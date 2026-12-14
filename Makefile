lab6: $(wildcard *.cpp algorithms/*.cpp *.h)
	g++ -std=c++11 -Wall -I. -Ialgorithms -o lab6 *.cpp algorithms/*.cpp

clean:
	rm -f lab6

.PHONY: clean
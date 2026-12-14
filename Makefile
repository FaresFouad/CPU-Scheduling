build: lab6.cpp
	g++ -std=c++17 lab6.cpp -o lab6

run: build
	./lab6 < $(FILE)

test: build
	cat $(Input) | ./lab6 | diff $(Output) -

clean:
	rm -f lab6
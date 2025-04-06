practice: main.cpp practice-logic.h
	gcc main.cpp -o practice -lraylib -lstdc++

run: practice
	./practice

clean:
	rm -f practice
practice: main.cpp
	gcc main.cpp -o practice -lraylib

run: practice
	./practice

clean:
	rm -f practice
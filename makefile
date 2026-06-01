CXX = g++
CXXFLAGS = -Wall

mytest: dealer.o mytest.cpp
	$(CXX) $(CXXFLAGS) dealer.o mytest.cpp -o mytest

dealer.o: dealer.h dealer.cpp
	$(CXX) $(CXXFLAGS) -c dealer.cpp

driver: dealer.o driver.cpp
	$(CXX) $(CXXFLAGS) dealer.o driver.cpp -o driver

run_driver:
	./driver

clean:
	rm *~
	rm *.o

run:
	./mytest

val:
	valgrind ./mytest
debug:
	gdb gdbarg1 --args ./mytest
CXX = g++
CXXFLAGS = -std=c++17 -Wall

DIAS = Dia1/dia1 Dia7/dia7 Dia6/dia6 Dia8/dia8

all: $(DIAS)

Dia1/dia1: Dia1/dia1.cpp
	$(CXX) $(CXXFLAGS) Dia1/dia1.cpp -o Dia1/dia1

Dia7/dia7: Dia7/dia7.cpp
	$(CXX) $(CXXFLAGS) Dia7/dia7.cpp -o Dia7/dia7

Dia6/dia6: Dia6/dia6.cpp
	$(CXX) $(CXXFLAGS) Dia6/dia6.cpp -o Dia6/dia6

Dia8/dia8: Dia8/dia8.cpp
	$(CXX) $(CXXFLAGS) Dia8/dia8.cpp -o Dia8/dia8

clean:
	rm -f $(DIAS)

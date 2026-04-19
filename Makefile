CPPFLAGS = -Wall -Wextra -I ~/Source/asio-1.36.0/include -DASIO_STANDALONE

pch:
	g++ -x c++-header $(CPPFLAGS) pch.hpp -o pch.hpp.ghc

all:
	g++ $(CPPFLAGS) main.cpp -o server
